/* SPDX-License-Identifier: BSD-2-Clause */
#ifndef G973F_COLD_LINK_H
#define G973F_COLD_LINK_H
#include <stdint.h>
enum g973_cold_phase { G973_PRE_HCE, G973_POST_HCE, G973_PRE_LINK, G973_POST_LINK };
enum g973_cold_state { G973_NEW, G973_PREPARE, G973_HCE_WAIT, G973_HCE_POST, G973_LINK_PRE, G973_READY_UIC, G973_CLEAR_STALE, G973_UIC_WAIT, G973_LINK_POST, G973_READY_LISTS, G973_LINK_READY, G973_LINK_FAILED };
struct g973_cold_ops {
 void *context;
 int (*owner_current)(void *,uint64_t); /* actual owner provider; not supplied here */
 int (*platform_phase)(void *,uint64_t,enum g973_cold_phase); /* 1 complete; 0 wait; -1 failure */
 int (*read)(void *,uint64_t,uint32_t,uint32_t *);
 int (*write)(void *,uint64_t,uint32_t,uint32_t);
};
struct g973_cold_link {enum g973_cold_state state;uint64_t epoch,last_ms,deadline_ms,earliest_ms;};
/* Caller owns the current epoch and serializes calls. Monotonic milliseconds.
 * Nonblocking progression only; failure is terminal for this object. */
int g973_cold_begin(struct g973_cold_link *,const struct g973_cold_ops *,uint64_t,uint64_t);
int g973_cold_step(struct g973_cold_link *,const struct g973_cold_ops *,uint64_t);
#endif
