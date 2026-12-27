#pragma once
#include <ntddk.h>
typedef struct {int Dma32BitAddresses,Dma64BitAddresses;} PORT_CONFIGURATION_INFORMATION,*PPORT_CONFIGURATION_INFORMATION;typedef struct {int64_t QuadPart;} STOR_PHYSICAL_ADDRESS;
ULONG StorPortReadRegisterUlong(PVOID,PULONG);void StorPortWriteRegisterUlong(PVOID,PULONG,ULONG);PVOID StorPortGetUncachedExtension(PVOID,PPORT_CONFIGURATION_INFORMATION,ULONG);STOR_PHYSICAL_ADDRESS StorPortGetPhysicalAddress(PVOID,PVOID,PVOID,ULONG *);
