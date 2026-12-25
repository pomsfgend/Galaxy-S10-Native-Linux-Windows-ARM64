#ifndef G973F_BATTERY_PROVIDER_H
#define G973F_BATTERY_PROVIDER_H
#include <stdbool.h>
#include <stdint.h>
#define BAT_UNKNOWN UINT32_C(0xffffffff)
#define BAT_DISCHARGING 1u
#define BAT_CHARGING 2u
#define BAT_CRITICAL 4u
enum {BAT_EVENT_DEVICE_CHECK=1u,BAT_EVENT_BST_80=2u,BAT_EVENT_BIX_81=4u,BAT_EVENT_AC_80=8u,BAT_EVENT_TRIP=16u};
/* Static verified battery data: units mWh / mV / ms / parts per 100000.
 * No capacity inferred from SOCREP without independently validated energy
 * calibration; no fabricated model/serial/cycle. */
typedef struct {
 uint32_t design_mwh,full_mwh,design_mv,warning_mwh,low_mwh,cycles,accuracy,
          max_sample_ms,min_sample_ms,max_avg_ms,min_avg_ms,gran1_mwh,gran2_mwh;
 char model[32],serial[32],type[16],oem[32];
} g973f_bix;
/* Runtime event source owns the bus after EBS and knows freshness, battery
 * presence, signed current/charge state and actual main input independently.
 * Rate is magnitude in mW, energy in mWh and voltage across cell in mV. */
typedef struct {
 uint64_t timestamp_ms,sequence;
 bool presence_verified,present,main_verified,main_online,bix_verified,bst_verified;
 g973f_bix bix;
 uint32_t state,rate_mw,remaining_mwh,voltage_mv;
} g973f_battery_sample;
typedef struct {
 bool exact_model,post_ebs_transport_verified,energy_calibration_verified,
      irq_notify_verified,exclusive_battery_owner,hardware_thermal_protection_preserved,
      windows_zero_rate_behavior_verified;
 uint32_t freshness_ms;
} g973f_battery_provider;
typedef struct {
 g973f_battery_sample last,observed;
 bool have_sample,have_observed,bix_visible,bst_visible,ac_visible,trip_armed,last_psr;
 uint8_t sta,ac_sta;
 uint32_t trip_mwh;
} g973f_battery_context;
typedef struct {
 uint8_t sta,ac_sta;
 bool bix_valid,bst_valid,psr_valid;
 uint32_t state,rate_mw,remaining_mwh,voltage_mv,psr;
 unsigned events;
} g973f_battery_result;
bool g973f_bix_valid(const g973f_bix*);
bool g973f_bst_valid(const g973f_battery_sample*);
void g973f_battery_reset(g973f_battery_context*);
bool g973f_battery_trip(g973f_battery_context*,uint32_t);
g973f_battery_result g973f_battery_update(g973f_battery_context*,const g973f_battery_provider*,const g973f_battery_sample*,uint64_t);
#endif
