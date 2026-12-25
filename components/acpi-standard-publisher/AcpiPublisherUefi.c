/* SPDX-License-Identifier: BSD-2-Clause-Patent
 * Reference library adapter only. No driver entry/auto-dispatch.
 */
#include <Uefi.h>
#include <Protocol/AcpiTable.h>
#include <Protocol/AcpiSystemDescriptionTable.h>
#include <Library/UefiBootServicesTableLib.h>
#include "AcpiPublisherCore.h"
typedef struct { EFI_ACPI_TABLE_PROTOCOL *Table; EFI_ACPI_SDT_PROTOCOL *Sdt; } Context;
static AWord Exists(void *c,AU32 sig,int *present) {
 Context *ctx=c;UINTN i,key;EFI_ACPI_SDT_HEADER *h;EFI_ACPI_TABLE_VERSION ver;EFI_STATUS st;
 *present=0;
 for(i=0;i<1024;++i){
  h=NULL;st=ctx->Sdt->GetAcpiTable(i,&h,&ver,&key);
  if(st==EFI_NOT_FOUND)return EFI_SUCCESS;
  if(st!=EFI_SUCCESS)return st;
  if(h==NULL || h->Length<ACPI_HEADER_LEN)return EFI_COMPROMISED_DATA;
  if(h->Signature==sig){*present=1;return EFI_SUCCESS;}
 }
 return EFI_ABORTED;
}
static AWord Install(void *c,const AByte *b,ASize n,AWord *key) {
 Context *ctx=c;
 /* Protocol contract copies the caller's validated bytes. */
 return ctx->Table->InstallAcpiTable(ctx->Table,(VOID *)(UINTN)b,n,key);
}
static AWord Uninstall(void *c,AWord key) {
 Context *ctx=c;return ctx->Table->UninstallAcpiTable(ctx->Table,key);
}
/* Must be called by an already-reviewed platform owner before OS handoff.
 * Caller must ensure sole publication owner, immutable validated table set,
 * approved platform policy, Boot Services availability and no concurrent
 * mutation of ACPI. This routine makes no claim to authenticate tables.
 */
EFI_STATUS EFIAPI PublishValidatedStandardFive(IN CONST ATable *Tables,IN UINTN Count,OUT AResult *Result) {
 Context ctx={0};AOps ops;EFI_STATUS s;
 if(Result==NULL)return EFI_INVALID_PARAMETER;
 Result->Code=ABadArgument;Result->FailedSignature=0;Result->PrimaryStatus=0;
 Result->RollbackStatus=0;Result->InstalledBeforeFailure=0;Result->Remaining=0;
 s=gBS->LocateProtocol(&gEfiAcpiTableProtocolGuid,NULL,(VOID **)&ctx.Table);
 if(s!=EFI_SUCCESS)return s;
 s=gBS->LocateProtocol(&gEfiAcpiSdtProtocolGuid,NULL,(VOID **)&ctx.Sdt);
 if(s!=EFI_SUCCESS)return s;
 if(ctx.Table==NULL||ctx.Sdt==NULL||ctx.Table->InstallAcpiTable==NULL||ctx.Table->UninstallAcpiTable==NULL||ctx.Sdt->GetAcpiTable==NULL)return EFI_UNSUPPORTED;
 ops.Context=&ctx;ops.Exists=Exists;ops.Install=Install;ops.Uninstall=Uninstall;
 *Result=AcpiPublishFive(Tables,Count,&ops);
 switch(Result->Code){
 case AOk:return EFI_SUCCESS;
 case AExisting:return EFI_ALREADY_STARTED;
 case AEnumerationFailed:case AInstallFailed:return (EFI_STATUS)Result->PrimaryStatus;
 case ARollbackFailed:return EFI_ABORTED;
 default:return EFI_COMPROMISED_DATA;
 }
}
