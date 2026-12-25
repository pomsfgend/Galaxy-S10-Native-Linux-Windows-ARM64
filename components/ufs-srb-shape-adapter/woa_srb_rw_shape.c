/* Original field adapter compiled in isolation only. */
#include "woa_srb_rw_shape.h"

_Static_assert(sizeof(((SCSI_REQUEST_BLOCK *)0)->Cdb) == 16,
               "classic SRB CDB size");
_Static_assert(sizeof(((SCSI_REQUEST_BLOCK *)0)->CdbLength) == 1,
               "classic SRB CdbLength width");
_Static_assert(sizeof(((SCSI_REQUEST_BLOCK *)0)->DataTransferLength) == 4,
               "classic SRB length width");
_Static_assert(sizeof(((SCSI_REQUEST_BLOCK *)0)->SrbFlags) == 4,
               "classic SRB flags width");
_Static_assert(sizeof(SCSI_REQUEST_BLOCK) <= UINT16_MAX,
               "classic SRB Length representable");

woa_srb_shape_status woa_srb_check_rw_shape(
    const SCSI_REQUEST_BLOCK *srb, size_t readable_extent,
    uint64_t block_count, uint32_t logical_block_bytes,
    uint32_t maximum_transfer_bytes,
    woa_rw_shape_status *shape_status, woa_rw_shape *out)
{
    ULONG mask;
    woa_rw_direction direction;
    if (out != NULL) {
        out->lba = 0;
        out->blocks = 0;
        out->byte_count = 0;
        out->direction = WOA_RW_NONE;
    }
    if (shape_status != NULL)
        *shape_status = WOA_RW_BAD_INPUT;
    if (srb == NULL || out == NULL || shape_status == NULL)
        return WOA_SRB_BAD_ARGUMENT;
    if (readable_extent < sizeof(*srb))
        return WOA_SRB_BAD_HEADER;
    if (srb->Length != sizeof(*srb) || srb->CdbLength > sizeof(srb->Cdb))
        return WOA_SRB_BAD_HEADER;
    if (srb->Function != SRB_FUNCTION_EXECUTE_SCSI)
        return WOA_SRB_NOT_EXECUTE_SCSI;
    mask = srb->SrbFlags & (SRB_FLAGS_DATA_IN | SRB_FLAGS_DATA_OUT);
    switch (mask) {
    case 0:
        direction = WOA_RW_NONE;
        break;
    case SRB_FLAGS_DATA_IN:
        direction = WOA_RW_IN;
        break;
    case SRB_FLAGS_DATA_OUT:
        direction = WOA_RW_OUT;
        break;
    default:
        /* Unspecified/ambiguous direction is not guessed. */
        return WOA_SRB_AMBIGUOUS_DIRECTION;
    }
    /* No access to DataBuffer, no SRB completion, no dispatch. */
    *shape_status = woa_rw_check_shape(
        srb->Cdb, (size_t)srb->CdbLength,
        (uint32_t)srb->DataTransferLength, direction, block_count,
        logical_block_bytes, maximum_transfer_bytes, out);
    return WOA_SRB_SHAPE_CHECKED;
}
