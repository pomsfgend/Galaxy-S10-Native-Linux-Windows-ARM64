/* SPDX-License-Identifier: BSD-2-Clause-Patent
 * Original source: bounded, caller-supplied ACPI publication transaction.
 */
#ifndef ACPI_PUBLISHER_CORE_H
#define ACPI_PUBLISHER_CORE_H
#ifdef ACPI_CORE_HOST
#include <stddef.h>
#include <stdint.h>
typedef uint8_t AByte;
typedef uint32_t AU32;
typedef uintptr_t AWord;
typedef size_t ASize;
#else
#include <Uefi.h>
typedef UINT8 AByte;
typedef UINT32 AU32;
typedef UINTN AWord;
typedef UINTN ASize;
#endif
enum { ACPI_COUNT=5, ACPI_HEADER_LEN=36 };
#define ACPI_MAX_BYTES ((ASize)1048576)
#define ACPI_SIG(a,b,c,d) ((AU32)(a)|((AU32)(b)<<8)|((AU32)(c)<<16)|((AU32)(d)<<24))
typedef struct { const AByte *Bytes; ASize Size; } ATable;
typedef AWord (*AExists)(void *,AU32,int *);
typedef AWord (*AInstall)(void *,const AByte *,ASize,AWord *);
typedef AWord (*AUninstall)(void *,AWord);
typedef struct { void *Context; AExists Exists; AInstall Install; AUninstall Uninstall; } AOps;
typedef enum { AOk, ABadArgument, ABadTable, AUnexpectedTable, ADuplicate, AExisting, AEnumerationFailed, AInstallFailed, ARollbackFailed } ACode;
typedef struct { ACode Code; AU32 FailedSignature; AWord PrimaryStatus,RollbackStatus; ASize InstalledBeforeFailure,Remaining; } AResult;
AResult AcpiPublishFive(const ATable *Tables, ASize Count,const AOps *Ops);
#endif
