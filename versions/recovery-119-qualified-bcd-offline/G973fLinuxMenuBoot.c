#include "G973fLinuxMenuBoot.h"
#include "G973fV9MenuBoot.h"
#include <Guid/Acpi.h>
#include <Guid/Fdt.h>
#include <Protocol/LoadedImage.h>
#include <Protocol/SimpleFileSystem.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/UefiLib.h>
#include <Library/DevicePathLib.h>
#include <Library/MemoryAllocationLib.h>
#include <Library/BaseMemoryLib.h>
#include <Library/BaseCryptLib.h>
#include <Library/DebugLib.h>
#include "G973fLinuxPinnedFdt.h"
STATIC CONST CHAR16 mLinuxFile[]=L"\\EFI\\systemd\\systemd-bootaa64.efi";
STATIC CONST UINT8 mLoaderSha[32]={0x8b,0x44,0x0a,0x84,0x95,0x34,0x68,0x8b,0x09,0x7f,0xf7,0x61,0x8d,0x30,0x6d,0x40,0xe6,0xb3,0x8a,0x30,0xc8,0x57,0x22,0x60,0xe2,0x66,0x1d,0xb8,0x12,0x4a,0xea,0xf8};
#define LOADER_SIZE 177152U
STATIC BOOLEAN mDescriptionDirty=FALSE;
STATIC BOOLEAN HasConfigTable(CONST EFI_GUID *Guid){
 VOID *Table=NULL;return !EFI_ERROR(EfiGetSystemConfigurationTable((EFI_GUID*)Guid,&Table))&&Table!=NULL;
}
BOOLEAN G973fLinuxDescriptionClean(VOID){return !mDescriptionDirty&&G973fV9DescriptionClean()&&!HasConfigTable(&gFdtTableGuid);}
STATIC EFI_STATUS ReadPinnedLoader(EFI_HANDLE Esp,OUT VOID **ImageBytes){
 EFI_SIMPLE_FILE_SYSTEM_PROTOCOL *Fs=NULL;EFI_FILE_PROTOCOL *Root=NULL,*File=NULL;
 EFI_STATUS S;VOID *Bytes=NULL;UINT8 Digest[32],Extra;UINTN Size;
 if(!Esp||!ImageBytes)return EFI_INVALID_PARAMETER;*ImageBytes=NULL;
 S=gBS->HandleProtocol(Esp,&gEfiSimpleFileSystemProtocolGuid,(VOID**)&Fs);
 if(EFI_ERROR(S)||!Fs||!Fs->OpenVolume)return EFI_ERROR(S)?S:EFI_NOT_READY;
 S=Fs->OpenVolume(Fs,&Root);if(EFI_ERROR(S)||!Root||!Root->Open||!Root->Close)return EFI_ERROR(S)?S:EFI_NOT_READY;
 S=Root->Open(Root,&File,(CHAR16*)mLinuxFile,EFI_FILE_MODE_READ,0);
 if(EFI_ERROR(S)||!File||!File->Read||!File->Close){S=EFI_ERROR(S)?S:EFI_NOT_READY;goto Done;}
 Bytes=AllocatePool(LOADER_SIZE);if(!Bytes){S=EFI_OUT_OF_RESOURCES;goto Done;}
 Size=LOADER_SIZE;S=File->Read(File,&Size,Bytes);
 if(EFI_ERROR(S)||Size!=LOADER_SIZE){S=EFI_ERROR(S)?S:EFI_COMPROMISED_DATA;goto Done;}
 Size=1;S=File->Read(File,&Size,&Extra);
 if(EFI_ERROR(S)||Size!=0){S=EFI_ERROR(S)?S:EFI_COMPROMISED_DATA;goto Done;}
 if(!Sha256HashAll(Bytes,LOADER_SIZE,Digest)||CompareMem(Digest,mLoaderSha,sizeof(Digest))){S=EFI_SECURITY_VIOLATION;goto Done;}
 *ImageBytes=Bytes;Bytes=NULL;S=EFI_SUCCESS;
Done:
 if(Bytes)FreePool(Bytes);
 if(File&&File->Close)(VOID)File->Close(File);
 if(Root&&Root->Close)(VOID)Root->Close(Root);
 return S;
}
EFI_STATUS G973fLinuxMenuBoot(BOOLEAN ExplicitSelected){
 EFI_HANDLE Esp=NULL,Image=NULL;EFI_DEVICE_PATH_PROTOCOL *Path=NULL;EFI_LOADED_IMAGE_PROTOCOL *Loaded=NULL;
 VOID *Bytes=NULL,*Fdt=NULL;EFI_STATUS S,Cleanup;CHAR16 *ExitData=NULL;UINTN ExitDataSize=0;
 if(!ExplicitSelected)return EFI_ABORTED;
 // A selected route never silently replaces an existing platform description.
 if(!G973fLinuxDescriptionClean()||HasConfigTable(&gEfiAcpi20TableGuid)||HasConfigTable(&gEfiAcpi10TableGuid))return EFI_NOT_READY;
 S=G973fResolveExactLinuxEsp(&Esp);if(EFI_ERROR(S))goto Done;
 S=ReadPinnedLoader(Esp,&Bytes);if(EFI_ERROR(S))goto Done;
 Path=FileDevicePath(Esp,(CHAR16*)mLinuxFile);if(!Path){S=EFI_OUT_OF_RESOURCES;goto Done;}
 // Normal firmware admission of the exact on-ESP image and actual device path.
 // Never attempt StartImage on any error, including SECURITY_VIOLATION.
 S=gBS->LoadImage(TRUE,gImageHandle,Path,Bytes,LOADER_SIZE,&Image);
 DEBUG((DEBUG_INFO,"G973f Linux ordinary LoadImage: %r\n",S));
 if(EFI_ERROR(S)||!Image){S=EFI_ERROR(S)?S:EFI_LOAD_ERROR;goto Done;}
 S=gBS->HandleProtocol(Image,&gEfiLoadedImageProtocolGuid,(VOID**)&Loaded);
 if(EFI_ERROR(S)||!Loaded||Loaded->DeviceHandle!=Esp){S=EFI_ERROR(S)?S:EFI_COMPROMISED_DATA;goto Done;}
 // The same pinned exact baseline FDT packed into firmware, not arbitrary ESP data.
 Fdt=AllocateCopyPool(sizeof(mPinnedLinuxFdt),mPinnedLinuxFdt);
 if(!Fdt){S=EFI_OUT_OF_RESOURCES;goto Done;}
 S=gBS->InstallConfigurationTable(&gFdtTableGuid,Fdt);
 if(EFI_ERROR(S))goto Done;
 mDescriptionDirty=TRUE;
 // systemd-boot reads existing loader.conf/BLS, preserving its ordinary
 // per-entry kernel admission, initrd and DT handling. No LoadOptions edits.
 S=gBS->StartImage(Image,&ExitDataSize,&ExitData);
 DEBUG((DEBUG_INFO,"G973f Linux ordinary StartImage returned: %r\n",S));
Done:
 if(ExitData)FreePool(ExitData);
 if(mDescriptionDirty){
  Cleanup=gBS->InstallConfigurationTable(&gFdtTableGuid,NULL);
  if(EFI_ERROR(Cleanup)||HasConfigTable(&gFdtTableGuid)){
   // Do not free published data and do not enter Windows until firmware reset.
   Fdt=NULL;if(!EFI_ERROR(S))S=EFI_ERROR(Cleanup)?Cleanup:EFI_NOT_READY;
  }else mDescriptionDirty=FALSE;
 }
 if(Fdt)FreePool(Fdt);
 if(Image)(VOID)gBS->UnloadImage(Image);
 if(Path)FreePool(Path);
 if(Bytes)FreePool(Bytes);
 return S;
}
