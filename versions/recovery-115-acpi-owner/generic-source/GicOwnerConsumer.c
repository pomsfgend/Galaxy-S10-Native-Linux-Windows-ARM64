/* SPDX-License-Identifier: BSD-2-Clause-Patent
 * Explicit caller only; no automatic registration or boot.
 */
#include <Uefi.h>
#include <Protocol/ArmGicV2BootCpuInfo.h>
#include <Library/ArmLib.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/GicV2BootCpuTarget.h>
#include "GicOwnerCompose.h"
EFI_STATUS EFIAPI ComposeWindowsAcpiFromGicOwner(IN CONST AcpiUpTemplates *Templates,
 OUT ATable Tables[ACPI_COUNT],OUT UINT8 Madt[148],OUT UINTN *Selected) {
 ARM_GIC_V2_BOOT_CPU_INFO_PROTOCOL *Info=NULL;
 ARM_GIC_V2_BOOT_CPU_SNAPSHOT Snapshot={0};
 EFI_STATUS Status;
 if(!Templates||!Tables||!Madt||!Selected)return EFI_INVALID_PARAMETER;
 Status=gBS->LocateProtocol(&gArmGicV2BootCpuInfoProtocolGuid,NULL,(VOID**)&Info);
 if(EFI_ERROR(Status))return Status;
 if(!Info||!Info->GetSnapshot)return EFI_NOT_READY;
 Status=Info->GetSnapshot(Info,&Snapshot);
 if(EFI_ERROR(Status))return Status;
 if(Snapshot.Revision!=ARM_GIC_V2_BOOT_CPU_INFO_REVISION||
    Snapshot.Size!=sizeof(Snapshot)||Snapshot.Reserved||Snapshot.InterfaceNumber>7||
    Snapshot.Affinity!=GicV2MpidrAffinity(ArmReadMpidr()))return EFI_COMPROMISED_DATA;
 AcpiBspIdentity Bsp={Snapshot.Affinity,0};
 size_t Index;
 AcpiUpResult R=ComposeUpFromOwner(Templates,&Bsp,Snapshot.InterfaceNumber,Tables,Madt,&Index);
 if(R!=ACPI_UP_OK)return EFI_COMPROMISED_DATA;
 *Selected=(UINTN)Index;
 return EFI_SUCCESS;
}


EFI_STATUS EFIAPI PublishWindowsAcpiFromGicOwner(IN CONST AcpiUpTemplates *Templates,OUT AResult *Result) {
 ATable Tables[ACPI_COUNT];UINT8 Madt[148];UINTN Selected;
 EFI_STATUS Status;
 if(!Result)return EFI_INVALID_PARAMETER;
 *Result=(AResult){ABadArgument,0,0,0,0,0};
 Status=ComposeWindowsAcpiFromGicOwner(Templates,Tables,Madt,&Selected);
 if(EFI_ERROR(Status))return Status;
 return PublishValidatedStandardFive(Tables,ACPI_COUNT,Result);
}
