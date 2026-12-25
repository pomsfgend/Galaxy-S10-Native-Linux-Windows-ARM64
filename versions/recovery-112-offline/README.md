# Recovery #112 — offline build result

This is a new recovered-source candidate, not the original #111 source tree. An offline structural Android BOOT candidate was separately packed. The owner later installed it through the existing recovery and performed a first hardware test on 25 Dec 2026. UEFI reached an ARM64 exception handler, before the menu; Windows did not boot. Hardware compatibility remains incomplete. The development phone has defective CC1/CC2 and modem; those limitations are not claims about all SM-G973F units.

## Build evidence

- EDK II / Mu-Silicium, ClangPDB ARM64, old recovered build baseline; build finished 2026-12-25 at 20:24:30 (local laptop clock), elapsed 13m27s, exit 0.
- Standard post-build image verification: 63 images verified. This is not a hardware test or a count of dispatched FV modules.
- Build log SHA-256: `db7b7be6e6e1a52e5676e7b34cfc1f4b5af33f7890187c8386ec009b49d736ae`.
- Private final source manifest SHA-256: `3071deef3a04c6d027c28163056a5944c8dfcb23e33effdb80e196ece6a5e1bd`. It records the actual recovered local source bytes, not a purported original Git checkout.

| Artifact | Bytes | SHA-256 |
|---|---:|---|
| SILICIUM_UEFI.fd | 2097152 | 29ba2953866a9808c26effd16395d68094faf55a0aca0115c9175bb7ef46de66 |
| FVMAIN_COMPACT.Fv | 2097152 | 29ba2953866a9808c26effd16395d68094faf55a0aca0115c9175bb7ef46de66 |
| FVMAIN.Fv | 6225920 | ca284b1e742f393103d727f05d973067e52830aa17f03d947744e008046f9c8e |

## Source provenance and limits

- Original historical source #110/#111 is unavailable; the recovered base is an older local source snapshot, with original submodule provenance incomplete. Exact equivalence is not claimed.
- Pinned public UFS board source reference: [AurexDev uefi-beyond1lte, 8a2741b](https://github.com/AurexDev/uefi-beyond1lte/commit/8a2741bae5ed30af89421e1426cfef162e1e0411). The project GPL-2.0-only license, source-level BSD-2-Clause-Patent notice and credited LineageOS calibration material are retained in the private source reference; mixed material is not redistributed here pending licensing review.
- The first-frame visual integration is an ordinary source-only candidate; it is not the complete animation player in a deployed phone.
- The manual Windows menu and its ordinary boot option preparation compile. Local partition profile is private, not published. It is not a proof of boot success.
- Additional ACPI publisher library compiled independently and in the full build, but was intentionally not activated. Baseline ACPI code remains in place. No active table readback is claimed.
- Existing approved source documentation: [splash player](../../components/splash-player/), [battery decoder](../../components/battery-decoder/), [touch parser](../../components/touch-parser/), [historical snapshots](../).
- The original raw firmware, third-party binaries, private device identifiers, unreconciled license material, and complete raw logs are excluded from publication.

## Actual build status

The full offline FD includes conventional DXE/BDS, UFS, DiskIo, partition and FAT filesystem, framebuffer and console, GPIO, HSI2C, PMIC, USB function and mass-storage, and ACPI table modules. An included module is not a verified working driver. An isolated structural Android BOOT v1 packaging check now passes under the original pinned Mu-Silicium packaging contract. An initial real test reached UEFI execution but failed before BDS/menu; this is not a usable release and no deployable binary is offered.

## Offline Android BOOT structural result

- Exact primary packaging source: [Project-Silicium/Mu-Silicium a8ca6f0](https://github.com/Project-Silicium/Mu-Silicium/tree/a8ca6f0d63709a55f66e8f68b0356da4a7cc75d5). Seven packaging inputs matched the pinned upstream Git objects; original license preserved.
- Standard header v1; payload, exact model DTB, ramdisk, padding, and total size verified offline. No signing or trust-policy change was performed.
- Candidate `Mu-beyond1lte.img`: 2,465,792 bytes, SHA-256 `3804084264cccb6372e6fb5e2af57c0b199d4d94c4d34b225153d21f1abb8983`.
- Structure check alone did not establish runtime compatibility; this is not the previous #111 BOOT and is not published as a binary.

## First device test — 2026-12-25

- The owner installed the staged image in the existing TWRP and rebooted. A photo shows the exception-handler stack dump and `ASSERT [ArmCpuDxe] CpuExceptionHandlerLib.c(438): ((BOOLEAN)(0==1))`. The menu was not reached, and the OS was not launched. Recovery was subsequently reached again.
- Source inspection shows line 438 is the generic terminal assertion; it does not identify the faulting driver. The original PC/ELR/ESR/FAR and module context are needed for accurate attribution. An older build had the same generic terminal assertion, not sufficient evidence for the same underlying cause.
- Status: offline build and packaging PASS; **first hardware startup FAIL**. A subsequent recorded boot captures the original exception in SecurityStubDxe, during its initialization before the menu; the exception class is a data-abort translation fault. The terminal ArmCpuDxe assertion is the generic exception handler. Source-map review is in progress; no conclusion about verification policy or UFS is drawn. Routine boot verbosity is a separate visual issue and exception diagnostics remain necessary.
