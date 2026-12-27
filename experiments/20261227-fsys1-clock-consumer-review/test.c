#include "fsys1_lease.h"
#include <assert.h>
#include <stdio.h>
typedef struct { unsigned refs[3], n; int failAcquire, failRelease; unsigned log[24]; } TEST;
static NTSTATUS get(PVOID c,ULONG id){TEST*t=c; unsigned i=id-48;assert(i<3);t->log[t->n++]=id; if((int)id==t->failAcquire)return -1; ++t->refs[i];return 0;}
static NTSTATUS put(PVOID c,ULONG id){TEST*t=c; unsigned i=id-48;assert(i<3);t->log[t->n++]=id+100;assert(t->refs[i]);if((int)id==t->failRelease)return -2;--t->refs[i];return 0;}
int main(void){
 TEST t={0}; FSYS1_PROVIDER p={&t,get,put}; FSYS1_LEASE a={0},b={0};
 assert(Fsys1AcquireUfsClocks(&a,&p)==0 && a.Held==7);
 assert(Fsys1AcquireUfsClocks(&a,&p)==STATUS_INVALID_DEVICE_STATE);
 assert(Fsys1AcquireUfsClocks(&b,&p)==0 && t.refs[0]==2 && t.refs[1]==2 && t.refs[2]==2);
 assert(Fsys1ReleaseUfsClocks(&a)==0 && !a.Provider && !a.Held && t.refs[0]==1 && t.refs[1]==1 && t.refs[2]==1);
 assert(t.log[6]==150 && t.log[7]==149 && t.log[8]==148);
 assert(Fsys1ReleaseUfsClocks(&b)==0 && !t.refs[0]&&!t.refs[1]&&!t.refs[2]);
 t=(TEST){0}; t.failAcquire=50; assert(Fsys1AcquireUfsClocks(&a,&p)==-1 && !a.Held&&!a.Provider);
 assert(t.n==5 && t.log[3]==149 && t.log[4]==148);
 t=(TEST){0}; t.failAcquire=50;t.failRelease=49; assert(Fsys1AcquireUfsClocks(&a,&p)==-1 && a.Held==3 && a.Provider==&p);
 assert(t.refs[0]==1 && t.refs[1]==1 && !t.refs[2]);t.failRelease=0;
 assert(Fsys1ReleaseUfsClocks(&a)==0 && !a.Provider&&!a.Held);
 assert(Fsys1ReleaseUfsClocks(&a)==0);
 t=(TEST){0}; assert(Fsys1AcquireUfsClocks(&a,&p)==0);t.failRelease=50;
 assert(Fsys1ReleaseUfsClocks(&a)==-2 && a.Held==7); t.failRelease=0;
 assert(Fsys1ReleaseUfsClocks(&a)==0 && !a.Held);
 puts("FSYS1 provider-reference transaction fixture PASS (host; no hardware)");
}
