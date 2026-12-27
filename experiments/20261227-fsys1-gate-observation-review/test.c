#include "fsys1_gate_observe.h"
#include <assert.h>
#include <stdio.h>
typedef struct{ULONG expectedBase,word[3],calls,failAt;} MOCK;
static NTSTATUS rd(PVOID ctx,ULONG off,ULONG*out){MOCK*m=ctx;ULONG i=m->calls++;assert(i<3);assert(off==m->expectedBase+4*i);if(m->failAt==i+1)return -1;*out=m->word[i];return STATUS_SUCCESS;}
int main(void){
 MOCK m={0x2094,{1u<<21,0,1u<<21},0,0};FSYS1_GATE_OBSERVATION o={99,99};
 assert(Fsys1ObserveGateWords(FSYS1_MANUAL,0x10000,rd,&m,&o)==0&&o.observedMask==7&&o.activeMask==5&&m.calls==3);
 m=(MOCK){0x6094,{0x30,0x40,0x30},0,0};assert(Fsys1ObserveGateWords(FSYS1_AUTO,0x10000,rd,&m,&o)==0&&o.activeMask==2&&m.calls==3);
 m.calls=0;assert(Fsys1ObserveGateWords(FSYS1_UNKNOWN,0x10000,rd,&m,&o)==STATUS_INVALID_DEVICE_STATE&&!m.calls&&!o.observedMask);
 assert(Fsys1ObserveGateWords(FSYS1_AUTO,0x6000,rd,&m,&o)==STATUS_INVALID_PARAMETER&&!m.calls&&!o.observedMask);
 m.failAt=2;assert(Fsys1ObserveGateWords(FSYS1_AUTO,0x10000,rd,&m,&o)==-1&&m.calls==2&&!o.observedMask&&!o.activeMask);
 puts("FSYS1 exact manual/auto read-only observation host fixture PASS");
}
