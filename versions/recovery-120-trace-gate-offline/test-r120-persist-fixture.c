#include "G973fTraceLog.h"
#include "G973fBdsLogExport.h"
#include "G973fBdsLogProfile.h"
#include "G973fWindowsTraceTags.h"
#include "bounded_trace_ring.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
EFI_GUID gEfiBlockIoProtocolGuid={1},gEfiPartitionInfoProtocolGuid={2},gEfiDevicePathProtocolGuid={3},gEfiSimpleFileSystemProtocolGuid={4};
static int log_handle;
static EFI_PARTITION_INFO_PROTOCOL pi;
static EFI_BLOCK_IO_MEDIA media;
static EFI_BLOCK_IO_PROTOCOL bio={&media};
typedef struct{EFI_DEVICE_PATH_PROTOCOL Parent;HARDDRIVE_DEVICE_PATH Hd;EFI_DEVICE_PATH_PROTOCOL End;} LOG_PATH;
static LOG_PATH dp;
static EFI_FILE_PROTOCOL root,file;
static EFI_SIMPLE_FILE_SYSTEM_PROTOCOL fs;
typedef struct{char name[27];UINT8 bytes[G973F_TRACE_MAX_FILE];size_t size;bool flushed;} ENTRY;
static ENTRY entries[8];
static int count,current,create_count,flush_count;static bool missing,fail_flush;
static UINT64 ticks=123400;
UINT64 ArmReadCntPct(VOID){return ++ticks;}
VOID ArmDataSynchronizationBarrier(VOID){}
VOID FreePool(VOID*p){free(p);}
VOID* CopyMem(VOID*d,const VOID*s,UINTN n){return memcpy(d,s,n);}
int CompareMem(const VOID*a,const VOID*b,UINTN n){return memcmp(a,b,n);}
BOOLEAN IsDevicePathValid(EFI_DEVICE_PATH_PROTOCOL*p,UINTN n){(void)n;return p==&dp.Parent&&DevicePathNodeLength(p)==4&&DevicePathNodeLength(NextDevicePathNode(p))==sizeof(HARDDRIVE_DEVICE_PATH);}
BOOLEAN IsDevicePathMultiInstance(EFI_DEVICE_PATH_PROTOCOL*p){(void)p;return false;}
static EFI_STATUS locate(UINTN type,EFI_GUID*g,VOID*key,UINTN*n,EFI_HANDLE**h){assert(type==ByProtocol&&g==&gEfiBlockIoProtocolGuid&&!key);if(missing)return EFI_NOT_FOUND;*h=malloc(sizeof(EFI_HANDLE));assert(*h);(*h)[0]=&log_handle;*n=1;return EFI_SUCCESS;}
static EFI_STATUS handle(EFI_HANDLE h,EFI_GUID*g,VOID**out){assert(h==&log_handle);if(g==&gEfiBlockIoProtocolGuid)*out=&bio;else if(g==&gEfiPartitionInfoProtocolGuid)*out=&pi;else if(g==&gEfiDevicePathProtocolGuid)*out=&dp.Parent;else if(g==&gEfiSimpleFileSystemProtocolGuid)*out=&fs;else return EFI_NOT_FOUND;return EFI_SUCCESS;}
static EFI_BOOT_SERVICES services={locate,handle};EFI_BOOT_SERVICES *gBS=&services;
static EFI_STATUS close_file(EFI_FILE_PROTOCOL*f){assert(f==&root||f==&file);return EFI_SUCCESS;}
static EFI_STATUS write_file(EFI_FILE_PROTOCOL*f,UINTN *n,VOID*data){assert(f==&file&&current>=0&&current<count&&*n<=sizeof(entries[0].bytes));memcpy(entries[current].bytes,data,*n);entries[current].size=*n;return EFI_SUCCESS;}
static EFI_STATUS flush_file(EFI_FILE_PROTOCOL*f){assert(f==&file&&current>=0);flush_count++;if(fail_flush)return EFI_DEVICE_ERROR;entries[current].flushed=true;return EFI_SUCCESS;}
static EFI_STATUS open_file(EFI_FILE_PROTOCOL*f,EFI_FILE_PROTOCOL**out,CHAR16*name,uint64_t mode,uint64_t attr){
 assert(f==&root&&attr==0);char s[27]={0};for(size_t i=0;i<26&&name[i];i++)s[i]=(char)name[i];assert(!strncmp(s,"\\R120-",6));
 for(int i=0;i<count;i++)if(!strcmp(entries[i].name,s)){current=i;*out=&file;return EFI_SUCCESS;}
 if(mode==EFI_FILE_MODE_READ)return EFI_NOT_FOUND;
 assert(mode==(EFI_FILE_MODE_READ|EFI_FILE_MODE_WRITE|EFI_FILE_MODE_CREATE)&&count<8);current=count++;create_count++;strcpy(entries[current].name,s);*out=&file;return EFI_SUCCESS;
}
static EFI_STATUS open_volume(EFI_SIMPLE_FILE_SYSTEM_PROTOCOL*f,EFI_FILE_PROTOCOL**out){assert(f==&fs);*out=&root;return EFI_SUCCESS;}
static void setup(void){
 pi.Type=PARTITION_TYPE_GPT;pi.Info.Gpt.PartitionTypeGUID=mWoaLog.PartitionType;pi.Info.Gpt.UniquePartitionGUID=mWoaLog.PartitionId;pi.Info.Gpt.StartingLBA=mWoaLog.First;pi.Info.Gpt.EndingLBA=mWoaLog.Last;memcpy(pi.Info.Gpt.PartitionName,L"WOA_LOG",sizeof(L"WOA_LOG"));
 media=(EFI_BLOCK_IO_MEDIA){true,true,false,4096,mWoaLog.Last-mWoaLog.First};
 dp.Parent=(EFI_DEVICE_PATH_PROTOCOL){3,1,{4,0}};dp.Hd.Header=(EFI_DEVICE_PATH_PROTOCOL){MEDIA_DEVICE_PATH,MEDIA_HARDDRIVE_DP,{sizeof(HARDDRIVE_DEVICE_PATH),0}};dp.Hd.PartitionNumber=mWoaLog.Number;dp.Hd.PartitionStart=mWoaLog.First;dp.Hd.PartitionSize=mWoaLog.Last-mWoaLog.First+1;memcpy(dp.Hd.Signature,&mWoaLog.PartitionId,16);dp.Hd.MBRType=MBR_TYPE_EFI_PARTITION_TABLE_HEADER;dp.Hd.SignatureType=SIGNATURE_TYPE_GUID;dp.End=(EFI_DEVICE_PATH_PROTOCOL){END_DEVICE_PATH_TYPE,END_ENTIRE_DEVICE_PATH_SUBTYPE,{4,0}};
 root=(EFI_FILE_PROTOCOL){open_file,NULL,NULL,close_file};file=(EFI_FILE_PROTOCOL){NULL,write_file,flush_file,close_file};fs=(EFI_SIMPLE_FILE_SYSTEM_PROTOCOL){open_volume};
}
static uint16_t tag(const UINT8*p,size_t i){p+=G973F_TRACE_HEADER+i*G973F_TRACE_RECORD+4;return p[0]|((uint16_t)p[1]<<8);}
static void save(const char*path,const ENTRY*e){FILE*f=fopen(path,"wb");assert(f&&fwrite(e->bytes,1,e->size,f)==e->size&&fclose(f)==0);}
int main(int argc,char **argv){
 assert(argc==3);setup();CONST UINT8*data=NULL;UINTN size=0;UINT64 token=0;const char report[]="R120 mock prehandoff verified";
 // Reproduce rejected old tag behavior exactly, then prove corrected actual path.
 G973fTraceBegin(0x5231313957494e31ULL);G973fTraceEvent(0x1190,1,0,37,41);
 assert(!G973fTraceSnapshot(&data,&size,&token)&&G973fPersistCurrentBdsReport(report,sizeof(report)-1)==EFI_NOT_READY&&!count);
 G973fTraceBegin(0x5231323057494e31ULL);G973fTraceEvent(R120_TRACE_GPT,1,0,37,41);G973fTraceEvent(R120_TRACE_BCD_BOOTMGR,1,0,20480,1799024);G973fTraceEvent(R120_TRACE_ACPI,1,0,0,0);G973fTraceEvent(R120_TRACE_BDS_OPTION,1,0,12,1);G973fTraceEvent(R120_TRACE_RECHECK,1,0,37,41);
 assert(G973fTraceSnapshot(&data,&size,&token)&&size==248&&g973f_trace_validate(data,size,token));
 for(size_t i=0;i<5;i++)assert(tag(data,i)==200+i);
 assert(G973fPersistCurrentBdsReport(report,sizeof(report)-1)==EFI_SUCCESS&&count==2&&create_count==2&&flush_count==2);
 assert(entries[0].flushed&&entries[1].flushed&&entries[0].size==sizeof(report)-1&&!memcmp(entries[0].bytes,report,sizeof(report)-1)&&entries[1].size==size&&!memcmp(entries[1].bytes,data,size));
 assert(g973f_trace_validate(entries[1].bytes,entries[1].size,token));save(argv[1],&entries[1]);
 assert(G973fPersistCurrentBdsReport(report,sizeof(report)-1)==EFI_ALREADY_STARTED&&count==2&&create_count==2);
 G973fTraceBegin(0x5231323057494e32ULL);G973fTraceEvent(R120_TRACE_RETURN,2,EFI_SECURITY_VIOLATION,0,0);
 assert(G973fTraceSnapshot(&data,&size,&token)&&size==88&&tag(data,0)==205);
 assert(G973fPersistCurrentBdsReport(report,sizeof(report)-1)==EFI_SUCCESS&&count==4&&create_count==4&&flush_count==4);assert(g973f_trace_validate(entries[3].bytes,entries[3].size,token));save(argv[2],&entries[3]);
 G973fTraceBegin(0x5231323057494e33ULL);G973fTraceEvent(R120_TRACE_GPT,1,EFI_NOT_FOUND,37,41);missing=true;
 assert(G973fPersistCurrentBdsReport(report,sizeof(report)-1)==EFI_NOT_FOUND&&count==4);missing=false;media.LastBlock--;
 assert(G973fPersistCurrentBdsReport(report,sizeof(report)-1)==EFI_NOT_READY&&count==4);media.LastBlock++;
 fail_flush=true;assert(G973fPersistCurrentBdsReport(report,sizeof(report)-1)==EFI_DEVICE_ERROR&&count==5&&!entries[4].flushed);
 puts("PASS actual TraceBegin -> push -> snapshot -> bounded BDS persistence fixture; old-tag regression, 5 prehandoff records, 1 return record, collisions, geometry, absent log, flush refusal");
}
