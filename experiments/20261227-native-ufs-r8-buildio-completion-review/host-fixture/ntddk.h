/* SPDX-License-Identifier: BSD-2-Clause; host fixture only. */
#pragma once
#include <stdint.h>
typedef int32_t NTSTATUS; typedef uint32_t ULONG; typedef void *PVOID; typedef uint8_t BOOLEAN;
#define TRUE ((BOOLEAN)1)
#define FALSE ((BOOLEAN)0)
#define STATUS_SUCCESS 0
#define STATUS_INVALID_PARAMETER (-1)
#define STATUS_NOT_SUPPORTED (-2)
#define STATUS_INVALID_BUFFER_SIZE (-3)
#define STATUS_DEVICE_CONFIGURATION_ERROR (-4)
#define NT_SUCCESS(a) ((a)>=0)