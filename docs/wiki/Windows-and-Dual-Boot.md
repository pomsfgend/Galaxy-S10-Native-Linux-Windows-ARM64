# Windows ARM64 и dual boot

[Home](README.md) · [Current Windows source](https://github.com/pomsfgend/samsung-s10/tree/main)

## What is actually verified
- UEFI/GOP started on SM-G973F; UFS/ESP metadata and files could be read by UEFI.
- №111 accepted a signed Microsoft EFI Boot Manager for a preflight load/unload. Windows kernel execution was not confirmed.
- Windows 11 Pro ARM64 23H2 image, roughly 50 GB logical size, finalized offline; not installed as the current separate OS partition. Historic images do not constitute a current install.
- №116 complete EDK2 build RC0, 63 PE modules and structural Android BOOT v1 packaging PASS. This is offline proof only. [Source and receipt](../../versions/recovery-116-equal-prehandoff-offline).

## Preconditions for a real combined test
1. Standard, model-matched UFS ownership transition, correct ACPI resource descriptions, compatible documented driver and conventional Boot Manager handoff.
2. A verified common selection route that preserves the known working Linux boot and logs. A complete image alone does not establish a working route.
3. Independent OS filesystems: equitable 50/50 geometry is planned offline. The future Windows partition (#41) is not currently created; no tested public repartition procedure exists.
4. Capture EFI stage, kernel and operating-system results separately. A Windows desktop and reboot back to Linux are distinct acceptance criteria.

## Open blocks
Native UFS, complete ACPI/common handoff, Windows kernel and graphics, touch, networking, sensors and power integration. No promise of signed driver compatibility or disabled protection is made; contributions based on standard documented mechanisms are welcome.

[Windows status](../../STATUS.md) · [Progress ledger](../../PROJECT-PROGRESS.md) · [Help wanted](Driver-Matrix-and-Help-Wanted.md)
