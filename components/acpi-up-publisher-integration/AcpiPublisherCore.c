/* SPDX-License-Identifier: BSD-2-Clause-Patent */
#include "AcpiPublisherCore.h"
static const AU32 Order[ACPI_COUNT] = {
 ACPI_SIG('D','S','D','T'), ACPI_SIG('F','A','C','P'),
 ACPI_SIG('A','P','I','C'), ACPI_SIG('G','T','D','T'), ACPI_SIG('P','P','T','T')
};
static AU32 Read32(const AByte *p) {
 return (AU32)p[0] | ((AU32)p[1]<<8) | ((AU32)p[2]<<16) | ((AU32)p[3]<<24);
}
static int Checksum(const AByte *p,ASize n) {
 AByte sum=0; ASize i; for(i=0;i<n;++i) sum=(AByte)(sum+p[i]); return sum==0;
}
static int Zero(const AByte *p,ASize n) {
 ASize i; for(i=0;i<n;++i) if(p[i]) return 0; return 1;
}
AResult AcpiPublishFive(const ATable *t,ASize count,const AOps *o) {
 AResult r={AOk,0,0,0,0,0};
 const ATable *sorted[ACPI_COUNT]={0}; AWord keys[ACPI_COUNT]={0};
 ASize i,j; int present; AU32 sig; AWord st;
 if(!t || count!=ACPI_COUNT || !o || !o->Exists || !o->Install || !o->Uninstall) {
  r.Code=ABadArgument;return r;
 }
 /* Complete structural preflight before querying or mutating protocol state.
  * Caller must authenticate/approve exact table content out of band.
  */
 for(i=0;i<count;++i) {
  if(!t[i].Bytes || t[i].Size<ACPI_HEADER_LEN || t[i].Size>ACPI_MAX_BYTES) {r.Code=ABadTable;return r;}
  sig=Read32(t[i].Bytes);r.FailedSignature=sig;
  if(Read32(t[i].Bytes+4)!=t[i].Size || !Checksum(t[i].Bytes,t[i].Size)) {r.Code=ABadTable;return r;}
  for(j=0;j<ACPI_COUNT && Order[j]!=sig;++j) {}
  if(j==ACPI_COUNT){r.Code=AUnexpectedTable;return r;}
  if(sorted[j]){r.Code=ADuplicate;return r;}
  /* This specific standard-table set requires a modern FADT template
   * with zero DSDT address fields. Protocol supplies runtime linkage.
   * Check only ACPI-format pointer fields, never touch hardware.
   */
  if(j==1 && (t[i].Size<148 || !Zero(t[i].Bytes+40,4) || !Zero(t[i].Bytes+140,8))) {r.Code=ABadTable;return r;}
  sorted[j]=&t[i];
 }
 for(i=0;i<ACPI_COUNT;++i) {
  r.FailedSignature=Order[i];present=0;
  st=o->Exists(o->Context,Order[i],&present);
  if(st){r.Code=AEnumerationFailed;r.PrimaryStatus=st;return r;}
  if(present){r.Code=AExisting;return r;}
 }
 for(i=0;i<ACPI_COUNT;++i) {
  st=o->Install(o->Context,sorted[i]->Bytes,sorted[i]->Size,&keys[i]);
  if(st){
   r.Code=AInstallFailed;r.FailedSignature=Order[i];r.PrimaryStatus=st;
   r.InstalledBeforeFailure=i;r.Remaining=i;
   while(i>0){--i;st=o->Uninstall(o->Context,keys[i]);if(st){if(!r.RollbackStatus)r.RollbackStatus=st;r.Code=ARollbackFailed;}else --r.Remaining;}
   return r;
  }
 }
 r.FailedSignature=0;r.Remaining=ACPI_COUNT;return r;
}
