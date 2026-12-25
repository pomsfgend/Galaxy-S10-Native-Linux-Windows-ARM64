/* SPDX-License-Identifier: BSD-2-Clause-Patent
 * Explicit library entry only; no driver dispatch or hardware operation.
 */
#include "AcpiUpPublisher.h"
EFI_STATUS EFIAPI PublishValidatedUp(IN CONST AcpiUpTemplates *t,IN CONST AcpiBspIdentity *b,OUT AcpiUpPublication *r){
 if(!r)return EFI_INVALID_PARAMETER;
 *r=(AcpiUpPublication){ACPI_UP_BAD_ARGUMENT,SIZE_MAX,{ABadArgument,0,0,0,0,0}};
 ATable tables[ACPI_COUNT];
 r->Selection=AcpiComposeUpFive(t,b,tables,&r->SelectedMadt);
 if(r->Selection==ACPI_UP_NO_MATCH)return EFI_NOT_FOUND;
 if(r->Selection==ACPI_UP_BAD_ARGUMENT)return EFI_INVALID_PARAMETER;
 if(r->Selection!=ACPI_UP_OK)return EFI_COMPROMISED_DATA;
 return PublishValidatedStandardFive(tables,ACPI_COUNT,&r->Publication);
}
