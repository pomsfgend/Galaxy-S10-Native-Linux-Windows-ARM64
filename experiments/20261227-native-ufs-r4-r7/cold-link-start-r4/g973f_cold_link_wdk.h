/* SPDX-License-Identifier: BSD-2-Clause */
#ifndef G973F_COLD_LINK_WDK_H
#define G973F_COLD_LINK_WDK_H
#include <ntddk.h>
#include <storport.h>
#include "g973f_cold_link.h"
/* Actual platform owner supplies these callbacks and a genuine PnP mapping.
 * No claim of ownership is made by this binding itself. */
struct g973_cold_wdk_binding {PVOID adapter;PUCHAR assigned_hci;ULONG mapped_bytes;void *platform;int (*owns)(void *,uint64_t);int (*phase)(void *,uint64_t,enum g973_cold_phase);};
BOOLEAN G973fMakeColdHciOps(struct g973_cold_wdk_binding *binding,struct g973_cold_ops *out);
#endif
