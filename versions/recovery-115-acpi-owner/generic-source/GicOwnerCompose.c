/* SPDX-License-Identifier: BSD-2-Clause-Patent */
#include "GicOwnerCompose.h"
AcpiUpResult ComposeUpFromOwner(const AcpiUpTemplates *t,const AcpiBspIdentity *b,
 unsigned target,ATable v[ACPI_COUNT],uint8_t m[148],size_t *selected) {
 if(!m||target>7)return ACPI_UP_BAD_ARGUMENT;
 AcpiUpResult r=AcpiComposeUpFive(t,b,v,selected);
 if(r!=ACPI_UP_OK)return r;
 for(size_t i=0;i<148;i++)m[i]=v[2].Bytes[i];
 /* ACPI 6.4 §5.2.12.14: GICC CPU Interface Number, DWORD offset 4
    in the selected single GICC structure beginning after MADT header. */
 m[48]=(uint8_t)target;m[49]=m[50]=m[51]=0;m[9]=0;
 uint8_t sum=0;for(size_t i=0;i<148;i++)sum=(uint8_t)(sum+m[i]);m[9]=(uint8_t)(0-sum);
 v[2]=(ATable){m,148};
 return ACPI_UP_OK;
}
