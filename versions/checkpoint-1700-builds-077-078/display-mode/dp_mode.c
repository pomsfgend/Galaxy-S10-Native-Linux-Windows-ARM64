#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
typedef struct {uint32_t width,height,pclk_khz,hblank,vblank,hfront,hpulse,vfront,vpulse;bool hpos,vpos;unsigned lanes,rate_code;} dp_mode;
static bool checksum(const uint8_t*p){unsigned s=0;for(unsigned i=0;i<128;i++)s+=p[i];return !(s&255u);}
static bool dtd(const uint8_t*d,dp_mode*r){dp_mode m={0};m.pclk_khz=(d[0]|((unsigned)d[1]<<8))*10u;m.width=d[2]|((d[4]&0xf0u)<<4);m.hblank=d[3]|((d[4]&15u)<<8);m.height=d[5]|((d[7]&0xf0u)<<4);m.vblank=d[6]|((d[7]&15u)<<8);m.hfront=d[8]|((d[11]&0xc0u)<<2);m.hpulse=d[9]|((d[11]&0x30u)<<4);m.vfront=(d[10]>>4)|((d[11]&0x0cu)<<2);m.vpulse=(d[10]&15u)|((d[11]&3u)<<4);m.hpos=(d[17]&2)!=0;m.vpos=(d[17]&4)!=0;if(!m.pclk_khz||!m.width||!m.height||m.width>1920||m.height>1080||!m.hpulse||!m.vpulse||m.hfront+m.hpulse>=m.hblank||m.vfront+m.vpulse>=m.vblank||(d[17]&0x80u)||(d[17]&0x18u)!=0x18u)return false;*r=m;return true;}
bool g973f_select_dp_mode(const uint8_t*edid,size_t n,const uint8_t*dpcd,size_t dn,unsigned pin_assignment,dp_mode*r){
 static const uint8_t hdr[]={0,255,255,255,255,255,255,0};if(!r||!edid||n<128||!dpcd||dn<16||!checksum(edid)||edid[18]!=1||(edid[19]!=3&&edid[19]!=4)||!(edid[20]&0x80)||dpcd[0]<0x10||dpcd[0]>0x14)return false;
 for(unsigned i=0;i<8;i++)if(edid[i]!=hdr[i])return false;
 unsigned l=dpcd[2]&31u;if(l!=1&&l!=2&&l!=4)return false;
 unsigned avail=(pin_assignment==4||pin_assignment==16)?4:(pin_assignment==8||pin_assignment==32)?2:0;if(!avail)return false;if(l>avail)l=avail;
 unsigned max=dpcd[1],rate;if(max==0x06||max==0x0a||max==0x14)rate=max;else if(max==0x1e)rate=0x14;else return false;
 for(unsigned j=0;j<4;j++){dp_mode m;if(!dtd(edid+54+j*18,&m))continue;uint64_t demand=(uint64_t)m.pclk_khz*24,cap=(uint64_t)rate*270000*l*8/10;if(demand*10>cap*9)continue;m.lanes=l;m.rate_code=rate;*r=m;return true;}return false;
}
