#include "description_route.h"
#include <assert.h>
#include <stdio.h>
static char a,b,c;
struct fake {struct route_pair now; int fail_call; int fail_call2; int calls; int read_fail;};
static int read_pair(void *o,struct route_pair *p){struct fake *f=o;if(f->read_fail)return -1;*p=f->now;return 0;}
static int set_pair(void *o,enum route_kind k,void *p){struct fake*f=o;if(++f->calls==f->fail_call||f->calls==f->fail_call2)return -1;if(k==ROUTE_FDT)f->now.fdt=p;else f->now.acpi=p;assert(!f->now.fdt||!f->now.acpi);return 0;}
int main(void){
 const struct route_pair ready={&a,&b}, missing={&a,0};const struct route_ops ops={read_pair,set_pair};
 struct fake f={.now={&a,0}};
 assert(route_select(ROUTE_DEFAULT,missing,&ops,&f)==ROUTE_EXISTING_LINUX&&f.calls==0);
 assert(route_select(ROUTE_WINDOWS_CHOICE,missing,&ops,&f)==ROUTE_MISSING&&f.calls==0&&f.now.fdt==&a);
 assert(route_select(ROUTE_LINUX_CHOICE,ready,&ops,&f)==ROUTE_READY&&f.calls==0);
 assert(route_select(ROUTE_WINDOWS_CHOICE,ready,&ops,&f)==ROUTE_READY&&f.calls==2&&!f.now.fdt&&f.now.acpi==&b);
 assert(route_select(ROUTE_LINUX_CHOICE,ready,&ops,&f)==ROUTE_READY&&f.calls==4&&f.now.fdt==&a&&!f.now.acpi);
 f=(struct fake){.now={&c,0}};assert(route_select(ROUTE_WINDOWS_CHOICE,ready,&ops,&f)==ROUTE_CONFLICT&&f.calls==0);
 f=(struct fake){.now={&a,&b}};assert(route_select(ROUTE_WINDOWS_CHOICE,ready,&ops,&f)==ROUTE_CONFLICT&&f.calls==0);
 f=(struct fake){.now={&a,0},.fail_call=1};assert(route_select(ROUTE_WINDOWS_CHOICE,ready,&ops,&f)==ROUTE_OPERATION_FAILED&&f.now.fdt==&a);
 f=(struct fake){.now={&a,0},.fail_call=2};assert(route_select(ROUTE_WINDOWS_CHOICE,ready,&ops,&f)==ROUTE_OPERATION_FAILED&&f.calls==3&&f.now.fdt==&a&&!f.now.acpi);
 f=(struct fake){.now={0,0}};assert(route_select(ROUTE_WINDOWS_CHOICE,ready,&ops,&f)==ROUTE_READY&&f.calls==1&&f.now.acpi==&b);
 f=(struct fake){.read_fail=1};assert(route_select(ROUTE_WINDOWS_CHOICE,ready,&ops,&f)==ROUTE_OPERATION_FAILED&&f.calls==0);
 f=(struct fake){.now={&a,0},.fail_call=2,.fail_call2=3};assert(route_select(ROUTE_WINDOWS_CHOICE,ready,&ops,&f)==ROUTE_ROLLBACK_FAILED&&!f.now.fdt&&!f.now.acpi);
 puts("PASS 12 cases: default unchanged, missing ACPI, XOR switches, foreign refusal, failed install rollback");
}
