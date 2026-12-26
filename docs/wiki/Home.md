# Samsung Galaxy S10 — Native Linux & Windows ARM64

**SM-G973F · beyond1lte · Exynos 9820 · EUR OPEN 26**

Исследовательский проект нативной загрузки Arch Linux ARM/KDE и Windows 11 ARM64 на Galaxy S10. Это не Android-приложение, DeX, эмулятор или готовый установщик.

## Состояние на 26.12.2026

| Направление | Доказательства |
|---|---|
| Linux/KDE | 🟩🟩🟩🟩🟩🟩🟩🟩🟥🟦🟨🟨🟩🟨 — 9/14 аппаратных этапов, 1/14 офлайн, 3/14 в работе, 1/14 блокирован |
| Windows/dual boot | 🟩🟩🟩🟩🟩🟨🟩🟥🟥 — 6/9 аппаратных этапов (UEFI, метаданные и записанные байты, не запуск Windows), 0/9 только офлайн, 1/9 в работе, 2/9 блокированы |

**27.12.2026 — фактический результат испытания:** №120 был записан и прошёл побайтовую проверку, но на телефоне произошла фатальная ошибка SecurityStubDxe до общего меню. Пара R120 TXT/BIN не появилась. Восстановлен проверенный U-Boot; Linux v9 загрузился, Semco Wi-Fi обнаружил сети и подключился (подтверждено пользователем), DECON и Panfrost активны по отчёту, рябь отсутствует и скорость выше по наблюдению пользователя. Привязка CPU6/trip2 подтверждена; полноценный нагрузочный тест и смена разрешения ещё не подтверждены. Автоповорот, полноценная громкость и глобальные жесты не прошли; логотип отображается между видимыми техническими строками. Раздел Windows #41 (~50 GB) сохранён, Windows ни разу не запущена. №121 со штатным криптопровайдером собран (63 PE), физически записан с точным readback префикса BOOT и всего раздела. Recovery, GPT, Windows BCD/WBM неизменны. Последующий запуск №121 прошёл ранее падавший этап SecurityStubDxe, но остановился до общего меню с фатальной ошибкой трансляции адреса в UfsDxe; R121 не появились. Ни Linux, ни Windows через №121 не запустились. Сохраняем обе файловые системы и ранее работающий Linux; следующий шаг — полный чек цепочки загрузки по этапам, а не повторная запись вслепую.

**27.12.2026 — №122, только офлайн-проверка:** полный контроль TWRP: GPT и Recovery без изменений; ESP — 218 файлов, 3 ожидаемых различия; Linux ext4 e2fsck RC0; повторная полная проверка SHA-256 Windows #41 (~50 GB) совпала. Отдельная EDK2-сборка со штатной проверкой образов завершена RC0 (63 PE, FD 2 MiB), 11 исходных файлов сверены после сборки. Тесты UFS/board selector/bounded errors/BlockIO — 36; memory preflight — 13; explicit selection — 13 и fixture PASS. Это офлайн-проверки контрактов, не аппаратный результат. №122 не записан и не готов к аппаратному тесту: остаются подтверждение DT/RAM в одной загрузке, DMA/UFS ownership Windows и штатное EFI admission.

**Следующие исправления (не аппаратный PASS):** физически проверены конфигурации отключения глобальной эмуляции мыши при сохранении двойного открытия Dolphin и защитного отступа, штатные действия Dolphin, переустановка подписанного пакета датчиков и ограниченный по версии запуск модуля, начальная громкость 50% и условный аудиопрофиль BLS, отключение экранного debug Plymouth. KWin 3.2: первый бесплатный CI остановился на HTTP 404 до компиляции; это не ошибка исходного кода. Повторный бесплатный [CI №7, запуск 52013862223](https://github.com/pomsfgend/samsung-s10/actions/runs/52013862223) завершён SUCCESS (исходники dc19fc1e; артефакт 5ba4e713…), 62 ELF / 2309 файлов, ABI совместим с предыдущим и включает запланированный экспорт. Пакет установлен на телефон и считан заново: 2309/2309, 0 изменённых, 63 зависимости проверены; политика и отпечатки строгой проверки подписей восстановлены. Исправленный opt-in включён. Поведение жестов, клавиатуры и прокрутки ещё предстоит проверить в общей сессии.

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
