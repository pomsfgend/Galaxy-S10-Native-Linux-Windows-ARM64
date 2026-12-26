#include "G973fWindowsMenuBoot.h"
#include "G973fWindowsMenuBootProfile.h"
#include "G973fLinuxMenuBoot.h"
#include <Library/UefiBootServicesTableLib.h>
#include <Library/DevicePathLib.h>
#include <Library/BaseMemoryLib.h>
#include <Library/MemoryAllocationLib.h>
#include <Protocol/BlockIo.h>
#include <Protocol/PartitionInfo.h>
#include <Protocol/DevicePath.h>
#include <Protocol/SimpleFileSystem.h>
EFI_STATUS EFIAPI G973fEnsureWindowsAcpiForSelectedMenu(VOID);
// Standard GPT type identifiers, not device-unique IDs.
STATIC CONST EFI_GUID EspType={0xc12a7328,0xf81f,0x11d2,{0xba,0x4b,0x00,0xa0,0xc9,0x3e,0xc9,0x3b}};
STATIC CONST EFI_GUID BasicType={0xebd0a0a2,0xb9e5,0x4433,{0x87,0xc0,0x68,0xb6,0xb7,0x26,0x99,0xc7}};
typedef struct { EFI_HANDLE Handle; CONST EFI_DEVICE_PATH_PROTOCOL *Path; UINTN ParentBytes; } VOLUME;
STATIC EFI_STATUS NativeLogical(EFI_HANDLE H,EFI_PARTITION_INFO_PROTOCOL *Pi,CONST EFI_GUID *Type,CONST G973F_BOOT_VOLUME_ID *Id,VOLUME *Out){
 EFI_BLOCK_IO_PROTOCOL *Io=NULL;EFI_DEVICE_PATH_PROTOCOL *Dp=NULL;EFI_STATUS S;
 if(Pi->Type!=PARTITION_TYPE_GPT||CompareMem(&Pi->Info.Gpt.PartitionTypeGUID,Type,sizeof(*Type))||
    Pi->Info.Gpt.StartingLBA!=Id->First||Pi->Info.Gpt.EndingLBA!=Id->Last)return EFI_COMPROMISED_DATA;
 S=gBS->HandleProtocol(H,&gEfiBlockIoProtocolGuid,(VOID**)&Io);if(EFI_ERROR(S))return S;
 if(!Io||!Io->Media||!Io->Media->MediaPresent||!Io->Media->LogicalPartition||Io->Media->ReadOnly||Io->Media->BlockSize!=4096||Io->Media->LastBlock!=Id->Last-Id->First)return EFI_NOT_READY;
 S=gBS->HandleProtocol(H,&gEfiDevicePathProtocolGuid,(VOID**)&Dp);if(EFI_ERROR(S))return S;
 if(!Dp||!IsDevicePathValid(Dp,0)||IsDevicePathMultiInstance(Dp))return EFI_NOT_READY;
 EFI_DEVICE_PATH_PROTOCOL *N=Dp;HARDDRIVE_DEVICE_PATH Hd;
 while(!IsDevicePathEnd(N)){
  if(DevicePathType(N)==MEDIA_DEVICE_PATH){
   if(DevicePathSubType(N)!=MEDIA_HARDDRIVE_DP||DevicePathNodeLength(N)!=sizeof(Hd)||!IsDevicePathEnd(NextDevicePathNode(N)))return EFI_COMPROMISED_DATA;
   CopyMem(&Hd,N,sizeof(Hd));
   if(Hd.MBRType!=MBR_TYPE_EFI_PARTITION_TABLE_HEADER||Hd.SignatureType!=SIGNATURE_TYPE_GUID||
     Hd.PartitionNumber!=Id->PartitionNumber||Hd.PartitionStart!=Id->First||Hd.PartitionSize!=Id->Last-Id->First+1||CompareMem(Hd.Signature,&Id->PartitionId,sizeof(EFI_GUID)))return EFI_COMPROMISED_DATA;
   Out->ParentBytes=(UINTN)((UINT8*)N-(UINT8*)Dp);
   if(!Out->ParentBytes||Out->ParentBytes>4096)return EFI_NOT_READY;
   Out->Handle=H;Out->Path=Dp;return EFI_SUCCESS;
  }
  N=NextDevicePathNode(N);
 }
 return EFI_NOT_READY;
}
STATIC EFI_STATUS CommonDisk(CONST VOLUME *E,CONST VOLUME *W,CONST G973F_BOOT_VOLUME_ID *Ei,CONST G973F_BOOT_VOLUME_ID *Wi){
 if(E->ParentBytes!=W->ParentBytes||CompareMem(E->Path,W->Path,E->ParentBytes))return EFI_COMPROMISED_DATA;
 UINTN Size=E->ParentBytes+sizeof(EFI_DEVICE_PATH_PROTOCOL);
 EFI_DEVICE_PATH_PROTOCOL *Parent=AllocatePool(Size);if(!Parent)return EFI_OUT_OF_RESOURCES;
 CopyMem(Parent,E->Path,E->ParentBytes);
 EFI_DEVICE_PATH_PROTOCOL *End=(EFI_DEVICE_PATH_PROTOCOL*)((UINT8*)Parent+E->ParentBytes);
 End->Type=END_DEVICE_PATH_TYPE;End->SubType=END_ENTIRE_DEVICE_PATH_SUBTYPE;End->Length[0]=sizeof(*End);End->Length[1]=0;
 EFI_DEVICE_PATH_PROTOCOL *Tail=Parent;EFI_HANDLE Disk=NULL;EFI_BLOCK_IO_PROTOCOL *Io=NULL;
 EFI_STATUS S=gBS->LocateDevicePath(&gEfiBlockIoProtocolGuid,&Tail,&Disk);
 if(!EFI_ERROR(S)){
  if(!Disk||Disk==E->Handle||Disk==W->Handle||!Tail||!IsDevicePathEnd(Tail))S=EFI_NOT_READY;
  else{S=gBS->HandleProtocol(Disk,&gEfiBlockIoProtocolGuid,(VOID**)&Io);
   if(!EFI_ERROR(S)&&(!Io||!Io->Media||!Io->Media->MediaPresent||Io->Media->LogicalPartition||Io->Media->ReadOnly||
      Io->Media->BlockSize!=4096||Io->Media->LastBlock<Ei->Last||Io->Media->LastBlock<Wi->Last))S=EFI_NOT_READY;
  }
 }
 FreePool(Parent);return S;
}
EFI_STATUS G973fResolveExactLinuxEsp(OUT EFI_HANDLE *Esp){
 EFI_HANDLE *Handles=NULL;UINTN Count=0;VOLUME E={0};EFI_STATUS S;
 if(!Esp)return EFI_INVALID_PARAMETER;*Esp=NULL;
 S=gBS->LocateHandleBuffer(ByProtocol,&gEfiBlockIoProtocolGuid,NULL,&Count,&Handles);if(EFI_ERROR(S))return S;
 if(!Handles||!Count||Count>4096){S=EFI_NOT_READY;goto Done;}
 for(UINTN i=0;i<Count;i++){
  EFI_PARTITION_INFO_PROTOCOL *Pi=NULL;
  S=gBS->HandleProtocol(Handles[i],&gEfiPartitionInfoProtocolGuid,(VOID**)&Pi);
  if(EFI_ERROR(S)||!Pi||Pi->Type!=PARTITION_TYPE_GPT)continue;
  if(!CompareMem(&Pi->Info.Gpt.UniquePartitionGUID,&mWindowsEspId.PartitionId,sizeof(EFI_GUID))){
   if(E.Handle){S=EFI_COMPROMISED_DATA;goto Done;}
   S=NativeLogical(Handles[i],Pi,&EspType,&mWindowsEspId,&E);if(EFI_ERROR(S))goto Done;
  }
 }
 if(!E.Handle){S=EFI_NOT_FOUND;goto Done;}
 // Reuse standard parent BlockIO validation with the same exact ESP identity.
 S=CommonDisk(&E,&E,&mWindowsEspId,&mWindowsEspId);if(EFI_ERROR(S))goto Done;
 EFI_SIMPLE_FILE_SYSTEM_PROTOCOL *Fs=NULL;S=gBS->HandleProtocol(E.Handle,&gEfiSimpleFileSystemProtocolGuid,(VOID**)&Fs);
 if(EFI_ERROR(S))goto Done;if(!Fs||!Fs->OpenVolume){S=EFI_NOT_READY;goto Done;}
 *Esp=E.Handle;S=EFI_SUCCESS;
Done:
 if(Handles)FreePool(Handles);return S;
}
EFI_STATUS G973fResolveWindowsBootVolumes(CONST G973F_BOOT_VOLUME_ID *Ei,CONST G973F_BOOT_VOLUME_ID *Wi,EFI_HANDLE *Esp,EFI_HANDLE *Windows){
 EFI_HANDLE *Handles=NULL;UINTN Count=0;VOLUME E={0},W={0};EFI_STATUS S;
 if(!Esp||!Windows||Esp==Windows)return EFI_INVALID_PARAMETER;*Esp=NULL;*Windows=NULL;
 if(!Ei||!Wi||!Ei->PartitionNumber||!Wi->PartitionNumber||Ei->PartitionNumber==Wi->PartitionNumber||Ei->First>Ei->Last||Wi->First>Wi->Last||
    Ei->Last==MAX_UINT64||Wi->Last==MAX_UINT64||!CompareMem(&Ei->PartitionId,&Wi->PartitionId,sizeof(EFI_GUID)))return EFI_INVALID_PARAMETER;
 S=gBS->LocateHandleBuffer(ByProtocol,&gEfiBlockIoProtocolGuid,NULL,&Count,&Handles);if(EFI_ERROR(S))return S;
 if(!Handles||!Count||Count>4096){S=EFI_NOT_READY;goto Done;}
 for(UINTN i=0;i<Count;i++){
  EFI_PARTITION_INFO_PROTOCOL *Pi=NULL;
  S=gBS->HandleProtocol(Handles[i],&gEfiPartitionInfoProtocolGuid,(VOID**)&Pi);
  if(EFI_ERROR(S)||!Pi||Pi->Type!=PARTITION_TYPE_GPT)continue;
  if(!CompareMem(&Pi->Info.Gpt.UniquePartitionGUID,&Ei->PartitionId,sizeof(EFI_GUID))){
   if(E.Handle){S=EFI_COMPROMISED_DATA;goto Done;}S=NativeLogical(Handles[i],Pi,&EspType,Ei,&E);if(EFI_ERROR(S))goto Done;
  }else if(!CompareMem(&Pi->Info.Gpt.UniquePartitionGUID,&Wi->PartitionId,sizeof(EFI_GUID))){
   if(W.Handle){S=EFI_COMPROMISED_DATA;goto Done;}S=NativeLogical(Handles[i],Pi,&BasicType,Wi,&W);if(EFI_ERROR(S))goto Done;
  }
 }
 if(!E.Handle||!W.Handle||E.Handle==W.Handle){S=EFI_NOT_FOUND;goto Done;}
 S=CommonDisk(&E,&W,Ei,Wi);if(EFI_ERROR(S))goto Done;
 EFI_SIMPLE_FILE_SYSTEM_PROTOCOL *Fs=NULL;S=gBS->HandleProtocol(E.Handle,&gEfiSimpleFileSystemProtocolGuid,(VOID**)&Fs);
 if(EFI_ERROR(S))goto Done;if(!Fs||!Fs->OpenVolume){S=EFI_NOT_READY;goto Done;}
 *Esp=E.Handle;*Windows=W.Handle;S=EFI_SUCCESS;
Done:
 if(Handles)FreePool(Handles);return S;
}
EFI_STATUS G973fBootSelectedWindows(BOOLEAN ExplicitSelected,CONST G973F_BOOT_VOLUME_ID *Ei,CONST G973F_BOOT_VOLUME_ID *Wi){
 if(!ExplicitSelected)return EFI_ABORTED;
 EFI_HANDLE Esp=NULL,Windows=NULL;UINTN Number;BOOLEAN Created;EFI_STATUS S;
 S=G973fResolveWindowsBootVolumes(Ei,Wi,&Esp,&Windows);if(EFI_ERROR(S))return S;
 S=G973fEnsureWindowsAcpiForSelectedMenu();if(EFI_ERROR(S))return S;
 S=G973fEnsureWindowsBootOption(TRUE,TRUE,Esp,Windows,Ei,Wi,&Number,&Created);if(EFI_ERROR(S))return S;
 if(Number>MAX_UINT16)return EFI_COMPROMISED_DATA;
 return G973fManualWindowsBoot(TRUE,(UINT16)Number,Esp,Windows,Ei,Wi);
}
EFI_STATUS G973fWindowsMenuBoot(BOOLEAN ExplicitSelected){
 if(!ExplicitSelected)return EFI_ABORTED;
 if(!G973fLinuxDescriptionClean())return EFI_NOT_READY;
#if G973F_WINDOWS23H2_PROFILE_READY
 return G973fBootSelectedWindows(TRUE,&mWindowsEspId,&mWindowsOsId);
#elif G973F_WINDOWS23H2_GEOMETRY_PROBE_READY
 EFI_HANDLE Esp=NULL,Windows=NULL;
 EFI_STATUS S=G973fResolveWindowsBootVolumes(&mWindowsEspId,&mWindowsOsId,&Esp,&Windows);
 if(EFI_ERROR(S))return S;
 return EFI_NOT_READY; /* BCD not independently bound. No boot or firmware table changes. */
#else
 return EFI_NOT_READY;
#endif
}
