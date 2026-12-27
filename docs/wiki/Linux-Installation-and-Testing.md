# Arch Linux ARM / KDE

[Home](Home.md) · [Current Linux source and status](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/linux)

## Подтверждённая конфигурация

**27.12.2026 — фактический результат испытания:** №120 был записан и прошёл побайтовую проверку, но на телефоне произошла фатальная ошибка SecurityStubDxe до общего меню. Пара R120 TXT/BIN не появилась. Восстановлен проверенный U-Boot; Linux v9 загрузился, Semco Wi-Fi обнаружил сети и подключился (подтверждено пользователем), DECON и Panfrost активны по отчёту, рябь отсутствует и скорость выше по наблюдению пользователя. Привязка CPU6/trip2 подтверждена; полноценный нагрузочный тест и смена разрешения ещё не подтверждены. Автоповорот, полноценная громкость и глобальные жесты не прошли; логотип отображается между видимыми техническими строками. Раздел Windows #41 (~50 GB) сохранён, Windows ни разу не запущена. №121 со штатным криптопровайдером собран (63 PE), физически записан с точным readback префикса BOOT и всего раздела. Recovery, GPT, Windows BCD/WBM неизменны. Последующий запуск №121 прошёл ранее падавший этап SecurityStubDxe, но остановился до общего меню с фатальной ошибкой трансляции адреса в UfsDxe; R121 не появились. Ни Linux, ни Windows через №121 не запустились. Сохраняем обе файловые системы и ранее работающий Linux; следующий шаг — полный чек цепочки загрузки по этапам, а не повторная запись вслепую.

**27.12.2026 — №122, только офлайн-проверка:** полный контроль TWRP: GPT и Recovery без изменений; ESP — 218 файлов, 3 ожидаемых различия; Linux ext4 e2fsck RC0; повторная полная проверка SHA-256 Windows #41 (~50 GB) совпала. Отдельная EDK2-сборка со штатной проверкой образов завершена RC0 (63 PE, FD 2 MiB), 11 исходных файлов сверены после сборки. Тесты UFS/board selector/bounded errors/BlockIO — 36; memory preflight — 13; explicit selection — 13 и fixture PASS. Это офлайн-проверки контрактов, не аппаратный результат. №122 не записан и не готов к аппаратному тесту: остаются подтверждение DT/RAM в одной загрузке, DMA/UFS ownership Windows и штатное EFI admission.

**Следующие исправления (не аппаратный PASS):** физически проверены конфигурации отключения глобальной эмуляции мыши при сохранении двойного открытия Dolphin и защитного отступа, штатные действия Dolphin, переустановка подписанного пакета датчиков и ограниченный по версии запуск модуля, начальная громкость 50% и условный аудиопрофиль BLS, отключение экранного debug Plymouth. KWin 3.2: первый бесплатный CI остановился на HTTP 404 до компиляции; это не ошибка исходного кода. Повторный бесплатный [CI №7, запуск 52013862223](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/actions/runs/52013862223) завершён SUCCESS (исходники dc19fc1e; артефакт 5ba4e713…), 62 ELF / 2309 файлов, ABI совместим с предыдущим и включает запланированный экспорт. Пакет установлен на телефон и считан заново: 2309/2309, 0 изменённых, 63 зависимости проверены; политика и отпечатки строгой проверки подписей восстановлены. Исправленный opt-in включён. Поведение жестов, клавиатуры и прокрутки ещё предстоит проверить в общей сессии.

## Preparation / воспроизводимость

- Use only the source version and signed package provenance recorded in the Linux branch. Verify the model, architecture, expected DTB and exact kernel/module compatibility.
- Review the published manifests, source hashes and build receipts. Do not copy boot or partition layouts from another Galaxy model.
- Preserve a known working profile and recoverable backups before any deployment. No public experimental partition/bootloader write recipe is published. Wait for a version-specific tested installation guide.

## Следующий комплексный тест на уже подготовленной системе

1. Войти в KDE; проверить, что загрузка, выключение и перезагрузка показывают графический интерфейс без лишних строк. Сохранить результат.
2. Подтвердить сохранение рабочего native DECON; проверить допустимые режимы отдельно; наблюдать артефакты, скорость прокрутки, задержку запуска, режимы, FPS только если измерены.
3. Проверить четыре положения устройства, безопасную область камеры и клавиатуру. Одиночный тап выбирает, двойной открывает, свайп прокручивает; двойной тап с удержанием — выделение/перетаскивание. Результат по каждому приложению записать.
4. Проверить доступные сети Wi-Fi, подключение и передачу данных; Bluetooth discovery/pairing отдельно. Не применять неизвестные калибровки или прошивки других вариантов.
5. Проверить разговорный/нижний динамики, моно/стерео и речь через системный воспроизводитель. Не считать увеличение процента программного сигнала повышением аппаратной мощности.
6. Сохранить диагностику частот, температуры и cooling bindings; до корректных датчиков не делать выводы об устойчивости нагрузочных режимов.
7. Отдельно записать пассивные температуры, обычную зарядку, сенсор, пробуждение и блокировку. Публиковать только обезличенный отчёт.

[Linux v9 source and receipts](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/linux/native-kde-source/post-login-v9) · [Linux STATUS](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/linux/STATUS.md) · [Reporting](Logs-and-Reporting.md)


---

## English — confirmed configuration

