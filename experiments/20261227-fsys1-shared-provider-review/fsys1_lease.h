/* SPDX-License-Identifier: GPL-2.0-only */
#ifndef G973F_FSYS1_LEASE_H
#define G973F_FSYS1_LEASE_H
#ifdef _KERNEL_MODE
#include <ntddk.h>
#else
#include <stdint.h>
#include <stddef.h>
typedef unsigned char BOOLEAN;
#define TRUE 1
#define FALSE 0
typedef int32_t NTSTATUS; typedef uint32_t ULONG; typedef void *PVOID;
#define NT_SUCCESS(s) ((s)>=0)
#define STATUS_SUCCESS ((NTSTATUS)0)
#define STATUS_INVALID_PARAMETER ((NTSTATUS)0xc000000d)
#define STATUS_INVALID_DEVICE_STATE ((NTSTATUS)0xc0000184)
#endif
/* Exact cf43 DT binding IDs; no physical addresses, no direct register operations.
 * A real provider owns parent clocks, critical gates, shared refcounts and
 * synchronous acquire/release semantics. Only STATUS_SUCCESS changes refs;
 * other statuses (including pending) MUST leave the previous reference state unchanged.
 */
enum { FSYS1_CORE=48,FSYS1_UNIPRO=49,FSYS1_FMP=50 };
typedef NTSTATUS (*FSYS1_REF)(PVOID,ULONG);
typedef struct { PVOID Context; FSYS1_REF Acquire,Release; } FSYS1_PROVIDER;
typedef struct { const FSYS1_PROVIDER *Provider; ULONG Held; } FSYS1_LEASE;
/* Caller serializes per-lease operations at PASSIVE_LEVEL and pins the real
 * provider lifetime (standard device/queried-interface reference ownership).
 * Zero initializes lease. No hardware ready, power rail or DMA guarantee. */
NTSTATUS Fsys1AcquireUfsClocks(FSYS1_LEASE *,const FSYS1_PROVIDER *);
NTSTATUS Fsys1ReleaseUfsClocks(FSYS1_LEASE *);
#endif
