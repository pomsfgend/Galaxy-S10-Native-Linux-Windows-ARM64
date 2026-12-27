#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <stdio.h>
#include <assert.h>
typedef uint8_t u8;typedef uint32_t u32;typedef uint64_t u64;typedef size_t N;typedef int Status;
#define OK 0
#define BAD 1
#define UNSUPPORTED 2
#define copy memcpy
#include "acpi111.h"
typedef struct {u32 revision,size;u64 affinity;u32 cpu_if,reserved;} CpuState;
enum { ROOT=0, XSDT=64, FADT=160, MADT=448, GTDT=608, PPTT=720, SSDT=848, DSDT=1024, PAGE=4096 };
static u64 le(const u8 *p,unsigned n){u64 x=0;for(unsigned i=0;i<n;++i)x|=(u64)p[i]<<(8*i);return x;}
static void wr(u8 *p,u64 x,unsigned n) {
    while(n--) { *p++=(u8)x; x>>=8; }
}
static void seal(u8 *p,N n,N off) {
    unsigned sum=0; N i;
    p[off]=0;
    for(i=0;i<n;++i) sum+=p[i];
    p[off]=(u8)(0u-sum);
}
static void clear_bytes(void *buf,N n) {
    volatile u8 *d=buf;
    while(n--) *d++=0;
}
static Status compose(u8 *page,u64 base,const CpuState *v) {
    static const u32 gsiv[4]={29,30,27,26};
    unsigned i; const u8 *m=0;
    /* Exact original reviewed UP template only. No added CPU or timers. */
    if(sizeof(tpl_GTDT)!=104 || le(tpl_GTDT+96,4) ||
       !(le(tpl_FACP+112,4)&(1u<<20)) || le(tpl_FACP+129,2) ||
       le(tpl_SSDT+78,1)!=0) return UNSUPPORTED;
    for(i=0;i<4;i++) if(le(tpl_GTDT+48+8*i,4)!=gsiv[i] ||
                         le(tpl_GTDT+52+8*i,4)!=2) return BAD;
    if(!base || (base&4095) || base>~(u64)0-PAGE || v->cpu_if>7) return BAD;
    for(i=0;i<8;i++) if(le(tpl_madt[i]+112,8)==v->affinity) {
        if(m) return BAD;
        m=tpl_madt[i];
    }
    if(!m) return UNSUPPORTED;
    if(m[44]!=11 || m[45]!=80 || le(m+52,4)!=0 || !(le(m+56,4)&1) ||
       m[124]!=12 || m[125]!=24 || m[144]!=2 || le(m+76,8)!=0x10102000 ||
       le(m+84,8)!=0x10106000 || le(m+92,8)!=0x10104000 ||
       le(m+132,8)!=0x10101000) return BAD;
    clear_bytes(page,PAGE);
    copy(page+DSDT,tpl_DSDT,sizeof(tpl_DSDT));
    copy(page+SSDT,tpl_SSDT,sizeof(tpl_SSDT));
    copy(page+PPTT,tpl_PPTT,sizeof(tpl_PPTT));
    copy(page+GTDT,tpl_GTDT,sizeof(tpl_GTDT));
    copy(page+MADT,m,148);
    wr(page+MADT+48,v->cpu_if,4);
    seal(page+MADT,148,9);
    copy(page+FADT,tpl_FACP,sizeof(tpl_FACP));
    wr(page+FADT+40,base+DSDT<=0xffffffffULL?base+DSDT:0,4);
    wr(page+FADT+140,base+DSDT,8);
    seal(page+FADT,sizeof(tpl_FACP),9);
    copy(page+XSDT,"XSDT",4); wr(page+XSDT+4,76,4); page[XSDT+8]=1;
    copy(page+XSDT+10,tpl_FACP+10,26);
    wr(page+XSDT+36,base+FADT,8);
    wr(page+XSDT+44,base+MADT,8);
    wr(page+XSDT+52,base+GTDT,8);
    wr(page+XSDT+60,base+PPTT,8);
    wr(page+XSDT+68,base+SSDT,8);
    seal(page+XSDT,76,9);
    copy(page,"RSD PTR ",8); copy(page+9,tpl_FACP+10,6); page[15]=2;
    wr(page+20,36,4); wr(page+24,base+XSDT,8);
    seal(page,20,8); seal(page,36,32);
    return OK;
}

static void sumz(const u8 *p,N n){unsigned s=0;while(n--)s+=*p++;assert((s&255)==0);}
int main(void){u8 page[PAGE];CpuState v={1,sizeof(v),0,0,0};
 for(unsigned i=0;i<8;i++){v.affinity=le(tpl_madt[i]+112,8);v.cpu_if=i;for(unsigned j=0;j<2;j++){u64 base=j?0x100000000ULL:0x100000;assert(compose(page,base,&v)==OK);assert(le(page+FADT+40,4)==(j?0:base+DSDT));assert(le(page+FADT+140,8)==base+DSDT);assert(le(page+MADT+48,4)==i);sumz(page,20);sumz(page,36);sumz(page+FADT,sizeof(tpl_FACP));sumz(page+MADT,148);sumz(page+XSDT,76);}}
 v.affinity=0xffffffffULL;assert(compose(page,0x100000,&v)==UNSUPPORTED);v.affinity=le(tpl_madt[0]+112,8);assert(compose(page,3,&v)==BAD);v.cpu_if=8;assert(compose(page,0x100000,&v)==BAD);puts("16 synthetic UP/low-high compositions + 3 rejected inputs PASS");return 0;}
