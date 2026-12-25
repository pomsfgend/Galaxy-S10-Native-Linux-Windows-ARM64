/* Original isolated request-shape checker. No I/O, no admission or permissions. */
#ifndef WOA_RW_SHAPE_H
#define WOA_RW_SHAPE_H
#include <stddef.h>
#include <stdint.h>

typedef enum {
    WOA_RW_NONE = 0, WOA_RW_IN = 1, WOA_RW_OUT = 2
} woa_rw_direction;

typedef enum {
    WOA_RW_SHAPE_VALID = 0,
    WOA_RW_NO_TRANSFER,
    WOA_RW_BAD_INPUT,
    WOA_RW_BAD_GEOMETRY,
    WOA_RW_BAD_CDB_LENGTH,
    WOA_RW_UNSUPPORTED_COMMAND,
    WOA_RW_UNSUPPORTED_OPTIONS,
    WOA_RW_BAD_DIRECTION,
    WOA_RW_OUT_OF_RANGE,
    WOA_RW_LENGTH_OVERFLOW,
    WOA_RW_LENGTH_MISMATCH,
    WOA_RW_ABOVE_MAX_TRANSFER
} woa_rw_shape_status;

typedef struct {
    uint64_t lba;
    uint32_t blocks;
    uint32_t byte_count;
    woa_rw_direction direction;
} woa_rw_shape;

static inline uint64_t woa_rw_be(const uint8_t *p, size_t count)
{
    size_t i;
    uint64_t v = 0;
    for (i = 0; i < count; ++i)
        v = (v << 8) | p[i];
    return v;
}

/* Plain READ/WRITE(10)/(16) only. No options are silently ignored.
 * This intentionally conservative isolated checker is NOT a complete SCSI
 * parser, nor authorization, nor a dispatch routine. A valid WRITE shape
 * is not a permission to issue a write. No caller buffer is accessed.
 */
static inline woa_rw_shape_status
woa_rw_check_shape(const uint8_t *cdb, size_t cdb_len,
                   uint32_t transfer_bytes, woa_rw_direction direction,
                   uint64_t block_count, uint32_t block_bytes,
                   uint32_t maximum_transfer_bytes, woa_rw_shape *out)
{
    uint64_t lba;
    uint32_t blocks, bytes;
    woa_rw_direction expected;
    size_t group_index, control_index;
    if (out != NULL) {
        out->lba = 0; out->blocks = 0; out->byte_count = 0;
        out->direction = WOA_RW_NONE;
    }
    if (cdb == NULL || out == NULL)
        return WOA_RW_BAD_INPUT;
    if ((block_bytes != 512u && block_bytes != 4096u) ||
        block_count == 0 || block_count > UINT64_MAX / block_bytes ||
        maximum_transfer_bytes == 0)
        return WOA_RW_BAD_GEOMETRY;
    if (cdb_len == 0)
        return WOA_RW_BAD_CDB_LENGTH;
    switch (cdb[0]) {
    case 0x28u: /* READ(10) */
    case 0x2au: /* WRITE(10) */
        if (cdb_len != 10)
            return WOA_RW_BAD_CDB_LENGTH;
        expected = cdb[0] == 0x28u ? WOA_RW_IN : WOA_RW_OUT;
        lba = woa_rw_be(cdb + 2, 4);
        blocks = (uint32_t)woa_rw_be(cdb + 7, 2);
        group_index = 6; control_index = 9;
        break;
    case 0x88u: /* READ(16) */
    case 0x8au: /* WRITE(16) */
        if (cdb_len != 16)
            return WOA_RW_BAD_CDB_LENGTH;
        expected = cdb[0] == 0x88u ? WOA_RW_IN : WOA_RW_OUT;
        lba = woa_rw_be(cdb + 2, 8);
        blocks = (uint32_t)woa_rw_be(cdb + 10, 4);
        group_index = 14; control_index = 15;
        break;
    default:
        return WOA_RW_UNSUPPORTED_COMMAND;
    }
    /* Options (including FUA, DPO and protection/group/control fields)
       need separately complete semantics; do not strip/ignore them. */
    if (cdb[1] != 0 || cdb[group_index] != 0 || cdb[control_index] != 0)
        return WOA_RW_UNSUPPORTED_OPTIONS;
    if (blocks == 0) {
        if (transfer_bytes != 0)
            return WOA_RW_LENGTH_MISMATCH;
        if (direction != WOA_RW_NONE && direction != expected)
            return WOA_RW_BAD_DIRECTION;
        /* Zero count means no logical blocks; no LBA range is consumed. */
        return WOA_RW_NO_TRANSFER;
    }
    if (direction != expected)
        return WOA_RW_BAD_DIRECTION;
    if (lba >= block_count || (uint64_t)blocks > block_count - lba)
        return WOA_RW_OUT_OF_RANGE;
    if (blocks > UINT32_MAX / block_bytes)
        return WOA_RW_LENGTH_OVERFLOW;
    bytes = blocks * block_bytes;
    if (transfer_bytes != bytes)
        return WOA_RW_LENGTH_MISMATCH;
    if (bytes > maximum_transfer_bytes)
        return WOA_RW_ABOVE_MAX_TRANSFER;
    out->lba = lba; out->blocks = blocks; out->byte_count = bytes;
    out->direction = expected;
    return WOA_RW_SHAPE_VALID;
}
#endif
