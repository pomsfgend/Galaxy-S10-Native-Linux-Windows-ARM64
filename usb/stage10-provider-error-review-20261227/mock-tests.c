
static void step(void){max77705_muic_work(&m.work);}
static void reset(void){memset(&m,0,sizeof m);memset(state,0,sizeof state);m.dev=&node;fails=attached=dfp=route_calls=route_error=sets=queues=withdraw_error=direct_calls=0;}
static void good(int host){attached=1;dfp=host?128:0;step();}
static unsigned num;
static void check(const char *msg,bool ok){printf("%s\"%s\":%s",num++?",":"",msg,ok?"true":"false");}
int main(void){
 printf("{");
 for(int h=0;h<2;h++)for(int f=1;f<=4;f++){
  char name[45];reset();good(h);int old=route_calls;fails=f;step();snprintf(name,sizeof(name),"withdraw_%s_read%d",h?"host":"gadget",f);check(name,!state[1]&&!state[2]&&old==route_calls&&!direct_calls&&queues==2);
 }
 reset();good(1);check("initial_already_attached",state[2]&&!state[1]&&route_calls==1);
 attached=0;step();check("valid_detach",!state[1]&&!state[2]&&!m.routed);
 reset();good(0);check("valid_gadget",state[1]&&!state[2]);
 reset();good(1);fails=3;step();fails=0;route_error=-1;step();check("require_reroute",!state[1]&&!state[2]&&route_calls==2);
 reset();good(1);fails=4;step();fails=0;good(1);check("recovered_valid_host",state[2]&&!state[1]);
 reset();good(1);fails=4;withdraw_error=1;step();withdraw_error=0;step();check("retry_withdraw",!state[2]&&!state[1]);
 reset();fails=4;step();step();check("unknown_initial_no_route_no_events",!state[1]&&!state[2]&&!route_calls&&!sets&&!direct_calls&&queues==2);
 reset();good(1);m.role_sw=&m;m.current_role=USB_ROLE_HOST;fails=4;step();check("no_direct_role_command_on_unknown",!direct_calls&&m.current_role==USB_ROLE_HOST);
 reset();good(1);fails=4;step();int n=sets;step();check("no_repeat_clear_notifications",sets==n);
 reset();m.mailbox_failed=true;good(1);check("does_not_override_mailbox_failure",!state[1]&&!state[2]&&!route_calls);
 puts("}");return 0;
}
