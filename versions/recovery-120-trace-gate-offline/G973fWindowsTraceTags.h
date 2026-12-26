#pragma once
#include <Uefi.h>
/* Reserved selected-Windows tag range; serialized ring accepts 1..255 only. */
#define R120_TRACE_GPT 200U
STATIC_ASSERT(R120_TRACE_GPT>0&&R120_TRACE_GPT<=255,"valid bounded trace tag");
#define R120_TRACE_BCD_BOOTMGR 201U
STATIC_ASSERT(R120_TRACE_BCD_BOOTMGR>0&&R120_TRACE_BCD_BOOTMGR<=255,"valid bounded trace tag");
#define R120_TRACE_ACPI 202U
STATIC_ASSERT(R120_TRACE_ACPI>0&&R120_TRACE_ACPI<=255,"valid bounded trace tag");
#define R120_TRACE_BDS_OPTION 203U
STATIC_ASSERT(R120_TRACE_BDS_OPTION>0&&R120_TRACE_BDS_OPTION<=255,"valid bounded trace tag");
#define R120_TRACE_RECHECK 204U
STATIC_ASSERT(R120_TRACE_RECHECK>0&&R120_TRACE_RECHECK<=255,"valid bounded trace tag");
#define R120_TRACE_RETURN 205U
STATIC_ASSERT(R120_TRACE_RETURN>0&&R120_TRACE_RETURN<=255,"valid bounded trace tag");
