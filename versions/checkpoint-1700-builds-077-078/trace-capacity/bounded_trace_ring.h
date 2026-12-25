#ifndef G973F_TRACE_RING_H
#define G973F_TRACE_RING_H
#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#define G973F_TRACE_CAP 512u
#define G973F_TRACE_RECORD 40u
#define G973F_TRACE_HEADER 48u
#define G973F_TRACE_MAX_FILE (G973F_TRACE_HEADER+G973F_TRACE_CAP*G973F_TRACE_RECORD)
/* Single BSP/single writer, caller must serialize if future APs are enabled.
 * No pointers, keys, OTP values or arbitrary memory dumps in records. */
typedef struct { uint8_t bytes[G973F_TRACE_CAP][G973F_TRACE_RECORD]; uint32_t next,count,overwritten; uint64_t boot_token; bool initialized; } g973f_trace_ring;
void g973f_trace_init(g973f_trace_ring*,uint64_t boot_token);
bool g973f_trace_push(g973f_trace_ring*,uint16_t tag,uint8_t phase,uint8_t flags,uint64_t tick,uint64_t status,uint32_t arg0,uint32_t arg1);
bool g973f_trace_serialize(const g973f_trace_ring*,void*buffer,size_t capacity,size_t*length);
/* Bounded persistent slot: retain newest contiguous sequence, encode omitted count. */
bool g973f_trace_serialize_latest(const g973f_trace_ring*,void*buffer,size_t capacity,size_t*length);
bool g973f_trace_validate(const void*buffer,size_t length,uint64_t expected_boot_token);
/* This is only an abstract file backend contract, not a UFS/FAT implementation.
 * Provider must establish every proof independently. No post-EBS disk calls. */
typedef struct {bool exclusive_ufs_owner,dma_verified,gpt_crc_verified,exact_log_partition,fat32_4kn,boot_services_active;void*ctx;bool(*create_new_and_flush)(void*,const char*,const void*,size_t);bool(*read_exact)(void*,const char*,void*,size_t); } g973f_trace_backend;
bool g973f_trace_flush(const g973f_trace_ring*,const g973f_trace_backend*,void*scratch,size_t scratch_cap,void*verify,size_t verify_cap);
#endif
