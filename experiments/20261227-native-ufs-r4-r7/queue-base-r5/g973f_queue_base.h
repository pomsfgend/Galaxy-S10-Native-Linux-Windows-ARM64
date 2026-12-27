/* SPDX-License-Identifier: BSD-2-Clause */
#ifndef G973F_QUEUE_BASE_H
#define G973F_QUEUE_BASE_H
#include "g973f_workspace.h"
#include "g973f_cold_link.h"
struct g973_queue_plan {uint64_t epoch;uint32_t utr_low,utmr_low,ucd_low;};
enum g973_queue_state {G973_QUEUE_NEW,G973_QUEUE_BASES,G973_QUEUE_RUNNING,G973_QUEUE_FAILED};
struct g973_queue_progress {enum g973_queue_state state;struct g973_queue_plan plan;};
struct g973_queue_ops {void *context;int (*owns)(void *,uint64_t);int (*irq_ready)(void *,uint64_t);int (*read)(void *,uint64_t,uint32_t,uint32_t *);int (*write)(void *,uint64_t,uint32_t,uint32_t);};
int g973f_make_queue_plan(const struct g973f_dma_limits *,const struct g973f_layout *,const struct g973_cold_link *,struct g973_queue_plan *);
/* Requires the actual Windows-owned initialized queue allocation, not an
 * arbitrary physical address. Implementation only programs ordinary HCI lists;
 * no interrupt enable, command submission or device start is claimed. */
int g973f_bind_queue_bases(struct g973_queue_progress *,const struct g973_queue_ops *,const struct g973_queue_plan *);
int g973f_start_idle_lists(struct g973_queue_progress *,const struct g973_queue_ops *);
#endif
