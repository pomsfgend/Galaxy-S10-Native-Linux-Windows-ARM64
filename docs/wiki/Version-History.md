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
| Linux v5 | Signed packages and diagnostics; audio/panel/splash issues observed |
| Linux v6 | Rollback candidates, quiet U-Boot write and readback; test results separate |
| Linux v7 | Diagnostics measured text splash and missing thermal link |
| Linux v8 | Source-only KWin delta and equal-size Windows image offline |
| Linux v9 | Image, initramfs, 24 modules / 1400 CRC verified offline only |

## Full evidence
- [HISTORY.md](../../HISTORY.md) — archival numbered UEFI chronology.
- [SOURCE-INDEX.md](../../SOURCE-INDEX.md) — exact retained source and known gaps.
- [Versions](../../versions) — version-specific receipts.
- [Linux history and source](https://github.com/pomsfgend/samsung-s10/tree/linux/native-kde-source).
- [PROJECT-PROGRESS.md](../../PROJECT-PROGRESS.md) — canonical live milestone and version ledger.

Every new checkpoint must contain the date, exact source/ref, compile/test result, actual hardware result or pending state, changes and next step. Do not silently revise old failures into successes.
