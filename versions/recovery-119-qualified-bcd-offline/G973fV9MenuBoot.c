#include "G973fV9MenuBoot.h"
#include "G973fLinuxMenuBoot.h"
#include <Guid/Acpi.h>
#include <Guid/Fdt.h>
#include <Protocol/LoadedImage.h>
#include <Protocol/DevicePath.h>
#include <Protocol/LoadFile2.h>
#include <Protocol/SimpleFileSystem.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/UefiLib.h>
#include <Library/DevicePathLib.h>
#include <Library/MemoryAllocationLib.h>
#include <Library/BaseMemoryLib.h>
#include <Library/BaseCryptLib.h>
#include <Library/DebugLib.h>
#include "G973fV9PinnedProfile.h"
STATIC BOOLEAN mV9Dirty=FALSE;
STATIC VOID *mRegisteredInitrd=NULL;
STATIC EFI_HANDLE mInitrdHandle=NULL;
STATIC EFI_STATUS EFIAPI LoadPinnedInitrd(EFI_LOAD_FILE2_PROTOCOL*,EFI_DEVICE_PATH_PROTOCOL*,BOOLEAN,UINTN*,VOID*);
STATIC EFI_LOAD_FILE2_PROTOCOL mInitrdProtocol={LoadPinnedInitrd};
typedef struct {VENDOR_DEVICE_PATH Vendor;EFI_DEVICE_PATH_PROTOCOL End;} INITRD_MEDIA_PATH;
STATIC_ASSERT(sizeof(INITRD_MEDIA_PATH)==24,"standard initrd device path size");
STATIC INITRD_MEDIA_PATH mInitrdPath={
 {{MEDIA_DEVICE_PATH,MEDIA_VENDOR_DP,{sizeof(VENDOR_DEVICE_PATH),0}},
  {0x5568e427,0x68fc,0x4f3d,{0xac,0x74,0xca,0x55,0x52,0x31,0xcc,0x68}}},
 {END_DEVICE_PATH_TYPE,END_ENTIRE_DEVICE_PATH_SUBTYPE,{sizeof(EFI_DEVICE_PATH_PROTOCOL),0}}
};
BOOLEAN G973fV9DescriptionClean(VOID){return !mV9Dirty&&!mRegisteredInitrd&&!mInitrdHandle;}
STATIC BOOLEAN HasConfigTable(CONST EFI_GUID *Guid){
 VOID *Table=NULL;return !EFI_ERROR(EfiGetSystemConfigurationTable((EFI_GUID*)Guid,&Table))&&Table!=NULL;
}
STATIC EFI_STATUS EFIAPI LoadPinnedInitrd(EFI_LOAD_FILE2_PROTOCOL *This,EFI_DEVICE_PATH_PROTOCOL *FilePath,BOOLEAN BootPolicy,UINTN *BufferSize,VOID *Buffer){
 if(This!=&mInitrdProtocol||!FilePath||!BufferSize||!IsDevicePathEnd(FilePath)||DevicePathNodeLength(FilePath)!=sizeof(EFI_DEVICE_PATH_PROTOCOL))return EFI_INVALID_PARAMETER;
 if(BootPolicy)return EFI_UNSUPPORTED;
 if(!mRegisteredInitrd||!mInitrdHandle)return EFI_NOT_READY;
 if(!Buffer||*BufferSize<V9_INITRD_SIZE){*BufferSize=V9_INITRD_SIZE;return EFI_BUFFER_TOO_SMALL;}
 CopyMem(Buffer,mRegisteredInitrd,V9_INITRD_SIZE);*BufferSize=V9_INITRD_SIZE;return EFI_SUCCESS;
}
STATIC EFI_STATUS ReadPinned(EFI_HANDLE Esp,CONST CHAR16 *Name,UINTN ExpectedSize,CONST UINT8 ExpectedHash[32],OUT VOID **Result){
 EFI_SIMPLE_FILE_SYSTEM_PROTOCOL *Fs=NULL;EFI_FILE_PROTOCOL *Root=NULL,*File=NULL;
 EFI_STATUS S;VOID *Bytes=NULL;UINT8 Digest[32],Extra;UINTN Total=0,Size;
 if(!Esp||!Name||!ExpectedSize||!Result)return EFI_INVALID_PARAMETER;*Result=NULL;
 S=gBS->HandleProtocol(Esp,&gEfiSimpleFileSystemProtocolGuid,(VOID**)&Fs);
 if(EFI_ERROR(S)||!Fs||!Fs->OpenVolume)return EFI_ERROR(S)?S:EFI_NOT_READY;
 S=Fs->OpenVolume(Fs,&Root);if(EFI_ERROR(S)||!Root||!Root->Open||!Root->Close)return EFI_ERROR(S)?S:EFI_NOT_READY;
 S=Root->Open(Root,&File,(CHAR16*)Name,EFI_FILE_MODE_READ,0);
 if(EFI_ERROR(S)||!File||!File->Read||!File->Close){S=EFI_ERROR(S)?S:EFI_NOT_READY;goto Done;}
 Bytes=AllocatePool(ExpectedSize);if(!Bytes){S=EFI_OUT_OF_RESOURCES;goto Done;}
 while(Total<ExpectedSize){
  Size=ExpectedSize-Total;S=File->Read(File,&Size,(UINT8*)Bytes+Total);
  if(EFI_ERROR(S)||!Size||Size>ExpectedSize-Total){S=EFI_ERROR(S)?S:EFI_COMPROMISED_DATA;goto Done;}Total+=Size;
 }
 Size=1;S=File->Read(File,&Size,&Extra);
 if(EFI_ERROR(S)||Size){S=EFI_ERROR(S)?S:EFI_COMPROMISED_DATA;goto Done;}
 if(!Sha256HashAll(Bytes,ExpectedSize,Digest)||CompareMem(Digest,ExpectedHash,sizeof(Digest))){S=EFI_SECURITY_VIOLATION;goto Done;}
 *Result=Bytes;Bytes=NULL;S=EFI_SUCCESS;
Done:
 if(Bytes)FreePool(Bytes);
 if(File&&File->Close)(VOID)File->Close(File);
 if(Root&&Root->Close)(VOID)Root->Close(Root);
 return S;
}
STATIC EFI_STATUS RunPinnedV9(BOOLEAN ExplicitSelected,CONST CHAR16 *Options,UINT32 OptionSize){
 EFI_HANDLE Esp=NULL,Image=NULL,Existing=NULL;EFI_DEVICE_PATH_PROTOCOL *ImagePath=NULL,*InitPath;
 EFI_LOADED_IMAGE_PROTOCOL *Loaded=NULL;VOID *Kernel=NULL,*Initrd=NULL,*Fdt=NULL,*OldOptions=NULL;
 UINT32 OldOptionsSize=0;CHAR16 *ExitData=NULL;UINTN ExitDataSize=0;EFI_STATUS S,Cleanup;
 BOOLEAN FdtInstalled=FALSE,OptionsChanged=FALSE;
 if(!ExplicitSelected)return EFI_ABORTED;
 if(!G973fLinuxDescriptionClean()||!G973fV9DescriptionClean()||HasConfigTable(&gEfiAcpi20TableGuid)||HasConfigTable(&gEfiAcpi10TableGuid)||HasConfigTable(&gFdtTableGuid))return EFI_NOT_READY;
 InitPath=(EFI_DEVICE_PATH_PROTOCOL*)&mInitrdPath;
 S=gBS->LocateDevicePath(&gEfiLoadFile2ProtocolGuid,&InitPath,&Existing);
 if(!EFI_ERROR(S))return EFI_NOT_READY;
 if(S!=EFI_NOT_FOUND)return S;
 S=G973fResolveExactLinuxEsp(&Esp);if(EFI_ERROR(S))goto Done;
 S=ReadPinned(Esp,mV9KernelPath,V9_KERNEL_SIZE,mV9KernelSha,&Kernel);if(EFI_ERROR(S))goto Done;
 S=ReadPinned(Esp,mV9InitrdPath,V9_INITRD_SIZE,mV9InitrdSha,&Initrd);if(EFI_ERROR(S))goto Done;
 ImagePath=FileDevicePath(Esp,(CHAR16*)mV9KernelPath);if(!ImagePath){S=EFI_OUT_OF_RESOURCES;goto Done;}
 S=gBS->LoadImage(TRUE,gImageHandle,ImagePath,Kernel,V9_KERNEL_SIZE,&Image);
 DEBUG((DEBUG_INFO,"G973f v9 ordinary EFI stub LoadImage: %r\n",S));
 if(EFI_ERROR(S)||!Image){S=EFI_ERROR(S)?S:EFI_LOAD_ERROR;goto Done;}
 S=gBS->HandleProtocol(Image,&gEfiLoadedImageProtocolGuid,(VOID**)&Loaded);
 if(EFI_ERROR(S)||!Loaded||Loaded->DeviceHandle!=Esp){S=EFI_ERROR(S)?S:EFI_COMPROMISED_DATA;goto Done;}
 Fdt=AllocateCopyPool(sizeof(mV9FdtData),mV9FdtData);
 if(!Fdt){S=EFI_OUT_OF_RESOURCES;goto Done;}
 S=gBS->InstallConfigurationTable(&gFdtTableGuid,Fdt);
 if(EFI_ERROR(S))goto Done;
 FdtInstalled=TRUE;
 mRegisteredInitrd=Initrd;
 S=gBS->InstallMultipleProtocolInterfaces(&mInitrdHandle,&gEfiDevicePathProtocolGuid,&mInitrdPath,&gEfiLoadFile2ProtocolGuid,&mInitrdProtocol,NULL);
 if(EFI_ERROR(S)||!mInitrdHandle){
  if(mInitrdHandle){mV9Dirty=TRUE;}else mRegisteredInitrd=NULL;
  S=EFI_ERROR(S)?S:EFI_DEVICE_ERROR;goto Done;
 }
 OldOptions=Loaded->LoadOptions;OldOptionsSize=Loaded->LoadOptionsSize;
 Loaded->LoadOptions=(VOID*)Options;Loaded->LoadOptionsSize=OptionSize;OptionsChanged=TRUE;
 S=gBS->StartImage(Image,&ExitDataSize,&ExitData);
 DEBUG((DEBUG_INFO,"G973f v9 ordinary EFI stub returned: %r\n",S));
Done:
 if(ExitData)FreePool(ExitData);
 if(OptionsChanged){Loaded->LoadOptions=OldOptions;Loaded->LoadOptionsSize=OldOptionsSize;}
 if(mInitrdHandle){
  Cleanup=gBS->UninstallMultipleProtocolInterfaces(mInitrdHandle,&gEfiDevicePathProtocolGuid,&mInitrdPath,&gEfiLoadFile2ProtocolGuid,&mInitrdProtocol,NULL);
  if(EFI_ERROR(Cleanup)){mV9Dirty=TRUE;Initrd=NULL;if(!EFI_ERROR(S))S=Cleanup;}
  else{mInitrdHandle=NULL;mRegisteredInitrd=NULL;}
 }
 if(FdtInstalled){
  Cleanup=gBS->InstallConfigurationTable(&gFdtTableGuid,NULL);
  if(EFI_ERROR(Cleanup)||HasConfigTable(&gFdtTableGuid)){mV9Dirty=TRUE;Fdt=NULL;if(!EFI_ERROR(S))S=EFI_ERROR(Cleanup)?Cleanup:EFI_NOT_READY;}
 }
 if(Fdt)FreePool(Fdt);
 if(Image)(VOID)gBS->UnloadImage(Image);
 if(ImagePath)FreePool(ImagePath);
 if(Kernel)FreePool(Kernel);
 if(Initrd)FreePool(Initrd);
 return S;
}

EFI_STATUS G973fV9MenuBoot(BOOLEAN ExplicitSelected){return RunPinnedV9(ExplicitSelected,mV9Options,sizeof(mV9Options));}
EFI_STATUS G973fV9SemcoMenuBoot(BOOLEAN ExplicitSelected){return RunPinnedV9(ExplicitSelected,mV9SemcoOptions,sizeof(mV9SemcoOptions));}
