# История версий / Version history

Исторические результаты сохраняются как есть. Не все старые исходники восстановлены; отсутствие точного архива не заменяется реконструкцией под прежним номером.

| Checkpoint | Evidence / result |
|---|---|
| DIAG / ранние версии | Сохранённые архивы и тесты; см. полный HISTORY |
| #111 | EFI preflight observed; Windows kernel not reached |
| #112 | Offline compilation and package PASS; hardware exception before menu |
| #113 | Comparison link FAIL; diagnostic delta separately archived |
| #114 | 63 PE / structural BOOT pass offline |
| #115 | Offline PASS; no confirmed new hardware boot |
| #116 | RC0, 63 PE, BOOT pass offline; common route unresolved |
| #117 | Full BOOT built offline |
| #118 | Full BOOT built offline; Semco first-test candidate |
| #119 | Full BOOT plus offline qualified BCD; bounded trace tag defect discovered before physical write |
| #120 | Corrected trace tags 200–205, full BOOT 63 PE; physical BOOT exact readback, pre-menu SecurityStubDxe fatal; no trace pair; verified U-Boot restored |
| Linux v5 | Signed packages and diagnostics; audio/panel/splash issues observed |
| Linux v6 | Rollback candidates, quiet U-Boot write and readback; test results separate |
| Linux v7 | Diagnostics measured text splash and missing thermal link |
| Linux v8 | Source-only KWin delta and equal-size Windows image offline |
| Linux v9 | Image, initramfs, 24 modules / 1400 CRC verified; KDE booted via restored U-Boot, Semco and DECON/Panfrost passed; gestures, automatic rotation and audio failed |
| #121 | Standard provider plus preserved verifier dependency; 63 PE and BOOT package verified offline and physically read back exactly; subsequent UfsDxe translation fault before menu, earlier SecurityStubDxe stage reached/passed; no R121 pair, no OS boot |
| #122 | Full secure-enabled EDK2 compile RC0, 63 PE, 2 MiB FD; 11 source files verified, UFS 36 / memory 13 / selection 13 + fixture tests PASS offline. Fresh TWRP recheck preserved partitions; no physical write or readiness claim; same-boot memory and native UFS/EFI ownership unresolved |
| KWin 3.2 | First CI HTTP 404 before compilation; retry #7 SUCCESS, 62 ELF / 2309 files; exact physical package readback 2309/2309, 0 changed. Corrected opt-in enabled; gesture runtime pending |
| Final physical kit (historical before boot) | 50/50 GPT, Windows image 47/47 and full SHA, BCD and #120 BOOT readback PASS. TWRP, no reboot. |

## Full evidence
- [HISTORY.md](../../HISTORY.md) — archival numbered UEFI chronology.
- [SOURCE-INDEX.md](../../SOURCE-INDEX.md) — exact retained source and known gaps.
- [Versions](../../versions) — version-specific receipts.
- [Linux history and source](https://github.com/pomsfgend/samsung-s10/tree/linux/native-kde-source).
- [PROJECT-PROGRESS.md](../../PROJECT-PROGRESS.md) — canonical live milestone and version ledger.

Every new checkpoint must contain the date, exact source/ref, compile/test result, actual hardware result or pending state, changes and next step. Do not silently revise old failures into successes.
