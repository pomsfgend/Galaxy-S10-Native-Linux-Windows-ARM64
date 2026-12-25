#include "G973fWindowsMenuBoot.h"
#include <Library/UefiBootServicesTableLib.h>
#include <Library/DevicePathLib.h>
#include <Library/MemoryAllocationLib.h>
#include <Library/BaseMemoryLib.h>
#include <Protocol/BlockIo.h>
#include <Protocol/PartitionInfo.h>
#include <Protocol/DevicePath.h>
#include <Protocol/SimpleFileSystem.h>
#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
EFI_BOOT_SERVICES B={0};EFI_BOOT_SERVICES *gBS=&B;
EFI_GUID gEfiBlockIoProtocolGuid,gEfiPartitionInfoProtocolGuid,gEfiDevicePathProtocolGuid,gEfiSimpleFileSystemProtocolGuid;
static int H[4];static EFI_BLOCK_IO_MEDIA Media[3];static EFI_BLOCK_IO_PROTOCOL Io[3];static EFI_PARTITION_INFO_PROTOCOL Pi[2];static EFI_SIMPLE_FILE_SYSTEM_PROTOCOL Fs;
static struct { EFI_DEVICE_PATH_PROTOCOL Prefix; HARDDRIVE_DEVICE_PATH Hd; EFI_DEVICE_PATH_PROTOCOL End; } P[2];
static EFI_DEVICE_PATH_PROTOCOL End={END_DEVICE_PATH_TYPE,END_ENTIRE_DEVICE_PATH_SUBTYPE,{4,0}};
static unsigned HandleCount=3,Ensures,Boots;static BOOLEAN NoFs,FailEnsure,NoDisk;
VOID *EFIAPI AllocatePool(UINTN n){return malloc(n);}
VOID EFIAPI FreePool(VOID *p){free(p);}
VOID *EFIAPI CopyMem(VOID *a,CONST VOID*b,UINTN n){return memcpy(a,b,n);}
INTN EFIAPI CompareMem(CONST VOID*a,CONST VOID*b,UINTN n){return memcmp(a,b,n);}
UINT8 EFIAPI DevicePathType(CONST VOID*p){return ((CONST EFI_DEVICE_PATH_PROTOCOL*)p)->Type;}
UINT8 EFIAPI DevicePathSubType(CONST VOID*p){return ((CONST EFI_DEVICE_PATH_PROTOCOL*)p)->SubType;}
UINTN EFIAPI DevicePathNodeLength(CONST VOID*p){const EFI_DEVICE_PATH_PROTOCOL *d=p;return d->Length[0]|((UINTN)d->Length[1]<<8);}
EFI_DEVICE_PATH_PROTOCOL *EFIAPI NextDevicePathNode(CONST VOID*p){return (EFI_DEVICE_PATH_PROTOCOL*)((UINT8*)p+DevicePathNodeLength(p));}
BOOLEAN EFIAPI IsDevicePathEnd(CONST VOID*p){return DevicePathType(p)==END_DEVICE_PATH_TYPE&&DevicePathSubType(p)==END_ENTIRE_DEVICE_PATH_SUBTYPE;}
BOOLEAN EFIAPI IsDevicePathValid(CONST EFI_DEVICE_PATH_PROTOCOL *p,UINTN n){(VOID)n;return p!=NULL;}
BOOLEAN EFIAPI IsDevicePathMultiInstance(CONST EFI_DEVICE_PATH_PROTOCOL *p){(VOID)p;return FALSE;}
static EFI_STATUS EFIAPI OpenVolume(EFI_SIMPLE_FILE_SYSTEM_PROTOCOL *t,EFI_FILE_PROTOCOL **r){(VOID)t;(VOID)r;return EFI_UNSUPPORTED;}
static EFI_STATUS EFIAPI Handles(EFI_LOCATE_SEARCH_TYPE s,EFI_GUID *g,VOID*k,UINTN*n,EFI_HANDLE **out){(VOID)k;assert(s==ByProtocol&&g==&gEfiBlockIoProtocolGuid);*n=HandleCount;*out=malloc(sizeof(EFI_HANDLE)*HandleCount);for(unsigned i=0;i<HandleCount;i++)(*out)[i]=&H[i];return EFI_SUCCESS;}
static EFI_STATUS EFIAPI Protocol(EFI_HANDLE h,EFI_GUID *g,VOID **out){
 unsigned i=h==&H[0]?0:h==&H[1]?1:h==&H[2]?2:0;
 if(g==&gEfiPartitionInfoProtocolGuid){if(i==2)return EFI_NOT_FOUND;*out=&Pi[i];}
 else if(g==&gEfiBlockIoProtocolGuid)*out=&Io[i];
 else if(g==&gEfiDevicePathProtocolGuid){if(i==2)return EFI_NOT_FOUND;*out=&P[i].Prefix;}
 else if(g==&gEfiSimpleFileSystemProtocolGuid&&i==0&&!NoFs)*out=&Fs;
 else return EFI_NOT_FOUND;return EFI_SUCCESS;
}
static EFI_STATUS EFIAPI Locate(EFI_GUID *g,EFI_DEVICE_PATH_PROTOCOL **d,EFI_HANDLE *h){assert(g==&gEfiBlockIoProtocolGuid&&DevicePathNodeLength(*d)==4);if(NoDisk)return EFI_NOT_FOUND;*d=NextDevicePathNode(*d);*h=&H[2];return EFI_SUCCESS;}
EFI_STATUS G973fEnsureWindowsBootOption(BOOLEAN selected,BOOLEAN add,EFI_HANDLE e,EFI_HANDLE w,CONST G973F_BOOT_VOLUME_ID *ei,CONST G973F_BOOT_VOLUME_ID *wi,UINTN *n,BOOLEAN *c){assert(selected&&add&&e==&H[0]&&w==&H[1]&&ei&&wi);Ensures++;if(FailEnsure)return EFI_DEVICE_ERROR;*n=7;*c=FALSE;return EFI_SUCCESS;}
EFI_STATUS G973fManualWindowsBoot(BOOLEAN selected,UINT16 n,EFI_HANDLE e,EFI_HANDLE w,CONST G973F_BOOT_VOLUME_ID *ei,CONST G973F_BOOT_VOLUME_ID *wi){assert(selected&&n==7&&e==&H[0]&&w==&H[1]&&ei&&wi);Boots++;return EFI_DEVICE_ERROR;}
int main(void){
 B.LocateHandleBuffer=Handles;B.HandleProtocol=Protocol;B.LocateDevicePath=Locate;Fs.OpenVolume=OpenVolume;
 const EFI_GUID espType={0xc12a7328,0xf81f,0x11d2,{0xba,0x4b,0x00,0xa0,0xc9,0x3e,0xc9,0x3b}},basicType={0xebd0a0a2,0xb9e5,0x4433,{0x87,0xc0,0x68,0xb6,0xb7,0x26,0x99,0xc7}};
 const G973F_BOOT_VOLUME_ID ids[2]={{{1,2,3,{1}},100,199,7},{{2,3,4,{2}},300,499,9}};
 for(unsigned i=0;i<3;i++){Media[i].MediaPresent=TRUE;Media[i].LogicalPartition=i!=2;Media[i].BlockSize=4096;Media[i].LastBlock=i==2?1000:ids[i].Last-ids[i].First;Io[i].Media=&Media[i];}
 for(unsigned i=0;i<2;i++){
  Pi[i].Type=PARTITION_TYPE_GPT;Pi[i].Info.Gpt.UniquePartitionGUID=ids[i].PartitionId;Pi[i].Info.Gpt.PartitionTypeGUID=i?basicType:espType;Pi[i].Info.Gpt.StartingLBA=ids[i].First;Pi[i].Info.Gpt.EndingLBA=ids[i].Last;
  P[i].Prefix.Type=HARDWARE_DEVICE_PATH;P[i].Prefix.SubType=HW_VENDOR_DP;P[i].Prefix.Length[0]=4;
  P[i].Hd.Header.Type=MEDIA_DEVICE_PATH;P[i].Hd.Header.SubType=MEDIA_HARDDRIVE_DP;P[i].Hd.Header.Length[0]=sizeof(HARDDRIVE_DEVICE_PATH);P[i].Hd.PartitionNumber=ids[i].PartitionNumber;P[i].Hd.PartitionStart=ids[i].First;P[i].Hd.PartitionSize=ids[i].Last-ids[i].First+1;P[i].Hd.MBRType=MBR_TYPE_EFI_PARTITION_TABLE_HEADER;P[i].Hd.SignatureType=SIGNATURE_TYPE_GUID;memcpy(P[i].Hd.Signature,&ids[i].PartitionId,sizeof(EFI_GUID));P[i].End=End;
 }
 EFI_HANDLE e,w;assert(G973fResolveWindowsBootVolumes(&ids[0],&ids[1],&e,&w)==EFI_SUCCESS&&e==&H[0]&&w==&H[1]);
 EFI_GUID linuxType={0x11111111,0x2222,0x3333,{1}};Pi[1].Info.Gpt.PartitionTypeGUID=linuxType;assert(G973fResolveNativeBootVolumes(&ids[0],&ids[1],&linuxType,&e,&w)==EFI_SUCCESS);Pi[1].Info.Gpt.PartitionTypeGUID=basicType;
 assert(G973fWindowsMenuBoot(TRUE)==EFI_NOT_READY&&Ensures==0&&Boots==0);
 assert(G973fBootSelectedWindows(FALSE,&ids[0],&ids[1])==EFI_ABORTED&&Ensures==0);
 Media[1].ReadOnly=TRUE;assert(G973fBootSelectedWindows(TRUE,&ids[0],&ids[1])==EFI_NOT_READY&&Ensures==0);Media[1].ReadOnly=FALSE;
 HandleCount=4;assert(G973fResolveWindowsBootVolumes(&ids[0],&ids[1],&e,&w)==EFI_COMPROMISED_DATA);HandleCount=3;
 HandleCount=1;assert(G973fResolveWindowsBootVolumes(&ids[0],&ids[1],&e,&w)==EFI_NOT_FOUND);HandleCount=3;
 NoFs=TRUE;assert(G973fResolveWindowsBootVolumes(&ids[0],&ids[1],&e,&w)==EFI_NOT_FOUND);NoFs=FALSE;
 NoDisk=TRUE;assert(G973fResolveWindowsBootVolumes(&ids[0],&ids[1],&e,&w)==EFI_NOT_FOUND);NoDisk=FALSE;
 P[1].Prefix.SubType=HW_PCI_DP;assert(G973fResolveWindowsBootVolumes(&ids[0],&ids[1],&e,&w)==EFI_COMPROMISED_DATA);P[1].Prefix.SubType=HW_VENDOR_DP;
 Pi[1].Info.Gpt.PartitionTypeGUID=espType;assert(G973fResolveWindowsBootVolumes(&ids[0],&ids[1],&e,&w)==EFI_COMPROMISED_DATA);Pi[1].Info.Gpt.PartitionTypeGUID=basicType;
 FailEnsure=TRUE;assert(G973fBootSelectedWindows(TRUE,&ids[0],&ids[1])==EFI_DEVICE_ERROR&&Ensures==1&&Boots==0);FailEnsure=FALSE;
 assert(G973fBootSelectedWindows(TRUE,&ids[0],&ids[1])==EFI_DEVICE_ERROR&&Ensures==2&&Boots==1);
 puts("PASS: synthetic native GPT pair/parent/SFS, missing/duplicate/readonly/wrong path/type, explicit action, ensure failure, one standard BDS handoff mock");return 0;
}
