/* SPDX-License-Identifier: BSD-2-Clause-Patent */
#include "AcpiUpPublisher.h"
AcpiUpResult AcpiComposeUpFive(const AcpiUpTemplates *t,const AcpiBspIdentity *b,ATable v[ACPI_COUNT],size_t *index){
 if(!index)return ACPI_UP_BAD_ARGUMENT;
 *index=SIZE_MAX;
 if(!v)return ACPI_UP_BAD_ARGUMENT;
 for(size_t i=0;i<ACPI_COUNT;i++)v[i]=(ATable){0,0};
 AcpiUpResult s=acpi_up_select(t,b,index);
 if(s!=ACPI_UP_OK)return s;
 const AcpiBlob ordered[ACPI_COUNT]={t->dsdt,t->fadt,t->madt[*index],t->gtdt,t->pptt};
 for(size_t i=0;i<ACPI_COUNT;i++)v[i]=(ATable){ordered[i].bytes,ordered[i].length};
 return s;
}
AcpiUpPublication AcpiPublishUpWithOps(const AcpiUpTemplates *t,const AcpiBspIdentity *b,const AOps *ops){
 AcpiUpPublication r={ACPI_UP_BAD_ARGUMENT,SIZE_MAX,{ABadArgument,0,0,0,0,0}};
 ATable tables[ACPI_COUNT];
 r.Selection=AcpiComposeUpFive(t,b,tables,&r.SelectedMadt);
 if(r.Selection==ACPI_UP_OK)r.Publication=AcpiPublishFive(tables,ACPI_COUNT,ops);
 return r;
}
