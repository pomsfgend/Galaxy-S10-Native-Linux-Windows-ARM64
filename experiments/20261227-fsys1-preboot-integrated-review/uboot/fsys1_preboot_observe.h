/* SPDX-License-Identifier: GPL-2.0-only */
#ifndef G973F_FSYS1_PREBOOT_OBSERVE_H
#define G973F_FSYS1_PREBOOT_OBSERVE_H
/* No hardware-mode assertion. A standard manual gate implementation reports
 * its own configured bit; actual CMU runtime auto/manual mode is still unknown. */
struct g973f_fsys1_leaf {
    unsigned int binding_id;
    int lookup_status, gate_status, rate_status, refcount;
    unsigned long rate_hz;
};
struct g973f_fsys1_snapshot {
    unsigned int version, registered_mask, configured_mask, valid_gate_mask, valid_rate_mask;
    unsigned int manual_driver, runtime_mode_known;
    struct g973f_fsys1_leaf leaf[3];
};
struct udevice;
int g973f_fsys1_snapshot(struct udevice *owner,struct g973f_fsys1_snapshot *out);
#endif
