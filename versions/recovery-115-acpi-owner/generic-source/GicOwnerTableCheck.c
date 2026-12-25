/* SPDX-License-Identifier: BSD-2-Clause-Patent */
#include "GicOwnerTableCheck.h"
static uint64_t le(const uint8_t*p,unsigned n){uint64_t v=0;for(unsigned i=0;i<n;i++)v|=(uint64_t)p[i]<<(8*i);return v;}
static int sumzero(const uint8_t*p,size_t n){uint8_t s=0;for(size_t i=0;i<n;i++)s=(uint8_t)(s+p[i]);return !s;}
TableSetState CheckOwnTableSet(const ATable e[ACPI_COUNT],const ATable a[ACPI_COUNT],uint64_t addr) {
 if(!e||!a)return TABLE_SET_INVALID;
 size_t count=0;for(size_t i=0;i<ACPI_COUNT;i++)if(a[i].Bytes)++count;
 if(!count)return TABLE_SET_EMPTY;
 if(count!=ACPI_COUNT||!addr)return TABLE_SET_INVALID;
 for(size_t i=0;i<ACPI_COUNT;i++){
  if(!e[i].Bytes||a[i].Size!=e[i].Size||a[i].Size<36||
    le(a[i].Bytes+4,4)!=a[i].Size||!sumzero(a[i].Bytes,a[i].Size))return TABLE_SET_INVALID;
  for(size_t j=0;j<a[i].Size;j++){
   /* Standard ACPI install protocol supplies FADT DSDT address(es) and checksum. */
   if(i==1&&(j==9||(j>=40&&j<44)||(j>=140&&j<148)))continue;
   if(a[i].Bytes[j]!=e[i].Bytes[j])return TABLE_SET_INVALID;
  }
 }
 if(a[1].Size<148||le(a[1].Bytes+140,8)!=addr)return TABLE_SET_INVALID;
 uint64_t legacy=le(a[1].Bytes+40,4);
 if(legacy&&((addr>0xffffffffULL)||legacy!=addr))return TABLE_SET_INVALID;
 return TABLE_SET_VALID;
}
int CheckAcpi2RootPointer(const uint8_t*p,size_t n){
 const char magic[]="RSD PTR ";
 if(!p||n!=36)return 0;
 for(unsigned i=0;i<8;i++)if(p[i]!=(uint8_t)magic[i])return 0;
 return p[15]>=2&&le(p+20,4)==n&&le(p+24,8)!=0&&sumzero(p,20)&&sumzero(p,n);
}
