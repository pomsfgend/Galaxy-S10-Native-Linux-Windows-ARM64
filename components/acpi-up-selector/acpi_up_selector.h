#ifndef ACPI_UP_SELECTOR_H
#define ACPI_UP_SELECTOR_H
#include <stddef.h>
#include <stdint.h>
typedef struct { const uint8_t *bytes; size_t length; } AcpiBlob;
/* MPIDR affinity is supplied by the normal platform CPU identity owner:
   only Aff3 and Aff2:0, no MPIDR register flags. UID is the ACPI UP UID. */
typedef struct { uint64_t affinity; uint32_t uid; } AcpiBspIdentity;
typedef struct { AcpiBlob dsdt,pptt,gtdt,fadt; AcpiBlob madt[8]; } AcpiUpTemplates;
typedef enum { ACPI_UP_OK=0, ACPI_UP_BAD_ARGUMENT, ACPI_UP_BAD_TABLE, ACPI_UP_NO_MATCH, ACPI_UP_AMBIGUOUS } AcpiUpResult;
AcpiUpResult acpi_up_select(const AcpiUpTemplates *set,const AcpiBspIdentity *bsp,size_t *madt_index);
#endif
