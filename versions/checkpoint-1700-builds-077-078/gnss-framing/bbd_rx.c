#include "bbd_rx.h"
/* Transport format confirmed in GPL bbd_rpc_lh.c (LineageOS exynos9820).
 * CRC8 polynomial 0x4d, nibble-swap result, excludes TL sequence and CRC.
 * Packet boundary B0 00 / B0 01; escapes B0 03/04/05 for B0/11/13.
 * Implemented independently with bounded fields; no unchecked pointer reads. */
enum {SCAN,AFTER_ESCAPE,DATA,DATA_ESCAPE};
uint8_t bbd_crc_payload(const uint8_t*p,size_t n){
 uint8_t x=0;if(!p&&n)return 0;for(size_t i=0;i<n;++i){x^=p[i];for(unsigned j=0;j<8;++j)x=(uint8_t)((x<<1)^((x&0x80)?0x4d:0));}
 return (uint8_t)((x<<4)|(x>>4));
}
void bbd_rx_init(bbd_rx*s){if(s)*s=(bbd_rx){0};}
void bbd_rx_set_reliable_sync(bbd_rx*s,uint8_t prior){if(s){s->have_reliable_sync=true;s->last_reliable=prior;s->have_reliable_frame=false;}}
static bool var15(const uint8_t*b,size_t n,size_t*i,uint16_t*v){
 if(*i>=n)return false;
 uint16_t x=b[(*i)++];if(x&0x80){if(*i>=n)return false;x=(uint16_t)(((x&0x7f)<<8)|b[(*i)++]);}
 *v=x;return true;
}
static bool rpc_pass(const uint8_t*b,size_t n,const bbd_sink*s,bool emit){
 size_t i=0;while(i<n){uint16_t id,len;if(!var15(b,n,&i,&id)||!var15(b,n,&i,&len)||len>n-i)return false;
  if(id==BBD_RPC_SENSOR_RESPONSE){if(len<2)return false;uint16_t l=(uint16_t)(b[i]|b[i+1]<<8);if(l!=len-2)return false;
   if(emit&&s->sensor)s->sensor(s->ctx,b+i+2,l);
  }else if(emit&&s->opaque)s->opaque(s->ctx,id,b+i,len);
  i+=len;
 }return i==n;
}
static bool finish(bbd_rx*s,const bbd_sink*k){
 size_t n=s->used;const uint8_t*b=s->body;if(n<4||bbd_crc_payload(b+1,n-2)!=b[n-1])return false;
 size_t end=n-1,i=3;uint16_t len=b[1],flags=b[2];bbd_meta m={0};m.seq=b[0];m.flags=flags;m.crc=b[n-1];
 for(unsigned j=0;j<16&&flags;++j){uint16_t bit=(uint16_t)(1u<<j);if(!(flags&bit))continue;
  if(i>=end)return false;
  flags=(uint16_t)(flags&~bit);uint8_t detail=b[i++];
  switch(j){case 0:case 2:case 3:case 4:case 5:case 9:break;
   case 1:m.reliable=true;m.reliable_seq=detail;break;
   case 6:len=(uint16_t)(len|((uint16_t)detail<<8));break;
   case 7:flags=(uint16_t)(flags|((uint16_t)detail<<8));m.flags|=(uint16_t)detail<<8;break;
   case 8:m.internal=true;break;default:return false;}
 }
 if(flags||len!=end-i||len>BBD_MAX_PAYLOAD)return false;
 m.length=len;
 if(!m.internal&&!rpc_pass(b+i,len,k,false))return false;
 if(m.reliable){
  /* A passive parser must not assume remote sequence sync, generate ACKs
   * or commit duplicate sensor samples until negotiated by bus owner. */
  if(!s->have_reliable_sync){s->unsynced++;if(k->frame)k->frame(k->ctx,&m);return true;}
  if(s->have_reliable_frame&&m.reliable_seq==s->last_reliable&&m.crc==s->last_crc&&len==s->last_length){
   m.duplicate=true;s->duplicates++;if(k->frame)k->frame(k->ctx,&m);return true;
  }
  if(m.reliable_seq!=(uint8_t)(s->last_reliable+1))return false;
  s->last_reliable=m.reliable_seq;s->last_crc=m.crc;s->last_length=len;s->have_reliable_frame=true;
 }
 if(k->frame)k->frame(k->ctx,&m);
 if(!m.internal)(void)rpc_pass(b+i,len,k,true);
 return true;
}
static void append(bbd_rx*s,uint8_t b){
 if(s->used<sizeof s->body){s->body[s->used++]=b;s->state=DATA;}else{s->state=SCAN;s->used=0;s->rejected++;}
}
void bbd_rx_feed(bbd_rx*s,const bbd_sink*k,const uint8_t*p,size_t n){
 if(!s||!k||(!p&&n))return;
 for(size_t i=0;i<n;++i){uint8_t x=p[i];
  if(x==0x11||x==0x13)continue; /* unescaped flow control bytes */
  switch(s->state){case SCAN:if(x==0xb0)s->state=AFTER_ESCAPE;break;
  case AFTER_ESCAPE:
   if(x==0){s->used=0;s->state=DATA;}else if(x!=0xb0)s->state=SCAN;
   break;
  case DATA:if(x==0xb0)s->state=DATA_ESCAPE;else append(s,x);break;
  case DATA_ESCAPE:
   if(x==1){if(finish(s,k))s->accepted++;else s->rejected++;s->state=SCAN;s->used=0;}
   else if(x==3)append(s,0xb0);else if(x==4)append(s,0x11);else if(x==5)append(s,0x13);
   else if(x==0){s->used=0;s->state=DATA;s->rejected++;}
   else {s->used=0;s->state=x==0xb0?AFTER_ESCAPE:SCAN;s->rejected++;}break;
  default:s->used=0;s->state=SCAN;s->rejected++;break;}
 }
}
