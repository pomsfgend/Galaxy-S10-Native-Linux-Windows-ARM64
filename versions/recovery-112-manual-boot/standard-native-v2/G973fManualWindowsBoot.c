#include "G973fManualWindowsBoot.h"
#include <Library/UefiBootManagerLib.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/UefiRuntimeServicesTableLib.h>
#include <Library/DevicePathLib.h>
#include <Library/BaseMemoryLib.h>
#include <Guid/GlobalVariable.h>
#include <Protocol/BlockIo.h>
#include <Protocol/PartitionInfo.h>
#include <Protocol/DevicePath.h>
#include <Protocol/SimpleFileSystem.h>
STATIC CONST CHAR16 Path[]=L"\\EFI\\Microsoft\\Boot\\bootmgfw.efi";
STATIC CHAR16 Lower(CHAR16 C){return C>=L'A'&&C<=L'Z'?(CHAR16)(C+L'a'-L'A'):C;}
STATIC EFI_STATUS Volume(EFI_HANDLE H,CONST G973F_BOOT_VOLUME_ID *Expected){
 CONST EFI_GUID *Id=&Expected->PartitionId; EFI_LBA First=Expected->First,Last=Expected->Last;
 EFI_BLOCK_IO_PROTOCOL *Io=NULL; EFI_PARTITION_INFO_PROTOCOL *Pi=NULL; EFI_DEVICE_PATH_PROTOCOL *Dp=NULL; EFI_STATUS S;
 if(H==NULL)return EFI_NOT_READY;
 S=gBS->HandleProtocol(H,&gEfiBlockIoProtocolGuid,(VOID**)&Io);if(EFI_ERROR(S))return S;
 if(!Io||!Io->Media||!Io->Media->MediaPresent||!Io->Media->LogicalPartition||Io->Media->ReadOnly||Io->Media->BlockSize!=4096||Io->Media->LastBlock!=Last-First)return EFI_NOT_READY;
 S=gBS->HandleProtocol(H,&gEfiPartitionInfoProtocolGuid,(VOID**)&Pi);if(EFI_ERROR(S))return S;
 if(!Pi||Pi->Type!=PARTITION_TYPE_GPT||CompareMem(&Pi->Info.Gpt.UniquePartitionGUID,Id,sizeof(*Id))||Pi->Info.Gpt.StartingLBA!=First||Pi->Info.Gpt.EndingLBA!=Last)return EFI_COMPROMISED_DATA;
 S=gBS->HandleProtocol(H,&gEfiDevicePathProtocolGuid,(VOID**)&Dp);if(EFI_ERROR(S))return S;
 if(!Dp||!IsDevicePathValid(Dp,0)||IsDevicePathMultiInstance(Dp))return EFI_NOT_READY;
 HARDDRIVE_DEVICE_PATH Hd; BOOLEAN Found=FALSE;
 for(;!IsDevicePathEnd(Dp);Dp=NextDevicePathNode(Dp)){
   if(DevicePathType(Dp)==MEDIA_DEVICE_PATH){
     if(DevicePathSubType(Dp)!=MEDIA_HARDDRIVE_DP||Found||DevicePathNodeLength(Dp)!=sizeof(Hd)||!IsDevicePathEnd(NextDevicePathNode(Dp)))return EFI_COMPROMISED_DATA;
     CopyMem(&Hd,Dp,sizeof(Hd));Found=TRUE;
   }
 }
 if(!Found||Hd.MBRType!=MBR_TYPE_EFI_PARTITION_TABLE_HEADER||Hd.SignatureType!=SIGNATURE_TYPE_GUID||
    Hd.PartitionNumber!=Expected->PartitionNumber||Hd.PartitionStart!=First||
    Hd.PartitionSize!=Last-First+1||CompareMem(Hd.Signature,Id,sizeof(*Id)))return EFI_COMPROMISED_DATA;
 return EFI_SUCCESS;
}
STATIC EFI_STATUS Eligible(EFI_BOOT_MANAGER_LOAD_OPTION *Option,EFI_HANDLE Esp){
 EFI_DEVICE_PATH_PROTOCOL *Tail; EFI_HANDLE Found=NULL; EFI_STATUS S; EFI_SIMPLE_FILE_SYSTEM_PROTOCOL *Fs=NULL; EFI_FILE_PROTOCOL *Root=NULL,*File=NULL;
 if(!Option||Option->OptionType!=LoadOptionTypeBoot||!(Option->Attributes&LOAD_OPTION_ACTIVE)||!Option->FilePath||!IsDevicePathValid(Option->FilePath,0)||IsDevicePathMultiInstance(Option->FilePath))return EFI_UNSUPPORTED;
 Tail=Option->FilePath;S=gBS->LocateDevicePath(&gEfiSimpleFileSystemProtocolGuid,&Tail,&Found);if(EFI_ERROR(S))return S;
 if(Found!=Esp||!Tail||DevicePathType(Tail)!=MEDIA_DEVICE_PATH||DevicePathSubType(Tail)!=MEDIA_FILEPATH_DP||DevicePathNodeLength(Tail)!=sizeof(EFI_DEVICE_PATH_PROTOCOL)+sizeof(Path)||!IsDevicePathEnd(NextDevicePathNode(Tail)))return EFI_UNSUPPORTED;
 CONST CHAR16 *Name=(CONST CHAR16*)((CONST UINT8*)Tail+sizeof(EFI_DEVICE_PATH_PROTOCOL));
 for(UINTN i=0;i<sizeof(Path)/sizeof(Path[0]);i++)if(Lower(Name[i])!=Lower(Path[i]))return EFI_UNSUPPORTED;
 S=gBS->HandleProtocol(Esp,&gEfiSimpleFileSystemProtocolGuid,(VOID**)&Fs);if(EFI_ERROR(S))return S;
 if(!Fs||!Fs->OpenVolume)return EFI_NOT_READY;
 S=Fs->OpenVolume(Fs,&Root);if(EFI_ERROR(S))return S;
 if(!Root||!Root->Open||!Root->Close)return EFI_DEVICE_ERROR;
 S=Root->Open(Root,&File,(CHAR16*)Path,EFI_FILE_MODE_READ,0);
 if(!EFI_ERROR(S)){if(!File||!File->Close)S=EFI_DEVICE_ERROR;else S=File->Close(File);}
 EFI_STATUS RootStatus=Root->Close(Root);return EFI_ERROR(S)?S:RootStatus;
}
EFI_STATUS G973fManualWindowsBoot(BOOLEAN ExplicitSelected,UINT16 Number,EFI_HANDLE Esp,EFI_HANDLE Windows,CONST G973F_BOOT_VOLUME_ID *EspId,CONST G973F_BOOT_VOLUME_ID *WindowsId){
 EFI_BOOT_MANAGER_LOAD_OPTION *Options=NULL,*Selected=NULL; EFI_STATUS S; UINTN Count=0,Size=1; UINT8 Sb=0;
 if(!ExplicitSelected)return EFI_ABORTED;
 if(!Esp||!Windows||Esp==Windows||!EspId||!WindowsId)return EFI_NOT_READY;
 if(!EspId->PartitionNumber||!WindowsId->PartitionNumber||EspId->PartitionNumber==WindowsId->PartitionNumber||EspId->First>EspId->Last||WindowsId->First>WindowsId->Last||EspId->Last==MAX_UINT64||WindowsId->Last==MAX_UINT64||!CompareMem(&EspId->PartitionId,&WindowsId->PartitionId,sizeof(EFI_GUID)))return EFI_INVALID_PARAMETER;
 S=gRT->GetVariable(L"SecureBoot",&gEfiGlobalVariableGuid,NULL,&Size,&Sb);if(EFI_ERROR(S))return S;
 if(Size!=1||Sb!=1)return EFI_SECURITY_VIOLATION;
 S=Volume(Esp,EspId);if(EFI_ERROR(S))return S;
 S=Volume(Windows,WindowsId);if(EFI_ERROR(S))return S;
 Options=EfiBootManagerGetLoadOptions(&Count,LoadOptionTypeBoot);if(!Options)return EFI_NOT_FOUND;
 S=EFI_NOT_FOUND;
 for(UINTN i=0;i<Count;i++)if(Options[i].OptionNumber==Number){if(Selected){S=EFI_COMPROMISED_DATA;goto Done;}Selected=&Options[i];}
 if(!Selected)goto Done;
 S=Eligible(Selected,Esp);if(EFI_ERROR(S))goto Done;
 S=Volume(Esp,EspId);if(EFI_ERROR(S))goto Done;
 S=Volume(Windows,WindowsId);if(EFI_ERROR(S))goto Done;
 // Standard firmware-selected Boot#### path, no custom image loader or bypass.
 // Standard BootManager performs normal boot policy, ReadyToBoot, BootCurrent.
 EfiBootManagerBoot(Selected);S=Selected->Status;
Done:
 {EFI_STATUS FreeStatus=EfiBootManagerFreeLoadOptions(Options,Count);if(!EFI_ERROR(S)&&EFI_ERROR(FreeStatus))S=FreeStatus;}
 return S;
}
