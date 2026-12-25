/* SPDX-License-Identifier: BSD-2-Clause-Patent */
#ifndef GIC_V2_BOOT_CPU_TARGET_H
#define GIC_V2_BOOT_CPU_TARGET_H
#ifdef GIC_TARGET_HOST
#include <stdint.h>
typedef uint32_t GIC_U32;
typedef uint64_t GIC_U64;
#else
#include <Uefi.h>
typedef UINT32 GIC_U32;
typedef UINT64 GIC_U64;
#endif
/* Use only the already captured banked ITARGETSR0 value. All nonzero byte
 * lanes must agree on one target; zero/allones/multi-target fails normally. */
static inline int GicV2TargetIndex(GIC_U32 Word,GIC_U32 *Index) {
 GIC_U32 target=0;
 if(!Index)return 0;
 *Index=0;
 for(unsigned i=0;i<4;i++){
   GIC_U32 lane=(Word>>(8*i))&0xffU;
   if(!lane)continue;
   if((lane&(lane-1))||(target&&target!=lane))return 0;
   target=lane;
 }
 if(!target)return 0;
 for(unsigned i=0;i<8;i++)if(target==(1U<<i)){*Index=i;return 1;}
 return 0;
}
static inline GIC_U64 GicV2MpidrAffinity(GIC_U64 Value) {
 return Value & 0x000000ff00ffffffULL;
}
#endif
