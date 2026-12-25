#include <bounded_trace_ring.h>
#include <assert.h>
#include <stdio.h>
#include <string.h>
static unsigned le32(const unsigned char*p){return (unsigned)p[0]|(unsigned)p[1]<<8|(unsigned)p[2]<<16|(unsigned)p[3]<<24;}
int main(void){g973f_trace_ring r;unsigned char huge[G973F_TRACE_MAX_FILE],small[4096];size_t n=0;
 for(unsigned count=1;count<1025;count++){
  g973f_trace_init(&r,53);for(unsigned i=1;i<=count;i++)assert(g973f_trace_push(&r,1,1,0,i,0,i,0));
  memset(small,0xCC,sizeof small);assert(g973f_trace_serialize_latest(&r,small,sizeof small,&n));
  unsigned retained=count<101?count:101;assert(n==48+40*retained&&n<=sizeof small);assert(g973f_trace_validate(small,n,53));assert(le32(small+16)==retained&&le32(small+20)==count-retained+1&&le32(small+28)==count-retained&&le32(small+48+40*(retained-1))==count);
  assert(small[n]==0xCC);assert(g973f_trace_serialize(&r,huge,sizeof huge,&n));assert(g973f_trace_validate(huge,n,53));
  if(count>101)assert(!g973f_trace_serialize(&r,small,sizeof small,&n)&&n==0);
  assert(!g973f_trace_serialize_latest(&r,small,87,&n)&&n==0);
  assert(g973f_trace_serialize_latest(&r,small,88,&n)&&n==88&&g973f_trace_validate(small,n,53));
  small[n-1]^=1;assert(!g973f_trace_validate(small,n,53));
 }
 puts("PASS 1024 counts, 4KiB latest 101 records, loss counter, wrap, strict serializer, corruption, capacities");return 0;}
