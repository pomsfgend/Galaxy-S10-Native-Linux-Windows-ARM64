#include "bbd_rx.h"
#include <assert.h>
#include <string.h>
#include <stdio.h>
typedef struct {unsigned sensors,unknown,frames;uint8_t got[16];uint16_t id;} log_t;
static void sensor(void*x,const uint8_t*p,size_t n){log_t*l=x;l->sensors++;assert(n<=sizeof(l->got));memcpy(l->got,p,n);}
static void opaque(void*x,uint16_t id,const uint8_t*p,size_t n){log_t*l=x;l->unknown++;l->id=id;assert(p||n==0);}
static void frame(void*x,const bbd_meta*m){((log_t*)x)->frames++;assert(m);}
static size_t packet(const uint8_t*b,size_t n,uint8_t*w,bool corrupt){
 size_t i=0;w[i++]=0xb0;w[i++]=0;
 for(size_t j=0;j<=n;j++){uint8_t x=j<n?b[j]:bbd_crc_payload(b+1,n-1);if(j==n&&corrupt)x^=1;
  if(x==0xb0||x==0x11||x==0x13){w[i++]=0xb0;w[i++]=x==0xb0?3:x==0x11?4:5;}else w[i++]=x;
 }w[i++]=0xb0;w[i++]=1;return i;
}
int main(void){
 bbd_rx r;log_t l={0};bbd_sink k={&l,sensor,opaque,frame};uint8_t w[128];size_t n;
 bbd_rx_init(&r);uint8_t b[]={1,9,0,33,5,3,0,0xb0,0x11,0x13,2,0};
 n=packet(b,sizeof b,w,false);for(size_t i=0;i<n;i++)bbd_rx_feed(&r,&k,w+i,1);
 assert(r.accepted==1&&l.sensors==1&&l.unknown==1&&l.id==2&&l.got[0]==0xb0&&l.got[1]==0x11&&l.got[2]==0x13);
 n=packet(b,sizeof b,w,true);bbd_rx_feed(&r,&k,w,n);assert(r.rejected==1&&l.sensors==1);
 uint8_t malformed[]={1,9,0,33,5,3,0,1,2,3,2,1};
 n=packet(malformed,sizeof malformed,w,false);bbd_rx_feed(&r,&k,w,n);assert(r.rejected==2&&l.sensors==1);
 uint8_t invalid_sensor[]={1,5,0,33,3,2,0,1};n=packet(invalid_sensor,sizeof invalid_sensor,w,false);bbd_rx_feed(&r,&k,w,n);assert(r.rejected==3);
 uint8_t longid[]={2,4,0,0x81,0xff,1,0x42};n=packet(longid,sizeof longid,w,false);bbd_rx_feed(&r,&k,w,n);assert(r.accepted==2&&l.id==511);
 uint8_t rel[]={3,7,2,7,33,5,3,0,4,5,6};n=packet(rel,sizeof rel,w,false);bbd_rx_feed(&r,&k,w,n);assert(r.unsynced==1&&l.sensors==1);
 bbd_rx_set_reliable_sync(&r,6);bbd_rx_feed(&r,&k,w,n);assert(l.sensors==2);bbd_rx_feed(&r,&k,w,n);assert(r.duplicates==1&&l.sensors==2);
 rel[3]=9;n=packet(rel,sizeof rel,w,false);bbd_rx_feed(&r,&k,w,n);assert(r.rejected==4&&l.sensors==2);
 uint8_t internal[]={1,0,0x80,1,0};n=packet(internal,sizeof internal,w,false);bbd_rx_feed(&r,&k,w,n);assert(l.sensors==2);
 uint8_t over[2100];memset(over,0x55,sizeof over);over[0]=0xb0;over[1]=0;bbd_rx_feed(&r,&k,over,sizeof over);assert(r.rejected>=5);
 n=packet(b,sizeof b,w,false);bbd_rx_feed(&r,&k,w,n);assert(l.sensors==3);
 puts("PASS BBD framing, escape, CRC, split stream, mixed RPC, malformed length, reliable sync/replay, oversize/resync");return 0;
}
