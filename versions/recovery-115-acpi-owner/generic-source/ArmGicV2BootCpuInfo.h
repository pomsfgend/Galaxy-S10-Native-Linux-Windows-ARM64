/* SPDX-License-Identifier: BSD-2-Clause-Patent
 * Boot-services-only informational snapshot from the initialized GICv2 owner.
 * This is not a security/permission protocol and does not operate hardware.
 */
#ifndef ARM_GIC_V2_BOOT_CPU_INFO_H
#define ARM_GIC_V2_BOOT_CPU_INFO_H
#include <Uefi.h>
#define ARM_GIC_V2_BOOT_CPU_INFO_REVISION 1U
typedef struct {
 UINT32 Revision;
 UINT32 Size;
 UINT64 Affinity;
 UINT32 InterfaceNumber;
 UINT32 Reserved;
} ARM_GIC_V2_BOOT_CPU_SNAPSHOT;
typedef struct _ARM_GIC_V2_BOOT_CPU_INFO_PROTOCOL ARM_GIC_V2_BOOT_CPU_INFO_PROTOCOL;
typedef EFI_STATUS (EFIAPI *ARM_GIC_V2_GET_BOOT_CPU_INFO)(
  IN CONST ARM_GIC_V2_BOOT_CPU_INFO_PROTOCOL *This,
  OUT ARM_GIC_V2_BOOT_CPU_SNAPSHOT *Snapshot);
struct _ARM_GIC_V2_BOOT_CPU_INFO_PROTOCOL {
 ARM_GIC_V2_GET_BOOT_CPU_INFO GetSnapshot;
};
extern EFI_GUID gArmGicV2BootCpuInfoProtocolGuid;
#endif
