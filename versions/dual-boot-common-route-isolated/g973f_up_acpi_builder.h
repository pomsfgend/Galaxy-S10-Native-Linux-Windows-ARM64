/* SPDX-License-Identifier: GPL-2.0-or-later */
#ifndef G973F_UP_ACPI_BUILDER_H
#define G973F_UP_ACPI_BUILDER_H
/* No device access. Input is an observation from the actual ordinary CPU/GIC/
 * timer owners. The current U-Boot board has no such owner; do not generate
 * or publish using synthetic fixture values. */
#define UP_PAGE_BYTES 4096u
#define UP_RSDP 0u
#define UP_XSDT 64u
#define UP_FADT 128u
#define UP_MADT 416u
#define UP_GTDT 576u
#define UP_DSDT 704u
struct up_identity {
    unsigned long long affinity; /* normalized MPIDR affinity from BSP owner */
    unsigned int target_mask; /* actual one-hot GICv2 banked target from owner */
    unsigned int timer_hz;
    unsigned long long gicd,gicc,gich,gicv;
};
static inline int up_identity_valid(const struct up_identity *p)
{
    if(!p||!(p->affinity<=5||p->affinity==0x100||p->affinity==0x101))return 0;
    if(!p->target_mask||p->target_mask>255||(p->target_mask&(p->target_mask-1)))return 0;
    /* Exact dec4927 exynos9820.dtsi GICv2 resources and architected timer. */
    return p->timer_hz==26000000&&p->gicd==0x10101000ULL&&p->gicc==0x10102000ULL&&
        p->gich==0x10104000ULL&&p->gicv==0x10106000ULL;
}
static inline void up_put(unsigned char *p,unsigned n,unsigned long long v)
{ for(unsigned j=0;j<n;j++){p[j]=(unsigned char)v;v>>=8;} }
static inline unsigned up_sum(const unsigned char *p,unsigned n)
{ unsigned s=0;for(unsigned i=0;i<n;i++)s+=p[i];return s&255; }
static inline void up_copy(unsigned char*d,const unsigned char*s,unsigned n)
{ for(unsigned i=0;i<n;i++)d[i]=s[i]; }
static inline void up_header(unsigned char *p,const char* sig,unsigned len,unsigned rev)
{
    up_copy(p,(const unsigned char*)sig,4);up_put(p+4,4,len);p[8]=(unsigned char)rev;p[9]=0;
    up_copy(p+10,(const unsigned char*)"S10   ",6);up_copy(p+16,(const unsigned char*)"G973FUP ",8);
    up_put(p+24,4,1);up_copy(p+28,(const unsigned char*)"S10 ",4);up_put(p+32,4,1);
}
static inline void up_checksum(unsigned char *p,unsigned len){p[9]=0;p[9]=(unsigned char)(0-up_sum(p,len));}
static inline int up_build(unsigned char *page,unsigned long long base,const struct up_identity *id,
                           const unsigned char *dsdt,unsigned dsdt_len)
{
    unsigned int index=0,mask;
    if(!page||!base||(base&4095)||base>~0ULL-UP_PAGE_BYTES||!up_identity_valid(id)||!dsdt||dsdt_len<36||dsdt_len>256||up_sum(dsdt,dsdt_len))return -1;
    if(dsdt[0]!='D'||dsdt[1]!='S'||dsdt[2]!='D'||dsdt[3]!='T'||
       ((unsigned)dsdt[4]|((unsigned)dsdt[5]<<8)|((unsigned)dsdt[6]<<16)|((unsigned)dsdt[7]<<24))!=dsdt_len)return -1;
    for(unsigned i=0;i<UP_PAGE_BYTES;i++)page[i]=0;
    mask=id->target_mask;while((mask&1)==0){index++;mask>>=1;}
    unsigned char *r=page+UP_RSDP,*x=page+UP_XSDT,*f=page+UP_FADT,*m=page+UP_MADT,*g=page+UP_GTDT;
    up_copy(page+UP_DSDT,dsdt,dsdt_len);
    up_copy(r,(const unsigned char*)"RSD PTR ",8);up_copy(r+9,(const unsigned char*)"S10   ",6);r[15]=2;
    up_put(r+20,4,36);up_put(r+24,8,base+UP_XSDT);r[8]=(unsigned char)(0-up_sum(r,20));r[32]=(unsigned char)(0-up_sum(r,36));
    up_header(x,"XSDT",60,1);up_put(x+36,8,base+UP_FADT);up_put(x+44,8,base+UP_MADT);up_put(x+52,8,base+UP_GTDT);up_checksum(x,60);
    up_header(f,"FACP",276,6);f[45]=2; /* mobile preferred power profile */
    if(base+UP_DSDT<=0xffffffffULL)up_put(f+40,4,base+UP_DSDT);
    up_put(f+112,4,1u<<20); /* HW_REDUCED_ACPI; no RESET_REG or low power advertising */
    f[131]=3;up_put(f+140,8,base+UP_DSDT);up_checksum(f,276); /* ARM boot arch zero: no PSCI claim */
    up_header(m,"APIC",148,5);
    m[44]=11;m[45]=80;up_put(m+48,4,index);up_put(m+52,4,0);up_put(m+56,4,1); /* one BSP enabled, UID0 */
    up_put(m+76,8,id->gicc);up_put(m+84,8,id->gicv);up_put(m+92,8,id->gich);up_put(m+100,4,25);up_put(m+112,8,id->affinity);
    m[124]=12;m[125]=24;up_put(m+132,8,id->gicd);m[144]=2;up_checksum(m,148);
    up_header(g,"GTDT",104,3);up_put(g+36,8,~0ULL);up_put(g+48,4,29);up_put(g+52,4,2);
    up_put(g+56,4,30);up_put(g+60,4,2);up_put(g+64,4,27);up_put(g+68,4,2);
    up_put(g+72,4,26);up_put(g+76,4,2);up_put(g+80,8,~0ULL); /* no hypervisor virtual timer claim */
    up_checksum(g,104);
    return 0;
}
#endif
