/* SPDX-License-Identifier: BSD-2-Clause */
#ifndef G973F_NATIVE_START_H
#define G973F_NATIVE_START_H
#include "g973f_cold_hci_wdk.h"
#include "g973f_cold_link_wdk.h"
#include "g973f_queue_base_wdk.h"
enum g973_native_state {G973_NATIVE_NEW,G973_NATIVE_PREPARED,G973_NATIVE_LINK_START,G973_NATIVE_LINK_READY,G973_NATIVE_BUFFERS_READY,G973_NATIVE_BASES_READY,G973_NATIVE_LISTS_RUNNING,G973_NATIVE_FAILED};
struct g973_native_platform {void *ctx;int (*owns)(void *,uint64_t);int (*phase)(void *,uint64_t,enum g973_cold_phase);int (*irq_ready)(void *,uint64_t);};
struct g973_native_start {enum g973_native_state state;struct g973f_dma_limits limits;struct g973f_hci_snapshot before;struct g973f_wdk_workspace workspace;struct g973_cold_link link;struct g973_cold_wdk_binding cold;struct g973_cold_ops cold_ops;struct g973_queue_wdk_binding queue;struct g973_queue_ops queue_ops;struct g973_queue_progress lists;};
/* Caller establishes actual ordinary Exynos owner/PnP mapping and controls
 * serialized callback/IRQL. Zero-initialized object; failure is terminal until
 * platform-specific retirement confirms no hardware references remain. */
NTSTATUS G973fNativePrepare(struct g973_native_start *s,PVOID adapter,PPORT_CONFIGURATION_INFORMATION config,PUCHAR hci,ULONG bytes,const struct g973_native_platform *platform,const struct g973f_dma_limits *limits);
int G973fNativeStartLink(struct g973_native_start *s,uint64_t monotonic_ms);
int G973fNativePollLink(struct g973_native_start *s,uint64_t monotonic_ms);
NTSTATUS G973fNativePrepareQueues(struct g973_native_start *s);
int G973fNativeBindLists(struct g973_native_start *s);
int G973fNativeStartLists(struct g973_native_start *s);
#endif
