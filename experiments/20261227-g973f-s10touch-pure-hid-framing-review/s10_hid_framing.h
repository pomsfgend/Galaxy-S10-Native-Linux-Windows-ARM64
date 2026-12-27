/* SPDX-License-Identifier: GPL-2.0-only
 * Selected SM-G973F/y771 report/framing adaptation from
 * wu4nk/exynos-woa 55d548042a3078640c380923e1a9d7067f753f4e, drivers/S10Touch/{S10Touch.h,Hid.c,Driver.c}.
 * Not a KMDF driver; pure memory transformation. No hardware or capture.
 */
#ifndef S10_HID_FRAMING_H
#define S10_HID_FRAMING_H
#include <stddef.h>
#include <stdint.h>
enum { S10_CONTACTS=10, S10_REPORT_SIZE=64, S10_EVENT_SIZE=8, S10_EVENT_MAX=31,
       S10_BATCH_MAX_FRAMES=2*S10_EVENT_MAX+1, S10_REPORT_ID=0x54 };
enum s10_flags {
    S10_OK=0, S10_PARTIAL=1, S10_REINIT_REQUIRED=2, S10_QUEUE_FULL=4,
    S10_BAD_EVENT=8, S10_OVERFLOW=16, S10_INVALID_ARGUMENT=32
};
struct s10_contact { uint16_t x,y; uint8_t down,lifted; };
struct s10_state { struct s10_contact contacts[S10_CONTACTS]; };
struct s10_frame { uint8_t report[S10_REPORT_SIZE]; uint8_t move_only; };
extern const uint8_t s10_report_descriptor[654];
extern const size_t s10_report_descriptor_size;
/*
 * Input is a finite prevalidated stack snapshot, never a hardware reader.
 * Caller owns state/FIFO and supplies one 100-us scan time. No dynamic memory.
 * Require capacity >=2*count+1 before any state mutation; no frame silently dropped.
 * A partial snapshot may contain fewer events than the controller's first declared
 * count. More events than declared is rejected. No recovery command is executed:
 * flags communicate required review/recovery to an eventually bound provider.
 */
unsigned s10_decode_batch(struct s10_state *, const uint8_t *, size_t bytes,
                          uint16_t scan_time, struct s10_frame *, size_t capacity,
                          size_t *written);
/* Explicit release on actual lifecycle/error policy; no synthetic device access. */
size_t s10_release_all(struct s10_state *,uint16_t scan_time,struct s10_frame *,size_t capacity);
/* Explicit repeat only when contacts down; timing/policy outside this core. */
size_t s10_repeat(struct s10_state *,uint16_t scan_time,struct s10_frame *,size_t capacity);
#endif
