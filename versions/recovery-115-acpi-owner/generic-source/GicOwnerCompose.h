/* SPDX-License-Identifier: BSD-2-Clause-Patent
 * Pure standard ACPI GICC metadata composition; never touches hardware.
 */
#ifndef GIC_OWNER_COMPOSE_H
#define GIC_OWNER_COMPOSE_H
#include "../AcpiUpPublisherLib/AcpiUpPublisher.h"
AcpiUpResult ComposeUpFromOwner(const AcpiUpTemplates *Templates,const AcpiBspIdentity *Bsp,
 unsigned InterfaceNumber,ATable Tables[ACPI_COUNT],uint8_t Madt[148],size_t *Selected);
#endif
