#include "G973fBdsLogExport.h"
#include "G973fBdsLogProfile.h"
#include "G973fTraceLog.h"
#include "bounded_trace_ring.h"
#include <Library/UefiBootServicesTableLib.h>
#include <Library/DevicePathLib.h>
#include <Library/BaseMemoryLib.h>
#include <Library/MemoryAllocationLib.h>
#include <Protocol/BlockIo.h>
#include <Protocol/PartitionInfo.h>
#include <Protocol/DevicePath.h>
#include <Protocol/SimpleFileSystem.h>

STATIC EFI_STATUS FindLogVolume(CONST G973F_LOG_PROFILE *P,EFI_SIMPLE_FILE_SYSTEM_PROTOCOL **Fs){
 EFI_HANDLE *Handles=NULL;UINTN Count=0;EFI_HANDLE Found=NULL;EFI_STATUS S;
 *Fs=NULL;
 S=gBS->LocateHandleBuffer(ByProtocol,&gEfiBlockIoProtocolGuid,NULL,&Count,&Handles);if(EFI_ERROR(S))return S;
 if(!Handles||!Count||Count>4096){S=EFI_NOT_READY;goto Done;}
 for(UINTN i=0;i<Count;i++){
  EFI_PARTITION_INFO_PROTOCOL *Pi=NULL;
  S=gBS->HandleProtocol(Handles[i],&gEfiPartitionInfoProtocolGuid,(VOID**)&Pi);
  if(EFI_ERROR(S)||!Pi||Pi->Type!=PARTITION_TYPE_GPT||CompareMem(&Pi->Info.Gpt.UniquePartitionGUID,&P->PartitionId,sizeof(EFI_GUID)))continue;
  if(Found){S=EFI_COMPROMISED_DATA;goto Done;}Found=Handles[i];
  STATIC CONST CHAR16 Expected[]=L"WOA_LOG";
  if(CompareMem(&Pi->Info.Gpt.PartitionTypeGUID,&P->PartitionType,sizeof(EFI_GUID))||
    CompareMem(Pi->Info.Gpt.PartitionName,Expected,sizeof(Expected))||
    Pi->Info.Gpt.StartingLBA!=P->First||Pi->Info.Gpt.EndingLBA!=P->Last){S=EFI_COMPROMISED_DATA;goto Done;}
  EFI_BLOCK_IO_PROTOCOL *Io=NULL;S=gBS->HandleProtocol(Found,&gEfiBlockIoProtocolGuid,(VOID**)&Io);
  if(EFI_ERROR(S))goto Done;
  if(!Io||!Io->Media||!Io->Media->MediaPresent||!Io->Media->LogicalPartition||
     Io->Media->ReadOnly||Io->Media->BlockSize!=4096||Io->Media->LastBlock!=P->Last-P->First){S=EFI_NOT_READY;goto Done;}
  EFI_DEVICE_PATH_PROTOCOL *Dp=NULL;S=gBS->HandleProtocol(Found,&gEfiDevicePathProtocolGuid,(VOID**)&Dp);
  if(EFI_ERROR(S))goto Done;
  if(!Dp||!IsDevicePathValid(Dp,0)||IsDevicePathMultiInstance(Dp)){S=EFI_NOT_READY;goto Done;}
  EFI_DEVICE_PATH_PROTOCOL *N=Dp;BOOLEAN Match=FALSE;
  for(;!IsDevicePathEnd(N);N=NextDevicePathNode(N)){
   if(DevicePathType(N)==MEDIA_DEVICE_PATH){
    HARDDRIVE_DEVICE_PATH Hd;
    if(N==Dp||DevicePathSubType(N)!=MEDIA_HARDDRIVE_DP||DevicePathNodeLength(N)!=sizeof(Hd)||!IsDevicePathEnd(NextDevicePathNode(N))){S=EFI_COMPROMISED_DATA;goto Done;}
    CopyMem(&Hd,N,sizeof(Hd));
    if(Hd.MBRType!=MBR_TYPE_EFI_PARTITION_TABLE_HEADER||Hd.SignatureType!=SIGNATURE_TYPE_GUID||
       Hd.PartitionNumber!=P->Number||Hd.PartitionStart!=P->First||Hd.PartitionSize!=P->Last-P->First+1||CompareMem(Hd.Signature,&P->PartitionId,sizeof(EFI_GUID))){S=EFI_COMPROMISED_DATA;goto Done;}
    Match=TRUE;
   }
  }
  if(!Match){S=EFI_NOT_READY;goto Done;}
 }
 if(!Found){S=EFI_NOT_FOUND;goto Done;}
 S=gBS->HandleProtocol(Found,&gEfiSimpleFileSystemProtocolGuid,(VOID**)Fs);
 if(!EFI_ERROR(S)&&(!*Fs||!(*Fs)->OpenVolume))S=EFI_NOT_READY;
Done:
 if(Handles)FreePool(Handles);
 if(EFI_ERROR(S))*Fs=NULL;
 return S;
}
STATIC VOID Name(UINT64 Token,BOOLEAN Binary,CHAR16 Out[27]){
 CONST CHAR16 Hex[]=L"0123456789ABCDEF";
 Out[0]=L'\\';Out[1]=L'R';Out[2]=L'1';Out[3]=L'1';Out[4]=L'3';Out[5]=L'-';
 for(UINTN i=0;i<16;i++)Out[6+i]=Hex[(Token>>(60-4*i))&15];
 Out[22]=L'.';Out[23]=Binary?L'B':L'T';Out[24]=Binary?L'I':L'X';Out[25]=Binary?L'N':L'T';Out[26]=0;
}
STATIC EFI_STATUS Absent(EFI_FILE_PROTOCOL *Root,CHAR16 *Path){
 EFI_FILE_PROTOCOL *F=NULL;EFI_STATUS S=Root->Open(Root,&F,Path,EFI_FILE_MODE_READ,0);
 if(S==EFI_NOT_FOUND)return EFI_SUCCESS;
 if(EFI_ERROR(S))return S;
 if(!F||!F->Close)return EFI_DEVICE_ERROR;
 S=F->Close(F);return EFI_ERROR(S)?S:EFI_ALREADY_STARTED;
}
STATIC EFI_STATUS SaveNew(EFI_FILE_PROTOCOL *Root,CHAR16 *Path,CONST VOID *Data,UINTN Size){
 // Recheck absence immediately before CREATE. Sole normal BDS writer only.
 EFI_STATUS S=Absent(Root,Path);if(EFI_ERROR(S))return S;
 EFI_FILE_PROTOCOL *F=NULL;S=Root->Open(Root,&F,Path,EFI_FILE_MODE_READ|EFI_FILE_MODE_WRITE|EFI_FILE_MODE_CREATE,0);
 if(EFI_ERROR(S))return S;
 if(!F||!F->Close)return EFI_DEVICE_ERROR;
 if(!F->Write||!F->Flush)S=EFI_UNSUPPORTED;
 else{
  UINTN N=Size;S=F->Write(F,&N,(VOID*)Data);
  if(!EFI_ERROR(S)&&N!=Size)S=EFI_DEVICE_ERROR;
  if(!EFI_ERROR(S))S=F->Flush(F);
 }
 EFI_STATUS C=F->Close(F);return EFI_ERROR(S)?S:C;
}
EFI_STATUS G973fExportBdsLog(CONST G973F_LOG_PROFILE *P,CONST CHAR8 *Report,UINTN ReportSize,CONST UINT8 *Trace,UINTN TraceSize,UINT64 Token){
 if(!P||P->Number!=35||P->First>P->Last||P->Last==MAX_UINT64||!Report||!ReportSize||ReportSize>512||!Trace||
    TraceSize<G973F_TRACE_HEADER||TraceSize>G973F_TRACE_MAX_FILE||Token==0)return EFI_INVALID_PARAMETER;
 EFI_SIMPLE_FILE_SYSTEM_PROTOCOL *Fs;EFI_STATUS S=FindLogVolume(P,&Fs);if(EFI_ERROR(S))return S;
 EFI_FILE_PROTOCOL *Root=NULL;S=Fs->OpenVolume(Fs,&Root);if(EFI_ERROR(S))return S;
 if(!Root||!Root->Close)return EFI_DEVICE_ERROR;
 if(!Root->Open){Root->Close(Root);return EFI_UNSUPPORTED;}
 CHAR16 Txt[27],Bin[27];Name(Token,FALSE,Txt);Name(Token,TRUE,Bin);
 // Refuse the pair if either name is already present; never truncate old logs.
 S=Absent(Root,Txt);if(!EFI_ERROR(S))S=Absent(Root,Bin);
 if(!EFI_ERROR(S))S=SaveNew(Root,Txt,Report,ReportSize);
 if(!EFI_ERROR(S))S=SaveNew(Root,Bin,Trace,TraceSize);
 EFI_STATUS C=Root->Close(Root);return EFI_ERROR(S)?S:C;
}
EFI_STATUS G973fPersistCurrentBdsReport(CONST CHAR8 *Report,UINTN ReportSize){
#if G973F_WOA_LOG_PROFILE_READY
 CONST UINT8 *Trace=NULL;UINTN TraceSize=0;UINT64 Token=0;
 if(!G973fTraceSnapshot(&Trace,&TraceSize,&Token))return EFI_NOT_READY;
 return G973fExportBdsLog(&mWoaLog,Report,ReportSize,Trace,TraceSize,Token);
#else
 (VOID)Report;(VOID)ReportSize;return EFI_NOT_READY;
#endif
}
