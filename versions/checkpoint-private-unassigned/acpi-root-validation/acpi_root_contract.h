#ifndef G973F_ACPI_ROOT_CONTRACT_H
#define G973F_ACPI_ROOT_CONTRACT_H
#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
/* Callback must prove range is in one ACPI-reclaim/NVS descriptor before
 * exposing a pointer; no MMIO, guessed addresses or page-map changes. */
typedef const uint8_t *(*g973f_acpi_map)(void *,uint64_t,size_t);
enum g973f_acpi_root_result {
 G973F_ACPI_ROOT_OK=0, G973F_ACPI_ROOT_INPUT, G973F_ACPI_ROOT_RSDP,
 G973F_ACPI_ROOT_XSDT, G973F_ACPI_ROOT_ENTRY, G973F_ACPI_ROOT_DUPLICATE,
 G973F_ACPI_ROOT_MISSING, G973F_ACPI_ROOT_FADT
};
static uint32_t ar32(const uint8_t *p){return (uint32_t)p[0]|((uint32_t)p[1]<<8)|((uint32_t)p[2]<<16)|((uint32_t)p[3]<<24);}
static uint64_t ar64(const uint8_t *p){return ar32(p)|((uint64_t)ar32(p+4)<<32);}
static bool arsig(const uint8_t *p,const char *s,size_t n){if(!p)return false;for(size_t i=0;i<n;++i)if(p[i]!=(uint8_t)s[i])return false;return true;}
static bool arsum(const uint8_t *p,size_t n){uint8_t sum=0;if(!p)return false;for(size_t i=0;i<n;++i)sum+=(uint8_t)p[i];return sum==0;}
static const uint8_t *artable(g973f_acpi_map map,void *ctx,uint64_t a,size_t max,uint32_t *len){
 const uint8_t *p=map(ctx,a,36);if(!p)return NULL;
 uint32_t n=ar32(p+4);if(n<36||n>max)return NULL;
 p=map(ctx,a,n);if(!p||!arsum(p,n))return NULL;*len=n;return p;
}
/* expected[] = installed DSDT, FADT, MADT, GTDT addresses, not draft blobs.
 * UP is valid; this validates OS discovery only, not secondary startup. */
static enum g973f_acpi_root_result g973f_acpi_root_validate(
 g973f_acpi_map map,void *ctx,uint64_t rsdp,const uint64_t expected[4]){
 if(!map||!rsdp||!expected)return G973F_ACPI_ROOT_INPUT;
 for(unsigned i=0;i<4;i++){if(!expected[i])return G973F_ACPI_ROOT_INPUT;
  for(unsigned j=0;j<i;j++)if(expected[i]==expected[j])return G973F_ACPI_ROOT_INPUT;}
 const uint8_t *r=map(ctx,rsdp,36);
 if(!r||!arsig(r,"RSD PTR ",8)||r[15]<2||!arsum(r,20))return G973F_ACPI_ROOT_RSDP;
 uint32_t n=ar32(r+20);uint64_t xa=ar64(r+24);
 if(n<36||n>4096||!xa||!arsum(map(ctx,rsdp,n),n))return G973F_ACPI_ROOT_RSDP;
 const uint8_t *x=artable(map,ctx,xa,4096,&n);
 if(!x||!arsig(x,"XSDT",4)||(n-36)%8!=0)return G973F_ACPI_ROOT_XSDT;
 unsigned seen=0;
 static const char *sig[4]={"DSDT","FACP","APIC","GTDT"};
 for(uint32_t i=36;i<n;i+=8){
  uint64_t a=ar64(x+i);if(!a||a==xa||a==rsdp||a==expected[0])return G973F_ACPI_ROOT_ENTRY;
  for(uint32_t j=36;j<i;j+=8)if(ar64(x+j)==a)return G973F_ACPI_ROOT_DUPLICATE;
  uint32_t len;const uint8_t *p=artable(map,ctx,a,1024*1024,&len);
  if(!p)return G973F_ACPI_ROOT_ENTRY;
  for(unsigned j=0;j<4;j++) if(arsig(p,sig[j],4)){
   if(j==0||a!=expected[j]||(seen&(1u<<j)))return G973F_ACPI_ROOT_DUPLICATE;
   seen|=1u<<j;
   if(j==1 && (len<148||ar64(p+140)!=expected[0]))return G973F_ACPI_ROOT_FADT;
  }
 }
 if(seen!=14)return G973F_ACPI_ROOT_MISSING;
 uint32_t dl;const uint8_t *dsdt=artable(map,ctx,expected[0],1024*1024,&dl);
 if(!dsdt||!arsig(dsdt,"DSDT",4))return G973F_ACPI_ROOT_FADT;
 return G973F_ACPI_ROOT_OK;
}
#endif
