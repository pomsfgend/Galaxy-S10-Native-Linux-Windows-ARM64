#include "gauge.h"
/* G973F stock MAX77705: exact DT sense factor 2, average current 312.5 uA/LSB.
 * Relative capacity units (1000 = full battery), no unverified nominal voltage.
 * No thermal control, battery chemistry, alarm thresholds or raw register writes. */
enum gauge_result g973f_gauge_decode(const gauge_raw*r,gauge_sample*s) {
 if(!r||!s)return GAUGE_UNKNOWN;
 *s=(gauge_sample){0};
 if(r->status0==0xffff||r->status1==0xffff)return GAUGE_UNKNOWN;
 if((r->status0&r->status1)&8u)return GAUGE_ABSENT;
 if((r->status0|r->status1)&8u)return GAUGE_UNKNOWN;
 if(r->soc>=0x6500||!r->vcell||r->vcell==0xffff||r->avg==0xffff||!r->design||r->design==0xffff||!r->full||r->full==0xffff)return GAUGE_UNKNOWN;
 /* Relative scale for design capacity from the actually read design/full capacity. */
 if(r->full>r->design*2u||r->design>r->full*10u)return GAUGE_UNKNOWN;
 if(r->input==0xff||r->details0==0xff||r->details1==0xff||r->mode==0xff)return GAUGE_UNKNOWN;
 unsigned mode=r->mode&15u,phase=r->details1&15u;
 /* Source proof: valid independent CHGIN, no source/boost. Wireless mode left unsupported rather than mislabeled. */
 bool wired=(r->input&0x40u)&&(r->details0&0x60u)==0x60u&&(mode==4||mode==5);
 bool none=!(r->input&0x60u)&&(r->details0&0x60u)<=0x20u&&(mode==0||mode==4||mode==5);
 if((r->input&0x20u)||(!wired&&!none))return GAUGE_UNKNOWN;
 if(phase==0x0b||phase==9||phase>=12)return GAUGE_UNKNOWN; /* watchdog/unknown phase: no valid status */
 int32_t net=(r->avg&0x8000u)?(int32_t)r->avg-65536:(int32_t)r->avg;
 /* Actual raw 312.5 uA / full mAh, same full-scale relative units/hour. */
 int32_t rate=(net*5000)/(16*(int32_t)r->full);
 /* A nonzero raw current rounding to zero is genuinely below relative precision. */
 uint32_t state=wired?G_ONLINE:0;
 if(net<0)state|=G_DISCHARGING;
 else if(net>0&&wired&&phase<=2)state|=G_CHARGING;
 else if(net>0&&wired&&(phase==3||phase==4))rate=INT32_MIN; /* full but positive net current: no invented charge rate */
 else if(net>0)return GAUGE_UNKNOWN; /* conflicting phase/source */
 if(!wired&&net>0)return GAUGE_UNKNOWN; /* do not tell Windows it has external power */
 s->cap=(uint32_t)r->soc*10/256;if(s->cap>G_FULL)s->cap=G_FULL;
 s->design=(uint32_t)r->design*G_FULL/r->full;
 s->voltage=(uint32_t)r->vcell*5/64;
 s->state=state;s->rate=rate;
 return s->voltage?GAUGE_OK:GAUGE_UNKNOWN;
}

