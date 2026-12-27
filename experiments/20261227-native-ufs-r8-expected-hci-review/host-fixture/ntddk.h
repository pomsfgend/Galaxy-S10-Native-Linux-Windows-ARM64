/* SPDX-License-Identifier: BSD-2-Clause; host fixture only. */
#pragma once
#include <stddef.h>
#include <stdint.h>
typedef int32_t NTSTATUS;typedef void *PVOID;typedef uint32_t ULONG,*PULONG;typedef uint8_t *PUCHAR;typedef uintptr_t ULONG_PTR;
#define STATUS_SUCCESS 0
#define STATUS_INVALID_PARAMETER (-1)
#define STATUS_DEVICE_CONFIGURATION_ERROR (-2)
#define NT_SUCCESS(a) ((a)>=0)
