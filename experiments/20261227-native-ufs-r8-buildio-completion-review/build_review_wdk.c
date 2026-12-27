/* SPDX-License-Identifier: BSD-2-Clause */
#include <ntddk.h>
#include <storport.h>
#include "build_review.h"
NTSTATUS G973fReviewReadSg(PVOID,PSCSI_REQUEST_BLOCK,ULONG,ULONG,struct g973f_sg_summary *);
/* For live legacy data-in execute-SCSI SRBs only, in genuine BuildIo callback.
 * NOT_HANDLED: enclosing callback handles request; PREPARED: ordinary StartIo
 * path may consume review metadata but still must have genuine owner and I/O;
 * COMPLETED_REJECT: enclosing BuildIo must return FALSE and never complete again.
 * srbe_bytes is the actual registered SrbExtensionSize, not an observed guess. */
enum g973f_build_disposition G973fPrepareReadBuildReview(PVOID adapter,PSCSI_REQUEST_BLOCK s,ULONG srbe_bytes,ULONG max_transfer,ULONG segment_limit){
 NTSTATUS status;
 struct g973f_request_review *r;
 if(!adapter||!s||s->Length<sizeof(*s)||s->Function!=SRB_FUNCTION_EXECUTE_SCSI||
    (s->SrbFlags&(SRB_FLAGS_DATA_IN|SRB_FLAGS_DATA_OUT))!=SRB_FLAGS_DATA_IN||!s->DataTransferLength)
   return G973F_NOT_HANDLED;
 if(!s->SrbExtension||srbe_bytes<sizeof(*r)) return G973F_NOT_HANDLED;
 r=s->SrbExtension;
 *r=(struct g973f_request_review){0};
 status=G973fReviewReadSg(adapter,s,max_transfer,segment_limit,&r->summary);
 if(!NT_SUCCESS(status)){
   s->DataTransferLength=0;
   s->SrbStatus=SRB_STATUS_INVALID_REQUEST;
   s->ScsiStatus=0;
   /* This is the final access to s/r. No later pointer use. */
   StorPortNotification(RequestComplete,adapter,s);
   return G973F_COMPLETED_REJECT;
 }
 r->requested=s->DataTransferLength;
 r->state=G973F_REVIEW_PREPARED;
 return G973F_PREPARED;
}
/* Genuine synchronized StartIo on that same live SRB, once. This is NOT a
 * hardware start or completion. No review metadata survives completion. */
BOOLEAN G973fConsumeReadBuildReview(PSCSI_REQUEST_BLOCK s,ULONG srbe_bytes,struct g973f_sg_summary *out){
 struct g973f_request_review *r;
 if(!out)return FALSE;
 *out=(struct g973f_sg_summary){0};
 if(!s||s->Length<sizeof(*s)||s->Function!=SRB_FUNCTION_EXECUTE_SCSI||
    (s->SrbFlags&(SRB_FLAGS_DATA_IN|SRB_FLAGS_DATA_OUT))!=SRB_FLAGS_DATA_IN||
    !s->SrbExtension||srbe_bytes<sizeof(*r))return FALSE;
 r=s->SrbExtension;
 if(r->state!=G973F_REVIEW_PREPARED)return FALSE;
 if(r->requested!=s->DataTransferLength||r->summary.total!=r->requested||!r->summary.count){
   r->summary=(struct g973f_sg_summary){0};r->requested=0;r->state=G973F_REVIEW_CONSUMED;return FALSE;
 }
 *out=r->summary;
 r->summary=(struct g973f_sg_summary){0};r->requested=0;r->state=G973F_REVIEW_CONSUMED;
 return TRUE;
}