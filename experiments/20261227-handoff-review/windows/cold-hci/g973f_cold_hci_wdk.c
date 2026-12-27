/* SPDX-License-Identifier: BSD-2-Clause */
#include "g973f_cold_hci_wdk.h"
static void snapshot(PVOID adapter,PUCHAR base,struct g973f_hci_snapshot *s) {
    #define R(off) StorPortReadRegisterUlong(adapter,(PULONG)(base+(off)))
    s->cap=R(0x00);s->version=R(0x08);s->is=R(0x20);s->ie=R(0x24);
    s->hcs=R(0x30);s->hce=R(0x34);s->utr_db=R(0x58);s->utr_run=R(0x60);
    s->utmr_db=R(0x78);s->utmr_run=R(0x80);
    #undef R
}
NTSTATUS G973fObserveColdHci(PVOID adapter,PUCHAR base,ULONG bytes,uint64_t epoch,struct g973f_hci_snapshot *out) {
    if (!adapter || !base || !out || !epoch || bytes!=0x200 || ((ULONG_PTR)base&3)) return STATUS_INVALID_PARAMETER;
    struct g973f_hci_snapshot a={0},b={0};
    snapshot(adapter,base,&a);snapshot(adapter,base,&b);
    if(!g973f_hci_cold_valid(&a,&b)) return STATUS_DEVICE_CONFIGURATION_ERROR;
    *out=b;return STATUS_SUCCESS;
}
