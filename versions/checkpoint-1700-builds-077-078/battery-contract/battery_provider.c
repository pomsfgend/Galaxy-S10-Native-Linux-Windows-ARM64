#include "battery_provider.h"
static bool physical(uint32_t v){return v!=0&&v<=0x7fffffffu;}
static bool text_ok(const char*p,unsigned n,bool required){
 if(required&&!p[0])return false;
 for(unsigned i=0;i<n;i++){unsigned v=(unsigned char)p[i];if(!v)return true;if(v<32u||v>126u)return false;}
 return false;
}
bool g973f_bix_valid(const g973f_bix*b){
 if(!b||!physical(b->design_mwh)||!physical(b->full_mwh)||!physical(b->design_mv)||
    !physical(b->cycles)||b->accuracy<95000u||b->accuracy>100000u||
    b->low_mwh>(b->design_mwh/20u)||
    (b->warning_mwh!=BAT_UNKNOWN&&b->warning_mwh>b->design_mwh)||
    !physical(b->gran1_mwh)||b->gran1_mwh>b->design_mwh/100u||
    !physical(b->gran2_mwh)||b->gran2_mwh>75u||b->gran2_mwh>b->design_mwh/400u)
  return false;
 if(b->max_sample_ms!=BAT_UNKNOWN&&b->min_sample_ms!=BAT_UNKNOWN&&b->max_sample_ms<b->min_sample_ms)return false;
 if(b->max_avg_ms!=BAT_UNKNOWN&&b->min_avg_ms!=BAT_UNKNOWN&&b->max_avg_ms<b->min_avg_ms)return false;
 return text_ok(b->model,sizeof b->model,true)&&text_ok(b->serial,sizeof b->serial,true)&&
        text_ok(b->type,sizeof b->type,false)&&text_ok(b->oem,sizeof b->oem,false);
}
bool g973f_bst_valid(const g973f_battery_sample*s){
 if(!s||!s->bst_verified||s->remaining_mwh>0x7fffffffu||!physical(s->voltage_mv)||
    s->rate_mw>0x7fffffffu||s->state>7u||(s->state&3u)==3u)return false;
 if(s->bix_verified&&s->remaining_mwh>s->bix.full_mwh)return false;
 // ACPI permits measured zero for truly idle rate or certain empty/critical
 // capacity. Never manufacture a positive value. Microsoft's documented
 // positive rate/capacity constraint conflicts for these states; activation
 // is gated by independent Windows behavior validation including idle/empty.
 if((s->state&3u)?!physical(s->rate_mw):s->rate_mw!=0)return false;
 if(!s->remaining_mwh&&!(s->state&BAT_CRITICAL))return false;
 return true;
}
static bool provider(const g973f_battery_provider*p){
 return p&&p->exact_model&&p->post_ebs_transport_verified&&p->energy_calibration_verified&&
 p->irq_notify_verified&&p->exclusive_battery_owner&&p->hardware_thermal_protection_preserved&&
 p->windows_zero_rate_behavior_verified&&
 p->freshness_ms>0&&p->freshness_ms<=60000u;
}
static bool same_text(const char*a,const char*b,unsigned n){
 for(unsigned i=0;i<n;i++){if(a[i]!=b[i])return false;if(!a[i])return true;}return false;
}
static bool same_bix(const g973f_bix*a,const g973f_bix*b){
 return a->design_mwh==b->design_mwh&&a->full_mwh==b->full_mwh&&a->design_mv==b->design_mv&&
 a->warning_mwh==b->warning_mwh&&a->low_mwh==b->low_mwh&&a->cycles==b->cycles&&a->accuracy==b->accuracy&&
 a->max_sample_ms==b->max_sample_ms&&a->min_sample_ms==b->min_sample_ms&&a->max_avg_ms==b->max_avg_ms&&
 a->min_avg_ms==b->min_avg_ms&&a->gran1_mwh==b->gran1_mwh&&a->gran2_mwh==b->gran2_mwh&&
 same_text(a->model,b->model,sizeof a->model)&&same_text(a->serial,b->serial,sizeof a->serial)&&
 same_text(a->type,b->type,sizeof a->type)&&same_text(a->oem,b->oem,sizeof a->oem);
}
static bool same_bst(const g973f_battery_sample*a,const g973f_battery_sample*b){
 return a->state==b->state&&a->rate_mw==b->rate_mw&&a->remaining_mwh==b->remaining_mwh&&a->voltage_mv==b->voltage_mv;
}
void g973f_battery_reset(g973f_battery_context*c){if(c)*c=(g973f_battery_context){0};}
bool g973f_battery_trip(g973f_battery_context*c,uint32_t v){
 if(!c||!c->bst_visible||!c->bix_visible)return false;
 if(v>c->last.bix.full_mwh)return false;
 c->trip_armed=v!=0;c->trip_mwh=v;return true;
}
g973f_battery_result g973f_battery_update(g973f_battery_context*c,const g973f_battery_provider*p,const g973f_battery_sample*sample,uint64_t now){
 g973f_battery_result r={.rate_mw=BAT_UNKNOWN,.remaining_mwh=BAT_UNKNOWN,.voltage_mv=BAT_UNKNOWN,.psr=BAT_UNKNOWN};
 if(!c)return r;
 bool ready=provider(p), fresh=ready&&sample&&sample->timestamp_ms<=now&&now-sample->timestamp_ms<=p->freshness_ms&&
   sample->sequence>0&&(!c->have_observed||sample->sequence>c->observed.sequence||
   (sample->sequence==c->observed.sequence&&sample->timestamp_ms==c->observed.timestamp_ms&&
    sample->present==c->observed.present&&sample->presence_verified==c->observed.presence_verified&&
    sample->main_verified==c->observed.main_verified&&sample->main_online==c->observed.main_online&&
    sample->bix_verified==c->observed.bix_verified&&same_bix(&sample->bix,&c->observed.bix)&&
    sample->bst_verified==c->observed.bst_verified&&same_bst(sample,&c->observed)));
 if(fresh&&c->have_observed&&sample->timestamp_ms<c->observed.timestamp_ms)fresh=false;
 if(fresh){c->observed=*sample;c->have_observed=true;}
 if(fresh&&sample->presence_verified){
  if(!sample->present)r.sta=0x0fu;
  else if(sample->bix_verified&&g973f_bix_valid(&sample->bix)&&g973f_bst_valid(sample)){
   bool static_ok=true;
   // Same physical pack: invariant original design; full-charge capacity must
   // not change during discharge; cycle transitions and identity checked.
   if(c->have_sample&&c->last.present&&c->last.bix_verified){
    static_ok=same_text(sample->bix.serial,c->last.bix.serial,sizeof sample->bix.serial)&&sample->bix.design_mwh==c->last.bix.design_mwh&&sample->bix.design_mv==c->last.bix.design_mv&&
     sample->bix.cycles>=c->last.bix.cycles&&(!(sample->state&BAT_DISCHARGING)||sample->bix.full_mwh==c->last.bix.full_mwh);
   }
   if(static_ok){
    r.sta=0x1fu;r.bix_valid=true;r.bst_valid=true;r.state=sample->state;r.rate_mw=sample->rate_mw;
    r.remaining_mwh=sample->remaining_mwh;r.voltage_mv=sample->voltage_mv;
   }
  }
 }
 if(fresh&&sample->main_verified){r.ac_sta=0x0fu;r.psr_valid=true;r.psr=sample->main_online?1u:0u;}
 if(r.sta!=c->sta||r.ac_sta!=c->ac_sta)r.events|=BAT_EVENT_DEVICE_CHECK;
 if(r.bix_valid!=c->bix_visible||(r.bix_valid&&!same_bix(&sample->bix,&c->last.bix)))r.events|=BAT_EVENT_BIX_81;
 if(r.bst_valid!=c->bst_visible||(r.bst_valid&&!same_bst(sample,&c->last)))r.events|=BAT_EVENT_BST_80;
 if(r.psr_valid!=c->ac_visible||(r.psr_valid&&sample->main_online!=c->last_psr))r.events|=BAT_EVENT_AC_80;
 if(r.bst_valid&&c->bst_visible&&c->trip_armed){
  uint32_t prev=c->last.remaining_mwh,cur=sample->remaining_mwh,t=c->trip_mwh;
  if((prev>t&&cur<=t)||(prev<t&&cur>=t)){r.events|=BAT_EVENT_TRIP|BAT_EVENT_BST_80;c->trip_armed=false;}
 }
 if(!r.bst_valid)c->trip_armed=false;
 // Do not advance known-good pack data if provider reports invalid present
 // battery. A later valid sample must still compare to original identity.
 if(fresh&&sample->presence_verified&&(!sample->present||r.bst_valid)){
  c->last=*sample;c->have_sample=true;
 }else if(!fresh&&!ready){c->have_sample=false;c->have_observed=false;}
 if(r.psr_valid)c->last_psr=sample->main_online;
 c->sta=r.sta;c->ac_sta=r.ac_sta;c->bix_visible=r.bix_valid;c->bst_visible=r.bst_valid;c->ac_visible=r.psr_valid;
 return r;
}
