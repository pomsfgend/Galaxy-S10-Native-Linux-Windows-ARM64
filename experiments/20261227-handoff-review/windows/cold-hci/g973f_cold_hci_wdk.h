/* SPDX-License-Identifier: BSD-2-Clause */
#ifndef G973F_COLD_HCI_WDK_H
#define G973F_COLD_HCI_WDK_H
#include <ntddk.h>
#include <storport.h>
#include "g973f_cold_hci.h"
/* Caller must own the verified current platform and exact PnP-mapped HCI.
 * This read-only observation is not permission to start hardware. */
NTSTATUS G973fObserveColdHci(PVOID adapter,PUCHAR mapped_hci,ULONG mapped_bytes,uint64_t owner_epoch,struct g973f_hci_snapshot *out);
#endif
