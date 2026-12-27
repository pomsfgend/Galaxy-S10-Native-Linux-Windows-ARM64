/* SPDX-License-Identifier: BSD-2-Clause */
#include "sg_review.h"
bool g973f_sg_begin(struct g973f_sg_review *s,uint32_t expected,uint32_t max_transfer,uint32_t segment_limit){
 if(!s)return false;
 *s=(struct g973f_sg_review){0};
 if(!expected||!max_transfer||expected>max_transfer||!segment_limit||segment_limit>G973F_REVIEW_MAX_SEGMENTS)return false;
 s->expected=expected;s->limit=segment_limit;s->valid=true;return true;
}
bool g973f_sg_add(struct g973f_sg_review *s,uint64_t address,uint32_t length){
 if(!s||!s->valid)return false;
 if(!length||s->current.count>=s->limit||address>UINT64_MAX-(uint64_t)(length-1u)||s->current.total>s->expected||length>s->expected-s->current.total){s->valid=false;return false;}
 ++s->current.count;s->current.total+=length;if(length>s->current.max_segment)s->current.max_segment=length;return true;
}
bool g973f_sg_end(struct g973f_sg_review *s,struct g973f_sg_summary *out){
 if(!out)return false;
 *out=(struct g973f_sg_summary){0};
 if(!s||!s->valid)return false;
 s->valid=false;
 if(!s->current.count||s->current.total!=s->expected)return false;
 *out=s->current;return true;
}