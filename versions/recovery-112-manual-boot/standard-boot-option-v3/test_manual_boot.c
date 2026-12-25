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
#include <stdlib.h>
#include <Library/MemoryAllocationLib.h>
EFI_BOOT_SERVICES BS={0}; EFI_RUNTIME_SERVICES RT={0}; EFI_BOOT_SERVICES *gBS=&BS; EFI_RUNTIME_SERVICES *gRT=&RT;
EFI_GUID gEfiBlockIoProtocolGuid,gEfiPartitionInfoProtocolGuid,gEfiDevicePathProtocolGuid,gEfiSimpleFileSystemProtocolGuid,gEfiGlobalVariableGuid;
STATIC int DummyEsp,DummyWin; STATIC EFI_HANDLE E=&DummyEsp,W=&DummyWin;
STATIC EFI_BLOCK_IO_MEDIA Media[2]; STATIC EFI_BLOCK_IO_PROTOCOL Io[2]; STATIC EFI_PARTITION_INFO_PROTOCOL Pi[2];
STATIC EFI_DEVICE_PATH_PROTOCOL VolumePath={END_DEVICE_PATH_TYPE,END_ENTIRE_DEVICE_PATH_SUBTYPE,{4,0}};
STATIC struct { HARDDRIVE_DEVICE_PATH Hd; EFI_DEVICE_PATH_PROTOCOL End; } Vol[2];
STATIC CONST CHAR16 P[]=L"\\EFI\\Microsoft\\Boot\\bootmgfw.efi";
STATIC struct { EFI_DEVICE_PATH_PROTOCOL Node; CHAR16 Name[sizeof(P)/sizeof(P[0])]; EFI_DEVICE_PATH_PROTOCOL End; } F;
STATIC EFI_BOOT_MANAGER_LOAD_OPTION Options[2]; STATIC UINTN OptionCount=1,Boots,Frees,Closes; STATIC UINT8 Sb=1; STATIC BOOLEAN WrongFound=FALSE,FileAbsent=FALSE,Multi=FALSE;
STATIC int EnsureMode=0; STATIC UINT16 Vars[4],OrderMock[4],NextMock;STATIC UINTN VarCount,OrderCount,EnumIndex,Adds,ExpectedNew;STATIC BOOLEAN HasNext,Inactive,ShortPath,Race,AddFails,MalformedOrder;
STATIC struct { EFI_DEVICE_PATH_PROTOCOL Node; CHAR16 Name[sizeof(P)/sizeof(P[0])]; EFI_DEVICE_PATH_PROTOCOL End; } Other;
STATIC BOOLEAN Eq(CONST CHAR16 *a,CONST CHAR16 *b){while(*a&&*b&&*a==*b){a++;b++;}return *a==*b;}
STATIC UINT16 Decode(CONST CHAR16 *n){UINT16 v=0;for(unsigned i=4;i<8;i++){CHAR16 c=n[i];v=(UINT16)((v<<4)|(c>=L'A'?c-L'A'+10:c-L'0'));}return v;}
STATIC VOID Encode(UINT16 n,CHAR16 *s){CONST CHAR16 hex[]=L"0123456789ABCDEF";s[0]=L'B';s[1]=L'o';s[2]=L'o';s[3]=L't';for(unsigned i=0;i<4;i++)s[4+i]=hex[(n>>(12-4*i))&15];s[8]=0;}
STATIC EFI_FILE_PROTOCOL Root,File; STATIC EFI_SIMPLE_FILE_SYSTEM_PROTOCOL Fs;
INTN EFIAPI CompareMem(CONST VOID *a,CONST VOID *b,UINTN n){return memcmp(a,b,n);}
VOID *EFIAPI CopyMem(VOID *a,CONST VOID *b,UINTN n){return memcpy(a,b,n);}
UINT8 EFIAPI DevicePathType(CONST VOID *p){return ((CONST EFI_DEVICE_PATH_PROTOCOL*)p)->Type;}
UINT8 EFIAPI DevicePathSubType(CONST VOID *p){return ((CONST EFI_DEVICE_PATH_PROTOCOL*)p)->SubType;}
UINTN EFIAPI DevicePathNodeLength(CONST VOID *p){CONST EFI_DEVICE_PATH_PROTOCOL *d=p;return d->Length[0]|((UINTN)d->Length[1]<<8);}
EFI_DEVICE_PATH_PROTOCOL *EFIAPI NextDevicePathNode(CONST VOID *p){return (EFI_DEVICE_PATH_PROTOCOL*)((UINT8*)p+DevicePathNodeLength(p));}
BOOLEAN EFIAPI IsDevicePathEnd(CONST VOID *p){return DevicePathType(p)==END_DEVICE_PATH_TYPE&&DevicePathSubType(p)==END_ENTIRE_DEVICE_PATH_SUBTYPE;}
BOOLEAN EFIAPI IsDevicePathValid(CONST EFI_DEVICE_PATH_PROTOCOL *p,UINTN n){(VOID)n;return p!=NULL;}
BOOLEAN EFIAPI IsDevicePathMultiInstance(CONST EFI_DEVICE_PATH_PROTOCOL *p){return Multi&&p==&F.Node;}
STATIC EFI_STATUS EFIAPI Close(EFI_FILE_PROTOCOL *f){assert(f==&Root||f==&File);Closes++;return EFI_SUCCESS;}
STATIC EFI_STATUS EFIAPI Open(EFI_FILE_PROTOCOL *r,EFI_FILE_PROTOCOL **f,CHAR16 *name,UINT64 m,UINT64 a){assert(r==&Root&&m==EFI_FILE_MODE_READ&&a==0&&!memcmp(name,P,sizeof(P)));if(FileAbsent)return EFI_NOT_FOUND;*f=&File;return EFI_SUCCESS;}
STATIC EFI_STATUS EFIAPI OpenVolume(EFI_SIMPLE_FILE_SYSTEM_PROTOCOL *fs,EFI_FILE_PROTOCOL **r){assert(fs==&Fs);*r=&Root;return EFI_SUCCESS;}
STATIC EFI_STATUS EFIAPI Handle(EFI_HANDLE h,EFI_GUID *g,VOID **out){unsigned k=h==E?0:1;assert(h==E||h==W);if(g==&gEfiBlockIoProtocolGuid)*out=&Io[k];else if(g==&gEfiPartitionInfoProtocolGuid)*out=&Pi[k];else if(g==&gEfiDevicePathProtocolGuid)*out=&Vol[k];else if(g==&gEfiSimpleFileSystemProtocolGuid&&h==E)*out=&Fs;else return EFI_NOT_FOUND;return EFI_SUCCESS;}
STATIC EFI_STATUS EFIAPI Locate(EFI_GUID *g,EFI_DEVICE_PATH_PROTOCOL **d,EFI_HANDLE *h){assert(g==&gEfiSimpleFileSystemProtocolGuid);if(EnsureMode&&ShortPath)return EFI_NOT_FOUND;*h=WrongFound?W:E;return EFI_SUCCESS;}
STATIC EFI_STATUS EFIAPI Var(CHAR16 *n,EFI_GUID *g,UINT32 *a,UINTN *s,VOID *d){
 (VOID)a;assert(g==&gEfiGlobalVariableGuid);
 if(Eq(n,L"SecureBoot")){assert(*s==1);*(UINT8*)d=Sb;return EFI_SUCCESS;}
 assert(EnsureMode);
 if(Eq(n,L"BootOrder")){if(!OrderCount)return EFI_NOT_FOUND;UINTN size=MalformedOrder?3:OrderCount*2;if(!d||*s<size){*s=size;return EFI_BUFFER_TOO_SMALL;}memcpy(d,OrderMock,size);*s=size;return EFI_SUCCESS;}
 if(Eq(n,L"BootNext")){if(!HasNext)return EFI_NOT_FOUND;assert(*s==2);memcpy(d,&NextMock,2);return EFI_SUCCESS;}
 UINT16 v=Decode(n);for(UINTN i=0;i<VarCount;i++)if(Vars[i]==v){*s=8;return EFI_BUFFER_TOO_SMALL;}
 if(Race&&v==ExpectedNew){*s=8;return EFI_BUFFER_TOO_SMALL;}return EFI_NOT_FOUND;
}
STATIC EFI_STATUS EFIAPI NextVar(UINTN *size,CHAR16 *name,EFI_GUID *g){
 if(!name[0])EnumIndex=0;
 if(EnumIndex==VarCount)return EFI_NOT_FOUND;
 assert(*size>=18);Encode(Vars[EnumIndex++],name);*size=18;*g=gEfiGlobalVariableGuid;return EFI_SUCCESS;
}
VOID *EFIAPI AllocatePool(UINTN n){return malloc(n);}
VOID *EFIAPI AllocateZeroPool(UINTN n){return calloc(1,n);}
VOID EFIAPI FreePool(VOID *p){free(p);}
EFI_DEVICE_PATH_PROTOCOL *EFIAPI FileDevicePath(EFI_HANDLE h,CONST CHAR16 *path){
 assert(h==E&&Eq(path,P));void *p=malloc(sizeof(F));assert(p);memcpy(p,&F,sizeof(F));return p;
}
EFI_STATUS EFIAPI EfiBootManagerVariableToLoadOption(CHAR16 *name,EFI_BOOT_MANAGER_LOAD_OPTION *opt){
 UINT16 n=Decode(name);*opt=Options[0];opt->OptionNumber=n;opt->Description=NULL;opt->FilePath=n==0?&Other.Node:&F.Node;
 opt->Attributes=Inactive&&n==7?0:LOAD_OPTION_ACTIVE;return EFI_SUCCESS;
}
EFI_STATUS EFIAPI EfiBootManagerInitializeLoadOption(EFI_BOOT_MANAGER_LOAD_OPTION *opt,UINTN number,EFI_BOOT_MANAGER_LOAD_OPTION_TYPE type,UINT32 attributes,CHAR16 *description,EFI_DEVICE_PATH_PROTOCOL *path,UINT8 *optional,UINT32 size){
 assert(type==LoadOptionTypeBoot&&attributes==LOAD_OPTION_ACTIVE&&!optional&&!size&&description);memset(opt,0,sizeof(*opt));opt->OptionNumber=number;opt->OptionType=type;opt->Attributes=attributes;opt->Description=malloc(2);opt->FilePath=malloc(sizeof(F));assert(opt->Description&&opt->FilePath);memcpy(opt->FilePath,path,sizeof(F));return EFI_SUCCESS;
}
EFI_STATUS EFIAPI EfiBootManagerFreeLoadOption(EFI_BOOT_MANAGER_LOAD_OPTION *opt){if(opt->Description){free(opt->Description);free(opt->FilePath);}return EFI_SUCCESS;}
EFI_STATUS EFIAPI EfiBootManagerAddLoadOptionVariable(EFI_BOOT_MANAGER_LOAD_OPTION *opt,UINTN position){
 assert(position==MAX_UINTN&&opt->OptionNumber==ExpectedNew&&opt->Attributes==LOAD_OPTION_ACTIVE);Adds++;return AddFails?EFI_DEVICE_ERROR:EFI_SUCCESS;
}EFI_BOOT_MANAGER_LOAD_OPTION *EFIAPI EfiBootManagerGetLoadOptions(UINTN *n,EFI_BOOT_MANAGER_LOAD_OPTION_TYPE t){assert(t==LoadOptionTypeBoot);*n=OptionCount;return Options;}
EFI_STATUS EFIAPI EfiBootManagerFreeLoadOptions(EFI_BOOT_MANAGER_LOAD_OPTION *o,UINTN n){assert(o==Options&&n==OptionCount);Frees++;return EFI_SUCCESS;}
VOID EFIAPI EfiBootManagerBoot(EFI_BOOT_MANAGER_LOAD_OPTION *o){assert(o==&Options[0]);Boots++;o->Status=EFI_DEVICE_ERROR;}
int main(void){
 BS.HandleProtocol=Handle;BS.LocateDevicePath=Locate;RT.GetVariable=Var;Root.Open=Open;Root.Close=Close;File.Close=Close;Fs.OpenVolume=OpenVolume;
 EFI_GUID e={0x11111111,0x2222,0x3333,{1,2,3,4,5,6,7,8}},w={0x99999999,0x8888,0x7777,{8,7,6,5,4,3,2,1}};
 G973F_BOOT_VOLUME_ID Ei={e,100,199,7},Wi={w,300,499,9};
 for(unsigned i=0;i<2;i++){Media[i].MediaPresent=TRUE;Media[i].LogicalPartition=TRUE;Media[i].BlockSize=4096;Io[i].Media=&Media[i];Pi[i].Type=PARTITION_TYPE_GPT;}
 Pi[0].Info.Gpt.StartingLBA=100;Pi[0].Info.Gpt.EndingLBA=199;Pi[0].Info.Gpt.UniquePartitionGUID=e;Pi[1].Info.Gpt.StartingLBA=300;Pi[1].Info.Gpt.EndingLBA=499;Pi[1].Info.Gpt.UniquePartitionGUID=w;Media[0].LastBlock=199-100;Media[1].LastBlock=499-300;
 for(unsigned i=0;i<2;i++){const G973F_BOOT_VOLUME_ID *id=i?&Wi:&Ei;Vol[i].Hd.Header.Type=MEDIA_DEVICE_PATH;Vol[i].Hd.Header.SubType=MEDIA_HARDDRIVE_DP;Vol[i].Hd.Header.Length[0]=sizeof(HARDDRIVE_DEVICE_PATH);Vol[i].Hd.PartitionNumber=id->PartitionNumber;Vol[i].Hd.PartitionStart=id->First;Vol[i].Hd.PartitionSize=id->Last-id->First+1; Vol[i].Hd.MBRType=MBR_TYPE_EFI_PARTITION_TABLE_HEADER;Vol[i].Hd.SignatureType=SIGNATURE_TYPE_GUID;memcpy(Vol[i].Hd.Signature,&id->PartitionId,sizeof(EFI_GUID));Vol[i].End=VolumePath;}
 F.Node.Type=MEDIA_DEVICE_PATH;F.Node.SubType=MEDIA_FILEPATH_DP;F.Node.Length[0]=sizeof(P)+4;memcpy(F.Name,P,sizeof(P));F.End=VolumePath;
 Options[0].OptionNumber=7;Options[0].OptionType=LoadOptionTypeBoot;Options[0].Attributes=LOAD_OPTION_ACTIVE;Options[0].FilePath=&F.Node;Options[1]=Options[0];
 assert(G973fManualWindowsBoot(FALSE,7,E,W,&Ei,&Wi)==EFI_ABORTED&&Boots==0);
 Wi.First=500;assert(G973fManualWindowsBoot(TRUE,7,E,W,&Ei,&Wi)==EFI_INVALID_PARAMETER);Wi.First=300;
 Sb=0;assert(G973fManualWindowsBoot(TRUE,7,E,W,&Ei,&Wi)==EFI_SECURITY_VIOLATION);Sb=1;
 Media[1].ReadOnly=TRUE;assert(G973fManualWindowsBoot(TRUE,7,E,W,&Ei,&Wi)==EFI_NOT_READY);Media[1].ReadOnly=FALSE;
 Pi[0].Info.Gpt.EndingLBA--;assert(G973fManualWindowsBoot(TRUE,7,E,W,&Ei,&Wi)==EFI_COMPROMISED_DATA);Pi[0].Info.Gpt.EndingLBA++;
 assert(G973fManualWindowsBoot(TRUE,9,E,W,&Ei,&Wi)==EFI_NOT_FOUND);OptionCount=2;assert(G973fManualWindowsBoot(TRUE,7,E,W,&Ei,&Wi)==EFI_COMPROMISED_DATA);OptionCount=1;
 Vol[1].Hd.Signature[0]^=1;assert(G973fManualWindowsBoot(TRUE,7,E,W,&Ei,&Wi)==EFI_COMPROMISED_DATA);Vol[1].Hd.Signature[0]^=1;
 Vol[0].Hd.PartitionNumber++;assert(G973fManualWindowsBoot(TRUE,7,E,W,&Ei,&Wi)==EFI_COMPROMISED_DATA);Vol[0].Hd.PartitionNumber--;
 Vol[1].Hd.Header.SubType=MEDIA_RAM_DISK_DP;assert(G973fManualWindowsBoot(TRUE,7,E,W,&Ei,&Wi)==EFI_COMPROMISED_DATA);Vol[1].Hd.Header.SubType=MEDIA_HARDDRIVE_DP;
 Vol[0].Hd.PartitionSize--;assert(G973fManualWindowsBoot(TRUE,7,E,W,&Ei,&Wi)==EFI_COMPROMISED_DATA);Vol[0].Hd.PartitionSize++;
 WrongFound=TRUE;assert(G973fManualWindowsBoot(TRUE,7,E,W,&Ei,&Wi)==EFI_UNSUPPORTED);WrongFound=FALSE;
 Multi=TRUE;assert(G973fManualWindowsBoot(TRUE,7,E,W,&Ei,&Wi)==EFI_UNSUPPORTED);Multi=FALSE;
 F.Name[2]=L'X';assert(G973fManualWindowsBoot(TRUE,7,E,W,&Ei,&Wi)==EFI_UNSUPPORTED);F.Name[2]=P[2];
 FileAbsent=TRUE;assert(G973fManualWindowsBoot(TRUE,7,E,W,&Ei,&Wi)==EFI_NOT_FOUND&&Closes==1);FileAbsent=FALSE;
 assert(G973fManualWindowsBoot(TRUE,7,E,W,&Ei,&Wi)==EFI_DEVICE_ERROR&&Boots==1);assert(Frees==7&&Closes==3);
 EnsureMode=1;RT.GetNextVariableName=NextVar;memcpy(&Other,&F,sizeof(F));Other.Name[2]=L'X';
 UINTN n;BOOLEAN created;ExpectedNew=3;Vars[0]=0;VarCount=1;OrderMock[0]=2;OrderCount=1;HasNext=TRUE;NextMock=1;
 assert(G973fEnsureWindowsBootOption(FALSE,TRUE,E,W,&Ei,&Wi,&n,&created)==EFI_ABORTED&&Adds==0);
 assert(G973fEnsureWindowsBootOption(TRUE,FALSE,E,W,&Ei,&Wi,&n,&created)==EFI_NOT_FOUND&&Adds==0);
 assert(G973fEnsureWindowsBootOption(TRUE,TRUE,E,W,&Ei,&Wi,&n,&created)==EFI_SUCCESS&&n==3&&created&&Adds==1&&Boots==1);
 Race=TRUE;assert(G973fEnsureWindowsBootOption(TRUE,TRUE,E,W,&Ei,&Wi,&n,&created)==EFI_ALREADY_STARTED&&Adds==1);Race=FALSE;
 AddFails=TRUE;assert(G973fEnsureWindowsBootOption(TRUE,TRUE,E,W,&Ei,&Wi,&n,&created)==EFI_DEVICE_ERROR&&!created&&Adds==2);AddFails=FALSE;
 Vars[1]=7;VarCount=2;OrderMock[1]=7;OrderCount=2;
 assert(G973fEnsureWindowsBootOption(TRUE,TRUE,E,W,&Ei,&Wi,&n,&created)==EFI_SUCCESS&&n==7&&!created&&Adds==2);
 Vars[2]=8;VarCount=3;assert(G973fEnsureWindowsBootOption(TRUE,TRUE,E,W,&Ei,&Wi,&n,&created)==EFI_COMPROMISED_DATA&&Adds==2);VarCount=2;
 OrderCount=1;assert(G973fEnsureWindowsBootOption(TRUE,TRUE,E,W,&Ei,&Wi,&n,&created)==EFI_ALREADY_STARTED&&Adds==2);OrderCount=2;
 Inactive=TRUE;assert(G973fEnsureWindowsBootOption(TRUE,TRUE,E,W,&Ei,&Wi,&n,&created)==EFI_ALREADY_STARTED&&Adds==2);Inactive=FALSE;
 ShortPath=TRUE;assert(G973fEnsureWindowsBootOption(TRUE,TRUE,E,W,&Ei,&Wi,&n,&created)==EFI_ALREADY_STARTED&&Adds==2);ShortPath=FALSE;
 MalformedOrder=TRUE;assert(G973fEnsureWindowsBootOption(TRUE,TRUE,E,W,&Ei,&Wi,&n,&created)==EFI_COMPROMISED_DATA&&Adds==2);MalformedOrder=FALSE;
 assert(Boots==1);puts("PASS: v2 baseline plus v3 explicit creation/reuse, orphan number, BootNext/order, race, add failure, duplicate, orphan target, inactive/short path, malformed order; no automatic boot");return 0;
}
