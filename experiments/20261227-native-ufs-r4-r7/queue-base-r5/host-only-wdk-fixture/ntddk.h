#pragma once
#include <stdint.h>
#include <stddef.h>
typedef int32_t NTSTATUS;typedef uint8_t BOOLEAN,*PUCHAR;typedef uint32_t ULONG,*PULONG;typedef void *PVOID;typedef uintptr_t ULONG_PTR;
#define TRUE 1
#define FALSE 0
#define STATUS_SUCCESS 0
#define STATUS_INVALID_PARAMETER (-1)
#define PASSIVE_LEVEL 0
unsigned KeGetCurrentIrql(void);void KeMemoryBarrier(void);
