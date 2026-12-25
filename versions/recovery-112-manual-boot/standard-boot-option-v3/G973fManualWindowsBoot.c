#include "G973fManualWindowsBoot.h"
#include <Library/UefiBootManagerLib.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/UefiRuntimeServicesTableLib.h>
#include <Library/DevicePathLib.h>
#include <Library/BaseMemoryLib.h>
#include <Library/MemoryAllocationLib.h>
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
// Standard BDS option preparation only. No image launch or security variable edits.
STATIC BOOLEAN CanonicalTail(CONST EFI_DEVICE_PATH_PROTOCOL *Tail){
 if(!Tail||DevicePathType(Tail)!=MEDIA_DEVICE_PATH||DevicePathSubType(Tail)!=MEDIA_FILEPATH_DP||
 DevicePathNodeLength(Tail)!=sizeof(EFI_DEVICE_PATH_PROTOCOL)+sizeof(Path)||!IsDevicePathEnd(NextDevicePathNode(Tail)))return FALSE;
 CONST CHAR16 *Name=(CONST CHAR16*)((CONST UINT8*)Tail+sizeof(EFI_DEVICE_PATH_PROTOCOL));
 for(UINTN i=0;i<sizeof(Path)/sizeof(Path[0]);i++)if(Lower(Name[i])!=Lower(Path[i]))return FALSE;
 return TRUE;
}
// 1 full exact path, 2 ambiguous/short path for this target (do not duplicate).
STATIC UINTN TargetKind(EFI_BOOT_MANAGER_LOAD_OPTION *Opt,EFI_HANDLE Esp,CONST G973F_BOOT_VOLUME_ID *Id){
 if(!Opt||Opt->OptionType!=LoadOptionTypeBoot||!Opt->FilePath||!IsDevicePathValid(Opt->FilePath,0)||IsDevicePathMultiInstance(Opt->FilePath))return 0;
 EFI_DEVICE_PATH_PROTOCOL *Tail=Opt->FilePath;EFI_HANDLE Found=NULL;
 if(!EFI_ERROR(gBS->LocateDevicePath(&gEfiSimpleFileSystemProtocolGuid,&Tail,&Found))&&Found==Esp&&CanonicalTail(Tail))return 1;
 Tail=Opt->FilePath;
 if(CanonicalTail(Tail))return 2;
 if(DevicePathType(Tail)==MEDIA_DEVICE_PATH&&DevicePathSubType(Tail)==MEDIA_HARDDRIVE_DP&&DevicePathNodeLength(Tail)==sizeof(HARDDRIVE_DEVICE_PATH)){
   HARDDRIVE_DEVICE_PATH Hd;CopyMem(&Hd,Tail,sizeof(Hd));
   if(Hd.MBRType==MBR_TYPE_EFI_PARTITION_TABLE_HEADER&&Hd.SignatureType==SIGNATURE_TYPE_GUID&&Hd.PartitionNumber==Id->PartitionNumber&&
      !CompareMem(Hd.Signature,&Id->PartitionId,sizeof(EFI_GUID))&&CanonicalTail(NextDevicePathNode(Tail)))return 2;
 }
 return 0;
}
STATIC BOOLEAN BootName(CONST CHAR16 *Name,UINT16 *Number){
 if(Name[0]!=L'B'||Name[1]!=L'o'||Name[2]!=L'o'||Name[3]!=L't'||Name[8]!=0)return FALSE;
 UINT16 n=0;for(UINTN i=4;i<8;i++){CHAR16 c=Name[i];UINT16 d;
   if(c>=L'0'&&c<=L'9')d=(UINT16)(c-L'0');else if(c>=L'A'&&c<=L'F')d=(UINT16)(c-L'A'+10);else return FALSE;
   n=(UINT16)((n<<4)|d);
 }*Number=n;return TRUE;
}
STATIC VOID MakeBootName(UINT16 Number,CHAR16 Name[9]){
 CONST CHAR16 Hex[]=L"0123456789ABCDEF";Name[0]=L'B';Name[1]=L'o';Name[2]=L'o';Name[3]=L't';
 for(UINTN i=0;i<4;i++)Name[4+i]=Hex[(Number>>(12-4*i))&15];Name[8]=0;
}
STATIC VOID Mark(UINT8 *Bits,UINT16 N){Bits[N/8]|=(UINT8)(1u<<(N%8));}
STATIC BOOLEAN Marked(CONST UINT8 *Bits,UINT16 N){return (Bits[N/8]&(1u<<(N%8)))!=0;}
STATIC BOOLEAN InOrder(CONST UINT16 *Order,UINTN Count,UINT16 N){
 for(UINTN i=0;i<Count;i++)if(Order[i]==N)return TRUE;return FALSE;
}
EFI_STATUS G973fEnsureWindowsBootOption(BOOLEAN ExplicitSelected,BOOLEAN AddAllowed,EFI_HANDLE Esp,EFI_HANDLE Windows,CONST G973F_BOOT_VOLUME_ID *EspId,CONST G973F_BOOT_VOLUME_ID *WindowsId,UINTN *Number,BOOLEAN *Created){
 EFI_STATUS S;UINTN Size=1,OrderBytes=0,Count=0;UINT8 Sb=0;UINT16 *Order=NULL,Next=0;UINT8 *Bits=NULL;
 EFI_DEVICE_PATH_PROTOCOL *Dp=NULL;EFI_BOOT_MANAGER_LOAD_OPTION NewOption={0};BOOLEAN Initialized=FALSE;
 UINTN FoundNumber=LoadOptionNumberUnassigned;BOOLEAN Conflict=FALSE;CHAR16 Name[256]={0};EFI_GUID Guid={0};
 if(!Number||!Created)return EFI_INVALID_PARAMETER;*Number=LoadOptionNumberUnassigned;*Created=FALSE;
 if(!ExplicitSelected)return EFI_ABORTED;
 if(!Esp||!Windows||Esp==Windows||!EspId||!WindowsId)return EFI_NOT_READY;
 if(!EspId->PartitionNumber||!WindowsId->PartitionNumber||EspId->PartitionNumber==WindowsId->PartitionNumber||EspId->First>EspId->Last||WindowsId->First>WindowsId->Last||EspId->Last==MAX_UINT64||WindowsId->Last==MAX_UINT64||!CompareMem(&EspId->PartitionId,&WindowsId->PartitionId,sizeof(EFI_GUID)))return EFI_INVALID_PARAMETER;
 S=gRT->GetVariable(L"SecureBoot",&gEfiGlobalVariableGuid,NULL,&Size,&Sb);if(EFI_ERROR(S))return S;
 if(Size!=1||Sb!=1)return EFI_SECURITY_VIOLATION;
 S=Volume(Esp,EspId);if(EFI_ERROR(S))return S;S=Volume(Windows,WindowsId);if(EFI_ERROR(S))return S;
 if(!gRT->GetNextVariableName)return EFI_UNSUPPORTED;
 Bits=AllocateZeroPool(8192);if(!Bits)return EFI_OUT_OF_RESOURCES;
 // Mark even orphaned Boot#### and stale BootOrder references; never overwrite.
 S=gRT->GetVariable(L"BootOrder",&gEfiGlobalVariableGuid,NULL,&OrderBytes,NULL);
 if(S==EFI_BUFFER_TOO_SMALL){
   if(!OrderBytes||OrderBytes%2||OrderBytes>131072){S=EFI_COMPROMISED_DATA;goto Done;}
   Order=AllocatePool(OrderBytes);if(!Order){S=EFI_OUT_OF_RESOURCES;goto Done;}
   Size=OrderBytes;S=gRT->GetVariable(L"BootOrder",&gEfiGlobalVariableGuid,NULL,&Size,Order);
   if(EFI_ERROR(S))goto Done;if(Size!=OrderBytes){S=EFI_COMPROMISED_DATA;goto Done;}
   Count=Size/sizeof(UINT16);for(UINTN i=0;i<Count;i++)Mark(Bits,Order[i]);
 }else if(S!=EFI_NOT_FOUND){if(!EFI_ERROR(S))S=EFI_COMPROMISED_DATA;goto Done;}
 Size=sizeof(Next);S=gRT->GetVariable(L"BootNext",&gEfiGlobalVariableGuid,NULL,&Size,&Next);
 if(!EFI_ERROR(S)){if(Size!=sizeof(Next)){S=EFI_COMPROMISED_DATA;goto Done;}Mark(Bits,Next);}
 else if(S!=EFI_NOT_FOUND)goto Done;
 for(UINTN i=0;;i++){
   if(i==131072){S=EFI_ABORTED;goto Done;}
   Size=sizeof(Name);S=gRT->GetNextVariableName(&Size,Name,&Guid);
   if(S==EFI_NOT_FOUND)break;if(EFI_ERROR(S))goto Done;
   if(Size<sizeof(CHAR16)||Size>sizeof(Name)||Size%sizeof(CHAR16)||Name[Size/sizeof(CHAR16)-1]!=0){S=EFI_COMPROMISED_DATA;goto Done;}
   if(Size!=9*sizeof(CHAR16)||CompareMem(&Guid,&gEfiGlobalVariableGuid,sizeof(Guid)))continue;
   UINT16 n;if(!BootName(Name,&n))continue;Mark(Bits,n);
   EFI_BOOT_MANAGER_LOAD_OPTION Opt={0};S=EfiBootManagerVariableToLoadOption(Name,&Opt);if(EFI_ERROR(S))goto Done;
   UINTN Kind=TargetKind(&Opt,Esp,EspId);
   if(Kind){
     if(FoundNumber!=LoadOptionNumberUnassigned||Conflict){S=EFI_COMPROMISED_DATA;EfiBootManagerFreeLoadOption(&Opt);goto Done;}
     if(Kind!=1||!InOrder(Order,Count,n)||Opt.OptionNumber!=n||!(Opt.Attributes&LOAD_OPTION_ACTIVE))Conflict=TRUE;
     else{S=Eligible(&Opt,Esp);if(EFI_ERROR(S)){EfiBootManagerFreeLoadOption(&Opt);goto Done;}FoundNumber=n;}
   }
   S=EfiBootManagerFreeLoadOption(&Opt);if(EFI_ERROR(S))goto Done;
 }
 if(Conflict){S=EFI_ALREADY_STARTED;goto Done;}
 if(FoundNumber!=LoadOptionNumberUnassigned){*Number=FoundNumber;S=EFI_SUCCESS;goto Done;}
 if(!AddAllowed){S=EFI_NOT_FOUND;goto Done;}
 UINTN Candidate=0;while(Candidate<LoadOptionNumberMax&&Marked(Bits,(UINT16)Candidate))Candidate++;
 if(Candidate==LoadOptionNumberMax){S=EFI_OUT_OF_RESOURCES;goto Done;}
 Dp=FileDevicePath(Esp,Path);if(!Dp){S=EFI_OUT_OF_RESOURCES;goto Done;}
 S=EfiBootManagerInitializeLoadOption(&NewOption,Candidate,LoadOptionTypeBoot,LOAD_OPTION_ACTIVE,L"Windows Boot Manager",Dp,NULL,0);
 if(EFI_ERROR(S))goto Done;Initialized=TRUE;
 if(!NewOption.Description||!NewOption.FilePath){S=EFI_OUT_OF_RESOURCES;goto Done;}
 S=Eligible(&NewOption,Esp);if(EFI_ERROR(S))goto Done;
 S=Volume(Esp,EspId);if(EFI_ERROR(S))goto Done;S=Volume(Windows,WindowsId);if(EFI_ERROR(S))goto Done;
 CHAR16 Check[9];MakeBootName((UINT16)Candidate,Check);Size=0;
 S=gRT->GetVariable(Check,&gEfiGlobalVariableGuid,NULL,&Size,NULL);
 if(S!=EFI_NOT_FOUND){if(S==EFI_BUFFER_TOO_SMALL||!EFI_ERROR(S))S=EFI_ALREADY_STARTED;goto Done;}
 // Normal BDS menu is the sole, non-concurrent option editor at this point.
 S=EfiBootManagerAddLoadOptionVariable(&NewOption,MAX_UINTN);
 if(!EFI_ERROR(S)){*Number=NewOption.OptionNumber;*Created=TRUE;}
Done:
 if(Initialized){EFI_STATUS F=EfiBootManagerFreeLoadOption(&NewOption);if(!EFI_ERROR(S)&&EFI_ERROR(F))S=F;}
 if(Dp)FreePool(Dp);if(Order)FreePool(Order);if(Bits)FreePool(Bits);
 return S;
}
