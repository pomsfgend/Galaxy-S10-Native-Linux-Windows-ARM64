#ifndef G973F_SENSOR_BACKEND_H
#define G973F_SENSOR_BACKEND_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
/* Exact shared Broadcom BCM4773 SSP transport resources (G973F). */
typedef struct{uint64_t spi;uint32_t len,spi_gsiv,fifo,clock_hz,mode,cs;uint32_t host_req_gsiv,shub_int_gsiv;} ssp_resources;
typedef struct{bool exact_model,shared_bbd_owner,firmware_ready,irq_owned,spi_owned,rail_1p8,protocol_verified;uint32_t boot_serial,evidence_serial;uint8_t whoami;uint64_t sensor_mask;} ssp_evidence;
#define SSP_ACCEL 0u
#define SSP_GYRO 1u
#define SSP_BARO 5u
#define SSP_BYPASS 0x37u
bool ssp_resources_match(const ssp_resources*);
bool ssp_attach(const ssp_resources*,const ssp_evidence*,uint8_t);
/* Header-only discovery requests for the existing serialized BBD owner. No SPI access. */
bool ssp_query(uint8_t command,uint8_t out[9]);
typedef struct{uint8_t id;int32_t axis[3];int32_t pressure_raw,temperature_raw;uint64_t timestamp_raw;} ssp_sample;
typedef bool(*ssp_emit)(void*,const ssp_sample*);
/* Parse validated complete BBD sensor payload; no HIF framing, GPS payload, or raw bus access.
 * Preflight complete batch before dispatch; only normal ACCEL/GYRO/PRESSURE records supported. */
bool ssp_decode(const ssp_resources*,const ssp_evidence*,const uint8_t*,size_t,ssp_emit,void*);
/* Shared BBD owner routes only sensor endpoint bytes here. 4B SSP header, async HUB2AP_WRITE=2; no command acknowledgements or GPS frames. */
typedef struct{uint8_t header[4],buffer[2000];size_t header_used,used,want;bool failed;} ssp_bbd_rx;
bool ssp_bbd_feed(ssp_bbd_rx*,const ssp_resources*,const ssp_evidence*,const uint8_t*,size_t,ssp_emit,void*);
#endif
