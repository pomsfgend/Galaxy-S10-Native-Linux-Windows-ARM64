# Отчёты и диагностика / Logs and reporting

[Reporting guide](../../REPORTING.md)

## Что приложить
- Exact model, board revision if known, branch/commit/version and tested profile. Do not post serial numbers or device-specific identifiers.
- Expected and observed result, reproducible steps, test duration and whether it is real hardware, offline build or mock.
- Linux: diagnostic summaries for kernel/module/DTB mismatch, journal errors, display owner, KWin, observed Wi-Fi/BT status, audio, thermal/cooling links, temperatures and measured frequency. FPS only if measured.
- Windows: EFI stage and sanitized result, ACPI table validation summary, standard Boot Manager status, OS startup/driver error if available. Do not equate UEFI reading with Windows driver operation.
- Supply short relevant excerpts or a sanitized report, not a full raw private device dump. If no logs exist, state exactly what was visible.

## Redaction checklist
Remove account names and emails, local user paths, serial/IMEI/MAC, unique partition/device identifiers, Wi-Fi credentials, access tokens, security certificates/keys and unrelated private file names. Do not upload OEM firmware blobs, system images or personal data. Keep time relative, model and software version exact. Review screenshots for notifications and account details.

## Where to report
[Linux issue](https://github.com/pomsfgend/samsung-s10/issues/new?template=linux-bug.yml) · [Windows issue](https://github.com/pomsfgend/samsung-s10/issues/new?template=windows-bug.yml) · [Feature proposal](https://github.com/pomsfgend/samsung-s10/issues/new?template=feature.yml) · [All issues](https://github.com/pomsfgend/samsung-s10/issues).

Suggested result fields: Model / Revision / Exact commit / Evidence class / Step / Expected / Actual / PASS-FAIL-PENDING / Sanitized log / Reproduction. A negative result is useful, not a failure of the report.
