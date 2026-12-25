/* SPDX-License-Identifier: BSD-2-Clause-Patent */
#include "AcpiPublisherCore.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
typedef struct {int exists,fail_enum,fail_inst,fail_rollback,queries,calls,undos; AWord undo_keys[5]; AU32 seen[5];} Fake;
static AWord E(void *c,AU32 sig,int *p){Fake*f=c;(void)sig;f->queries++;*p=(f->exists==f->queries);return f->fail_enum==f->queries?9:0;}
static AWord I(void*c,const AByte*p,ASize n,AWord*k){Fake*f=c;(void)n;int index=f->calls++;f->seen[index]=(AU32)p[0]|((AU32)p[1]<<8)|((AU32)p[2]<<16)|((AU32)p[3]<<24);if(f->fail_inst==f->calls)return 11;*k=(AWord)f->calls;return 0;}
static AWord U(void*c,AWord k){Fake*f=c;f->undo_keys[f->undos++]=k;return f->fail_rollback==(int)k?13:0;}
static void Make(AByte*p,ASize n,const char*s){ASize i;AByte sum=0;memset(p,0,n);memcpy(p,s,4);p[4]=(AByte)n;p[5]=(AByte)(n>>8);p[8]=6;for(i=0;i<n;++i)sum=(AByte)(sum+p[i]);p[9]=(AByte)(0-sum);}
static void fix(AByte *p,ASize n){ASize i;AByte s=0;p[9]=0;for(i=0;i<n;++i)s=(AByte)(s+p[i]);p[9]=(AByte)(0-s);}
int main(void){
 AByte b[5][276];ATable t[5];const char*s[]={"PPTT","FACP","GTDT","APIC","DSDT"};Fake f;AOps ops={&f,E,I,U};AResult r;int i,n=0;
 for(i=0;i<5;++i){t[i].Bytes=b[i];t[i].Size=i==1?276:36;Make(b[i],t[i].Size,s[i]);}
 #define RUN(expect) do {r=AcpiPublishFive(t,5,&ops);assert(r.Code==(expect));++n;}while(0)
 memset(&f,0,sizeof f);RUN(AOk);assert(f.calls==5&&f.undos==0&&r.Remaining==5);
 assert(f.seen[0]==ACPI_SIG('D','S','D','T')&&f.seen[1]==ACPI_SIG('F','A','C','P'));
 memset(&f,0,sizeof f);b[0][9]++;RUN(ABadTable);assert(f.calls==0&&f.queries==0);b[0][9]--;
 memset(&f,0,sizeof f);t[0].Size--;RUN(ABadTable);assert(f.calls==0);t[0].Size++;
 memset(&f,0,sizeof f);Make(b[0],36,"SSDT");RUN(AUnexpectedTable);assert(f.calls==0);Make(b[0],36,"PPTT");
 memset(&f,0,sizeof f);Make(b[0],36,"DSDT");RUN(ADuplicate);assert(f.calls==0);Make(b[0],36,"PPTT");
 memset(&f,0,sizeof f);b[1][140]=1;fix(b[1],276);RUN(ABadTable);assert(!f.calls);b[1][140]=0;fix(b[1],276);
 memset(&f,0,sizeof f);f.exists=4;RUN(AExisting);assert(f.calls==0);
 memset(&f,0,sizeof f);f.fail_enum=5;RUN(AEnumerationFailed);assert(r.PrimaryStatus==9&&f.calls==0);
 for(i=1;i<=5;++i){memset(&f,0,sizeof f);f.fail_inst=i;RUN(AInstallFailed);assert(r.PrimaryStatus==11&&r.Remaining==0&&f.undos==i-1);for(int j=0;j<f.undos;++j)assert(f.undo_keys[j]==(AWord)(i-1-j));}
 memset(&f,0,sizeof f);f.fail_inst=5;f.fail_rollback=2;RUN(ARollbackFailed);assert(r.PrimaryStatus==11&&r.RollbackStatus==13&&r.Remaining==1&&f.undos==4);
 r=AcpiPublishFive(t,4,&ops);assert(r.Code==ABadArgument);++n;
 printf("%d synthetic tests passed (no real ACPI protocol/hardware)\n",n);
}
