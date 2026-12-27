/* SPDX-License-Identifier: BSD-2-Clause */
#ifndef G973F_NOP_H
#define G973F_NOP_H
#include "g973f_native_start.h"
enum g973_nop_state{G973_NOP_NEW,G973_NOP_PENDING,G973_NOP_COMPLETE,G973_NOP_FAILED};
struct g973_nop_probe{enum g973_nop_state state;uint64_t epoch,deadline_ms,last_ms;};
/* No media command or PRDT data transfer. The ordinary Exynos owner supplies
 * the same checked setup_xfer_req role for tag 0, after independently verified
 * platform ownership/coherency. A failure prohibits queue reuse until retirement. */
int G973fNopBegin(struct g973_nop_probe *probe,struct g973_native_start *s,uint64_t now,int (*platform_setup_tag0)(void *,uint64_t));
int G973fNopPoll(struct g973_nop_probe *probe,struct g973_native_start *s,uint64_t now);
#endif
