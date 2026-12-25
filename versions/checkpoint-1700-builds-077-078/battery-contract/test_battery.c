#include "battery_provider.h"
#include <assert.h>
#include <stdio.h>
int main(void){
 g973f_battery_provider p={true,true,true,true,true,true,true,2000};
 g973f_battery_context c;g973f_battery_reset(&c);
 g973f_battery_sample s={.timestamp_ms=100,.sequence=1,.presence_verified=true,.present=true,.main_verified=true,.main_online=false,.bix_verified=true,.bst_verified=true,
 .bix={.design_mwh=13000,.full_mwh=12000,.design_mv=3850,.warning_mwh=700,.low_mwh=500,.cycles=100,.accuracy=98000,
 .max_sample_ms=BAT_UNKNOWN,.min_sample_ms=BAT_UNKNOWN,.max_avg_ms=BAT_UNKNOWN,.min_avg_ms=BAT_UNKNOWN,.gran1_mwh=100,.gran2_mwh=25,.model="TEST_ONLY",.serial="TEST_SERIAL",.type="LION",.oem="MOCK"},
 .state=BAT_DISCHARGING,.rate_mw=2000,.remaining_mwh=9000,.voltage_mv=3800};
 g973f_battery_result r=g973f_battery_update(&c,&p,&s,100);
 assert(r.sta==0x1f&&r.bst_valid&&r.bix_valid&&r.psr_valid&&r.psr==0&&r.events==15);
 r=g973f_battery_update(&c,&p,&s,101);assert(r.events==0&&r.sta==0x1f);
 assert(g973f_battery_trip(&c,8000));
 s.sequence++;s.timestamp_ms=101;s.remaining_mwh=7999;
 r=g973f_battery_update(&c,&p,&s,101);assert(r.events==(BAT_EVENT_TRIP|BAT_EVENT_BST_80));assert(!c.trip_armed);
 s.sequence++;s.timestamp_ms=102;s.state=BAT_CHARGING;s.main_online=true;s.bix.full_mwh=12100;
 r=g973f_battery_update(&c,&p,&s,102);assert(r.events==(BAT_EVENT_BST_80|BAT_EVENT_BIX_81|BAT_EVENT_AC_80));assert(r.psr==1);
 r=g973f_battery_update(&c,&p,&s,2203);assert(!r.sta&&!r.ac_sta&&!r.bst_valid&&r.rate_mw==BAT_UNKNOWN&&r.remaining_mwh==BAT_UNKNOWN&&r.psr==BAT_UNKNOWN);
 r=g973f_battery_update(&c,&p,&s,2204);assert(!r.events);
 s.sequence++;s.timestamp_ms=2204;s.state=3;
 r=g973f_battery_update(&c,&p,&s,2204);assert(!r.sta&&!r.bst_valid);
 s.sequence++;s.timestamp_ms++;s.state=BAT_DISCHARGING;s.bix.full_mwh=12099;
 r=g973f_battery_update(&c,&p,&s,s.timestamp_ms);assert(!r.sta&&!r.bst_valid);
 s.sequence++;s.timestamp_ms++;s.bix.full_mwh=12100;s.rate_mw=2000;
 r=g973f_battery_update(&c,&p,&s,s.timestamp_ms);assert(r.sta==0x1f);
 s.sequence++;s.timestamp_ms++;s.state=0;s.rate_mw=0;
 r=g973f_battery_update(&c,&p,&s,s.timestamp_ms);assert(r.sta==0x1f&&r.state==0&&r.rate_mw==0);
 s.sequence++;s.timestamp_ms++;s.state=BAT_CRITICAL|BAT_DISCHARGING;s.rate_mw=1000;s.remaining_mwh=0;
 r=g973f_battery_update(&c,&p,&s,s.timestamp_ms);assert(r.sta==0x1f&&r.state==5&&r.remaining_mwh==0);
 p.windows_zero_rate_behavior_verified=false;r=g973f_battery_update(&c,&p,&s,s.timestamp_ms);assert(!r.sta&&!r.ac_sta);
 p.windows_zero_rate_behavior_verified=true;
 s.sequence++;s.timestamp_ms++;s.present=false;s.bst_verified=false;r=g973f_battery_update(&c,&p,&s,s.timestamp_ms);assert(r.sta==0x0f&&!r.bst_valid);
 p.post_ebs_transport_verified=false;r=g973f_battery_update(&c,&p,&s,s.timestamp_ms);assert(!r.sta&&!r.ac_sta);
 puts("ACPI BATTERY CONTRACT PASS");
}
