/* SPDX-License-Identifier: BSD-2-Clause */
#include "g973f_durability.h"
#include <scsi.h>
#include <stdio.h>
#include <assert.h>
#include <string.h>
int main(void){
    struct g973f_flush_request q={0}; SCSI_REQUEST_BLOCK a={SRB_FUNCTION_FLUSH,1,2,3,{0xff}},b={SRB_FUNCTION_SHUTDOWN,1,2,3,{0xfe}};PSCSI_REQUEST_BLOCK ret=NULL;UCHAR code=0;unsigned n=0;
    #define T(c) do{assert(c);n++;}while(0)
    T(!G973fPrepareDurabilityRequest(NULL,1,2,3,7,&q));
    T(!G973fPrepareDurabilityRequest(&a,1,2,3,0,&q));
    T(!G973fPrepareDurabilityRequest(&a,1,2,4,7,&q));
    a.Function=0;T(!G973fPrepareDurabilityRequest(&a,1,2,3,7,&q));a.Function=SRB_FUNCTION_FLUSH;
    T(G973fPrepareDurabilityRequest(&a,1,2,3,7,&q));
    UCHAR expect[10]={0x35};T(memcmp(q.command,expect,10)==0 && a.Cdb[0]==0xff && q.original==&a);
    T(!G973fPrepareDurabilityRequest(&b,1,2,3,7,&q));
    T(!G973fCompleteDurabilityRequest(&q,8,TRUE,0,&ret,&code)&&ret==NULL&&q.original==&a);
    T(!G973fCompleteDurabilityRequest(&q,7,TRUE,0,NULL,&code));
    T(G973fCompleteDurabilityRequest(&q,7,TRUE,0,&ret,&code)&&ret==&a&&code==SRB_STATUS_SUCCESS);
    T(!G973fCompleteDurabilityRequest(&q,7,TRUE,0,&ret,&code));
    T(G973fPrepareDurabilityRequest(&b,1,2,3,8,&q)&&b.Cdb[0]==0xfe);
    T(G973fCompleteDurabilityRequest(&q,8,FALSE,0,&ret,&code)&&ret==&b&&code==SRB_STATUS_ERROR);
    T(G973fPrepareDurabilityRequest(&b,1,2,3,9,&q));
    T(G973fCompleteDurabilityRequest(&q,9,TRUE,2,&ret,&code)&&code==SRB_STATUS_ERROR);
    printf("%u durability command/completion tests PASS\n",n);return 0;
}
