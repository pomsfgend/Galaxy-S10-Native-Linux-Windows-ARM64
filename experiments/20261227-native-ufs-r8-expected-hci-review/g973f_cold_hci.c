/* SPDX-License-Identifier: BSD-2-Clause */
#include "g973f_cold_hci.h"
/* Exact UFSHCI regular HCI masks from the locally built U-Boot ufshci.h. */
#define HCI_ERROR_MASK UINT32_C(0x00070884)
#define HCS_ERROR_MASK UINT32_C(0x30)
int g973f_hci_version_known(uint32_t v) {
    return v==0x10000 || v==0x10100 || v==0x200 || v==0x210 || v==0x300 || v==0x310 || v==0x400;
}
static int valid(const struct g973f_hci_snapshot *a) {
    return a && a->cap && a->cap!=UINT32_MAX && g973f_hci_version_known(a->version) && a->is!=UINT32_MAX && a->hcs!=UINT32_MAX && !(a->is&HCI_ERROR_MASK) && !(a->hcs&HCS_ERROR_MASK) && !a->ie && !a->hce && !a->utr_db && !a->utr_run && !a->utmr_db && !a->utmr_run;
}
int g973f_hci_cold_valid(const struct g973f_hci_snapshot *a,const struct g973f_hci_snapshot *b) {
    return valid(a)&&valid(b)&&a->cap==b->cap&&a->version==b->version&&a->is==b->is&&a->hcs==b->hcs;
}

int g973f_hci_cold_valid_expected(const struct g973f_hci_snapshot *a,const struct g973f_hci_snapshot *b,uint32_t expected) {
    return g973f_hci_version_known(expected) && g973f_hci_cold_valid(a,b) && a->version==expected && b->version==expected;
}
