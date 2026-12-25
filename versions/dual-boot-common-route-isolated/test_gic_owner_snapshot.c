#include "g973f_gic_owner_snapshot.h"
#include <assert.h>
#include <stdio.h>
int main(void){
 struct g973f_owner_observation s={0,0,26000000,0x10101000,0x10102000,0x10104000,0x10106000};struct up_identity i;
 for(unsigned int n=0;n<8;n++){unsigned int bit=1u<<n;s.banked_word=bit*0x01010101u;assert(up_identity_from_owner(&s,&i)&&i.target_mask==bit);s.banked_word=bit<<16;assert(up_identity_from_owner(&s,&i)&&i.target_mask==bit);}
 unsigned int bad[]={0,0xffffffffu,0x03030303,0x01020101,0x02000400};
 for(unsigned int j=0;j<sizeof(bad)/sizeof(bad[0]);j++){s.banked_word=bad[j];assert(!up_identity_from_owner(&s,&i)&&!i.target_mask);}
 s.banked_word=0x01010101;s.mpidr_affinity=0x200;assert(!up_identity_from_owner(&s,&i));
 s.mpidr_affinity=0;s.timer_hz=1;assert(!up_identity_from_owner(&s,&i));
 s.timer_hz=26000000;s.gicc=0;assert(!up_identity_from_owner(&s,&i));
 assert(!up_identity_from_owner(0,&i));assert(!up_identity_from_owner(&s,0));
 puts("PASS 26 owner snapshot tests; synthetic observations only, no owner present in current U-Boot");
}
