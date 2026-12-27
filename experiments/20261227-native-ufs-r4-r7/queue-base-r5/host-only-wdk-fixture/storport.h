#pragma once
#include <ntddk.h>
typedef struct {int unused;} PORT_CONFIGURATION_INFORMATION,*PPORT_CONFIGURATION_INFORMATION;
ULONG StorPortReadRegisterUlong(PVOID,PULONG);void StorPortWriteRegisterUlong(PVOID,PULONG,ULONG);
