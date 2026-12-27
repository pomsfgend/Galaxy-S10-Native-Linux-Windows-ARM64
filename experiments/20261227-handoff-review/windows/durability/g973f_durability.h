/* SPDX-License-Identifier: BSD-2-Clause */
#ifndef G973F_DURABILITY_H
#define G973F_DURABILITY_H
#include <ntddk.h>
#include <storport.h>
#include <stdint.h>
struct g973f_flush_request { PSCSI_REQUEST_BLOCK original; uint64_t epoch; UCHAR path,target,lun,command[10]; };
/* Called by the serialized owner of the actual request. Does not submit I/O,
 * call StorPortNotification, or claim hardware ownership. The original SRB
 * stays valid until the existing transport completes it exactly once. */
BOOLEAN G973fPrepareDurabilityRequest(PSCSI_REQUEST_BLOCK srb,UCHAR path,UCHAR target,UCHAR lun,uint64_t epoch,struct g973f_flush_request *state);
BOOLEAN G973fCompleteDurabilityRequest(struct g973f_flush_request *state,uint64_t epoch,BOOLEAN transport_ok,UCHAR scsi_status,PSCSI_REQUEST_BLOCK *original,UCHAR *status);
#endif
