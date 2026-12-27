# G973F U-Boot / Windows native UFS — source-only review checkpoint

27 December 2026. Target: Samsung Galaxy S10 SM-G973F (beyond1lte), Exynos 9820, EUR OPEN 26.

**NOT A RELEASE, NOT FLASHABLE.** The current build does not provide verified Windows platform ownership or cold initialization. Windows StartImage remains blocked and the UFS ACPI node is disabled. None of the new source in this checkpoint was exercised on the handset. The previous Linux v9 hardware results are unchanged.

## Contents and provenance

- `firmware/0002-g973f-checked-ebs.patch`: checked U-Boot UFS/EBS lifecycle delta from the independently reproduced handoff review. Based on [chiffathefox/u-boot dec4927b](https://github.com/chiffathefox/u-boot/tree/dec4927b4ad5b789b0854050096fc80250627de7), the local previously reviewed quiet selector source. The upstream GPL source/patch notices are preserved. The local device-specific selector and ACPI payload are intentionally not included.
- `firmware/gic-timer/`: read-only current GICv2 and architectural timer witness and adapter to the handoff interface. Only the ordinary platform driver may supply the genuine GIC owner; the adapter is not registered, does not modify clock/security state, and does not establish a native storage owner. The reference logic is from the standard GICv2 implementation, see [Linux irq-gic.c](https://github.com/torvalds/linux/blob/master/drivers/irqchip/irq-gic.c).
- `windows/workspace-r2/`: normal StorPort-owned allocation and DMA range/layout validation, including a separate task-management list.
- `windows/durability/`: full-LUN SYNCHRONIZE CACHE command preparation and original-request completion gate.
- `windows/cold-hci/`: read-only stopped-HCI observation using standard StorPort register APIs after a verified platform owner is available.
- `firmware/fixtures/` and `windows/fixtures/`: standalone host-only test doubles, never use as device/WDK headers. Real WDK/ARM64 cross-compiled object verification used genuine installed headers, which are not redistributed.

Each source retains its SPDX identifier. GPL-2.0-or-later firmware and BSD-2-Clause isolated Windows components are separate; no OEM firmware, private table data, signing keys, partition identifiers, private logs, binaries or installable package are included.

## Reproduced evidence (offline)

| Component | Result |
| --- | --- |
| Handoff archive SHA checks | 64/64 |
| Firmware source/host tests | 196/196; 13/13 patch inputs/outputs verified |
| Full ARM64 U-Boot | RC0; 371 CC; previous board DTB/configuration unchanged |
| GIC/timer adapter | 46/46 host tests; 5 ARM64 objects |
| StorPort workspace/durability/cold HCI | 97/97 host tests; 4096/4096 alignment offsets; 5 ARM64 WDK objects |

Tests are host fixtures and compile/format checks, not physical hardware evidence. No boot image is distributed. The actual current-session platform owner, timer validity, native UFS cold init, ordinary admission and two-OS launch remain gates.

## Test notes

Use a normal host C compiler for `*_test.c` with its paired implementation; use only the corresponding fixture include directory for wrapper/adapter host tests. Build Windows objects with genuine ARM64 WDK headers and a normal compiler, and do not link fixture headers. The firmware adapter references the exact verified U-Boot API; it requires genuine platform owner registration. Full build depends on the review's pinned local quiet source and exact selector (not shipped). Do not apply a device-specific configuration blindly.

See [source integrity](SHA256SUMS) and [project progress](../../PROJECT-PROGRESS.md).
