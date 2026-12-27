/* SPDX-License-Identifier: BSD-2-Clause */
#ifndef G973F_SG_REVIEW_H
#define G973F_SG_REVIEW_H
#include <stdint.h>
#include <stdbool.h>
#define G973F_REVIEW_MAX_SEGMENTS 64u
struct g973f_sg_summary { uint32_t count,total,max_segment; };
struct g973f_sg_review { uint32_t expected,limit; struct g973f_sg_summary current; bool valid; };
bool g973f_sg_begin(struct g973f_sg_review *,uint32_t expected,uint32_t max_transfer,uint32_t segment_limit);
bool g973f_sg_add(struct g973f_sg_review *,uint64_t address,uint32_t length);
bool g973f_sg_end(struct g973f_sg_review *,struct g973f_sg_summary *);
#endif