// SPDX-License-Identifier: GPL-2.0-only
#include "s10-mode-review.h"
#include <assert.h>
#include <errno.h>
#include <stdio.h>
struct fixture {int fail;int seen;int restores;int restore_fail;};
static int step(void *ctx,enum s10_stage s,unsigned i) {
 struct fixture *f=ctx;
 assert(i<2);
 assert((int)s==f->seen++);
 return (int)s==f->fail ? -ETIMEDOUT:0;
}
static int restore(void *ctx,unsigned old) {
 struct fixture *f=ctx;
 assert(old<2);
 f->restores++;
 return f->restore_fail ? -EIO:0;
}
static unsigned be16(const uint8_t *p){return ((unsigned)p[0]<<8)|p[1];}
int main(void) {
 unsigned actual;
 struct s10_backend b={S10_MODESET_READY,step,restore};
 struct s10_packet_plan pp[5];
 for(unsigned i=0;i<2;i++){
  const struct s10_mode *m=&s10_modes[i];
  assert(s10_mode_plan(i,pp)==0);
  assert(pp[0].kind==COMPRESSION && pp[0].len==1 && pp[0].data[0]==1);
  assert(pp[1].kind==PPS_PACKET && pp[1].len==128);
  assert(be16(pp[1].data+6)==m->h && be16(pp[1].data+8)==m->w);
  assert(be16(pp[1].data+10)==m->sh && be16(pp[1].data+12)==m->sw);
  assert(be16(pp[2].data+3)+1==m->w && be16(pp[3].data+3)+1==m->h);
  assert(pp[4].data[1]==m->scaler);
  assert(m->w==2*m->sw && m->h%m->sh==0);
  assert(m->enc_sw==m->sw/3 && m->enc_sw%2==0);
  assert(2*m->enc_sw==(i?360:480));
  assert(m->underrun_lp_ref==(i?5278:2877));
  struct fixture f={.fail=-1};
  assert(s10_mode_transition(&b,&f,i,1-i,&actual)==0);
  assert(actual==1-i && f.seen==STAGE_COUNT && !f.restores);
  for(int fail=0;fail<STAGE_COUNT;fail++){
   f=(struct fixture){.fail=fail};
   assert(s10_mode_transition(&b,&f,i,1-i,&actual)==-ETIMEDOUT);
   assert(actual==i && f.seen==fail+1 && f.restores==1);
   f=(struct fixture){.fail=fail,.restore_fail=1};
   assert(s10_mode_transition(&b,&f,i,1-i,&actual)==-EIO);
   assert(actual==~0u && f.restores==1);
  }
  for(unsigned bit=1;bit<=32;bit<<=1){
   struct s10_backend bad=b; bad.ready&=~bit;
   f=(struct fixture){.fail=-1};
   assert(s10_mode_transition(&bad,&f,i,1-i,&actual)==-ENODEV);
   assert(actual==i && !f.seen && !f.restores);
  }
 }
 assert(s10_mode_plan(2,pp)==-EINVAL);
 assert(s10_mode_plan(0,NULL)==-EINVAL);
 assert(s10_mode_transition(NULL,NULL,0,0,&actual)==0 && actual==0);
 puts("43 scenarios: 2 packet geometries, 2 directional success, 24 fail/restore, 12 missing backend capabilities, 3 invalid/no-op; all PASS");
}

