#ifndef TEST_NTDDK_H
#define TEST_NTDDK_H
#include <stdint.h>
#include <stddef.h>
typedef int32_t NTSTATUS; typedef void *PVOID; typedef uintptr_t ULONG_PTR; typedef uint32_t ULONG;
#define STATUS_SUCCESS 0
#define STATUS_INVALID_PARAMETER (-1)
#define STATUS_NOT_SUPPORTED (-2)
#define STATUS_INSUFFICIENT_RESOURCES (-3)
#define STATUS_DATA_ERROR (-4)
#define STATUS_DEVICE_CONFIGURATION_ERROR (-5)
#endif
