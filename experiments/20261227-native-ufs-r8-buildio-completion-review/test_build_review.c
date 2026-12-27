/* SPDX-License-Identifier: BSD-2-Clause; host-only wrapper fixture. */
#include "storport.h"
#include "build_review.h"
#include <assert.h>
#include <stdarg.h>
#include <stdio.h>
enum g973f_build_disposition G973fPrepareReadBuildReview(PVOID,PSCSI_REQUEST_BLOCK,ULONG,ULONG,ULONG);
BOOLEAN G973fConsumeReadBuildReview(PSCSI_REQUEST_BLOCK,ULONG,struct g973f_sg_summary *);
static unsigned completions,sgcalls; static PSTOR_SCATTER_GATHER_LIST next;
PSTOR_SCATTER_GATHER_LIST StorPortGetScatterGatherList(PVOID a,PSCSI_REQUEST_BLOCK s){assert(a&&s);++sgcalls;return next;}
void StorPortNotification(enum NotificationType n,PVOID a,...){va_list v;va_start(v,a);PSCSI_REQUEST_BLOCK s=va_arg(v,PSCSI_REQUEST_BLOCK);va_end(v);assert(n==RequestComplete&&a&&s&&s->SrbStatus==SRB_STATUS_INVALID_REQUEST&&s->DataTransferLength==0&&s->ScsiStatus==0);++completions;}
int main(void){
 struct g973f_request_review r={0}; struct g973f_sg_summary o={0}; int adapter=1;
 struct srb_fixture s={.Length=sizeof(s),.Function=SRB_FUNCTION_EXECUTE_SCSI,.CdbLength=10,.SrbFlags=SRB_FLAGS_DATA_IN,.DataTransferLength=4096,.SrbExtension=&r};
 STOR_SCATTER_GATHER_LIST list={1,{{{4096},4096}}}; unsigned n=0;
 #define T(x) do{assert(x);++n;}while(0)
 next=&list;T(G973fPrepareReadBuildReview(&adapter,&s,sizeof(r),65536,16)==G973F_PREPARED&&completions==0&&sgcalls==1);
 T(G973fConsumeReadBuildReview(&s,sizeof(r),&o)&&o.total==4096&&o.count==1&&r.state==G973F_REVIEW_CONSUMED);
 T(!G973fConsumeReadBuildReview(&s,sizeof(r),&o)&&o.total==0&&completions==0);
 T(G973fPrepareReadBuildReview(&adapter,&s,sizeof(r),65536,16)==G973F_PREPARED&&sgcalls==2);
 s.DataTransferLength=2048;T(!G973fConsumeReadBuildReview(&s,sizeof(r),&o)&&completions==0&&o.count==0);
 s.DataTransferLength=4096;T(!G973fConsumeReadBuildReview(&s,sizeof(r),&o)&&r.state==G973F_REVIEW_CONSUMED);list.List[0].Length=4095;T(G973fPrepareReadBuildReview(&adapter,&s,sizeof(r),65536,16)==G973F_COMPLETED_REJECT&&completions==1&&sgcalls==3);
 T(!G973fConsumeReadBuildReview(&s,sizeof(r),&o)&&completions==1);
 s.DataTransferLength=4096;s.Function=SRB_FUNCTION_FLUSH;T(G973fPrepareReadBuildReview(&adapter,&s,sizeof(r),65536,16)==G973F_NOT_HANDLED&&completions==1&&sgcalls==3);
 s.Function=SRB_FUNCTION_EXECUTE_SCSI;s.SrbFlags=SRB_FLAGS_DATA_OUT;T(G973fPrepareReadBuildReview(&adapter,&s,sizeof(r),65536,16)==G973F_NOT_HANDLED&&completions==1&&sgcalls==3);
 s.SrbFlags=SRB_FLAGS_DATA_IN;T(G973fPrepareReadBuildReview(&adapter,&s,0,65536,16)==G973F_NOT_HANDLED&&completions==1&&sgcalls==3);
 printf("%u host-only BuildIo completion assertions PASS\n",n);return 0;
}