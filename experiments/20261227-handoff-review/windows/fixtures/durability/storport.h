#pragma once
#include <ntddk.h>
typedef struct {UCHAR Function,PathId,TargetId,Lun,Cdb[16];} SCSI_REQUEST_BLOCK,*PSCSI_REQUEST_BLOCK;
#define SRB_FUNCTION_FLUSH 0x08
#define SRB_FUNCTION_SHUTDOWN 0x07
#define SRB_STATUS_SUCCESS 0x01
#define SRB_STATUS_ERROR 0x04

#define SCSIOP_SYNCHRONIZE_CACHE 0x35
#define SCSISTAT_GOOD 0
