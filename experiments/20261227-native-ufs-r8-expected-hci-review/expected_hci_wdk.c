/* SPDX-License-Identifier: BSD-2-Clause */
#include "g973f_cold_hci_wdk.h"
/* Consumes expected only from independent current platform/ownership evidence.
 * This function never derives ownership or expected version from a snapshot;
 * no new MMIO mapping/read/write, delegates the existing owner-bound observer. */
NTSTATUS G973fObserveColdHciExpected(PVOID adapter,PUCHAR base,ULONG bytes,uint64_t epoch,uint32_t expected,struct g973f_hci_snapshot *out){
    struct g973f_hci_snapshot current={0};
    NTSTATUS st;
    if(!out)return STATUS_INVALID_PARAMETER;
    *out=(struct g973f_hci_snapshot){0};
    if(!adapter||!base||!epoch||!g973f_hci_version_known(expected))return STATUS_INVALID_PARAMETER;
    st=G973fObserveColdHci(adapter,base,bytes,epoch,&current);
    if(!NT_SUCCESS(st))return st;
    if(!g973f_hci_cold_valid_expected(&current,&current,expected))return STATUS_DEVICE_CONFIGURATION_ERROR;
    *out=current;return STATUS_SUCCESS;
}