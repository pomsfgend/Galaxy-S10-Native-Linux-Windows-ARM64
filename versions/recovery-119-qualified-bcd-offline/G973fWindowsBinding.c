#include "G973fWindowsBinding.h"
#include <Protocol/SimpleFileSystem.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/MemoryAllocationLib.h>
#include <Library/BaseMemoryLib.h>
#include <Library/BaseCryptLib.h>
#include "G973fWindowsBindingProfile.h"
#define GPT_BLOCK 4096U
#define GPT_REGION_BLOCKS 5U
#define GPT_REGION_BYTES (GPT_BLOCK*GPT_REGION_BLOCKS)
STATIC CONST UINT8 mGptMagic[8]={'E','F','I',' ','P','A','R','T'};
EFI_STATUS G973fVerifyPlannedDisk(IN EFI_BLOCK_IO_PROTOCOL *Io){
 UINTN Alignment,Pages=EFI_SIZE_TO_PAGES(GPT_REGION_BYTES);
 VOID *Primary=NULL,*Backup=NULL,*Joined=NULL;
 UINT8 Digest[32];EFI_STATUS S;
 if(!Io||!Io->Media||!Io->ReadBlocks||!Io->Media->MediaPresent||Io->Media->LogicalPartition||
    Io->Media->ReadOnly||Io->Media->BlockSize!=GPT_BLOCK||Io->Media->LastBlock!=G973F_EXPECTED_DISK_LAST_BLOCK)return EFI_NOT_READY;
 Alignment=MAX(GPT_BLOCK,Io->Media->IoAlign);
 if(Alignment>65536||(Alignment&(Alignment-1)))return EFI_UNSUPPORTED;
 Primary=AllocateAlignedPages(Pages,Alignment);
 Backup=AllocateAlignedPages(Pages,Alignment);
 Joined=AllocatePool(2*GPT_REGION_BYTES);
 if(!Primary||!Backup||!Joined){S=EFI_OUT_OF_RESOURCES;goto Done;}
 // Read-only standard block I/O: primary header+entry array and backup array+header.
 S=Io->ReadBlocks(Io,Io->Media->MediaId,1,GPT_REGION_BYTES,Primary);
 if(EFI_ERROR(S))goto Done;
 S=Io->ReadBlocks(Io,Io->Media->MediaId,Io->Media->LastBlock-4,GPT_REGION_BYTES,Backup);
 if(EFI_ERROR(S))goto Done;
 if(CompareMem(Primary,mGptMagic,sizeof(mGptMagic))||
    CompareMem((UINT8*)Backup+4*GPT_BLOCK,mGptMagic,sizeof(mGptMagic))||
    CompareMem((UINT8*)Primary+56,&mExpectedDiskGuid,sizeof(EFI_GUID))||
    CompareMem((UINT8*)Backup+4*GPT_BLOCK+56,&mExpectedDiskGuid,sizeof(EFI_GUID))){S=EFI_COMPROMISED_DATA;goto Done;}
 CopyMem(Joined,Primary,GPT_REGION_BYTES);
 CopyMem((UINT8*)Joined+GPT_REGION_BYTES,Backup,GPT_REGION_BYTES);
 // Offline plan independently CRC-verified both headers and all entries.
 // Exact byte digest binds both headers, all entries, GUIDs and boundaries.
 if(!Sha256HashAll(Joined,2*GPT_REGION_BYTES,Digest)||CompareMem(Digest,mExpectedGptSha,sizeof(Digest))){S=EFI_COMPROMISED_DATA;goto Done;}
 S=EFI_SUCCESS;
Done:
 if(Joined)FreePool(Joined);
 if(Primary)FreeAlignedPages(Primary,Pages);
 if(Backup)FreeAlignedPages(Backup,Pages);
 return S;
}
STATIC EFI_STATUS VerifyPinnedFile(IN EFI_FILE_PROTOCOL *Root,IN CONST CHAR16 *Name,IN UINTN Expected,IN CONST UINT8 Hash[32]){
 EFI_FILE_PROTOCOL *File=NULL;VOID *Bytes=NULL;UINT8 Digest[32],Extra;UINTN Total=0,Size;EFI_STATUS S;
 if(!Root||!Root->Open||!Name||!Expected)return EFI_INVALID_PARAMETER;
 S=Root->Open(Root,&File,(CHAR16*)Name,EFI_FILE_MODE_READ,0);
 if(EFI_ERROR(S))return S;
 if(!File||!File->Read||!File->Close){S=EFI_DEVICE_ERROR;goto Done;}
 Bytes=AllocatePool(Expected);if(!Bytes){S=EFI_OUT_OF_RESOURCES;goto Done;}
 while(Total<Expected){
  Size=Expected-Total;S=File->Read(File,&Size,(UINT8*)Bytes+Total);
  if(EFI_ERROR(S)||!Size||Size>Expected-Total){S=EFI_ERROR(S)?S:EFI_COMPROMISED_DATA;goto Done;}Total+=Size;
 }
 Size=1;S=File->Read(File,&Size,&Extra);
 if(EFI_ERROR(S)||Size){S=EFI_ERROR(S)?S:EFI_COMPROMISED_DATA;goto Done;}
 if(!Sha256HashAll(Bytes,Expected,Digest)||CompareMem(Digest,Hash,sizeof(Digest))){S=EFI_SECURITY_VIOLATION;goto Done;}
 S=EFI_SUCCESS;
Done:
 if(Bytes)FreePool(Bytes);
 if(File&&File->Close){EFI_STATUS C=File->Close(File);if(!EFI_ERROR(S)&&EFI_ERROR(C))S=C;}
 return S;
}
STATIC EFI_STATUS NoStaleBcdLog(EFI_FILE_PROTOCOL *Root,CONST CHAR16 *Name){
 EFI_FILE_PROTOCOL *File=NULL;EFI_STATUS S=Root->Open(Root,&File,(CHAR16*)Name,EFI_FILE_MODE_READ,0);
 if(S==EFI_NOT_FOUND)return EFI_SUCCESS;
 if(EFI_ERROR(S))return S;
 if(File&&File->Close)(VOID)File->Close(File);
 return EFI_COMPROMISED_DATA;
}
EFI_STATUS G973fVerifyBoundWindowsEsp(IN EFI_HANDLE Esp){
 EFI_SIMPLE_FILE_SYSTEM_PROTOCOL *Fs=NULL;EFI_FILE_PROTOCOL *Root=NULL;EFI_STATUS S,C;
 if(!Esp)return EFI_INVALID_PARAMETER;
 S=gBS->HandleProtocol(Esp,&gEfiSimpleFileSystemProtocolGuid,(VOID**)&Fs);
 if(EFI_ERROR(S)||!Fs||!Fs->OpenVolume)return EFI_ERROR(S)?S:EFI_NOT_READY;
 S=Fs->OpenVolume(Fs,&Root);if(EFI_ERROR(S)||!Root||!Root->Close)return EFI_ERROR(S)?S:EFI_DEVICE_ERROR;
 if(!Root->Open){Root->Close(Root);return EFI_DEVICE_ERROR;}
 S=NoStaleBcdLog(Root,L"\\EFI\\Microsoft\\Boot\\BCD.LOG");
 if(!EFI_ERROR(S))S=NoStaleBcdLog(Root,L"\\EFI\\Microsoft\\Boot\\BCD.LOG1");
 if(!EFI_ERROR(S))S=NoStaleBcdLog(Root,L"\\EFI\\Microsoft\\Boot\\BCD.LOG2");
 if(!EFI_ERROR(S)) S=VerifyPinnedFile(Root,L"\\EFI\\Microsoft\\Boot\\BCD",G973F_EXPECTED_BCD_SIZE,mExpectedBcdSha);
 if(!EFI_ERROR(S))S=VerifyPinnedFile(Root,L"\\EFI\\Microsoft\\Boot\\bootmgfw.efi",G973F_EXPECTED_BOOTMGR_SIZE,mExpectedBootMgrSha);
 C=Root->Close(Root);return EFI_ERROR(S)?S:C;
}
