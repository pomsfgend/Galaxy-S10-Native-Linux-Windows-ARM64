#include "acpi_up_selector.h"
static uint32_t le32(const uint8_t *p){return (uint32_t)p[0]|((uint32_t)p[1]<<8)|((uint32_t)p[2]<<16)|((uint32_t)p[3]<<24);}
static uint64_t le64(const uint8_t *p){return (uint64_t)le32(p)|((uint64_t)le32(p+4)<<32);}
static int table(AcpiBlob b,const char sig[4],size_t n,uint8_t rev){
 if(!b.bytes||b.length!=n||n<36||le32(b.bytes+4)!=n||b.bytes[8]!=rev)return 0;
 for(unsigned i=0;i<4;i++)if(b.bytes[i]!=(uint8_t)sig[i])return 0;
 uint8_t sum=0;for(size_t i=0;i<n;i++)sum=(uint8_t)(sum+b.bytes[i]);return sum==0;
}
static int madt_identity(AcpiBlob b,AcpiBspIdentity *id){
 if(!table(b,"APIC",148,5))return 0;
 const uint8_t *p=b.bytes+44;
 /* Exactly one declared 80-byte GICC followed by 24-byte GICD. */
 if(p[0]!=11||p[1]!=80||p[80]!=12||p[81]!=24||le32(p+12)!=1)return 0;
 id->uid=le32(p+8);id->affinity=le64(p+68);
 return id->uid==0&&(id->affinity&~UINT64_C(0xff00ffffff))==0;
}
AcpiUpResult acpi_up_select(const AcpiUpTemplates *set,const AcpiBspIdentity *bsp,size_t *madt_index){
 if(!madt_index)return ACPI_UP_BAD_ARGUMENT;
 *madt_index=SIZE_MAX;
 if(!set||!bsp||bsp->uid!=0||(bsp->affinity&~UINT64_C(0xff00ffffff)))return ACPI_UP_BAD_ARGUMENT;
 /* These exact profile lengths and revisions are from verified local compiled templates.
    FADT points to DSDT only after standard ACPI protocol linkage; no pointer is invented. */
 if(!table(set->dsdt,"DSDT",70,2)||!table(set->pptt,"PPTT",116,3)||
    !table(set->gtdt,"GTDT",104,3)||!table(set->fadt,"FACP",276,6))return ACPI_UP_BAD_TABLE;
 size_t selected=SIZE_MAX; int duplicate=0; AcpiBspIdentity ids[8];
 for(size_t i=0;i<8;i++){
   if(!madt_identity(set->madt[i],&ids[i]))return ACPI_UP_BAD_TABLE;
   for(size_t j=0;j<i;j++)if(ids[i].affinity==ids[j].affinity)duplicate=1;
   if(ids[i].affinity==bsp->affinity&&ids[i].uid==bsp->uid)selected=i;
 }
 if(duplicate)return ACPI_UP_AMBIGUOUS;
 if(selected==SIZE_MAX)return ACPI_UP_NO_MATCH;
 *madt_index=selected;return ACPI_UP_OK;
}
