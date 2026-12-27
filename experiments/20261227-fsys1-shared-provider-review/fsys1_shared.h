/* SPDX-License-Identifier: GPL-2.0-only */
#ifndef G973F_FSYS1_PROVIDER_H
#define G973F_FSYS1_PROVIDER_H
#include "fsys1_lease.h"
/* Distinct exact Linux intermediate clocks. These are service names, not
 * register addresses or guessed hardware selectors. Backend resolves the
 * actual selected parent, all upstream dependencies, and critical clocks. */
enum { FSYS1_BUS_DIV=0,FSYS1_EMBEDDED_MUX=1 };
typedef NTSTATUS (*FSYS1_PARENT_OP)(PVOID,ULONG);
typedef NTSTATUS (*FSYS1_LEAF_OP)(PVOID,ULONG,BOOLEAN);
typedef struct { PVOID Context; FSYS1_PARENT_OP HoldParent,DropParent; FSYS1_LEAF_OP HoldGate; } FSYS1_BACKEND;
typedef struct { FSYS1_BACKEND Backend; FSYS1_PROVIDER Consumer; ULONG LeafRefs[3],ParentUsers[2],ParentHeld; BOOLEAN Initialized; } FSYS1_SHARED;
/* Single serialized platform owner, at PASSIVE_LEVEL. Caller pins genuine
 * backend lifetime. Backend holds/releases independently acquired references,
 * and preserves previous state on any status other than STATUS_SUCCESS. */
NTSTATUS Fsys1SharedInit(FSYS1_SHARED *,const FSYS1_BACKEND *);
NTSTATUS Fsys1SharedDrain(FSYS1_SHARED *);
NTSTATUS Fsys1SharedStop(FSYS1_SHARED *);
#endif
