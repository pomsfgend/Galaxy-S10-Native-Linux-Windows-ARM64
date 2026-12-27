/* SPDX-License-Identifier: BSD-2-Clause */
#ifndef G973F_COLD_HCI_H
#define G973F_COLD_HCI_H
#include <stdint.h>
struct g973f_hci_snapshot { uint32_t cap, version, is, ie, hcs, hce, utr_db, utr_run, utmr_db, utmr_run; };
/* Necessary condition only; cannot establish power/PHY/DMA ownership. */
int g973f_hci_cold_valid(const struct g973f_hci_snapshot *a,const struct g973f_hci_snapshot *b);
int g973f_hci_version_known(uint32_t expected);
int g973f_hci_cold_valid_expected(const struct g973f_hci_snapshot *,const struct g973f_hci_snapshot *,uint32_t expected);
#endif
