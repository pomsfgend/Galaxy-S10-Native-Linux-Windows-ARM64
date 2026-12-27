# Нужна помощь / Contributors wanted

> **Актуальная сборка / Current build:** [Матрица / Milestone ledger](PROJECT-PROGRESS.md) · [Проверенный вход / Verified bootstrap](START-HERE.md) · [4PDA](https://4pda.to/forum/index.php?showtopic=1132543). Linux v9/KDE, OLED brightness and Semco Wi-Fi work; Windows kernel/desktop not confirmed. / Linux v9/KDE, регулировка яркости и Wi-Fi Semco подтверждены; ядро и рабочий стол Windows не запущены. Исторические результаты ниже сохранены с исходными датами. / Historical records below retain their original dates.

**Samsung Galaxy S10 SM-G973F (beyond1lte), Exynos 9820, EUR OPEN 26.** Не смешивайте результаты с SM-G970F/S10e, SM-G975F/S10+, Snapdragon или другой ревизией платы без явного обозначения.

## Начать с открытой задачи / Start with an open issue

- [Bootstrap docs / Проверка bootstrap](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/issues/1) — **good first issue**.
- [Linux v9 device reports / Отчёты](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/issues/2), [KDE touch / жесты](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/issues/3), [Linux audio / звук](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/issues/4), [Windows StorPort/ACPI review](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/issues/5).
- [All open contributions / Все открытые задачи](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/issues?q=is%3Aissue%20is%3Aopen%20label%3A%22help%20wanted%22) · [Discussions / Обсуждения](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/discussions).

RU: Первичный вклад не требует телефона: воспроизводимая инструкция, обзор исходников или проверка хостовых тестов уже полезны. EN: An initial contribution need not involve a phone: reproducible documentation, source review and host-test verification are welcome.

## Приоритеты / Help wanted

- Windows: стандартные UFS ownership/ACPI ресурсы и обычный общий boot handoff на точной модели. Требуются проверяемые исходники, первичные документы и реальные результаты запуска.
- Linux: KWin ARM64 build и системные touch/drag/scroll, экранная клавиатура и безопасная область камеры; нативный display DECON и режимы панели; датчики/автоповорот; аудиомаршрут и измерения громкости; Wi-Fi BCM4375.
- Hardware testing: владельцы точно SM-G973F могут сообщать проверенные результаты, включая ревизию, версию сборки, логи, версии ядра/драйвера и условия теста. Compilation is not a hardware test.

## Issues and pull requests

1. Open a [Linux report](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/issues/new?template=linux-bug.yml), [Windows report](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/issues/new?template=windows-bug.yml) or [feature proposal](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/issues/new?template=feature.yml).
2. State exact hardware model/revision, branch/commit/version, expected and actual result, reproducible steps and relevant **sanitized** logs. Identify whether the result is compile-only, simulated, offline verified or tested on real hardware. A negative result is useful too.
3. For code, fork, branch and submit a [pull request](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/pulls) with the source origin/license, diff, tests, and version-specific evidence. Link the relevant Issue; keep hardware-specific changes separated. Don't overwrite version history.
4. No private device logs, serial numbers, MAC addresses, credentials, OEM firmware blobs, proprietary OS images, security keys/certificates or personal data. Remove these before posting. Follow the source license and attribution.

EN: Help with the genuine standard UFS/ACPI ownership handoff, the native DECON display stack, ARM64 KWin, sensors/rotation, audio and verified Wi-Fi support is especially welcome. We need reproducible, model-specific evidence. Please use Issues for reports and Pull Requests for licensed source changes; include sanitized logs and explicitly distinguish offline compilation from hardware testing. This is a research project, not a released installer.

[Current progress](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/main/PROJECT-PROGRESS.md) · [Reporting guide](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/main/REPORTING.md)

---

## English — Scope and priorities

**Samsung Galaxy S10 SM-G973F (beyond1lte), Exynos 9820, EUR OPEN 26.** Do not mix results with SM-G970F/S10e, SM-G975F/S10+, Snapdragon or a different board revision without explicitly identifying them.

- Windows: standard UFS ownership/ACPI resources and the common boot handoff on the exact model. Verifiable sources, primary documentation and real boot results are needed.
- Linux: ARM64 KWin build and system-wide touch/drag/scroll, on-screen keyboard and camera-safe area; native DECON display and panel modes; sensors/auto-rotation; audio path and volume measurements; BCM4375 Wi-Fi.
- Hardware testing: owners of exactly SM-G973F can report verified results including revision, build number, logs, kernel/driver versions and test conditions. Compilation is not a hardware test.

## Русский — Issues и pull requests

1. Создайте [отчёт Linux](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/issues/new?template=linux-bug.yml), [отчёт Windows](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/issues/new?template=windows-bug.yml) или [предложение функции](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/issues/new?template=feature.yml).
2. Укажите точную модель и ревизию, ветку/коммит/версию, ожидаемый и фактический результат, воспроизводимые шаги и соответствующие **обезличенные** журналы. Уточните, была ли только компиляция, симуляция, офлайн-проверка или тест на реальном устройстве. Отрицательный результат тоже полезен.
3. Для изменений кода создайте форк и ветку, отправьте [pull request](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/pulls) с происхождением и лицензией кода, diff, тестами и доказательствами для конкретной версии. Свяжите его с соответствующим Issue; аппаратно-зависимые изменения разделяйте. Не перезаписывайте историю версий.
4. Не публикуйте приватные журналы устройства, серийные номера, MAC-адреса, учётные данные, OEM firmware blobs, проприетарные образы ОС, ключи/сертификаты или персональные данные. Удалите их перед публикацией. Соблюдайте лицензии и атрибуцию исходников.

Это исследовательский проект, а не выпущенный установщик.

[Текущий прогресс](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/main/PROJECT-PROGRESS.md) · [Руководство по отчётам](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/main/REPORTING.md)
