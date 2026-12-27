/* SPDX-License-Identifier: BSD-2-Clause */
/* Compile/link review only. No driver entry or activation path. */
#include <ntddk.h>
#include <storport.h>
#include "sg_review.h"
/* Genuine HwStorBuildIo/StartIo request context only: owner of live SRB is StorPort.
 * No SG pointer or address escapes, no DeviceBase access or DMA operation.
 * Only current READ data SRBs; separate no-data and unsupported requests. */
NTSTATUS G973fReviewReadSg(PVOID adapter,PSCSI_REQUEST_BLOCK srb,ULONG max_transfer,ULONG segment_limit,struct g973f_sg_summary *out){
 struct g973f_sg_review review;
 if(!out)return STATUS_INVALID_PARAMETER;
 *out=(struct g973f_sg_summary){0};
 if(!adapter||!srb||srb->Length<sizeof(*srb)||srb->Function!=SRB_FUNCTION_EXECUTE_SCSI||srb->CdbLength==0||srb->CdbLength>sizeof(srb->Cdb))return STATUS_INVALID_PARAMETER;
 if((srb->SrbFlags&(SRB_FLAGS_DATA_IN|SRB_FLAGS_DATA_OUT))!=SRB_FLAGS_DATA_IN)return STATUS_NOT_SUPPORTED;
 if(!g973f_sg_begin(&review,srb->DataTransferLength,max_transfer,segment_limit))return STATUS_INVALID_BUFFER_SIZE;
 PSTOR_SCATTER_GATHER_LIST list=StorPortGetScatterGatherList(adapter,srb);
 if(!list||!list->NumberOfElements||list->NumberOfElements>segment_limit)return STATUS_DEVICE_CONFIGURATION_ERROR;
 for(ULONG i=0;i<list->NumberOfElements;i++){
   const STOR_SCATTER_GATHER_ELEMENT *e=&list->List[i];
   if(!g973f_sg_add(&review,(uint64_t)e->PhysicalAddress.QuadPart,e->Length))return STATUS_DEVICE_CONFIGURATION_ERROR;
 }
 return g973f_sg_end(&review,out)?STATUS_SUCCESS:STATUS_DEVICE_CONFIGURATION_ERROR;
}