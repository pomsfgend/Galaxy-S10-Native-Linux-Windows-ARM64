/* SPDX-License-Identifier: BSD-2-Clause-Patent
 * Caller-controlled standard ACPI UP table selection/publication composition.
 */
#ifndef ACPI_UP_PUBLISHER_H
#define ACPI_UP_PUBLISHER_H
#include "AcpiPublisherCore.h"
#include "acpi_up_selector.h"
typedef struct { AcpiUpResult Selection; size_t SelectedMadt; AResult Publication; } AcpiUpPublication;
/* Returns the selected standard table data only; no protocol calls. */
AcpiUpResult AcpiComposeUpFive(const AcpiUpTemplates *Templates,const AcpiBspIdentity *Bsp,
                               ATable Tables[ACPI_COUNT],size_t *SelectedMadt);
/* Caller supplies normal publisher operations; no automatic invocation. */
AcpiUpPublication AcpiPublishUpWithOps(const AcpiUpTemplates *Templates,const AcpiBspIdentity *Bsp,
                                     const AOps *Ops);
#ifndef ACPI_CORE_HOST
/* Normal UEFI ACPI Table/SDT protocol entry; caller owns publication lifecycle. */
EFI_STATUS EFIAPI PublishValidatedStandardFive(IN CONST ATable *Tables,IN UINTN Count,OUT AResult *Result);
EFI_STATUS EFIAPI PublishValidatedUp(IN CONST AcpiUpTemplates *Templates,IN CONST AcpiBspIdentity *Bsp,
                                     OUT AcpiUpPublication *Result);
#endif
#endif
