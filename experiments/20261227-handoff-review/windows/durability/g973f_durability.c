/* SPDX-License-Identifier: BSD-2-Clause */
#include "g973f_durability.h"
BOOLEAN G973fPrepareDurabilityRequest(PSCSI_REQUEST_BLOCK srb,UCHAR path,UCHAR target,UCHAR lun,uint64_t epoch,struct g973f_flush_request *state) {
    if (!srb || !state || state->original || !epoch) return FALSE;
    if (srb->Function!=SRB_FUNCTION_FLUSH && srb->Function!=SRB_FUNCTION_SHUTDOWN) return FALSE;
    /* Only these input fields are read for flush/shutdown; the invalid CDB
     * and data fields of the supplied SRB are deliberately untouched. */
    if (srb->PathId!=path || srb->TargetId!=target || srb->Lun!=lun) return FALSE;
    struct g973f_flush_request q={0};
    q.original=srb; q.epoch=epoch; q.path=path;q.target=target;q.lun=lun;
    q.command[0]=SCSIOP_SYNCHRONIZE_CACHE; /* full LUN, no IMMED, no data */
    *state=q;
    return TRUE;
}
BOOLEAN G973fCompleteDurabilityRequest(struct g973f_flush_request *state,uint64_t epoch,BOOLEAN transport_ok,UCHAR scsi_status,PSCSI_REQUEST_BLOCK *original,UCHAR *status) {
    if(!state || !original || !status || !state->original || !epoch || state->epoch!=epoch) return FALSE;
    UCHAR s=(transport_ok && scsi_status==SCSISTAT_GOOD)?SRB_STATUS_SUCCESS:SRB_STATUS_ERROR;
    *original=state->original; *status=s;
    state->original=NULL; state->epoch=0;
    /* Caller completes the original SRB once. On failed/ambiguous transport,
     * queue retirement is separate; this function never authorizes reuse. */
    return TRUE;
}
