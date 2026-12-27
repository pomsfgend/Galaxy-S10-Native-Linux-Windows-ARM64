#pragma once
#include <ntddk.h>
ULONG StorPortReadRegisterUlong(PVOID,PULONG);void StorPortWriteRegisterUlong(PVOID,PULONG,ULONG);
