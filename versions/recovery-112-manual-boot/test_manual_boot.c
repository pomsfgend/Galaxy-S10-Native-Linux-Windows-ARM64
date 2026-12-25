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
#include <assert.h>
#include <stdio.h>
#include <string.h>
EFI_BOOT_SERVICES BS={0}; EFI_RUNTIME_SERVICES RT={0}; EFI_BOOT_SERVICES *gBS=&BS; EFI_RUNTIME_SERVICES *gRT=&RT;
EFI_GUID gEfiBlockIoProtocolGuid,gEfiPartitionInfoProtocolGuid,gEfiDevicePathProtocolGuid,gEfiSimpleFileSystemProtocolGuid,gEfiGlobalVariableGuid;
STATIC int DummyEsp,DummyWin; STATIC EFI_HANDLE E=&DummyEsp,W=&DummyWin;
STATIC EFI_BLOCK_IO_MEDIA Media[2]; STATIC EFI_BLOCK_IO_PROTOCOL Io[2]; STATIC EFI_PARTITION_INFO_PROTOCOL Pi[2];
STATIC EFI_DEVICE_PATH_PROTOCOL VolumePath={END_DEVICE_PATH_TYPE,END_ENTIRE_DEVICE_PATH_SUBTYPE,{4,0}};
STATIC CONST CHAR16 P[]=L"\\EFI\\Microsoft\\Boot\\bootmgfw.efi";
STATIC struct { EFI_DEVICE_PATH_PROTOCOL Node; CHAR16 Name[sizeof(P)/sizeof(P[0])]; EFI_DEVICE_PATH_PROTOCOL End; } F;
STATIC EFI_BOOT_MANAGER_LOAD_OPTION Options[2]; STATIC UINTN OptionCount=1,Calls,Boots,Frees,Closes; STATIC UINT8 Sb=1; STATIC BOOLEAN WrongFound=FALSE,FileAbsent=FALSE,OwnerSecondFails=FALSE,Multi=FALSE;
STATIC EFI_FILE_PROTOCOL Root,File; STATIC EFI_SIMPLE_FILE_SYSTEM_PROTOCOL Fs;
INTN EFIAPI CompareMem(CONST VOID *a,CONST VOID *b,UINTN n){return memcmp(a,b,n);}
UINT8 EFIAPI DevicePathType(CONST VOID *p){return ((CONST EFI_DEVICE_PATH_PROTOCOL*)p)->Type;}
UINT8 EFIAPI DevicePathSubType(CONST VOID *p){return ((CONST EFI_DEVICE_PATH_PROTOCOL*)p)->SubType;}
UINTN EFIAPI DevicePathNodeLength(CONST VOID *p){CONST EFI_DEVICE_PATH_PROTOCOL *d=p;return d->Length[0]|((UINTN)d->Length[1]<<8);}
EFI_DEVICE_PATH_PROTOCOL *EFIAPI NextDevicePathNode(CONST VOID *p){return (EFI_DEVICE_PATH_PROTOCOL*)((UINT8*)p+DevicePathNodeLength(p));}
BOOLEAN EFIAPI IsDevicePathEnd(CONST VOID *p){return DevicePathType(p)==END_DEVICE_PATH_TYPE&&DevicePathSubType(p)==END_ENTIRE_DEVICE_PATH_SUBTYPE;}
BOOLEAN EFIAPI IsDevicePathValid(CONST EFI_DEVICE_PATH_PROTOCOL *p,UINTN n){(VOID)n;return p!=NULL;}
BOOLEAN EFIAPI IsDevicePathMultiInstance(CONST EFI_DEVICE_PATH_PROTOCOL *p){(VOID)p;return Multi;}
STATIC EFI_STATUS EFIAPI Owner(EFI_HANDLE e,EFI_HANDLE w){assert(e==E&&w==W);Calls++;return OwnerSecondFails&&Calls==2?EFI_NOT_READY:EFI_SUCCESS;}
STATIC EFI_STATUS EFIAPI Close(EFI_FILE_PROTOCOL *f){assert(f==&Root||f==&File);Closes++;return EFI_SUCCESS;}
STATIC EFI_STATUS EFIAPI Open(EFI_FILE_PROTOCOL *r,EFI_FILE_PROTOCOL **f,CHAR16 *name,UINT64 m,UINT64 a){assert(r==&Root&&m==EFI_FILE_MODE_READ&&a==0&&!memcmp(name,P,sizeof(P)));if(FileAbsent)return EFI_NOT_FOUND;*f=&File;return EFI_SUCCESS;}
STATIC EFI_STATUS EFIAPI OpenVolume(EFI_SIMPLE_FILE_SYSTEM_PROTOCOL *fs,EFI_FILE_PROTOCOL **r){assert(fs==&Fs);*r=&Root;return EFI_SUCCESS;}
STATIC EFI_STATUS EFIAPI Handle(EFI_HANDLE h,EFI_GUID *g,VOID **out){unsigned k=h==E?0:1;assert(h==E||h==W);if(g==&gEfiBlockIoProtocolGuid)*out=&Io[k];else if(g==&gEfiPartitionInfoProtocolGuid)*out=&Pi[k];else if(g==&gEfiDevicePathProtocolGuid)*out=&VolumePath;else if(g==&gEfiSimpleFileSystemProtocolGuid&&h==E)*out=&Fs;else return EFI_NOT_FOUND;return EFI_SUCCESS;}
STATIC EFI_STATUS EFIAPI Locate(EFI_GUID *g,EFI_DEVICE_PATH_PROTOCOL **d,EFI_HANDLE *h){assert(g==&gEfiSimpleFileSystemProtocolGuid&&*d==&F.Node);*h=WrongFound?W:E;return EFI_SUCCESS;}
STATIC EFI_STATUS EFIAPI Var(CHAR16 *n,EFI_GUID *g,UINT32 *a,UINTN *s,VOID *d){(VOID)n;(VOID)a;assert(g==&gEfiGlobalVariableGuid&&*s==1);*(UINT8*)d=Sb;return EFI_SUCCESS;}
EFI_BOOT_MANAGER_LOAD_OPTION *EFIAPI EfiBootManagerGetLoadOptions(UINTN *n,EFI_BOOT_MANAGER_LOAD_OPTION_TYPE t){assert(t==LoadOptionTypeBoot);*n=OptionCount;return Options;}
EFI_STATUS EFIAPI EfiBootManagerFreeLoadOptions(EFI_BOOT_MANAGER_LOAD_OPTION *o,UINTN n){assert(o==Options&&n==OptionCount);Frees++;return EFI_SUCCESS;}
VOID EFIAPI EfiBootManagerBoot(EFI_BOOT_MANAGER_LOAD_OPTION *o){assert(o==&Options[0]);Boots++;o->Status=EFI_DEVICE_ERROR;}
int main(void){
 BS.HandleProtocol=Handle;BS.LocateDevicePath=Locate;RT.GetVariable=Var;Root.Open=Open;Root.Close=Close;File.Close=Close;Fs.OpenVolume=OpenVolume;
 EFI_GUID e={0x11111111,0x2222,0x3333,{1,2,3,4,5,6,7,8}},w={0x99999999,0x8888,0x7777,{8,7,6,5,4,3,2,1}};
 G973F_BOOT_VOLUME_ID Ei={e,100,199},Wi={w,300,499};
 for(unsigned i=0;i<2;i++){Media[i].MediaPresent=TRUE;Media[i].LogicalPartition=TRUE;Media[i].BlockSize=4096;Io[i].Media=&Media[i];Pi[i].Type=PARTITION_TYPE_GPT;}
 Pi[0].Info.Gpt.StartingLBA=100;Pi[0].Info.Gpt.EndingLBA=199;Pi[0].Info.Gpt.UniquePartitionGUID=e;Pi[1].Info.Gpt.StartingLBA=300;Pi[1].Info.Gpt.EndingLBA=499;Pi[1].Info.Gpt.UniquePartitionGUID=w;Media[0].LastBlock=199-100;Media[1].LastBlock=499-300;
 F.Node.Type=MEDIA_DEVICE_PATH;F.Node.SubType=MEDIA_FILEPATH_DP;F.Node.Length[0]=sizeof(P)+4;memcpy(F.Name,P,sizeof(P));F.End=VolumePath;
 Options[0].OptionNumber=7;Options[0].OptionType=LoadOptionTypeBoot;Options[0].Attributes=LOAD_OPTION_ACTIVE;Options[0].FilePath=&F.Node;Options[1]=Options[0];
 assert(G973fManualWindowsBoot(FALSE,7,E,W,&Ei,&Wi,Owner)==EFI_ABORTED&&Boots==0&&Calls==0);
 assert(G973fManualWindowsBoot(TRUE,7,E,W,&Ei,&Wi,NULL)==EFI_NOT_READY&&Boots==0);
 Wi.First=500;assert(G973fManualWindowsBoot(TRUE,7,E,W,&Ei,&Wi,Owner)==EFI_INVALID_PARAMETER);Wi.First=300;
 Sb=0;assert(G973fManualWindowsBoot(TRUE,7,E,W,&Ei,&Wi,Owner)==EFI_SECURITY_VIOLATION);Sb=1;
 Media[1].ReadOnly=TRUE;assert(G973fManualWindowsBoot(TRUE,7,E,W,&Ei,&Wi,Owner)==EFI_NOT_READY);Media[1].ReadOnly=FALSE;
 Pi[0].Info.Gpt.EndingLBA--;assert(G973fManualWindowsBoot(TRUE,7,E,W,&Ei,&Wi,Owner)==EFI_COMPROMISED_DATA);Pi[0].Info.Gpt.EndingLBA++;
 assert(G973fManualWindowsBoot(TRUE,9,E,W,&Ei,&Wi,Owner)==EFI_NOT_FOUND);OptionCount=2;assert(G973fManualWindowsBoot(TRUE,7,E,W,&Ei,&Wi,Owner)==EFI_COMPROMISED_DATA);OptionCount=1;
 WrongFound=TRUE;assert(G973fManualWindowsBoot(TRUE,7,E,W,&Ei,&Wi,Owner)==EFI_UNSUPPORTED);WrongFound=FALSE;
 Multi=TRUE;assert(G973fManualWindowsBoot(TRUE,7,E,W,&Ei,&Wi,Owner)==EFI_UNSUPPORTED);Multi=FALSE;
 F.Name[2]=L'X';assert(G973fManualWindowsBoot(TRUE,7,E,W,&Ei,&Wi,Owner)==EFI_UNSUPPORTED);F.Name[2]=P[2];
 FileAbsent=TRUE;assert(G973fManualWindowsBoot(TRUE,7,E,W,&Ei,&Wi,Owner)==EFI_NOT_FOUND&&Closes==1);FileAbsent=FALSE;
 Calls=0;OwnerSecondFails=TRUE;assert(G973fManualWindowsBoot(TRUE,7,E,W,&Ei,&Wi,Owner)==EFI_NOT_READY&&Boots==0);OwnerSecondFails=FALSE;
 Calls=0;assert(G973fManualWindowsBoot(TRUE,7,E,W,&Ei,&Wi,Owner)==EFI_DEVICE_ERROR&&Boots==1&&Calls==2);assert(Frees==8&&Closes==5);
 puts("PASS: explicit selection, owner, SecureBoot, exact volumes, duplicate/absent option, exact path, file, revalidation, standard BootManager returned error; mock only");return 0;
}
