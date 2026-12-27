/* SPDX-License-Identifier: BSD-2-Clause */
#ifndef G973F_WORKSPACE_WDK_H
#define G973F_WORKSPACE_WDK_H
#include <ntddk.h>
#include <storport.h>
#include "g973f_workspace.h"
struct g973f_wdk_workspace { PVOID allocation; struct g973f_layout va, dma; uint64_t owner_epoch; };
/* HwStorFindAdapter only, after independently verified platform ownership and
 * device resources. Call once per adapter lifetime, with zero initialized state.
 * This function does not publish ownership, modify hardware, or start queues. */
NTSTATUS G973fPrepareOsOwnedWorkspace(PVOID adapter, PPORT_CONFIGURATION_INFORMATION config, const struct g973f_dma_limits *limits, struct g973f_wdk_workspace *state);
#endif
