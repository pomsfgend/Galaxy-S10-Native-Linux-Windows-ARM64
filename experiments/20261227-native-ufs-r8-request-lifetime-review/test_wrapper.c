/* SPDX-License-Identifier: BSD-2-Clause */
#include "storport.h"
#include "sg_review.h"
#include <assert.h>
#include <stdio.h>
NTSTATUS G973fReviewReadSg(PVOID,PSCSI_REQUEST_BLOCK,ULONG,ULONG,struct g973f_sg_summary *);
static unsigned calls; static PSTOR_SCATTER_GATHER_LIST next;
PSTOR_SCATTER_GATHER_LIST StorPortGetScatterGatherList(PVOID a,PSCSI_REQUEST_BLOCK s){assert(a&&s);++calls;return next;}
int main(void){
 struct srb_fixture s={sizeof(s),SRB_FUNCTION_EXECUTE_SCSI,10,SRB_FLAGS_DATA_IN,4096,{0}};
 int adapter=1; struct g973f_sg_summary o={9,9,9}; STOR_SCATTER_GATHER_LIST list={1,{{{4096},4096}}}; unsigned n=0;
 #define T(x) do{assert(x);++n;}while(0)
 T(G973fReviewReadSg(0,&s,65536,16,&o)==STATUS_INVALID_PARAMETER&&calls==0&&o.count==0);
 s.SrbFlags=SRB_FLAGS_DATA_OUT;T(G973fReviewReadSg(&adapter,&s,65536,16,&o)==STATUS_NOT_SUPPORTED&&calls==0);
 s.SrbFlags=SRB_FLAGS_DATA_IN|SRB_FLAGS_DATA_OUT;T(G973fReviewReadSg(&adapter,&s,65536,16,&o)==STATUS_NOT_SUPPORTED&&calls==0);
 s.SrbFlags=SRB_FLAGS_DATA_IN;s.DataTransferLength=0;T(G973fReviewReadSg(&adapter,&s,65536,16,&o)==STATUS_INVALID_BUFFER_SIZE&&calls==0);
 s.DataTransferLength=4096;T(G973fReviewReadSg(&adapter,&s,65536,16,&o)==STATUS_DEVICE_CONFIGURATION_ERROR&&calls==1);
 next=&list;T(G973fReviewReadSg(&adapter,&s,65536,16,&o)==STATUS_SUCCESS&&calls==2&&o.count==1&&o.total==4096);
 list.NumberOfElements=17;T(G973fReviewReadSg(&adapter,&s,65536,16,&o)==STATUS_DEVICE_CONFIGURATION_ERROR&&calls==3&&o.total==0);
 list.NumberOfElements=1;list.List[0].Length=4095;T(G973fReviewReadSg(&adapter,&s,65536,16,&o)==STATUS_DEVICE_CONFIGURATION_ERROR&&calls==4&&o.total==0);
 list.List[0].Length=4096;s.Function=1;T(G973fReviewReadSg(&adapter,&s,65536,16,&o)==STATUS_INVALID_PARAMETER&&calls==4);
 s.Function=0;s.CdbLength=17;T(G973fReviewReadSg(&adapter,&s,65536,16,&o)==STATUS_INVALID_PARAMETER&&calls==4);
 printf("%u host-only actual-wrapper assertions PASS\n",n);return 0;
}