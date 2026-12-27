/* SPDX-License-Identifier: BSD-2-Clause */
#ifndef G973F_INQUIRY_H
#define G973F_INQUIRY_H
#include "g973f_nop.h"
enum g973_inquiry_state {G973_INQUIRY_NEW,G973_INQUIRY_PENDING,G973_INQUIRY_COMPLETE,G973_INQUIRY_FAILED};
struct g973_inquiry_result {uint8_t peripheral_type; char vendor[9],product[17],revision[5];};
struct g973_inquiry {enum g973_inquiry_state state;uint64_t epoch,deadline_ms,last_ms;struct g973_inquiry_result result;};
/* Standard SCSI INQUIRY only (36 bytes, no LBA or media I/O). Requires
 * completed NOP on this allocation and the same ordinary real owner. */
int G973fInquiryBegin(struct g973_inquiry *,struct g973_native_start *,const struct g973_nop_probe *,uint64_t,int (*)(void *,uint64_t));
int G973fInquiryPoll(struct g973_inquiry *,struct g973_native_start *,uint64_t);
#endif