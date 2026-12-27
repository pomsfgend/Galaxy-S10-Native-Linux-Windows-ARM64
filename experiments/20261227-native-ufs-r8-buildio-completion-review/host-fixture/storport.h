/* SPDX-License-Identifier: BSD-2-Clause; host fixture only. */
#pragma once
#include "ntddk.h"
#define SRB_FUNCTION_EXECUTE_SCSI 0u
#define SRB_FUNCTION_FLUSH 16u
#define SRB_FLAGS_DATA_IN 0x40u
#define SRB_FLAGS_DATA_OUT 0x80u
#define SRB_STATUS_INVALID_REQUEST 6u
struct srb_fixture { uint16_t Length; uint8_t Function,CdbLength,SrbStatus,ScsiStatus; ULONG SrbFlags,DataTransferLength; PVOID SrbExtension; uint8_t Cdb[16]; };
typedef struct srb_fixture *PSCSI_REQUEST_BLOCK;
typedef struct { int64_t QuadPart; } STOR_PHYSICAL_ADDRESS;
typedef struct { STOR_PHYSICAL_ADDRESS PhysicalAddress; ULONG Length; } STOR_SCATTER_GATHER_ELEMENT;
typedef struct { ULONG NumberOfElements; STOR_SCATTER_GATHER_ELEMENT List[64]; } STOR_SCATTER_GATHER_LIST,*PSTOR_SCATTER_GATHER_LIST;
PSTOR_SCATTER_GATHER_LIST StorPortGetScatterGatherList(PVOID,PSCSI_REQUEST_BLOCK);
enum NotificationType { RequestComplete };
void StorPortNotification(enum NotificationType,PVOID,...);