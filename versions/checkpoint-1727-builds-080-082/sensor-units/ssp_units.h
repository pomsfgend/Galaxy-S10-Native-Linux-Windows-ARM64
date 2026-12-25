#pragma once
#include <stdint.h>
/* Decoder's units contract: only source-verified calibration from exact SSP
 * firmware may set the scale/map; no default chip scale or orientation. */
typedef struct {
  uint32_t verified;
  uint8_t axis[3];
  int8_t sign[3];
  double accel_mps2_per_lsb[3], accel_offset_mps2[3];
  double pressure_pa_per_lsb, pressure_offset_pa;
} ssp_calibration;
int ssp_accel_g(const ssp_calibration*,const int16_t raw[3],float out[3]);
int ssp_pressure_bar(const ssp_calibration*,int32_t raw,float* out);
