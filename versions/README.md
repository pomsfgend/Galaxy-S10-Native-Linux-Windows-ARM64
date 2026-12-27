# Recovered source by checkpoint

These are exact source bytes from earlier project checkpoints, not reconstructed firmware. `source-files.csv` identifies each archive member, SHA-256, byte count and canonical repository location. Duplicate source bytes are stored once. The numbered build logs establish only that the checkpoint contains the listed builds, not that every file was linked into each image.

- [DIAG31 original source subset](diag31-source/README.md): preserved project menu, text rendering, bounded trace serialization, interval logic and original DejaVu font notice. DIAG31 denotes a diagnostic release, not dashboard build number 31.
- [Builds 77/78 (checkpoint 1700)](checkpoint-1700-builds-077-078/README.md): original font/menu layout, telemetry, battery, GNSS framing, power-plan and trace sources with original host tests.
- [Builds 80–82 (checkpoint 1727)](checkpoint-1727-builds-080-082/README.md): independent sensor unit conversions and original host test.
- [Checkpoint 1740](checkpoint-1740-unassigned/README.md): independent Bluetooth HCI length validation and original host test; sensor sources are identical to checkpoint 1727, no numbered build mapping.
- [Builds 90/91 (checkpoint 0034)](checkpoint-0034-builds-090-091/README.md): touch event decoding, pointer coordinate transforms, menu hitboxes; historical isolated sources only.

- [Unnumbered integration checkpoint](checkpoint-private-unassigned/README.md): original ACPI root data validation with synthetic test; see [34 provenance records](isolated-source-files-1700.csv) for the combined batch.
- [Recovery candidate #112 — splash source](recovery-112-splash/README.md): nine approved frames, verified source and tests; no complete BOOT.

For other version numbers, consult [SOURCE-INDEX](../SOURCE-INDEX.md). The earlier DIAG31 full archive, DIAG33/34 deltas and some DIAG35 worktrees are preserved privately but not yet fully reviewed for public redistribution. No exact source for 110 or 111 is available. The source chain 92–111 remains missing. Read [SOURCE-RECOVERY](../SOURCE-RECOVERY.md), [HISTORY](../HISTORY.md), [UPSTREAM](../UPSTREAM.md), and [LICENSES](../LICENSES.md).

Selected source is original isolated project work, with no identifiable external code copied verbatim; original upstream documentation/reference attribution remains in UPSTREAM. No project-wide software license was supplied, so this collection does not grant a new redistribution license. The owner's authorized project publication is distinct from third-party licensing. Mixed archives, hardware access/provider code, vendor assets, binaries, protected firmware and private logs have not been copied to this directory. The historical source subsets are not themselves a new firmware build or device test.

- Последний выборочный исторический набор: [11 оригинальных файлов дополнительной телеметрии, зарядки, сенсоров и выбора режима дисплея](checkpoint-1700-builds-077-078/README.md), [22 записи происхождения](isolated-source-files-final.csv). [Объём разбора и оставшиеся материалы](SOURCE-REVIEW-SCOPE.md) — не полная сборочная история.

- [Recovery candidate #112 — manual Windows boot](recovery-112-manual-boot/README.md): generic standard EDK2 Boot Manager component, real ARM64 compile and mocked API test PASS. Requires a genuine ordinary native storage owner and BDS selection; no complete BOOT or physical test.

- [Recovered #111 standard ACPI declarations](recovered-111-acpi/README.md): three reconstructed declarative tables from exact preserved firmware, verified checksum and iASL round-trip body; not original source or proof of active runtime tables.

- [Recovery candidate #112 — full offline build](recovery-112-offline/README.md): actual restored tree, 63 verified images, FD/FV hashes, source provenance and structurally verified Android BOOT v1; acceptance by the device is untested. Not a deployed Android BOOT or a recovered exact #111 source tree.

- [Recovery candidate #113 — nine-frame animation delta](recovery-113-animation-delta/README.md): visual-only patch and extracted host tests; existing three-second wait, no full new firmware build or hardware test.

- [Recovery candidate #113 — diagnostic delta](recovery-113-diagnostic-delta/): compact fatal output, version marker, generic ordinary BDS-time WOA_LOG report export and isolated tests. No complete build or device test yet; the private profile is omitted.

- [Recovery candidate #113 — offline comparison result](recovery-113-offline/README.md): verified source and full library compile; link incompatibility with restored Basecore, no new FD/BOOT or device test.

- [Recovery candidate #114 — offline upstream-core comparison PASS](recovery-114-offline/README.md): official core reference restored, normal diagnostics and visual changes retained; verified FD and structurally packed Android BOOT, no hardware test.

## Current reviewed checkpoints (source-only)

- [#116](recovery-116-equal-prehandoff-offline): offline build.
- [#117](recovery-117-common-offline): standard common route, offline.
- [#118](recovery-118-semco-offline): Semco-first route, offline.
- [#119](recovery-119-qualified-bcd-offline): qualified BCD proof; trace tag defect discovered before write.
- [#120](recovery-120-trace-gate-offline): corrected trace gate, full physical BOOT readback; later failed before the common menu in SecurityStubDxe; verified U-Boot restored, Linux v9 booted separately. [Sanitized final kit](recovery-120-trace-gate-offline/final-physical-kit-receipt.json).

- **#121 (status only):** offline package and physical BOOT readback verified. Actual device progressed beyond the previous SecurityStubDxe failure, then stopped at UfsDxe with a translation fault before menu; no R121 pair and no OS boot through this candidate. Complete #121 source bundle is not published here.

- **#122 (status only, not deployed):** full secure-enabled EDK2 compile RC0, 63 PE, FD 2 MiB and 11-source manifest verified; UFS/memory/selection contract tests passed offline. Fresh TWRP recheck of existing partitions passed. Same-boot DT/RAM, native DMA/UFS ownership and normal EFI trust admission remain unresolved. Complete source bundle not published here.

- [27 Dec U-Boot / UFS handoff review](../experiments/20261227-handoff-review/README.md): source-only firmware patch and isolated GIC/timer and Windows StorPort modules; full U-Boot offline link PASS, hardware readiness not confirmed.

[Current milestone ledger](../PROJECT-PROGRESS.md). Generated device-bound profiles, firmware payloads and private logs remain omitted.
