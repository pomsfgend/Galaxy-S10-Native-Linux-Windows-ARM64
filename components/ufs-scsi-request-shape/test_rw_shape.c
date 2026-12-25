/* Original tests, synthetic data only. No physical or virtual disk. */
#include "woa_rw_shape.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

static unsigned passed;
static void check(const uint8_t *cdb, size_t cdb_len, uint32_t bytes,
                  woa_rw_direction d, uint64_t capacity, uint32_t block_bytes,
                  uint32_t max, woa_rw_shape_status expected)
{
    woa_rw_shape out = {UINT64_MAX, UINT32_MAX, UINT32_MAX, WOA_RW_OUT};
    assert(woa_rw_check_shape(cdb,cdb_len,bytes,d,capacity,block_bytes,max,&out)
           == expected);
    if (expected != WOA_RW_SHAPE_VALID)
        assert(out.lba==0 && out.blocks==0 && out.byte_count==0 && out.direction==WOA_RW_NONE);
    ++passed;
}
static void put_be(uint8_t *p, size_t n, uint64_t v)
{
    while (n > 0) { p[--n] = (uint8_t)(v & 0xffu); v >>= 8; }
}
static void cdb10(uint8_t c[16], uint8_t op, uint32_t lba, uint16_t blocks)
{
    memset(c,0,16); c[0]=op; put_be(c+2,4,lba); put_be(c+7,2,blocks);
}
static void cdb16(uint8_t c[16], uint8_t op, uint64_t lba, uint32_t blocks)
{
    memset(c,0,16); c[0]=op; put_be(c+2,8,lba); put_be(c+10,4,blocks);
}
#define T(n,b,d,s) check(c,(n),(b),(d),1000,4096,1048576,(s))
int main(void)
{
    uint8_t c[16]; woa_rw_shape out;
    cdb10(c,0x28,10,2);
    T(10,8192,WOA_RW_IN,WOA_RW_SHAPE_VALID);
    assert(woa_rw_check_shape(c,10,8192,WOA_RW_IN,1000,4096,1048576,&out)==WOA_RW_SHAPE_VALID);
    assert(out.lba==10 && out.blocks==2 && out.byte_count==8192 && out.direction==WOA_RW_IN); ++passed;
    T(10,8192,WOA_RW_OUT,WOA_RW_BAD_DIRECTION);
    T(10,8192,WOA_RW_NONE,WOA_RW_BAD_DIRECTION);
    T(10,4096,WOA_RW_IN,WOA_RW_LENGTH_MISMATCH);
    T(10,8193,WOA_RW_IN,WOA_RW_LENGTH_MISMATCH);
    T(9,8192,WOA_RW_IN,WOA_RW_BAD_CDB_LENGTH);
    T(11,8192,WOA_RW_IN,WOA_RW_BAD_CDB_LENGTH);
    T(0,8192,WOA_RW_IN,WOA_RW_BAD_CDB_LENGTH);
    check(NULL,10,8192,WOA_RW_IN,1000,4096,1048576,WOA_RW_BAD_INPUT);
    assert(woa_rw_check_shape(c,10,8192,WOA_RW_IN,1000,4096,1048576,NULL)==WOA_RW_BAD_INPUT); ++passed;
    check(c,10,1024,WOA_RW_IN,1000,512,1048576,WOA_RW_SHAPE_VALID);
    check(c,10,8192,WOA_RW_IN,1000,0,1048576,WOA_RW_BAD_GEOMETRY);
    check(c,10,8192,WOA_RW_IN,1000,1024,1048576,WOA_RW_BAD_GEOMETRY);
    check(c,10,8192,WOA_RW_IN,0,4096,1048576,WOA_RW_BAD_GEOMETRY);
    check(c,10,8192,WOA_RW_IN,UINT64_MAX,4096,1048576,WOA_RW_BAD_GEOMETRY);
    check(c,10,8192,WOA_RW_IN,1000,4096,0,WOA_RW_BAD_GEOMETRY);
    check(c,10,8192,WOA_RW_IN,1000,4096,4096,WOA_RW_ABOVE_MAX_TRANSFER);
    c[1]=0x08; T(10,8192,WOA_RW_IN,WOA_RW_UNSUPPORTED_OPTIONS); /* FUA not silently stripped */
    c[1]=0; c[6]=1; T(10,8192,WOA_RW_IN,WOA_RW_UNSUPPORTED_OPTIONS);
    c[6]=0; c[9]=1; T(10,8192,WOA_RW_IN,WOA_RW_UNSUPPORTED_OPTIONS);
    cdb10(c,0x2a,999,1); T(10,4096,WOA_RW_OUT,WOA_RW_SHAPE_VALID); /* shape only */
    T(10,4096,WOA_RW_IN,WOA_RW_BAD_DIRECTION);
    cdb10(c,0x2a,999,2); T(10,8192,WOA_RW_OUT,WOA_RW_OUT_OF_RANGE);
    cdb10(c,0x28,1000,1); T(10,4096,WOA_RW_IN,WOA_RW_OUT_OF_RANGE);
    cdb10(c,0x28,UINT32_MAX,0); T(10,0,WOA_RW_NONE,WOA_RW_NO_TRANSFER);
    T(10,0,WOA_RW_IN,WOA_RW_NO_TRANSFER);
    T(10,1,WOA_RW_NONE,WOA_RW_LENGTH_MISMATCH);
    T(10,0,WOA_RW_OUT,WOA_RW_BAD_DIRECTION);
    cdb10(c,0x2a,0,0); T(10,0,WOA_RW_OUT,WOA_RW_NO_TRANSFER);
    cdb16(c,0x88,999,1); T(16,4096,WOA_RW_IN,WOA_RW_SHAPE_VALID);
    T(15,4096,WOA_RW_IN,WOA_RW_BAD_CDB_LENGTH);
    T(17,4096,WOA_RW_IN,WOA_RW_BAD_CDB_LENGTH);
    cdb16(c,0x8a,10,1); T(16,4096,WOA_RW_OUT,WOA_RW_SHAPE_VALID);
    c[14]=1; T(16,4096,WOA_RW_OUT,WOA_RW_UNSUPPORTED_OPTIONS);
    cdb16(c,0x88,UINT64_MAX,2); T(16,8192,WOA_RW_IN,WOA_RW_OUT_OF_RANGE);
    cdb16(c,0x88,0,UINT32_MAX);
    check(c,16,UINT32_MAX,WOA_RW_IN,UINT32_MAX,4096,UINT32_MAX,WOA_RW_LENGTH_OVERFLOW);
    cdb16(c,0x88,0,1048575);
    check(c,16,4294963200u,WOA_RW_IN,2000000,4096,UINT32_MAX,WOA_RW_SHAPE_VALID);
    cdb16(c,0x88,0,1048576);
    check(c,16,0,WOA_RW_IN,2000000,4096,UINT32_MAX,WOA_RW_LENGTH_OVERFLOW);
    cdb16(c,0x8a,UINT64_C(0x100000000),2);
    check(c,16,1024,WOA_RW_OUT,UINT64_C(0x100000002),512,1048576,WOA_RW_SHAPE_VALID);
    check(c,16,1024,WOA_RW_OUT,UINT64_C(0x100000001),512,1048576,WOA_RW_OUT_OF_RANGE);
    cdb16(c,0x8a,UINT64_MAX,0); T(16,0,WOA_RW_NONE,WOA_RW_NO_TRANSFER);
    memset(c,0,16); c[0]=0x08; T(6,0,WOA_RW_NONE,WOA_RW_UNSUPPORTED_COMMAND);
    c[0]=0x35; T(10,0,WOA_RW_NONE,WOA_RW_UNSUPPORTED_COMMAND); /* flush handled elsewhere */
    printf("PASS %u isolated SCSI request-shape tests; no device I/O\n",passed);
    return 0;
}
