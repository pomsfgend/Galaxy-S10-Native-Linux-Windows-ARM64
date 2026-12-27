/* SPDX-License-Identifier: BSD-2-Clause */
/* Host only test stand-ins. Never used with ARM64 WDK build. */
#pragma once
#include <stdint.h>
typedef int32_t NTSTATUS; typedef uint32_t ULONG; typedef void *PVOID;
#define STATUS_SUCCESS 0
#define STATUS_INVALID_PARAMETER (-1)
#define STATUS_NOT_SUPPORTED (-2)
#define STATUS_INVALID_BUFFER_SIZE (-3)
#define STATUS_DEVICE_CONFIGURATION_ERROR (-4)