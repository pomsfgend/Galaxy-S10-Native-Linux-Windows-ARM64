# Нужна помощь / Contributors wanted

**Samsung Galaxy S10 SM-G973F (beyond1lte), Exynos 9820, EUR OPEN 26.** Не смешивайте результаты с SM-G970F/S10e, SM-G975F/S10+, Snapdragon или другой ревизией платы без явного обозначения.

## Приоритеты / Help wanted

- Windows: стандартные UFS ownership/ACPI ресурсы и обычный общий boot handoff на точной модели. Требуются проверяемые исходники, первичные документы и реальные результаты запуска.
- Linux: KWin ARM64 build и системные touch/drag/scroll, экранная клавиатура и безопасная область камеры; нативный display DECON и режимы панели; датчики/автоповорот; аудиомаршрут и измерения громкости; Wi-Fi BCM4375.
- Hardware testing: владельцы точно SM-G973F могут сообщать проверенные результаты, включая ревизию, версию сборки, логи, версии ядра/драйвера и условия теста. Compilation is not a hardware test.

## Issues and pull requests

1. Open a [Linux report](https://github.com/pomsfgend/samsung-s10/issues/new?template=linux-bug.yml), [Windows report](https://github.com/pomsfgend/samsung-s10/issues/new?template=windows-bug.yml) or [feature proposal](https://github.com/pomsfgend/samsung-s10/issues/new?template=feature.yml).
2. State exact hardware model/revision, branch/commit/version, expected and actual result, reproducible steps and relevant **sanitized** logs. Identify whether the result is compile-only, simulated, offline verified or tested on real hardware. A negative result is useful too.
3. For code, fork, branch and submit a [pull request](https://github.com/pomsfgend/samsung-s10/pulls) with the source origin/license, diff, tests, and version-specific evidence. Link the relevant Issue; keep hardware-specific changes separated. Don't overwrite version history.
4. No private device logs, serial numbers, MAC addresses, credentials, OEM firmware blobs, proprietary OS images, security keys/certificates or personal data. Remove these before posting. Follow the source license and attribution.

EN: Help with the genuine standard UFS/ACPI ownership handoff, the native DECON display stack, ARM64 KWin, sensors/rotation, audio and verified Wi-Fi support is especially welcome. We need reproducible, model-specific evidence. Please use Issues for reports and Pull Requests for licensed source changes; include sanitized logs and explicitly distinguish offline compilation from hardware testing. This is a research project, not a released installer.

[Current progress](https://github.com/pomsfgend/samsung-s10/blob/main/PROJECT-PROGRESS.md) · [Reporting guide](https://github.com/pomsfgend/samsung-s10/blob/main/REPORTING.md)
