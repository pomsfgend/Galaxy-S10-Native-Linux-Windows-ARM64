#include "plan.h"
#include <stddef.h>
typedef uint32_t DWORD;
typedef void* HANDLE;
typedef uint16_t WCHAR;
#define API __declspec(dllimport)
API WCHAR *GetCommandLineW(void);
API WCHAR **CommandLineToArgvW(const WCHAR*,int*);
API void *LocalFree(void*);
API HANDLE GetStdHandle(DWORD);
API int WriteFile(HANDLE,const void*,DWORD,DWORD*,void*);
API __declspec(noreturn) void ExitProcess(DWORD);
API DWORD PowerGetActiveScheme(void*,plan_id**);
API DWORD PowerEnumerate(void*,const plan_id*,const plan_id*,DWORD,DWORD,uint8_t*,DWORD*);
API DWORD PowerSettingAccessCheck(DWORD,const plan_id*);
API DWORD PowerSetActiveScheme(void*,const plan_id*);
static const char* names[]={"eco","balanced","performance"};
static void put(const char*s){DWORD n=0,w=0;while(s[n])n++;(void)WriteFile(GetStdHandle((DWORD)-11),s,n,&w,0);}
static bool eq(const WCHAR*w,const char*s){while(*s&&*w==(uint8_t)*s){++w;++s;}return !*s&&!*w;}
static bool get(void*c,plan_id*out){(void)c;plan_id *p=0;DWORD r=PowerGetActiveScheme(0,&p);if(r||!p)return false;*out=*p;LocalFree(p);return true;}
static bool available(void*c,const plan_id *wanted){
 (void)c;for(DWORD i=0;i<256;i++){plan_id p;DWORD n=sizeof p;if(PowerEnumerate(0,0,0,16,i,(uint8_t*)&p,&n)||n!=sizeof p)return false;if(plan_equal(wanted,&p))return true;}return false;
}
static bool allowed(void*c,const plan_id*p){(void)c;return PowerSettingAccessCheck(19,0)==0&&PowerSettingAccessCheck(16,p)==0;}
static bool set(void*c,const plan_id*p){(void)c;return PowerSetActiveScheme(0,p)==0;}
static void status(void){plan_id active;bool ok=get(0,&active);for(unsigned i=0;i<PLAN_COUNT;i++){
 put(names[i]);put(available(0,&stock_plans[i])?": available":": unavailable");if(ok&&plan_equal(&stock_plans[i],&active))put(" [active]");put("\r\n");}
 if(!ok)put("Active plan unavailable.\r\n");else {
 bool known=false;for(unsigned i=0;i<PLAN_COUNT;i++)if(plan_equal(&stock_plans[i],&active))known=true;if(!known)put("Custom plan active.\r\n");}
 put("OS policy only; Exynos CPU/GPU OPP and overclock are not controlled.\r\n");
}
void mainCRTStartup(void){
 int n=0;WCHAR **a=CommandLineToArgvW(GetCommandLineW(),&n);
 if(!a)ExitProcess(2);
 if(n==1||(n==2&&eq(a[1],"status"))){status();LocalFree(a);ExitProcess(0);}
 plan_mode mode=PLAN_COUNT;
 if(n==3&&eq(a[1],"apply"))for(unsigned i=0;i<PLAN_COUNT;i++)if(eq(a[2],names[i]))mode=(plan_mode)i;
 LocalFree(a);
 if(mode==PLAN_COUNT){put("Usage: PowerPlanCtl status | apply eco|balanced|performance. Ultra/overclock unavailable.\r\n");ExitProcess(2);}
 plan_io io={0,get,available,allowed,set};plan_result r=plan_select(&io,mode);
 const char*msg[]={"OS power plan selected and confirmed.","Plan unavailable; unchanged.","Blocked by OS policy; unchanged.","Active plan unreadable; unchanged.","Requested plan not retained; previous plan confirmed.","Rollback failed; inspect Windows power settings."};
 put(msg[r]);put("\r\n");status();ExitProcess(r==PLAN_OK?0:3+r);
}
