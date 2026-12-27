// SPDX-License-Identifier: GPL-2.0-only
#include "s10-mode-review.h"
#include <errno.h>
#include <string.h>
int s10_mode_plan(unsigned i, struct s10_packet_plan out[5])
{
 const struct s10_mode *m;
 if (i>=2 || !out) return -EINVAL;
 m=&s10_modes[i];
 memset(out,0,sizeof(*out)*5);
 out[0].kind=COMPRESSION; out[0].len=1; out[0].data[0]=1;
 out[1].kind=PPS_PACKET; out[1].len=128; memcpy(out[1].data,m->pps,128);
 out[2].kind=DCS_COLUMN; out[2].len=5;
 out[2].data[0]=0x2a; out[2].data[3]=(m->w-1)>>8; out[2].data[4]=(m->w-1)&255;
 out[3].kind=DCS_PAGE; out[3].len=5;
 out[3].data[0]=0x2b; out[3].data[3]=(m->h-1)>>8; out[3].data[4]=(m->h-1)&255;
 out[4].kind=DCS_SCALER; out[4].len=6;
 out[4].data[0]=0xba; out[4].data[1]=m->scaler; out[4].data[2]=0x26;
 out[4].data[3]=0x08; out[4].data[4]=0x08; out[4].data[5]=0xf3;
 return 0;
}
int s10_mode_transition(const struct s10_backend *b,void *ctx,unsigned old,unsigned next,unsigned *actual)
{
 int ret;
 if (!actual || old>=2 || next>=2) return -EINVAL;
 *actual=old;
 if (old==next) return 0;
 if (!b || b->ready!=S10_MODESET_READY || !b->step || !b->restore) return -ENODEV;
 for (unsigned n=0;n<STAGE_COUNT;n++) {
  ret=b->step(ctx,(enum s10_stage)n,next);
  if (ret) {
   /* A quiesce failure may still have disturbed the old path. Restore/verify explicitly. */
   if (b->restore(ctx,old)) { *actual=~0u; return -EIO; }
   return ret;
  }
 }
 *actual=next;
 return 0;
}