**27 December 2026 — observed test result:** #120 was written and passed byte-for-byte verification, but the phone encountered a fatal SecurityStubDxe error before the common menu. The R120 TXT/BIN pair did not appear. The verified U-Boot was restored; Linux v9 booted, Semco Wi-Fi found networks and connected (confirmed by the user), DECON and Panfrost are active according to the report, and the user observed no ripple and higher speed. The CPU6/trip2 binding was confirmed; the full load test and resolution switching are not yet confirmed. Automatic rotation, full volume and global gestures failed; the logo appears between visible technical output. Windows #41 (~50 GB) was preserved; Windows has not booted. #121 with the standard crypto provider was built (63 PE) and physically written, with an exact readback of the BOOT prefix and the entire partition. Recovery, GPT, Windows BCD/WBM are unchanged. The subsequent #121 launch passed the previously failing SecurityStubDxe stage but stopped before the common menu with a fatal address translation fault in UfsDxe; R121 did not appear. Neither Linux nor Windows booted through #121. Both filesystems and previously working Linux are preserved; the next step is a complete stage-by-stage boot chain check rather than another blind write.

**27 December 2026 — #122, offline review only:** complete TWRP check: GPT and Recovery unchanged; ESP — 218 files, 3 expected differences; Linux ext4 e2fsck RC0; a repeated full SHA-256 check of Windows #41 (~50 GB) matched. The separate EDK2 build with standard image verification finished RC0 (63 PE, FD 2 MiB), and 11 source files were checked after compilation. UFS/board selector/bounded errors/BlockIO — 36 tests; memory preflight — 13; explicit selection — 13 and fixture PASS. These are offline contract tests, not hardware results. #122 has not been written and is not hardware-test-ready: same-boot DT/RAM confirmation, Windows DMA/UFS ownership and ordinary EFI admission remain unresolved.

**Next corrections (not hardware PASS):** physical checks covered configurations disabling global mouse emulation while preserving Dolphin double-click and the camera inset, standard Dolphin actions, reinstallation of the signed sensor package and version-bounded module start, 50% initial volume and conditional BLS audio profile, and disabling on-screen Plymouth debug output. KWin 3.2: the first free CI stopped at HTTP 404 before compilation; this was not a source-code error. The free retry [CI #7, run 52013862223](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/actions/runs/52013862223) finished SUCCESS (source dc19fc1e; artifact 5ba4e713…), 62 ELF / 2309 files, ABI compatible with the previous version and including the planned export. The package was installed and read back on the phone: 2309/2309, 0 changed, 63 dependencies checked; strict signature verification policy and fingerprints restored. The corrected opt-in is enabled. Gesture, keyboard and scrolling behavior remains to be tested in a combined session.

### Next combined test on the prepared system

1. Enter KDE; check whether boot, shutdown and restart display graphics without extraneous console lines. Record the result.
2. Confirm the working native DECON is retained; check supported modes separately; observe artifacts, scroll speed, launch latency and modes; report FPS only if measured.
3. Check all four orientations, the camera safe area and keyboard. Single tap selects, double tap opens, swipe scrolls; double tap with hold is selection/drag. Record the result for each application.
4. Check visible Wi-Fi networks, connection and data transfer; test Bluetooth discovery/pairing separately. Do not apply unknown calibrations or firmware for other variants.
5. Check earpiece/lower speaker, mono/stereo and speech using a system player. Do not treat increased software signal percentage as increased hardware power.
6. Save frequency, temperature and cooling binding diagnostics; before the sensors are correct, do not draw conclusions about load stability.
7. Record passive temperatures, ordinary charging, touchscreen, wake and lock separately. Publish only a sanitized report.

## Русский — подготовка и воспроизводимость

- Используйте только версию исходников и происхождение подписанных пакетов, записанные в ветке Linux. Проверяйте модель, архитектуру, ожидаемый DTB и точную совместимость ядра/модулей.
- Просматривайте опубликованные манифесты, хеши исходников и отчёты сборок. Не копируйте схему загрузки или разделов другой модели Galaxy.
- Сохраните проверенный рабочий профиль и восстанавливаемые резервные копии перед развёртыванием. Публичная экспериментальная инструкция записи загрузчика/разделов не опубликована. Дождитесь проверенного руководства для конкретной версии.

## Актуальное уточнение / Current status clarification — 27.12.2026

**RU:** На SM-G973F Linux v9 запускает KDE. Semco BCM4375 обнаруживает сети и подключается; Murata ещё не проверена. DECON/Panfrost активны, пользователь отметил отсутствие ряби, ускорение и подтвердил регулировку яркости OLED. Базовые касания и ручная ориентация работают; обнаружение Bluetooth подтверждено, фактическое сопряжение ещё нет. При масштабе 225% остаются ошибки интерфейса. Автоповорот отсутствует, звук тихий, глобальная эмуляция сенсорного ввода не прошла; логотип отображается между техническими строками. Максимальная частота GPU и разгон не подтверждены. Windows занимает проверенный раздел ~50 ГБ, но запуск ядра и рабочего стола не подтверждён.

**EN:** Linux v9 boots KDE on the SM-G973F. BCM4375 Semco finds networks and connects; Murata remains untested. DECON/Panfrost are active, the user observed no ripple, better responsiveness and confirmed OLED brightness adjustment. Basic touch and manual orientation work; Bluetooth discovery is confirmed, actual pairing remains unconfirmed. UI defects remain at 225% scaling. Auto-rotation is absent, audio is quiet, global touch emulation failed, and the logo appears between technical lines. GPU maximum frequency and overclocking are not confirmed. Windows occupies the verified ~50 GB partition but kernel and desktop boot are unconfirmed.

**Офлайн / Offline:** последний UFS-кандидат / latest UFS candidate — 229/229 tests PASS, 11 ARM64 COFF library objects; no new installable SYS or confirmed native owner / нового устанавливаемого SYS и подтверждённого нативного владельца нет. Публичный bootstrap проверен на 5 группах хостов и обеих ветках / public bootstrap tested across 5 host groups and both branches. Это не результат запуска Windows и не допуск к записи / this is not Windows boot evidence or deployment admission.
