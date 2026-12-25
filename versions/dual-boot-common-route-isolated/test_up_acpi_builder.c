#include "g973f_up_acpi_builder.h"
#include "g973f_up_dsdt_data.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static unsigned long long get(const unsigned char*p,unsigned n){unsigned long long v=0;for(unsigned i=0;i<n;i++)v|=(unsigned long long)p[i]<<(8*i);return v;}
static void save(const char*n,const unsigned char*p,unsigned len){FILE*f=fopen(n,"wb");assert(f);assert(fwrite(p,1,len,f)==len);fclose(f);}
int main(void){
 unsigned char page[UP_PAGE_BYTES],bad[sizeof(g973f_up_dsdt)];
 const unsigned long long base=0x100000000ULL; /* synthetic allocation only */
 struct up_identity id={0x100,0x20,26000000,0x10101000,0x10102000,0x10104000,0x10106000};
 assert(up_build(page,base,&id,g973f_up_dsdt,sizeof(g973f_up_dsdt))==0);
 assert(up_sum(page,20)==0&&up_sum(page,36)==0&&get(page+24,8)==base+UP_XSDT);
 assert(up_sum(page+UP_XSDT,60)==0&&get(page+UP_XSDT+36,8)==base+UP_FADT&&get(page+UP_XSDT+44,8)==base+UP_MADT&&get(page+UP_XSDT+52,8)==base+UP_GTDT);
 assert(up_sum(page+UP_FADT,276)==0&&get(page+UP_FADT+40,4)==0&&get(page+UP_FADT+140,8)==base+UP_DSDT);
 assert(get(page+UP_FADT+112,4)==1u<<20&&get(page+UP_FADT+129,2)==0);
 assert(up_sum(page+UP_MADT,148)==0&&get(page+UP_MADT+48,4)==5&&get(page+UP_MADT+52,4)==0&&get(page+UP_MADT+56,4)==1&&get(page+UP_MADT+112,8)==0x100);
 assert(page[UP_MADT+44]==11&&page[UP_MADT+45]==80&&page[UP_MADT+124]==12&&page[UP_MADT+125]==24);
 assert(up_sum(page+UP_GTDT,104)==0&&get(page+UP_GTDT+48,4)==29&&get(page+UP_GTDT+56,4)==30&&get(page+UP_GTDT+64,4)==27&&get(page+UP_GTDT+72,4)==26&&get(page+UP_GTDT+96,4)==0);
 assert(up_sum(page+UP_DSDT,sizeof(g973f_up_dsdt))==0);
 save("fixture-rsdp.bin",page,36);save("fixture-xsdt.bin",page+UP_XSDT,60);save("fixture-fadt.bin",page+UP_FADT,276);save("fixture-madt.bin",page+UP_MADT,148);save("fixture-gtdt.bin",page+UP_GTDT,104);save("fixture-dsdt.aml",page+UP_DSDT,sizeof(g973f_up_dsdt));
 assert(up_build(page,0x100000,&id,g973f_up_dsdt,sizeof(g973f_up_dsdt))==0&&get(page+UP_FADT+40,4)==0x100000+UP_DSDT);
 assert(up_build(page,base+1,&id,g973f_up_dsdt,sizeof(g973f_up_dsdt))==-1);
 assert(up_build(page,base,0,g973f_up_dsdt,sizeof(g973f_up_dsdt))==-1);
 id.target_mask=0;assert(up_build(page,base,&id,g973f_up_dsdt,sizeof(g973f_up_dsdt))==-1);
 id.target_mask=3;assert(up_build(page,base,&id,g973f_up_dsdt,sizeof(g973f_up_dsdt))==-1);
 id.target_mask=1;id.affinity=0x200;assert(up_build(page,base,&id,g973f_up_dsdt,sizeof(g973f_up_dsdt))==-1);
 id.affinity=0;id.timer_hz=1;assert(up_build(page,base,&id,g973f_up_dsdt,sizeof(g973f_up_dsdt))==-1);
 id.timer_hz=26000000;id.gicc=0;assert(up_build(page,base,&id,g973f_up_dsdt,sizeof(g973f_up_dsdt))==-1);
 id.gicc=0x10102000;memcpy(bad,g973f_up_dsdt,sizeof bad);bad[10]^=1;assert(up_build(page,base,&id,bad,sizeof bad)==-1);
 puts("PASS BSP-only synthetic composition: checksums, 4KiB pointers, one GICC, GICv2, timer, seven invalid cases");
}
