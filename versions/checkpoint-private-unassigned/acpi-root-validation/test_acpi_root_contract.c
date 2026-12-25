#include "acpi_root_contract.h"
#include <assert.h>
#include <string.h>
#include <stdio.h>
#define BASE UINT64_C(0x100000000)
static uint8_t b[4096];
static const uint8_t *readmap(void *ctx,uint64_t a,size_t n){
 (void)ctx;if(a<BASE||a-BASE>sizeof b||n>sizeof b-(size_t)(a-BASE))return NULL;
 return b+(size_t)(a-BASE);
}
static void put32(uint8_t *p,uint32_t x){for(unsigned i=0;i<4;i++)p[i]=(uint8_t)(x>>(i*8));}
static void put64(uint8_t *p,uint64_t x){put32(p,(uint32_t)x);put32(p+4,(uint32_t)(x>>32));}
static void fixsum(uint8_t *p,unsigned n,unsigned offset){p[offset]=0;uint8_t sum=0;for(unsigned i=0;i<n;i++)sum+=p[i];p[offset]=(uint8_t)(0-sum);}
static void tab(uint8_t *p,const char *sig,unsigned n){memset(p,0,n);memcpy(p,sig,4);put32(p+4,n);p[8]=2;fixsum(p,n,9);}
static const uint64_t expected[]={BASE+512,BASE+768,BASE+1280,BASE+1536};
static void fixture(void){
 memset(b,0,sizeof b);memcpy(b,"RSD PTR ",8);b[15]=2;put32(b+20,36);put64(b+24,BASE+128);fixsum(b,20,8);fixsum(b,36,32);
 tab(b+128,"XSDT",60);for(unsigned i=1;i<4;i++)put64(b+128+28+8*i,expected[i]);fixsum(b+128,60,9);
 tab(b+512,"DSDT",36);tab(b+768,"FACP",276);put64(b+768+140,expected[0]);fixsum(b+768,276,9);
 tab(b+1280,"APIC",148);tab(b+1536,"GTDT",104);
}
static enum g973f_acpi_root_result run(void){return g973f_acpi_root_validate(readmap,NULL,BASE,expected);}
int main(void){
 fixture();assert(run()==G973F_ACPI_ROOT_OK);
 b[8]^=1;assert(run()==G973F_ACPI_ROOT_RSDP);
 fixture();put64(b+24,BASE+4096);fixsum(b,36,32);assert(run()==G973F_ACPI_ROOT_XSDT);
 fixture();put64(b+128+36,BASE+9999);fixsum(b+128,60,9);assert(run()==G973F_ACPI_ROOT_ENTRY);
 fixture();put64(b+128+44,expected[1]);fixsum(b+128,60,9);assert(run()==G973F_ACPI_ROOT_DUPLICATE);
 fixture();put64(b+128+36,expected[0]);fixsum(b+128,60,9);assert(run()==G973F_ACPI_ROOT_ENTRY);
 fixture();put32(b+128+4,52);fixsum(b+128,52,9);assert(run()==G973F_ACPI_ROOT_MISSING);
 fixture();put64(b+768+140,BASE+511);fixsum(b+768,276,9);assert(run()==G973F_ACPI_ROOT_FADT);
 fixture();b[1536+20]^=1;assert(run()==G973F_ACPI_ROOT_ENTRY);
 fixture();b[512+20]^=1;assert(run()==G973F_ACPI_ROOT_FADT);
 fixture();put32(b+768+4,UINT32_MAX);assert(run()==G973F_ACPI_ROOT_ENTRY);
 puts("PASS 11 RSDP/XSDT/FADT/DSDT/GTDT/MADT discovery and malformed pointer cases");return 0;
}
