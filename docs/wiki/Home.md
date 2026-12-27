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

**Следующие исправления (не аппаратный PASS):** физически проверены конфигурации отключения глобальной эмуляции мыши при сохранении двойного открытия Dolphin и защитного отступа, штатные действия Dolphin, переустановка подписанного пакета датчиков и ограниченный по версии запуск модуля, начальная громкость 50% и условный аудиопрофиль BLS, отключение экранного debug Plymouth. KWin 3.2: первый бесплатный CI остановился на HTTP 404 до компиляции; это не ошибка исходного кода. Повторный бесплатный [CI №7, запуск 52013862223](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/actions/runs/52013862223) завершён SUCCESS (исходники dc19fc1e; артефакт 5ba4e713…), 62 ELF / 2309 файлов, ABI совместим с предыдущим и включает запланированный экспорт. Пакет установлен на телефон и считан заново: 2309/2309, 0 изменённых, 63 зависимости проверены; политика и отпечатки строгой проверки подписей восстановлены. Исправленный opt-in включён. Поведение жестов, клавиатуры и прокрутки ещё предстоит проверить в общей сессии.

[Актуальная матрица этапов и версия](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/main/PROJECT-PROGRESS.md) · [Исходники Windows](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/main) · [Исходники Linux](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/linux)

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

[Report an issue](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/issues/new/choose) · [Contributing guide](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/main/CONTRIBUTING.md) · [Discussions](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/discussions)


---

## English — full status and navigation

Research project for native Arch Linux ARM/KDE and Windows 11 ARM64 boot on Galaxy S10. It is not an Android application, DeX, an emulator or a finished installer.

### Status as of 26 December 2026

| Area | Evidence |
|---|---|
| Linux/KDE | 9/14 hardware milestones, 1/14 offline, 3/14 in progress, 1/14 blocked |
| Windows/dual boot | 6/9 hardware milestones (UEFI, metadata and written bytes, not Windows boot), 0/9 offline only, 1/9 in progress, 2/9 blocked |

**27 December 2026 — observed test result:** #120 was written and passed byte-for-byte verification, but the phone encountered a fatal SecurityStubDxe error before the common menu. The R120 TXT/BIN pair did not appear. The verified U-Boot was restored; Linux v9 booted, Semco Wi-Fi found networks and connected (confirmed by the user), DECON and Panfrost are active according to the report, and the user observed no ripple and higher speed. The CPU6/trip2 binding was confirmed; the full load test and resolution switching are not yet confirmed. Automatic rotation, full volume and global gestures failed; the logo appears between visible technical output. Windows #41 (~50 GB) was preserved; Windows has not booted. #121 with the standard crypto provider was built (63 PE) and physically written, with an exact readback of the BOOT prefix and the entire partition. Recovery, GPT, Windows BCD/WBM are unchanged. The subsequent #121 launch passed the previously failing SecurityStubDxe stage but stopped before the common menu with a fatal address translation fault in UfsDxe; R121 did not appear. Neither Linux nor Windows booted through #121. Both filesystems and previously working Linux are preserved; the next step is a complete stage-by-stage boot chain check rather than another blind write.

**27 December 2026 — #122, offline review only:** complete TWRP check: GPT and Recovery unchanged; ESP — 218 files, 3 expected differences; Linux ext4 e2fsck RC0; a repeated full SHA-256 check of Windows #41 (~50 GB) matched. The separate EDK2 build with standard image verification finished RC0 (63 PE, FD 2 MiB), and 11 source files were checked after compilation. UFS/board selector/bounded errors/BlockIO — 36 tests; memory preflight — 13; explicit selection — 13 and fixture PASS. These are offline contract tests, not hardware results. #122 has not been written and is not hardware-test-ready: same-boot DT/RAM confirmation, Windows DMA/UFS ownership and ordinary EFI admission remain unresolved.

**Next corrections (not hardware PASS):** physical checks covered configurations disabling global mouse emulation while preserving Dolphin double-click and the camera inset, standard Dolphin actions, reinstallation of the signed sensor package and version-bounded module start, 50% initial volume and conditional BLS audio profile, and disabling on-screen Plymouth debug output. KWin 3.2: the first free CI stopped at HTTP 404 before compilation; this was not a source-code error. The free retry [CI #7, run 52013862223](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/actions/runs/52013862223) finished SUCCESS (source dc19fc1e; artifact 5ba4e713…), 62 ELF / 2309 files, ABI compatible with the previous version and including the planned export. The package was installed and read back on the phone: 2309/2309, 0 changed, 63 dependencies checked; strict signature verification policy and fingerprints restored. The corrected opt-in is enabled. Gesture, keyboard and scrolling behavior remains to be tested in a combined session.

### Documentation guide

Use the shared links in *Навигация / Documentation* above:

- Architecture and Hardware: exact model, boot paths and support scope.
- Linux Installation and Testing: reproducibility and current Linux tests.
- Windows and Dual Boot: observed results, prerequisites and blockers.
- Version History: archived checkpoints from early DIAG to #120 and Linux v9, with later checkpoints also recorded.
- Driver Matrix and Help Wanted: drivers and priority community contributions.
- Logs and Reporting: diagnostics and report templates.
- Recovery and Rollback: principles for restoring a working profile.
- Licensing and Contributions: source, licenses, Issues and PRs.
- Release Checklist and Updates: readiness criteria and update workflow.

The current milestone matrix linked above is authoritative for subsequent status updates.

## Актуальное уточнение / Current status clarification — 27.12.2026

**RU:** На SM-G973F Linux v9 запускает KDE. Semco BCM4375 обнаруживает сети и подключается; Murata ещё не проверена. DECON/Panfrost активны, пользователь отметил отсутствие ряби, ускорение и подтвердил регулировку яркости OLED. Базовые касания и ручная ориентация работают; обнаружение Bluetooth подтверждено, фактическое сопряжение ещё нет. При масштабе 225% остаются ошибки интерфейса. Автоповорот отсутствует, звук тихий, глобальная эмуляция сенсорного ввода не прошла; логотип отображается между техническими строками. Максимальная частота GPU и разгон не подтверждены. Windows занимает проверенный раздел ~50 ГБ, но запуск ядра и рабочего стола не подтверждён.

**EN:** Linux v9 boots KDE on the SM-G973F. BCM4375 Semco finds networks and connects; Murata remains untested. DECON/Panfrost are active, the user observed no ripple, better responsiveness and confirmed OLED brightness adjustment. Basic touch and manual orientation work; Bluetooth discovery is confirmed, actual pairing remains unconfirmed. UI defects remain at 225% scaling. Auto-rotation is absent, audio is quiet, global touch emulation failed, and the logo appears between technical lines. GPU maximum frequency and overclocking are not confirmed. Windows occupies the verified ~50 GB partition but kernel and desktop boot are unconfirmed.

**Офлайн / Offline:** последний UFS-кандидат / latest UFS candidate — 229/229 tests PASS, 11 ARM64 COFF library objects; no new installable SYS or confirmed native owner / нового устанавливаемого SYS и подтверждённого нативного владельца нет. Публичный bootstrap проверен на 5 группах хостов и обеих ветках / public bootstrap tested across 5 host groups and both branches. Это не результат запуска Windows и не допуск к записи / this is not Windows boot evidence or deployment admission.
