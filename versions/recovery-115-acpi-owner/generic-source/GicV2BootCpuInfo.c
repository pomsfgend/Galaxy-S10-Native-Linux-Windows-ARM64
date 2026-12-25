/* SPDX-License-Identifier: BSD-2-Clause-Patent
 * Owner-only data publication; receives the driver's existing CpuTarget.
 * No MMIO, interrupt routing, trust, memory map or reset operations.
 */
#include <Uefi.h>
#include <Protocol/ArmGicV2BootCpuInfo.h>
#include <Library/ArmLib.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/GicV2BootCpuTarget.h>
STATIC ARM_GIC_V2_BOOT_CPU_SNAPSHOT mSnapshot;
STATIC BOOLEAN mReady;
STATIC EFI_STATUS EFIAPI GetSnapshot(IN CONST ARM_GIC_V2_BOOT_CPU_INFO_PROTOCOL *This,
 OUT ARM_GIC_V2_BOOT_CPU_SNAPSHOT *Snapshot);
STATIC ARM_GIC_V2_BOOT_CPU_INFO_PROTOCOL mInfo={GetSnapshot};
STATIC EFI_STATUS EFIAPI GetSnapshot(IN CONST ARM_GIC_V2_BOOT_CPU_INFO_PROTOCOL *This,
 OUT ARM_GIC_V2_BOOT_CPU_SNAPSHOT *Snapshot) {
 if(This!=&mInfo||!Snapshot)return EFI_INVALID_PARAMETER;
 if(!mReady)return EFI_NOT_READY;
 *Snapshot=mSnapshot;
 return EFI_SUCCESS;
}
EFI_STATUS EFIAPI PublishGicV2BootCpuInfo(IN EFI_HANDLE ImageHandle,IN UINT32 CpuTarget) {
 UINT32 Index;
 EFI_STATUS Status;
 if(!ImageHandle)return EFI_INVALID_PARAMETER;
 if(mReady)return EFI_ALREADY_STARTED;
 if(!GicV2TargetIndex(CpuTarget,&Index))return EFI_NOT_READY;
 mSnapshot=(ARM_GIC_V2_BOOT_CPU_SNAPSHOT){ARM_GIC_V2_BOOT_CPU_INFO_REVISION,
  sizeof(mSnapshot),GicV2MpidrAffinity(ArmReadMpidr()),Index,0};
 mReady=TRUE;
 Status=gBS->InstallMultipleProtocolInterfaces(&ImageHandle,&gArmGicV2BootCpuInfoProtocolGuid,&mInfo,NULL);
 if(EFI_ERROR(Status))mReady=FALSE;
 return Status;
}
