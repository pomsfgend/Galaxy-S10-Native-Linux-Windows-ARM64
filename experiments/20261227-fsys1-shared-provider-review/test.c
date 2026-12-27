#include "fsys1_shared.h"
#include <assert.h>
#include <stdio.h>
typedef struct { unsigned parent[2],gate[3],holds[2],drops[2],ons[3],offs[3]; int failParent,failDrop,failOn,failOff; } MOCK;
static NTSTATUS hold(PVOID c,ULONG p){MOCK*m=c;assert(p<2);if(m->failParent==(int)p+1)return -1;assert(!m->parent[p]);m->parent[p]++;m->holds[p]++;return 0;}
static NTSTATUS drop(PVOID c,ULONG p){MOCK*m=c;assert(p<2);if(m->failDrop==(int)p+1)return -2;assert(m->parent[p]==1);m->parent[p]--;m->drops[p]++;return 0;}
static NTSTATUS gate(PVOID c,ULONG id,BOOLEAN en){MOCK*m=c;unsigned i=id-48;assert(i<3);assert(m->parent[i==1]);if(en){if(m->failOn==(int)id)return -3;assert(!m->gate[i]);m->gate[i]++;m->ons[i]++;}else{if(m->failOff==(int)id)return -4;assert(m->gate[i]==1);m->gate[i]--;m->offs[i]++;}return 0;}
int main(void){
 MOCK m={0}; FSYS1_SHARED s={0}; FSYS1_BACKEND b={&m,hold,drop,gate}; FSYS1_LEASE a={0},z={0};
 assert(Fsys1SharedInit(&s,&b)==0);assert(Fsys1SharedInit(&s,&b)==STATUS_INVALID_DEVICE_STATE);
 assert(Fsys1AcquireUfsClocks(&a,&s.Consumer)==0);assert(s.ParentUsers[0]==2&&s.ParentUsers[1]==1&&m.holds[0]==1&&m.holds[1]==1);
 assert(Fsys1AcquireUfsClocks(&z,&s.Consumer)==0);assert(s.LeafRefs[0]==2&&s.LeafRefs[1]==2&&s.LeafRefs[2]==2&&m.ons[0]==1&&m.ons[1]==1&&m.ons[2]==1);
 assert(Fsys1SharedStop(&s)==STATUS_INVALID_DEVICE_STATE);
 assert(Fsys1ReleaseUfsClocks(&a)==0);assert(m.gate[0]&&m.gate[1]&&m.gate[2]);
 assert(Fsys1ReleaseUfsClocks(&z)==0);assert(!m.parent[0]&&!m.parent[1]&&m.drops[0]==1&&m.drops[1]==1);
 m.failParent=1;assert(Fsys1AcquireUfsClocks(&a,&s.Consumer)==-1&&!a.Held&&!s.ParentHeld);m.failParent=0;
 m.failOn=49;assert(Fsys1AcquireUfsClocks(&a,&s.Consumer)==-3&&!a.Held&&!s.ParentHeld);m.failOn=0;
 m.failOn=48;m.failDrop=1;assert(Fsys1AcquireUfsClocks(&a,&s.Consumer)==-3&&!a.Held&&s.ParentHeld==1);
 assert(Fsys1AcquireUfsClocks(&a,&s.Consumer)==STATUS_INVALID_DEVICE_STATE);
 assert(Fsys1SharedStop(&s)==-2);m.failDrop=0;m.failOn=0;assert(Fsys1SharedDrain(&s)==0&&!s.ParentHeld);
 assert(Fsys1AcquireUfsClocks(&a,&s.Consumer)==0);m.failOff=50;assert(Fsys1ReleaseUfsClocks(&a)==-4&&a.Held==7&&s.LeafRefs[2]==1);m.failOff=0;
 m.failDrop=1;assert(Fsys1ReleaseUfsClocks(&a)==0&&!a.Held&&s.ParentHeld==1);
 assert(Fsys1SharedStop(&s)==-2);m.failDrop=0;assert(Fsys1SharedStop(&s)==0&&!s.Initialized&&!s.ParentHeld&&!s.Consumer.Acquire);
 puts("FSYS1 shared provider host lifecycle PASS (simulated backend only)");
}
