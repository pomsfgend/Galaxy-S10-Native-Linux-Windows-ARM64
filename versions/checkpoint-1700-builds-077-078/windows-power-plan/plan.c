#include "plan.h"
/* Microsoft documented default scheme/personality GUIDs. Never create missing
 * schemes or infer unavailable CPU/GPU frequencies from an OS plan selection. */
const plan_id stock_plans[PLAN_COUNT]={
 {0xa1841308,0x3541,0x4fab,{0xbc,0x81,0xf7,0x15,0x56,0xf2,0x0b,0x4a}},
 {0x381b4222,0xf694,0x41f0,{0x96,0x85,0xff,0x5b,0xb2,0x60,0xdf,0x2e}},
 {0x8c5e7fda,0xe8bf,0x4a96,{0x9a,0x85,0xa6,0xe2,0x3a,0x8c,0x63,0x5c}}
};
bool plan_equal(const plan_id*a,const plan_id*b){
 if(a->d1!=b->d1||a->d2!=b->d2||a->d3!=b->d3)return false;
 for(unsigned i=0;i<8;i++)if(a->d4[i]!=b->d4[i])return false;
 return true;
}
plan_result plan_select(const plan_io*p,plan_mode m){
 if(!p||!p->get||!p->set||!p->allowed||!p->available||m<0||m>=PLAN_COUNT)return PLAN_UNAVAILABLE;
 const plan_id*d=&stock_plans[m];plan_id prior,actual;
 if(!p->get(p->ctx,&prior))return PLAN_NO_STATUS;
 if(plan_equal(&prior,d))return PLAN_OK;
 if(!p->available(p->ctx,d)||!p->available(p->ctx,&prior))return PLAN_UNAVAILABLE;
 if(!p->allowed(p->ctx,d)||!p->allowed(p->ctx,&prior))return PLAN_DENIED;
 if(p->set(p->ctx,d)&&p->get(p->ctx,&actual)&&plan_equal(&actual,d))return PLAN_OK;
 if(p->get(p->ctx,&actual)&&plan_equal(&actual,&prior))return PLAN_RESTORED;
 if(p->set(p->ctx,&prior)&&p->get(p->ctx,&actual)&&plan_equal(&actual,&prior))return PLAN_RESTORED;
 return PLAN_ROLLBACK_FAILED;
}
