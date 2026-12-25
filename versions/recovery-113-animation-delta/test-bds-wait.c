#include <Uefi.h>
#include <Library/UefiBootServicesTableLib.h>
#include <assert.h>
#include <stdio.h>
#define DEBUG(x) ((void)0)
#define DEBUG_INFO 0
#define EFI_TIMER_PERIOD_SECONDS(s) ((UINT64)(s)*10000000ULL)
#define PcdPlatformBootTimeOut 0
#define PcdGet16(x) 3
EFI_BOOT_SERVICES B={0};EFI_BOOT_SERVICES *gBS=&B;
static int TimerD,TimerV,Hot;static unsigned Created,Closed,Waits,Steps,ReadKeys,Calls,Stalls,Fallbacks,FailCreate,Early,FailWait;
static UINT16 Callback[32];
static VOID PlatformBootManagerWaitCallback(UINT16 t){assert(Calls<32);Callback[Calls++]=t;}
static VOID BdsReadKeys(VOID){ReadKeys++;}
static EFI_STATUS BdsWaitForSingleEvent(EFI_EVENT e,UINT64 t){assert(e==&Hot&&t==EFI_TIMER_PERIOD_SECONDS(1));Fallbacks++;return EFI_TIMEOUT;}
static EFI_STATUS EFIAPI Create(UINT32 t,EFI_TPL tpl,EFI_EVENT_NOTIFY f,VOID*c,EFI_EVENT *out){assert(t==EVT_TIMER&&tpl==0&&!f&&!c);if(FailCreate){FailCreate=0;return EFI_OUT_OF_RESOURCES;}*out=(Created++%2)==0?&TimerD:&TimerV;return EFI_SUCCESS;}
static EFI_STATUS EFIAPI Set(EFI_EVENT e,EFI_TIMER_DELAY type,UINT64 t){if(e==&TimerD)assert(type==TimerRelative&&t==EFI_TIMER_PERIOD_SECONDS(1));else assert(e==&TimerV&&type==TimerPeriodic&&t==3333333ULL);return EFI_SUCCESS;}
static EFI_STATUS EFIAPI Close(EFI_EVENT e){assert(e==&TimerD||e==&TimerV);Closed++;return EFI_SUCCESS;}
static EFI_STATUS EFIAPI Wait(UINTN count,EFI_EVENT *events,UINTN *index){Waits++;assert(count==2||count==3);unsigned d=count-2,v=count-1;assert(events[d]==&TimerD&&events[v]==&TimerV);if(count==3)assert(events[0]==&Hot);
 if(FailWait){FailWait=0;return EFI_DEVICE_ERROR;}if(Early&&count==3){*index=0;return EFI_SUCCESS;}
 // Third visual tick intentionally races deadline; callback must still be capped.
 if((Steps++%4)<3)*index=v;else *index=d;return EFI_SUCCESS;}
static EFI_STATUS EFIAPI Stall(UINTN u){assert(u==1000000);Stalls++;return EFI_SUCCESS;}
#include "BdsWaitVisualSecond-extracted.inc"
#include "BdsWait-extracted.inc"
static void clear(void){Created=Closed=Waits=Steps=ReadKeys=Calls=Stalls=Fallbacks=FailCreate=Early=FailWait=0;}
int main(void){
 B.CreateEvent=Create;B.SetTimer=Set;B.CloseEvent=Close;B.WaitForEvent=Wait;B.Stall=Stall;
 clear();BdsWait(&Hot);assert(Created==6&&Closed==6&&ReadKeys==3&&Calls==10);
 for(unsigned i=0;i<9;i++)assert(Callback[i]==3-i/3);assert(Callback[9]==0);
 clear();BdsWait(NULL);assert(Calls==10&&Closed==6&&Stalls==0);
 clear();Early=1;BdsWait(&Hot);assert(Calls==2&&Callback[0]==3&&Callback[1]==0&&Closed==2&&ReadKeys==1);
 clear();FailCreate=1;assert(BdsWaitVisualSecond(&Hot,3)==EFI_TIMEOUT&&Fallbacks==1&&Calls==2&&Callback[0]==0&&Callback[1]==3);
 clear();FailWait=1;assert(BdsWaitVisualSecond(&Hot,3)==EFI_DEVICE_ERROR&&Calls==2&&Callback[1]==0&&Closed==2);
 puts("PASS: actual BDS wait helper/full loop: nine callbacks in three existing deadlines, capped sub-ticks, hotkey priority, no-hotkey, fallback, error cleanup");return 0;
}
