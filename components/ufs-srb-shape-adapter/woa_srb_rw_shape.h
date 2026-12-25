/* Original isolated adapter for a caller-identified classic Windows SRB.
 * No I/O, no kernel calls, no driver integration, no write authorization.
 */
#ifndef WOA_SRB_RW_SHAPE_H
#define WOA_SRB_RW_SHAPE_H
#include <ntddk.h>
#include <storport.h>
#include "woa_rw_shape.h"

typedef enum {
    WOA_SRB_BAD_ARGUMENT = 0,
    WOA_SRB_BAD_HEADER,
    WOA_SRB_NOT_EXECUTE_SCSI,
    WOA_SRB_AMBIGUOUS_DIRECTION,
    WOA_SRB_SHAPE_CHECKED
} woa_srb_shape_status;

/* Contract: caller has an ordinary resident, aligned, classic SRB and knows
 * its readable extent and geometry. Do not cast an extended
 * STORAGE_REQUEST_BLOCK or unvalidated user pointer to this type.
 * WOA_SRB_SHAPE_CHECKED means only that the pure checker returned.
 */
woa_srb_shape_status woa_srb_check_rw_shape(
    const SCSI_REQUEST_BLOCK *srb, size_t readable_extent,
    uint64_t block_count, uint32_t logical_block_bytes,
    uint32_t maximum_transfer_bytes,
    woa_rw_shape_status *shape_status, woa_rw_shape *out);
#endif
