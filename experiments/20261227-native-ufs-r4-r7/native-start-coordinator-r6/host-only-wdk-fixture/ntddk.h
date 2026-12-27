#pragma once
#include <stdint.h>
#include <stddef.h>
typedef int32_t NTSTATUS;typedef uint8_t BOOLEAN,*PUCHAR;typedef uint32_t ULONG,*PULONG;typedef void *PVOID;typedef uintptr_t ULONG_PTR;
#define TRUE 1
#define FALSE 0
#define STATUS_SUCCESS 0
#define STATUS_INVALID_PARAMETER (-1)
#define STATUS_NOT_SUPPORTED (-2)
#define STATUS_INSUFFICIENT_RESOURCES (-3)
#define STATUS_DATA_ERROR (-4)
#define STATUS_DEVICE_CONFIGURATION_ERROR (-5)
#define PASSIVE_LEVEL 0
unsigned KeGetCurrentIrql(void);void KeMemoryBarrier(void);
