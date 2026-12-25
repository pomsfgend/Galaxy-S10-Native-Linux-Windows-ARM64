#ifndef G973F_CHARGE_EVIDENCE_H
#define G973F_CHARGE_EVIDENCE_H
#include <stdbool.h>
#include <stdint.h>
typedef struct {unsigned candidate,count;} g973f_charge_filter;
/* Existing usb_presence raw layout, source max77705 MUIC/charger:
 * ordinary status reg06 high nibble VBADC; reg08 bit7 real VBUS;
 * fake-VBUS bit3 excluded. Caller additionally validates charger INT_OK,
 * DETAILS_00 and buck mode independently, and all known port fault bits.
 * 1 = nominal 5V, 2 = elevated voltage evidence, NOT proof of AFC or PD. */
static inline unsigned g973f_charge_classify(const uint8_t r[8],uint8_t mask,bool input,bool fault){
 if(!r||mask!=0xffu||!input||fault||!(r[1]&0x80u)||(r[0]&8u)||r[0]==0xffu)return 0;
 unsigned band=r[0]>>4;
 return band==2u?1u:band>=3u&&band<=10u?2u:0u;
}
/* Three consecutive status-only samples; no retained assertion on loss. */
static inline unsigned g973f_charge_update(g973f_charge_filter *f,unsigned v){
 if(!v){f->candidate=0;f->count=0;return 0;}
 if(v!=f->candidate){f->candidate=v;f->count=1;}
 else if(f->count<3)++f->count;
 return f->count>=3?v:0;
}
#endif
