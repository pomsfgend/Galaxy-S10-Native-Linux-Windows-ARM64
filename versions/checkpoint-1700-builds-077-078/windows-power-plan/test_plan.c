#include "plan.h"
#include <assert.h>
#include <stdio.h>
typedef struct{plan_id current;bool missing,denied,partial,rollback_failed;unsigned writes;} mock;
static bool get(void*x,plan_id*p){*p=((mock*)x)->current;return true;}
static bool available(void*x,const plan_id*p){mock*m=x;return !(m->missing&&plan_equal(p,&stock_plans[PLAN_PERFORMANCE]));}
static bool allowed(void*x,const plan_id*p){(void)p;return !((mock*)x)->denied;}
static bool set(void*x,const plan_id*p){mock*m=x;++m->writes;if(m->rollback_failed&&m->writes>1)return false;m->current=*p;return !m->partial;}
int main(void){
 mock m={.current=stock_plans[PLAN_BALANCED]};plan_io io={&m,get,available,allowed,set};
 assert(plan_select(&io,PLAN_BALANCED)==PLAN_OK&&m.writes==0);
 m.missing=true;assert(plan_select(&io,PLAN_PERFORMANCE)==PLAN_UNAVAILABLE&&m.writes==0);
 m.missing=false;m.denied=true;assert(plan_select(&io,PLAN_ECO)==PLAN_DENIED&&m.writes==0);
 m.denied=false;assert(plan_select(&io,PLAN_ECO)==PLAN_OK&&m.writes==1);
 m.partial=true;m.writes=0;assert(plan_select(&io,PLAN_PERFORMANCE)==PLAN_ROLLBACK_FAILED&&plan_equal(&m.current,&stock_plans[PLAN_ECO]));
 m.partial=false;assert(plan_select(&io,PLAN_PERFORMANCE)==PLAN_OK);
 puts("WINPLAN POLICY PASS");
}
