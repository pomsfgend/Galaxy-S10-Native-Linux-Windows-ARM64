/* SPDX-License-Identifier: BSD-2-Clause */
#ifndef G973F_BUILD_REVIEW_H
#define G973F_BUILD_REVIEW_H
#include "sg_review.h"
enum g973f_build_disposition { G973F_NOT_HANDLED, G973F_PREPARED, G973F_COMPLETED_REJECT };
enum g973f_request_review_state { G973F_REVIEW_EMPTY, G973F_REVIEW_PREPARED, G973F_REVIEW_CONSUMED };
struct g973f_request_review { uint32_t state, requested; struct g973f_sg_summary summary; };
#endif