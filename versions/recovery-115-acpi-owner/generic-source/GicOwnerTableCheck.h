/* SPDX-License-Identifier: BSD-2-Clause-Patent */
#ifndef GIC_OWNER_TABLE_CHECK_H
#define GIC_OWNER_TABLE_CHECK_H
#include "GicOwnerCompose.h"
typedef enum { TABLE_SET_EMPTY, TABLE_SET_VALID, TABLE_SET_INVALID } TableSetState;
/* Only own five-table bundle, not a generic Windows requirement. */
TableSetState CheckOwnTableSet(const ATable Expected[ACPI_COUNT],
 const ATable Observed[ACPI_COUNT],uint64_t DsdtAddress);
int CheckAcpi2RootPointer(const uint8_t *Bytes,size_t Length);
#endif
