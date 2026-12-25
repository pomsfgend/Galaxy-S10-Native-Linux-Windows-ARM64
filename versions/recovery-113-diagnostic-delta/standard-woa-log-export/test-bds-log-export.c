#include "G973fBdsLogExport.h"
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
static int Dummy[2];static EFI_BLOCK_IO_MEDIA Media;static EFI_BLOCK_IO_PROTOCOL Io;static EFI_PARTITION_INFO_PROTOCOL Pi;static EFI_SIMPLE_FILE_SYSTEM_PROTOCOL Fs;
static struct {EFI_DEVICE_PATH_PROTOCOL Prefix;HARDDRIVE_DEVICE_PATH Hd;EFI_DEVICE_PATH_PROTOCOL End;} Path;
static EFI_FILE_PROTOCOL Root,Files[2];static unsigned Count=1,Creates,Writes,Flushes,Closes,RootCloses;static BOOLEAN Existing[2],Partial,FailFlush,NoFs;
static const CHAR8 R[]="test report";static const UINT8 T[48]={1,2,3};
VOID *EFIAPI AllocatePool(UINTN n){return malloc(n);}
VOID EFIAPI FreePool(VOID*p){free(p);}
VOID *EFIAPI CopyMem(VOID*a,CONST VOID*b,UINTN n){return memcpy(a,b,n);}
INTN EFIAPI CompareMem(CONST VOID*a,CONST VOID*b,UINTN n){return memcmp(a,b,n);}
UINT8 EFIAPI DevicePathType(CONST VOID*p){return ((CONST EFI_DEVICE_PATH_PROTOCOL*)p)->Type;}
UINT8 EFIAPI DevicePathSubType(CONST VOID*p){return ((CONST EFI_DEVICE_PATH_PROTOCOL*)p)->SubType;}
UINTN EFIAPI DevicePathNodeLength(CONST VOID*p){const EFI_DEVICE_PATH_PROTOCOL*d=p;return d->Length[0]|((UINTN)d->Length[1]<<8);}
EFI_DEVICE_PATH_PROTOCOL *EFIAPI NextDevicePathNode(CONST VOID*p){return (EFI_DEVICE_PATH_PROTOCOL*)((UINT8*)p+DevicePathNodeLength(p));}
BOOLEAN EFIAPI IsDevicePathEnd(CONST VOID*p){return DevicePathType(p)==END_DEVICE_PATH_TYPE&&DevicePathSubType(p)==END_ENTIRE_DEVICE_PATH_SUBTYPE;}
BOOLEAN EFIAPI IsDevicePathValid(CONST EFI_DEVICE_PATH_PROTOCOL*p,UINTN n){(VOID)n;return p!=NULL;}
BOOLEAN EFIAPI IsDevicePathMultiInstance(CONST EFI_DEVICE_PATH_PROTOCOL*p){(VOID)p;return FALSE;}
static EFI_STATUS EFIAPI Handles(EFI_LOCATE_SEARCH_TYPE s,EFI_GUID*g,VOID*k,UINTN*n,EFI_HANDLE**out){(VOID)k;assert(s==ByProtocol&&g==&gEfiBlockIoProtocolGuid);if(!Count)return EFI_NOT_FOUND;*n=Count;*out=malloc(sizeof(EFI_HANDLE)*Count);for(unsigned i=0;i<Count;i++)(*out)[i]=&Dummy[i];return EFI_SUCCESS;}
static EFI_STATUS EFIAPI Protocol(EFI_HANDLE h,EFI_GUID*g,VOID**out){assert(h==&Dummy[0]||h==&Dummy[1]);if(g==&gEfiBlockIoProtocolGuid)*out=&Io;else if(g==&gEfiPartitionInfoProtocolGuid)*out=&Pi;else if(g==&gEfiDevicePathProtocolGuid)*out=&Path;else if(g==&gEfiSimpleFileSystemProtocolGuid&&!NoFs)*out=&Fs;else return EFI_NOT_FOUND;return EFI_SUCCESS;}
static EFI_STATUS EFIAPI OpenVolume(EFI_SIMPLE_FILE_SYSTEM_PROTOCOL*f,EFI_FILE_PROTOCOL**r){assert(f==&Fs);*r=&Root;return EFI_SUCCESS;}
static EFI_STATUS EFIAPI Close(EFI_FILE_PROTOCOL*f){if(f==&Root)RootCloses++;else{assert(f==&Files[0]||f==&Files[1]);Closes++;}return EFI_SUCCESS;}
static EFI_STATUS EFIAPI Open(EFI_FILE_PROTOCOL*r,EFI_FILE_PROTOCOL**f,CHAR16*name,UINT64 mode,UINT64 attr){
 assert(r==&Root&&attr==0&&!memcmp(name,L"\\R113-0000000000000123.",23*sizeof(CHAR16)));
 unsigned i=name[23]==L'B'?1:0;assert(!memcmp(name+23,i?L"BIN":L"TXT",4*sizeof(CHAR16)));
 if(mode==EFI_FILE_MODE_READ){if(!Existing[i])return EFI_NOT_FOUND;*f=&Files[i];return EFI_SUCCESS;}
 assert(mode==(EFI_FILE_MODE_READ|EFI_FILE_MODE_WRITE|EFI_FILE_MODE_CREATE)&&!Existing[i]);
 Existing[i]=TRUE;Creates++;*f=&Files[i];return EFI_SUCCESS;
}
static EFI_STATUS EFIAPI Write(EFI_FILE_PROTOCOL*f,UINTN*n,VOID*p){unsigned i=f==&Files[1]?1:0;assert(f==&Files[i]&&*n==(i?sizeof(T):sizeof(R)-1)&&!memcmp(p,i?(const void*)T:(const void*)R,*n));Writes++;if(Partial)(*n)--;return EFI_SUCCESS;}
static EFI_STATUS EFIAPI Flush(EFI_FILE_PROTOCOL*f){assert(f==&Files[0]||f==&Files[1]);Flushes++;return FailFlush?EFI_DEVICE_ERROR:EFI_SUCCESS;}
static void clear(void){Count=1;Creates=Writes=Flushes=Closes=RootCloses=0;Existing[0]=Existing[1]=Partial=FailFlush=NoFs=FALSE;Media.ReadOnly=FALSE;}
int main(void){
 static const G973F_LOG_PROFILE P={{1,2,3,{4}},{8,7,6,{5}},100,199,35};
 B.LocateHandleBuffer=Handles;B.HandleProtocol=Protocol;Fs.OpenVolume=OpenVolume;Root.Open=Open;Root.Close=Close;for(unsigned i=0;i<2;i++){Files[i].Close=Close;Files[i].Write=Write;Files[i].Flush=Flush;}
 Media.MediaPresent=TRUE;Media.LogicalPartition=TRUE;Media.BlockSize=4096;Media.LastBlock=99;Io.Media=&Media;
 Pi.Type=PARTITION_TYPE_GPT;Pi.Info.Gpt.UniquePartitionGUID=P.PartitionId;Pi.Info.Gpt.PartitionTypeGUID=P.PartitionType;Pi.Info.Gpt.StartingLBA=P.First;Pi.Info.Gpt.EndingLBA=P.Last;memcpy(Pi.Info.Gpt.PartitionName,L"WOA_LOG",sizeof(L"WOA_LOG"));
 Path.Prefix.Type=HARDWARE_DEVICE_PATH;Path.Prefix.SubType=HW_VENDOR_DP;Path.Prefix.Length[0]=4;Path.Hd.Header.Type=MEDIA_DEVICE_PATH;Path.Hd.Header.SubType=MEDIA_HARDDRIVE_DP;Path.Hd.Header.Length[0]=sizeof(HARDDRIVE_DEVICE_PATH);Path.Hd.PartitionNumber=P.Number;Path.Hd.PartitionStart=P.First;Path.Hd.PartitionSize=100;Path.Hd.MBRType=MBR_TYPE_EFI_PARTITION_TABLE_HEADER;Path.Hd.SignatureType=SIGNATURE_TYPE_GUID;memcpy(Path.Hd.Signature,&P.PartitionId,sizeof(EFI_GUID));Path.End=(EFI_DEVICE_PATH_PROTOCOL){END_DEVICE_PATH_TYPE,END_ENTIRE_DEVICE_PATH_SUBTYPE,{4,0}};
 clear();assert(G973fExportBdsLog(&P,R,sizeof(R)-1,T,sizeof(T),0x123)==EFI_SUCCESS&&Creates==2&&Writes==2&&Flushes==2&&Closes==2&&RootCloses==1);
 assert(G973fExportBdsLog(&P,R,sizeof(R)-1,T,sizeof(T),0x123)==EFI_ALREADY_STARTED&&Creates==2&&Writes==2);
 clear();Existing[1]=TRUE;assert(G973fExportBdsLog(&P,R,sizeof(R)-1,T,sizeof(T),0x123)==EFI_ALREADY_STARTED&&!Creates&&!Writes);
 clear();Count=0;assert(G973fExportBdsLog(&P,R,sizeof(R)-1,T,sizeof(T),0x123)==EFI_NOT_FOUND&&!Writes);
 clear();Count=2;assert(G973fExportBdsLog(&P,R,sizeof(R)-1,T,sizeof(T),0x123)==EFI_COMPROMISED_DATA&&!Writes);
 clear();Media.ReadOnly=TRUE;assert(G973fExportBdsLog(&P,R,sizeof(R)-1,T,sizeof(T),0x123)==EFI_NOT_READY&&!Writes);
 clear();NoFs=TRUE;assert(G973fExportBdsLog(&P,R,sizeof(R)-1,T,sizeof(T),0x123)==EFI_NOT_FOUND&&!Writes);
 clear();Pi.Info.Gpt.PartitionName[0]=L'X';assert(G973fExportBdsLog(&P,R,sizeof(R)-1,T,sizeof(T),0x123)==EFI_COMPROMISED_DATA&&!Writes);Pi.Info.Gpt.PartitionName[0]=L'W';
 clear();Partial=TRUE;assert(G973fExportBdsLog(&P,R,sizeof(R)-1,T,sizeof(T),0x123)==EFI_DEVICE_ERROR&&Creates==1&&Writes==1&&!Flushes&&Closes==1&&RootCloses==1);
 clear();FailFlush=TRUE;assert(G973fExportBdsLog(&P,R,sizeof(R)-1,T,sizeof(T),0x123)==EFI_DEVICE_ERROR&&Creates==1&&Writes==1&&Flushes==1&&Closes==1&&RootCloses==1);
 clear();assert(G973fPersistCurrentBdsReport(R,sizeof(R)-1)==EFI_NOT_READY&&!Writes);
 puts("PASS: synthetic exact WOA_LOG SFS pair, unique no-overwrite, missing/duplicate/readonly/wrong name, partial/flush failure close, generic profile disabled");return 0;
}
