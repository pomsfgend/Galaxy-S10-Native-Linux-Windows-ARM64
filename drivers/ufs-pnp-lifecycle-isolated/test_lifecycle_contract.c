/* SPDX-License-Identifier: MIT */
#include <stdio.h>
#include <assert.h>
#include "woa_pnp_lifecycle_contract.h"
static unsigned count=0;
static void check(woa_observation *s,woa_record r,bool expected) {
 woa_observation before=*s;bool actual=woa_observe(s,&r);assert(actual==expected);
 if(!expected)assert(s->state==before.state && s->epoch==before.epoch);
 ++count;
}
#define R(e,c,n,p,q,d,t) ((woa_record){e,c,n,p,q,d,t})
int main(void){
 woa_observation s={WOA_DETACHED,0};
 check(&s,R(WOA_IO_OBSERVED,WOA_OTHER,0,1,1,0,0),0);
 check(&s,R(WOA_ENUMERATE,WOA_INTERRUPT,1,0,0,0,0),0);
 check(&s,R(WOA_ENUMERATE,WOA_PASSIVE,1,0,0,0,0),1);
 check(&s,R(WOA_PLATFORM_READY_EVENT,WOA_PASSIVE,1,0,0,0,0),0);
 check(&s,R(WOA_PLATFORM_READY_EVENT,WOA_PASSIVE,1,1,0,0,0),1);
 check(&s,R(WOA_INITIALIZE_EVENT,WOA_PASSIVE,1,1,0,0,0),0);
 check(&s,R(WOA_INITIALIZE_EVENT,WOA_INTERRUPT,1,1,1,0,0),0);
 check(&s,R(WOA_INITIALIZE_EVENT,WOA_PASSIVE,1,1,1,0,0),1);
 check(&s,R(WOA_IO_OBSERVED,WOA_OTHER,1,1,1,0,0),1);
 check(&s,R(WOA_IO_OBSERVED,WOA_OTHER,0,1,1,0,0),0);
 check(&s,R(WOA_STOP_EVENT,WOA_INTERRUPT,1,0,0,1,1),0);
 check(&s,R(WOA_QUIESCE_EVENT,WOA_PASSIVE,1,0,0,0,0),0);
 check(&s,R(WOA_QUIESCE_EVENT,WOA_PASSIVE,1,0,0,1,0),1);
 check(&s,R(WOA_IO_OBSERVED,WOA_OTHER,1,1,1,0,0),0);
 check(&s,R(WOA_STOP_EVENT,WOA_PASSIVE,1,0,0,1,1),0);
 check(&s,R(WOA_STOP_EVENT,WOA_INTERRUPT,1,0,0,1,0),0);
 check(&s,R(WOA_STOP_EVENT,WOA_INTERRUPT,1,0,0,1,1),1);
 check(&s,R(WOA_RESTART_EVENT,WOA_INTERRUPT,1,0,0,0,1),0);
 check(&s,R(WOA_RESTART_EVENT,WOA_PASSIVE,2,0,0,0,1),0);
 check(&s,R(WOA_RESTART_EVENT,WOA_INTERRUPT,2,0,0,0,1),1);
 check(&s,R(WOA_IO_OBSERVED,WOA_OTHER,2,1,1,0,0),0);
 check(&s,R(WOA_PLATFORM_READY_EVENT,WOA_PASSIVE,1,1,0,0,0),0);
 check(&s,R(WOA_PLATFORM_READY_EVENT,WOA_PASSIVE,2,1,0,0,0),1);
 check(&s,R(WOA_INITIALIZE_EVENT,WOA_PASSIVE,2,1,1,0,0),1);
 check(&s,R(WOA_SURPRISE_REMOVE_EVENT,WOA_OTHER,2,0,0,0,0),0);
 check(&s,R(WOA_SURPRISE_REMOVE_EVENT,WOA_OTHER,2,0,0,0,1),1);
 check(&s,R(WOA_IO_OBSERVED,WOA_OTHER,2,1,1,0,0),0);
 printf("%u synthetic lifecycle observations PASS (no hardware)\n",count);return 0;
}