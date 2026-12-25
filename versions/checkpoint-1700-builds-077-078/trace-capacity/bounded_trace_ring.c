#include "bounded_trace_ring.h"
#define COMMIT UINT32_C(0xc0dec0de)
static void zero(uint8_t*p,size_t n){for(size_t i=0;i<n;i++)p[i]=0;}
static void copy(uint8_t*d,const uint8_t*s,size_t n){for(size_t i=0;i<n;i++)d[i]=s[i];}
static bool equal(const uint8_t*a,const uint8_t*b,size_t n){uint8_t v=0;for(size_t i=0;i<n;i++)v|=a[i]^b[i];return v==0;}
static void le(uint8_t*p,uint64_t v,unsigned n){for(unsigned i=0;i<n;i++)p[i]=(uint8_t)(v>>(i*8u));}
static uint64_t get(const uint8_t*p,unsigned n){uint64_t v=0;for(unsigned i=0;i<n;i++)v|=(uint64_t)p[i]<<(i*8u);return v;}
static uint32_t crc(const uint8_t*p,size_t n){uint32_t c=UINT32_MAX;for(size_t i=0;i<n;i++){c^=p[i];for(unsigned j=0;j<8;j++)c=(c>>1)^((0u-(c&1u))&UINT32_C(0xedb88320));}return ~c;}
static bool record(const uint8_t*p,uint32_t seq){return seq&&get(p,4)==seq&&get(p+4,2)>0&&get(p+4,2)<=255&&get(p+32,4)==crc(p,32)&&get(p+36,4)==COMMIT;}
void g973f_trace_init(g973f_trace_ring*r,uint64_t token){if(!r)return;zero((uint8_t*)r,sizeof(*r));if(token){r->boot_token=token;r->next=1;r->initialized=true;}}
bool g973f_trace_push(g973f_trace_ring*r,uint16_t tag,uint8_t phase,uint8_t flags,uint64_t tick,uint64_t status,uint32_t a,uint32_t b){
 if(!r||!r->initialized||!tag||tag>255||!r->next||r->next==UINT32_MAX||r->count>G973F_TRACE_CAP)return false;
 uint8_t*p=r->bytes[(r->next-1)%G973F_TRACE_CAP];le(p+36,0,4);le(p,r->next,4);le(p+4,tag,2);p[6]=phase;p[7]=flags;le(p+8,tick,8);le(p+16,status,8);le(p+24,a,4);le(p+28,b,4);le(p+32,crc(p,32),4);
 /* Commit marker is last. Caller controls ordering/barrier at platform boundary.
  * Never serialize concurrently with a writer; torn/partial records fail CRC. */
 le(p+36,COMMIT,4);r->next++;if(r->count<G973F_TRACE_CAP)r->count++;else r->overwritten++;return true;
}
static bool serialize(const g973f_trace_ring*r,void*buf,size_t cap,size_t*len,bool tail){
 if(len)*len=0;if(!r||!buf||!len||!r->initialized||!r->count||r->count>G973F_TRACE_CAP||r->next<=r->count||r->overwritten!=(r->next-1-r->count))return false;
 if(cap<G973F_TRACE_HEADER+G973F_TRACE_RECORD)return false;
 uint32_t cnt=r->count;size_t max=(cap-G973F_TRACE_HEADER)/G973F_TRACE_RECORD;
 if(max<cnt){if(!tail)return false;cnt=(uint32_t)max;}
 size_t n=G973F_TRACE_HEADER+(size_t)cnt*G973F_TRACE_RECORD;
 uint32_t first=r->next-cnt;for(uint32_t i=0;i<cnt;i++)if(!record(r->bytes[(first+i-1)%G973F_TRACE_CAP],first+i))return false;
 static const uint8_t magic[8]={'G','9','7','3','F','L','O','G'};uint8_t*p=buf;zero(p,G973F_TRACE_HEADER);copy(p,magic,8);le(p+8,1,2);le(p+10,G973F_TRACE_HEADER,2);le(p+12,G973F_TRACE_RECORD,2);le(p+14,G973F_TRACE_CAP,2);le(p+16,cnt,4);le(p+20,first,4);le(p+24,r->next,4);le(p+28,first-1,4);le(p+32,r->boot_token,8);
 for(uint32_t i=0;i<cnt;i++)copy(p+G973F_TRACE_HEADER+(size_t)i*G973F_TRACE_RECORD,r->bytes[(first+i-1)%G973F_TRACE_CAP],G973F_TRACE_RECORD);
 le(p+40,crc(p+G973F_TRACE_HEADER,n-G973F_TRACE_HEADER),4);le(p+44,crc(p,44),4);*len=n;return true;
}
bool g973f_trace_serialize(const g973f_trace_ring*r,void*buf,size_t cap,size_t*len){return serialize(r,buf,cap,len,false);}
bool g973f_trace_serialize_latest(const g973f_trace_ring*r,void*buf,size_t cap,size_t*len){return serialize(r,buf,cap,len,true);}
bool g973f_trace_validate(const void*buf,size_t n,uint64_t token){
 static const uint8_t magic[8]={'G','9','7','3','F','L','O','G'};if(!buf||!token||n<G973F_TRACE_HEADER||n>G973F_TRACE_MAX_FILE)return false;const uint8_t*p=buf;
 if(!equal(p,magic,8)||get(p+8,2)!=1||get(p+10,2)!=G973F_TRACE_HEADER||get(p+12,2)!=G973F_TRACE_RECORD||get(p+14,2)!=G973F_TRACE_CAP||get(p+32,8)!=token||get(p+44,4)!=crc(p,44))return false;
 uint32_t cnt=(uint32_t)get(p+16,4),first=(uint32_t)get(p+20,4),next=(uint32_t)get(p+24,4),lost=(uint32_t)get(p+28,4);
 if(!cnt||cnt>G973F_TRACE_CAP||!first||next<=first||next-first!=cnt||lost!=first-1||n!=G973F_TRACE_HEADER+(size_t)cnt*G973F_TRACE_RECORD||get(p+40,4)!=crc(p+G973F_TRACE_HEADER,n-G973F_TRACE_HEADER))return false;
 for(uint32_t i=0;i<cnt;i++)if(!record(p+G973F_TRACE_HEADER+(size_t)i*G973F_TRACE_RECORD,first+i))return false;return true;
}
bool g973f_trace_flush(const g973f_trace_ring*r,const g973f_trace_backend*b,void*scratch,size_t sc,void*verify,size_t vc){
 if(!r||!b||!b->exclusive_ufs_owner||!b->dma_verified||!b->gpt_crc_verified||!b->exact_log_partition||!b->fat32_4kn||!b->boot_services_active||!b->create_new_and_flush||!b->read_exact||!scratch||!verify||scratch==verify)return false;
 size_t n=0;if(!g973f_trace_serialize(r,scratch,sc,&n)||vc<n)return false;
 char name[13]={'L','O','G','0','0','0','0','0','.','B','I','N','\0'};static const char hex[]="0123456789ABCDEF";uint32_t id=(uint32_t)(r->boot_token^(r->boot_token>>32));for(unsigned i=0;i<5;i++)name[7-i]=hex[(id>>(4*i))&15u];
 /* CREATE_NEW only. A name collision is a refusal, never overwrite. */
 if(!b->create_new_and_flush(b->ctx,name,scratch,n)||!b->read_exact(b->ctx,name,verify,n))return false;
 return equal(scratch,verify,n)&&g973f_trace_validate(verify,n,r->boot_token);
}
