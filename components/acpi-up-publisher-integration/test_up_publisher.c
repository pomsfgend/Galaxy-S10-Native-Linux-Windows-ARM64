/* SPDX-License-Identifier: BSD-2-Clause-Patent */
#include "AcpiUpPublisher.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static void put32(uint8_t *p,uint32_t n){for(unsigned i=0;i<4;i++)p[i]=(uint8_t)(n>>(8*i));}
static unsigned get32(const uint8_t *p){return (unsigned)p[0]|((unsigned)p[1]<<8)|((unsigned)p[2]<<16)|((unsigned)p[3]<<24);}
static void fix(uint8_t *p,size_t n){p[9]=0;uint8_t sum=0;for(size_t i=0;i<n;i++)sum=(uint8_t)(sum+p[i]);p[9]=(uint8_t)(0-sum);}
static AcpiBlob fixture(uint8_t *p,size_t n,const char *sig,uint8_t rev){memset(p,0,n);memcpy(p,sig,4);put32(p+4,(uint32_t)n);p[8]=rev;fix(p,n);return (AcpiBlob){p,n};}
static const AU32 signatures[]={ACPI_SIG('D','S','D','T'),ACPI_SIG('F','A','C','P'),ACPI_SIG('A','P','I','C'),ACPI_SIG('G','T','D','T'),ACPI_SIG('P','P','T','T')};
typedef struct {unsigned exists,installs,uninstalls,fail_at,rollback_fail_at,existing;const uint8_t *expected_madt; } Mock;
static AWord exists(void *ctx,AU32 s,int *p){Mock *m=ctx;assert(m->exists<5&&s==signatures[m->exists]);*p=(++m->exists==m->existing);return 0;}
static AWord install(void *ctx,const AByte *p,ASize n,AWord *k){Mock *m=ctx;assert(m->installs<5&&get32(p)==signatures[m->installs]&&get32(p+4)==n);if(m->installs==2)assert(p==m->expected_madt);if(++m->installs==m->fail_at)return 7;*k=m->installs;return 0;}
static AWord uninstall(void *ctx,AWord k){Mock *m=ctx;assert(k==m->fail_at-1-m->uninstalls);return ++m->uninstalls==m->rollback_fail_at?9:0;}
int main(void){
 uint8_t raw[12][276];AcpiUpTemplates t={0};AcpiBspIdentity b={0x13,0};
 t.dsdt=fixture(raw[0],70,"DSDT",2);t.pptt=fixture(raw[1],116,"PPTT",3);t.gtdt=fixture(raw[2],104,"GTDT",3);t.fadt=fixture(raw[3],276,"FACP",6);
 for(unsigned i=0;i<8;i++){uint8_t *p=raw[i+4];t.madt[i]=fixture(p,148,"APIC",5);p[44]=11;p[45]=80;p[124]=12;p[125]=24;put32(p+56,1);p[112]=(uint8_t)(0x10+i);fix(p,148);}
 Mock m={0};m.expected_madt=raw[7];AOps ops={&m,exists,install,uninstall};AcpiUpPublication r=AcpiPublishUpWithOps(&t,&b,&ops);
 assert(r.Selection==ACPI_UP_OK&&r.SelectedMadt==3&&r.Publication.Code==AOk&&r.Publication.Remaining==5&&m.exists==5&&m.installs==5);
 m=(Mock){0};m.expected_madt=raw[7];m.fail_at=4;r=AcpiPublishUpWithOps(&t,&b,&ops);
 assert(r.Publication.Code==AInstallFailed&&r.Publication.InstalledBeforeFailure==3&&r.Publication.Remaining==0&&m.uninstalls==3&&r.Publication.PrimaryStatus==7);
 m=(Mock){0};m.expected_madt=raw[7];m.fail_at=4;m.rollback_fail_at=2;r=AcpiPublishUpWithOps(&t,&b,&ops);
 assert(r.Publication.Code==ARollbackFailed&&r.Publication.Remaining==1&&r.Publication.RollbackStatus==9&&m.uninstalls==3);
 m=(Mock){0};m.existing=2;r=AcpiPublishUpWithOps(&t,&b,&ops);assert(r.Publication.Code==AExisting&&m.installs==0&&m.exists==2);
 m=(Mock){0};b.affinity=0x99;r=AcpiPublishUpWithOps(&t,&b,&ops);assert(r.Selection==ACPI_UP_NO_MATCH&&r.SelectedMadt==SIZE_MAX&&m.exists==0&&m.installs==0);
 b.affinity=0x13;raw[3][40]=1;fix(raw[3],276);r=AcpiPublishUpWithOps(&t,&b,&ops);assert(r.Selection==ACPI_UP_OK&&r.Publication.Code==ABadTable&&m.exists==0&&m.installs==0);
 puts("PASS: synthetic selector + real publisher order, selected MADT, reverse rollback/failure, existing table, unknown affinity, FADT linkage template");return 0;
}
