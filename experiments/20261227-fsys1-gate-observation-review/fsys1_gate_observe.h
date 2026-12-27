/* SPDX-License-Identifier: GPL-2.0-only */
#ifndef G973F_GATE_OBSERVE_H
#define G973F_GATE_OBSERVE_H
#ifdef _KERNEL_MODE
#include <ntddk.h>
#else
#include <stdint.h>
#include <stddef.h>
typedef uint32_t ULONG; typedef int32_t NTSTATUS; typedef void *PVOID;
#define STATUS_SUCCESS ((NTSTATUS)0)
#define STATUS_INVALID_PARAMETER ((NTSTATUS)0xc000000d)
#define STATUS_INVALID_DEVICE_STATE ((NTSTATUS)0xc0000184)
#endif
/* Modes MUST come from the genuine platform owner. The 64K descriptor size
 * is a Linux driver capability test, NOT proof of the current Windows mode. */
enum { FSYS1_UNKNOWN=0, FSYS1_MANUAL=1, FSYS1_AUTO=2 };
typedef struct { ULONG observedMask; ULONG activeMask; } FSYS1_GATE_OBSERVATION;
typedef NTSTATUS (*FSYS1_READ_WORD)(PVOID,ULONG,ULONG*);
NTSTATUS Fsys1ObserveGateWords(ULONG,ULONG,FSYS1_READ_WORD,PVOID,FSYS1_GATE_OBSERVATION*);
#ifdef _KERNEL_MODE
/* Internal review hook only. Genuine PnP hardware owner passes its own paired
 * raw/translated resource and current mapping, D0/lifetime/rail proven by owner.
 * Not a resource allocator, no arbitrary register interface, no public IOCTL. */
NTSTATUS Fsys1ObserveOwnedMappedGates(const CM_PARTIAL_RESOURCE_DESCRIPTOR*,const CM_PARTIAL_RESOURCE_DESCRIPTOR*,const volatile ULONG*,ULONG,FSYS1_GATE_OBSERVATION*);
#endif
#endif
