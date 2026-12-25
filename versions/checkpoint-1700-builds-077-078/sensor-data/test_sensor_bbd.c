#include "sensor_backend.h"
#include "../../113-gnss-isolated/bbd_rx.h"
#include <assert.h>
#include <stdio.h>
typedef struct{ssp_bbd_rx s;ssp_resources r;ssp_evidence e;unsigned sensors,unknown;bool ok;} joined;
static bool emit(void*c,const ssp_sample*s){joined*j=c;assert(s->id==5&&s->pressure_raw==0x1234&&s->temperature_raw==-2&&s->timestamp_raw==1);j->sensors++;return true;}
static void sensor(void*c,const uint8_t*p,size_t n){joined*j=c;j->ok=j->ok&&ssp_bbd_feed(&j->s,&j->r,&j->e,p,n,emit,j);}
static void opaque(void*c,uint16_t id,const uint8_t*p,size_t n){joined*j=c;(void)id;(void)p;(void)n;j->unknown++;}
static size_t packet(const uint8_t*b,size_t n,uint8_t*w,bool corrupt){size_t i=0;w[i++]=0xb0;w[i++]=0;for(size_t j=0;j<=n;j++){uint8_t v=j<n?b[j]:bbd_crc_payload(b+1,n-1);if(j==n&&corrupt)v^=1;if(v==0xb0||v==0x11||v==0x13){w[i++]=0xb0;w[i++]=v==0xb0?3:v==0x11?4:5;}else w[i++]=v;}w[i++]=0xb0;w[i++]=1;return i;}
int main(void){uint8_t raw[]={1,24,0,33,22,20,0,2,0,16,0,0x37,5,0x34,0x12,0,0,0xfe,0xff,1,0,0,0,0,0,0,0};uint8_t wire[128];size_t n=packet(raw,sizeof raw,wire,false);for(unsigned k=0;k<=n;k++){joined j={.r={0x10970000,0x100,458,64,25000000,3,0,52,69},.e={1,1,1,1,1,1,1,1,1,0x55,0x20},.ok=true};bbd_rx b;bbd_rx_init(&b);bbd_sink sink={&j,sensor,opaque,0};bbd_rx_feed(&b,&sink,wire,k);bbd_rx_feed(&b,&sink,wire+k,n-k);assert(b.accepted==1&&j.sensors==1&&j.ok&&!j.unknown);uint8_t bad[128];size_t bn=packet(raw,sizeof raw,bad,true);bbd_rx_feed(&b,&sink,bad,bn);assert(b.rejected==1&&j.sensors==1);}puts("PASS joined BBD escape/CRC/RPC33 -> SSP 4B header -> signed G973F barometer callback across every split; corrupt CRC never dispatches");}
