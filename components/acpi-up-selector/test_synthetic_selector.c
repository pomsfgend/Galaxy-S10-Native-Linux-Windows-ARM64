#include "acpi_up_selector.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static void put32(uint8_t *p,uint32_t n){for(unsigned i=0;i<4;i++)p[i]=(uint8_t)(n>>(8*i));}
static void fix(uint8_t *p,size_t n){p[9]=0;uint8_t sum=0;for(size_t i=0;i<n;i++)sum=(uint8_t)(sum+p[i]);p[9]=(uint8_t)(0-sum);}
static AcpiBlob fixture(uint8_t *p,size_t n,const char *sig,uint8_t rev){memset(p,0,n);memcpy(p,sig,4);put32(p+4,(uint32_t)n);p[8]=rev;fix(p,n);return (AcpiBlob){p,n};}
int main(void){
 uint8_t raw[12][276];AcpiUpTemplates t={0};size_t chosen;
 t.dsdt=fixture(raw[0],70,"DSDT",2);t.pptt=fixture(raw[1],116,"PPTT",3);t.gtdt=fixture(raw[2],104,"GTDT",3);t.fadt=fixture(raw[3],276,"FACP",6);
 /* Synthetic blobs exercise selector structure only; not installable ACPI data. */
 for(unsigned i=0;i<8;i++){uint8_t *p=raw[i+4];t.madt[i]=fixture(p,148,"APIC",5);p[44]=11;p[45]=80;p[124]=12;p[125]=24;put32(p+56,1);p[112]=(uint8_t)(0x10+i);fix(p,148);}
 for(unsigned i=0;i<8;i++){AcpiBspIdentity b={0x10+i,0};assert(acpi_up_select(&t,&b,&chosen)==ACPI_UP_OK&&chosen==i);}
 AcpiBspIdentity b={0x99,0};assert(acpi_up_select(&t,&b,&chosen)==ACPI_UP_NO_MATCH&&chosen==SIZE_MAX);
 b.affinity=0x10;b.uid=2;assert(acpi_up_select(&t,&b,&chosen)==ACPI_UP_BAD_ARGUMENT);b.uid=0;
 b.affinity=0x81000000;assert(acpi_up_select(&t,&b,&chosen)==ACPI_UP_BAD_ARGUMENT);b.affinity=0x10;
 raw[4][9]^=1;assert(acpi_up_select(&t,&b,&chosen)==ACPI_UP_BAD_TABLE);raw[4][9]^=1;
 raw[5][112]=0x10;fix(raw[5],148);assert(acpi_up_select(&t,&b,&chosen)==ACPI_UP_AMBIGUOUS);raw[5][112]=0x11;fix(raw[5],148);
 raw[0][9]^=1;assert(acpi_up_select(&t,&b,&chosen)==ACPI_UP_BAD_TABLE);raw[0][9]^=1;
 assert(acpi_up_select(&t,&b,&chosen)==ACPI_UP_OK&&chosen==0);
 puts("PASS: synthetic selector contract; not installable tables");return 0;
}
