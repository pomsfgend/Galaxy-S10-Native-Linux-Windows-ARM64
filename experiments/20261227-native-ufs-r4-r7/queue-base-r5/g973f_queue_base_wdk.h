/* SPDX-License-Identifier: BSD-2-Clause */
#ifndef G973F_QUEUE_BASE_WDK_H
#define G973F_QUEUE_BASE_WDK_H
#include <ntddk.h>
#include <storport.h>
#include "g973f_workspace_wdk.h"
#include "g973f_queue_base.h"
struct g973_queue_wdk_binding {PVOID adapter;PUCHAR assigned_hci;ULONG mapped_bytes;void *platform;int (*owns)(void *,uint64_t);int (*irq_ready)(void *,uint64_t);struct g973f_wdk_workspace *workspace;const struct g973f_dma_limits *limits;const struct g973_cold_link *link;struct g973_queue_plan prepared;BOOLEAN prepared_valid;};
/* Passive, only with real owner and never-active fresh StorPort allocation.
 * Does not touch HCI. The actual driver must keep allocation valid. */
NTSTATUS G973fPrepareIdleQueueBuffers(struct g973_queue_wdk_binding *b);
BOOLEAN G973fMakeQueueOps(struct g973_queue_wdk_binding *b,struct g973_queue_ops *out);
#endif
