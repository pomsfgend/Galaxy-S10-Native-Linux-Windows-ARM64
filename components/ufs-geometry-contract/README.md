# G973F Windows storage: source-level gap and offline geometry contract

Pinned reference: wu4nk/exynos-woa 55d548042a3078640c380923e1a9d7067f753f4e. Actual device SM-G973F; Windows partitions #37 ESP and #39 OS, logical sector 4096 B.

| Area | Evidence | Required normal engineering work |
|---|---|---|
| Build type/API | Reference Exynos9820Ufs.c L5178 accesses Adapter->WorkspaceFirmwareReserved in optional cached-bounce path; prior WDK compile diagnostic establishes missing internal member. Not a Windows SDK typedef or missing published API. | The existing documented Beyond1 profile already resolved compiler mismatch with original pinned source unchanged (verified WDK ARM64 compiler proof). Object RC0, 125668 bytes, SHA256 8BDAA48D044B36153ED01E947AE40979527DCAB8BAA6C63395F98F601E59793C. Default profile fails. This compiler success does not validate target runtime ownership or layout. |
| Layout | Pinned build-ufs.ps1 warns against cross-board use; reference Beyond1Dual partition positions differ. | Use actual LUN geometry, disk/partition identity by GUID from validated GPT, not numbered partition assumptions. Native Windows disk class/partition management handles standard GPT. Do not claim existing author fence is compatible. |
| 4Kn | Exact measured capacity 127943049216 B, 31236096 sectors. OS partition length 99999547392 B, 24413952 sectors, inclusive LBA 5986560–30400511. | Report truthful logical and physical access alignment and capacity; no 512-byte assumptions. Offline geometry test checks bounds, duplication, overlap, overflow, GUIDs and CRC proof flags. |
| Runtime | Reference INF labels the boot-start SCSI miniport Read-Only; existing documented source build proof states its default source is write-enabled with author-specific fences, not verified compatible. Existing Microsoft StorUFS is signed but not an exact Exynos binding. | Full Windows OS needs legitimate successful read/write semantics, truthful SCSI capacity/inquiry/status/sense, write completion and cache synchronization/flush durability, errors/timeouts/reset/power lifecycle, standard PnP and DMA resources. Read-only success or a boot image is not proof of runtime disk readiness. |
| Package/signing | Source INF ACPI EXYN9820, no verified production Microsoft-signed full RW package. | Exact compatible WDK package with INF/CAT, complete ordinary tests and Windows Hardware Compatibility Program/HLK signing; verify complete package and signatures. No trust bypass. |

Pure hosted JS tests 16/16 pass. Inputs use exact numeric target geometry plus synthetic disk/partition GUIDs, synthetic GPT validation flags and synthetic adjacent/overlapping ranges; no actual device GUIDs or serials. This is intentionally NOT a GPT parser, actual driver, write admission implementation, emulator or hardware proof. It makes no calls to storage/driver/device APIs and performs no phone/host writes. Tests protect against wrong disk/sector/partition identity, missing or invalid GPT proof flags, overlap, bad size and arithmetic overflow; successful renumber demonstrates GUID-based identification. The separate prior actual GPT check remains required.

Primary references:
- https://github.com/wu4nk/exynos-woa/blob/55d548042a3078640c380923e1a9d7067f753f4e/drivers/Exynos9820Ufs/Exynos9820Ufs.c#L5178
- https://github.com/wu4nk/exynos-woa/blob/55d548042a3078640c380923e1a9d7067f753f4e/drivers/Exynos9820Ufs/Exynos9820Ufs.inf
- https://github.com/wu4nk/exynos-woa/blob/55d548042a3078640c380923e1a9d7067f753f4e/drivers/Exynos9820Ufs/build-ufs.ps1
- https://learn.microsoft.com/en-us/windows-hardware/drivers/storage/storport-miniport-drivers
- https://learn.microsoft.com/en-us/windows-hardware/drivers/storage/storport-s-interface-with-storport-miniport-drivers
- https://learn.microsoft.com/en-us/windows-hardware/drivers/ddi/ntddstor/ns-ntddstor-_storage_access_alignment_descriptor
- https://learn.microsoft.com/en-us/windows-hardware/drivers/ddi/ntdddisk/ni-ntdddisk-ioctl_disk_get_drive_layout_ex
- https://uefi.org/specs/UEFI/2.9_A/05_GUID_Partition_Table_Format.html
- https://learn.microsoft.com/windows-hardware/drivers/dashboard/driver-signing-offerings
