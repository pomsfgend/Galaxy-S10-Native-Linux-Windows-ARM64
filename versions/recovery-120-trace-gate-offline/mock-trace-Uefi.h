#ifndef MOCK_UEFI_H
#define MOCK_UEFI_H
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
typedef uint8_t UINT8;typedef uint16_t UINT16;typedef uint32_t UINT32;typedef uint64_t UINT64;typedef uintptr_t UINTN;typedef uint64_t EFI_STATUS;typedef uint64_t EFI_LBA;typedef wchar_t CHAR16;typedef char CHAR8;typedef void VOID;typedef bool BOOLEAN;typedef void* EFI_HANDLE;
typedef struct{uint32_t a;uint16_t b,c;uint8_t d[8];} EFI_GUID;
typedef struct{UINT8 Type,SubType,Length[2];} EFI_DEVICE_PATH_PROTOCOL;
#pragma pack(push,1)
typedef struct{EFI_DEVICE_PATH_PROTOCOL Header;UINT32 PartitionNumber;UINT64 PartitionStart,PartitionSize;UINT8 Signature[16],MBRType,SignatureType;} HARDDRIVE_DEVICE_PATH;
#pragma pack(pop)
typedef struct {EFI_GUID PartitionTypeGUID,UniquePartitionGUID;EFI_LBA StartingLBA,EndingLBA;UINT64 Attributes;CHAR16 PartitionName[36];} EFI_PARTITION_ENTRY;
typedef struct{UINT32 Type;struct{EFI_PARTITION_ENTRY Gpt;} Info;} EFI_PARTITION_INFO_PROTOCOL;
typedef struct{BOOLEAN MediaPresent,LogicalPartition,ReadOnly;UINT32 BlockSize;EFI_LBA LastBlock;} EFI_BLOCK_IO_MEDIA;
typedef struct{EFI_BLOCK_IO_MEDIA *Media;} EFI_BLOCK_IO_PROTOCOL;
#define STATIC static
#define CONST const
#define IN
#define OUT
#define TRUE true
#define FALSE false
#define STATIC_ASSERT _Static_assert
#define MAX_UINT64 UINT64_MAX
#define EFI_ERROR(s) ((s)!=0)
#define EFI_SUCCESS 0
#define EFI_INVALID_PARAMETER 2
#define EFI_UNSUPPORTED 3
#define EFI_NOT_READY 6
#define EFI_DEVICE_ERROR 7
#define EFI_OUT_OF_RESOURCES 9
#define EFI_NOT_FOUND 14
#define EFI_ALREADY_STARTED 20
#define EFI_SECURITY_VIOLATION 26
#define EFI_COMPROMISED_DATA 33
#define EFI_FILE_MODE_READ 1ULL
#define EFI_FILE_MODE_WRITE 2ULL
#define EFI_FILE_MODE_CREATE 0x8000000000000000ULL
#define PARTITION_TYPE_GPT 2
#define MBR_TYPE_EFI_PARTITION_TABLE_HEADER 2
#define SIGNATURE_TYPE_GUID 2
#define MEDIA_DEVICE_PATH 4
#define MEDIA_HARDDRIVE_DP 1
#define END_DEVICE_PATH_TYPE 0x7f
#define END_ENTIRE_DEVICE_PATH_SUBTYPE 0xff
#define ByProtocol 2
#define DevicePathNodeLength(p) ((UINTN)((p)->Length[0]|((p)->Length[1]<<8)))
#define DevicePathType(p) ((p)->Type)
#define DevicePathSubType(p) ((p)->SubType)
#define IsDevicePathEnd(p) ((p)->Type==END_DEVICE_PATH_TYPE&&(p)->SubType==END_ENTIRE_DEVICE_PATH_SUBTYPE)
#define NextDevicePathNode(p) ((EFI_DEVICE_PATH_PROTOCOL*)((UINT8*)(p)+DevicePathNodeLength(p)))
typedef struct FILE_P EFI_FILE_PROTOCOL;
struct FILE_P{EFI_STATUS(*Open)(EFI_FILE_PROTOCOL*,EFI_FILE_PROTOCOL**,CHAR16*,uint64_t,uint64_t); EFI_STATUS(*Write)(EFI_FILE_PROTOCOL*,UINTN*,VOID*);EFI_STATUS(*Flush)(EFI_FILE_PROTOCOL*);EFI_STATUS(*Close)(EFI_FILE_PROTOCOL*);};
typedef struct FS_P EFI_SIMPLE_FILE_SYSTEM_PROTOCOL;
struct FS_P{EFI_STATUS(*OpenVolume)(EFI_SIMPLE_FILE_SYSTEM_PROTOCOL*,EFI_FILE_PROTOCOL**);};
typedef struct{
 EFI_STATUS (*LocateHandleBuffer)(UINTN,EFI_GUID*,VOID*,UINTN*,EFI_HANDLE**);
 EFI_STATUS (*HandleProtocol)(EFI_HANDLE,EFI_GUID*,VOID**);
} EFI_BOOT_SERVICES;
extern EFI_BOOT_SERVICES *gBS;
extern EFI_GUID gEfiBlockIoProtocolGuid,gEfiPartitionInfoProtocolGuid,gEfiDevicePathProtocolGuid,gEfiSimpleFileSystemProtocolGuid;
BOOLEAN IsDevicePathValid(EFI_DEVICE_PATH_PROTOCOL*,UINTN);
BOOLEAN IsDevicePathMultiInstance(EFI_DEVICE_PATH_PROTOCOL*);
VOID FreePool(VOID*);VOID* CopyMem(VOID*,const VOID*,UINTN);int CompareMem(const VOID*,const VOID*,UINTN);
UINT64 ArmReadCntPct(VOID);VOID ArmDataSynchronizationBarrier(VOID);
#endif

