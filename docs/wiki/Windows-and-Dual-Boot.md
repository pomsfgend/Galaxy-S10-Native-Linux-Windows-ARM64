# Windows ARM64 и dual boot

[Home](README.md) · [Current Windows source](https://github.com/pomsfgend/samsung-s10/tree/main)

## What is actually verified
- UEFI/GOP started on SM-G973F; UFS/ESP metadata and files could be read by UEFI.
- №111 accepted a signed Microsoft EFI Boot Manager for a preflight load/unload. Windows kernel execution was not confirmed.
- Windows 11 Pro ARM64 23H2 physically written to separate #41 (50,000,297,984 bytes), 47/47 chunks and full SHA-256 match. Canonical BCD verified, 215 other ESP files unchanged. No Windows boot evidence.
- №120 full build 63 PE, BOOT prefix (2,465,792 bytes) and full partition readback exact; Recovery unchanged. Later actual launch failed before the common menu in SecurityStubDxe; no R120 TXT/BIN pair, verified U-Boot restored. Windows #41 preserved; no Windows kernel result. [Source and receipt](../../versions/recovery-120-trace-gate-offline).


- №121: 63 PE and BOOT package verified offline with standard provider and verifier dependency, physically written, BOOT prefix and entire partition readback exact. GPT/Recovery/BCD/WBM unchanged; subsequent attempt progressed beyond SecurityStubDxe but failed with a translation fault in UfsDxe before menu; no R121 pair or either OS boot. No signature policy changes claimed.

## Preconditions for a real combined test
1. Standard, model-matched UFS ownership transition, correct ACPI resource descriptions, compatible documented driver and conventional Boot Manager handoff.
2. A verified common selection route that preserves the known working Linux boot and logs. A complete image alone does not establish a working route.
3. Independent OS filesystems: equal 50/50 GPT physically verified, Linux ext4 and Windows #41 image bytes checked. Linux v9 booted through restored U-Boot; Windows startup remains pending; no public repartition procedure is published.
4. Capture EFI stage, kernel and operating-system results separately. A Windows desktop and reboot back to Linux are distinct acceptance criteria.

## №122 — review-only checkpoint

Fresh TWRP recheck verified GPT, Recovery, ESP 218 files (3 expected differences), Linux ext4 e2fsck RC0, and a full ~50 GB Windows #41 SHA-256 match. Secure-enabled EDK2 full compile RC0, 63 PE, FD 2 MiB and 11 source files verified. UFS mapping and bounded error/BlockIO contract tests (36), memory preflight (13), explicit selection (13 + fixture) passed offline. The image is not flashed and not hardware-ready; same-boot DT/RAM, DMA/UFS Windows ownership and ordinary EFI trust admission remain unresolved.

## Next engineering checkpoint

Review the complete boot chain by milestone: firmware entry and memory mappings, DXE dependency/driver initialization, UFS protocol and storage visibility, selection menu, signed image handoff, Windows native UFS/ACPI and kernel; verify Linux and Windows separately. Preserve the existing partition data and working Linux profile. No unsupported startup result is claimed.

## Open blocks
Native UFS, complete ACPI/common handoff, Windows kernel and graphics, touch, networking, sensors and power integration. No promise of signed driver compatibility or disabled protection is made; contributions based on standard documented mechanisms are welcome.

[Windows status](../../STATUS.md) · [Progress ledger](../../PROJECT-PROGRESS.md) · [Help wanted](Driver-Matrix-and-Help-Wanted.md)
