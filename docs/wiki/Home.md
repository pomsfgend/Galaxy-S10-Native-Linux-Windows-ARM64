# Samsung Galaxy S10 — Native Linux & Windows ARM64

**SM-G973F · beyond1lte · Exynos 9820 · EUR OPEN 26**

Исследовательский проект нативной загрузки Arch Linux ARM/KDE и Windows 11 ARM64 на Galaxy S10. Это не Android-приложение, DeX, эмулятор или готовый установщик.

## Состояние на 26.12.2026

| Направление | Доказательства |
|---|---|
| Linux/KDE | 🟩🟩🟩🟩🟩🟩🟦🟦🟦🟦🟨🟨🟥🟥 — 6/14 аппаратных этапов, 4/14 офлайн, 2/14 в работе, 2/14 блокированы |
| Windows/dual boot | 🟩🟩🟩🟩🟩🟨🟩🟥🟥 — 6/9 аппаратных этапов (UEFI, метаданные и записанные байты, не запуск Windows), 0/9 только офлайн, 1/9 в работе, 2/9 блокированы |

Ранее Linux KDE реально запущен; экран, сенсор, Panfrost, ручная ориентация, Bluetooth discovery и обычная зарядка наблюдались. v9 (24 модуля, 1400 CRC, initramfs) и KWin физически подготовлены; A/B Wi-Fi профили и экспериментальные опции не активированы.

**Комплект большого прогона записан и проверен:** равные разделы Linux/Windows, Windows образ 50,000,297,984 байт (47/47 участков и полный SHA-256 совпали), канонический BCD, остальные 215 файлов ESP неизменны, BOOT №120 и весь раздел совпали с ожидаемыми байтами, Recovery неизменён. Телефон в TWRP, перезагрузки не было. Оба запуска ОС по новой схеме впереди; Windows native UFS и обычный Linux EFI admission не подтверждены. Это статусы конкретных этапов, не проценты общей готовности.

[Актуальная матрица этапов и версия](https://github.com/pomsfgend/samsung-s10/blob/main/PROJECT-PROGRESS.md) · [Исходники Windows](https://github.com/pomsfgend/samsung-s10/tree/main) · [Исходники Linux](https://github.com/pomsfgend/samsung-s10/tree/linux)

## Навигация / Documentation

- [Architecture-and-Hardware](Architecture-and-Hardware.md) — точная модель, цепочки загрузки и границы поддержки.
- [Linux-Installation-and-Testing](Linux-Installation-and-Testing.md) — воспроизводимость и проверка текущего Linux.
- [Windows-and-Dual-Boot](Windows-and-Dual-Boot.md) — фактические результаты, условия продолжения и блокеры.
- [Version-History](Version-History.md) — архив контрольных точек от ранних DIAG до №120 и Linux v9.
- [Driver-Matrix-and-Help-Wanted](Driver-Matrix-and-Help-Wanted.md) — драйверы и приоритетная помощь сообщества.
- [Logs-and-Reporting](Logs-and-Reporting.md) — диагностика и шаблоны отчётов.
- [Recovery-and-Rollback](Recovery-and-Rollback.md) — принципы восстановления рабочего профиля.
- [Licensing-and-Contributions](Licensing-and-Contributions.md) — источники, лицензии, Issues и PR.
- [Release-Checklist-and-Updates](Release-Checklist-and-Updates.md) — критерии готовности и порядок обновлений.

## English

Native Arch Linux KDE already boots on our exact SM-G973F. Windows ARM64 desktop and genuine dual boot are not yet confirmed. This wiki distinguishes real device observations from offline build evidence. Contributions and sanitized device-specific logs are welcome; test reports should include exact revision, commit/version, expected/observed result and reproduction steps. OEM firmware blobs, private device identifiers and credentials do not belong in this documentation.

[Report an issue](https://github.com/pomsfgend/samsung-s10/issues/new/choose) · [Contributing guide](https://github.com/pomsfgend/samsung-s10/blob/main/CONTRIBUTING.md) · [Discussions](https://github.com/pomsfgend/samsung-s10/discussions)
