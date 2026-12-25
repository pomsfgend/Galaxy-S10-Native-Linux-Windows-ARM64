#ifndef G973F_BBD_RX_H
#define G973F_BBD_RX_H
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
/* Broadcom BBD transport-layer RX decoder. Byte-stream input from one
 * owner of SPI17 SSI. No SPI, GPIO, power, ACK/TX or GNSS fix fabrication. */
#define BBD_RX_MAX_BODY 2062u
#define BBD_MAX_PAYLOAD 2048u
#define BBD_RPC_SENSOR_RESPONSE 33u
typedef struct {uint8_t seq,reliable_seq,crc;uint16_t flags,length;bool reliable,internal,duplicate;} bbd_meta;
typedef void(*bbd_sensor)(void*,const uint8_t*,size_t);
typedef void(*bbd_opaque)(void*,uint16_t,const uint8_t*,size_t);
typedef void(*bbd_frame)(void*,const bbd_meta*);
typedef struct {void *ctx;bbd_sensor sensor;bbd_opaque opaque;bbd_frame frame;} bbd_sink;
typedef struct {
 uint8_t state,body[BBD_RX_MAX_BODY],last_reliable,last_crc;
 uint16_t last_length;size_t used;
 bool have_reliable_sync,have_reliable_frame;
 uint32_t accepted,rejected,duplicates,unsynced;
} bbd_rx;
void bbd_rx_init(bbd_rx*);
void bbd_rx_set_reliable_sync(bbd_rx*,uint8_t prior_seq);
void bbd_rx_feed(bbd_rx*,const bbd_sink*,const uint8_t*,size_t);
uint8_t bbd_crc_payload(const uint8_t*,size_t);
#endif
