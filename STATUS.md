# Состояние Windows ARM64 / Windows ARM64 status


## Clean historical baseline builder audit / Аудит исторического сборщика — 26.12.2026

The locked cf43 Linux / dec4927b U-Boot baseline is separate from the historical 26 Dec v9/#120 physical kit. Signed Arch base and 594/594 packages verified, source 32/32 exact Git blobs. Clean kernel compile with 22/22 modules PASS; reference Image differs in 95 bytes, fully accounted for by build IDs, timestamp and initramfs epoch metadata (not bit-identical). Local offline U-Boot clean compile PASS; reference Android BOOT differs in 29 bytes: build date, FIT timestamp and derived header hash (not bit-identical). Optional fixed-metadata source-only proposal and focused fixture tests PASS; independent second full build and compat-vDSO target not run. Full isolated rootfs transaction deferred due to disk capacity; no hardware acceptance claim and no changes to original builder. [Public source/proof review](https://github.com/pomsfgend/samsung-s10/tree/linux/builder/reviews/clean-baseline-20261226).

**27.12.2026 — фактический результат испытания:** №120 был записан и прошёл побайтовую проверку, но на телефоне произошла фатальная ошибка SecurityStubDxe до общего меню. Пара R120 TXT/BIN не появилась. Восстановлен проверенный U-Boot; Linux v9 загрузился, Semco Wi-Fi обнаружил сети и подключился (подтверждено пользователем), DECON и Panfrost активны по отчёту, рябь отсутствует и скорость выше по наблюдению пользователя. Привязка CPU6/trip2 подтверждена; полноценный нагрузочный тест и смена разрешения ещё не подтверждены. Автоповорот, полноценная громкость и глобальные жесты не прошли; логотип отображается между видимыми техническими строками. Раздел Windows #41 (~50 GB) сохранён, Windows ни разу не запущена. №121 со штатным криптопровайдером собран (63 PE), физически записан с точным readback префикса BOOT и всего раздела. Recovery, GPT, Windows BCD/WBM неизменны. Последующий запуск №121 прошёл ранее падавший этап SecurityStubDxe, но остановился до общего меню с фатальной ошибкой трансляции адреса в UfsDxe; R121 не появились. Ни Linux, ни Windows через №121 не запустились. Сохраняем обе файловые системы и ранее работающий Linux; следующий шаг — полный чек цепочки загрузки по этапам, а не повторная запись вслепую.

**27.12.2026 — №122, только офлайн-проверка:** полный контроль TWRP: GPT и Recovery без изменений; ESP — 218 файлов, 3 ожидаемых различия; Linux ext4 e2fsck RC0; повторная полная проверка SHA-256 Windows #41 (~50 GB) совпала. Отдельная EDK2-сборка со штатной проверкой образов завершена RC0 (63 PE, FD 2 MiB), 11 исходных файлов сверены после сборки. Тесты UFS/board selector/bounded errors/BlockIO — 36; memory preflight — 13; explicit selection — 13 и fixture PASS. Это офлайн-проверки контрактов, не аппаратный результат. №122 не записан и не готов к аппаратному тесту: остаются подтверждение DT/RAM в одной загрузке, DMA/UFS ownership Windows и штатное EFI admission.

**Следующие исправления (не аппаратный PASS):** физически проверены конфигурации отключения глобальной эмуляции мыши при сохранении двойного открытия Dolphin и защитного отступа, штатные действия Dolphin, переустановка подписанного пакета датчиков и ограниченный по версии запуск модуля, начальная громкость 50% и условный аудиопрофиль BLS, отключение экранного debug Plymouth. KWin 3.2: первый бесплатный CI остановился на HTTP 404 до компиляции; это не ошибка исходного кода. Повторный бесплатный [CI №7, запуск 52013862223](https://github.com/pomsfgend/samsung-s10/actions/runs/52013862223) завершён SUCCESS (исходники dc19fc1e; артефакт 5ba4e713…), 62 ELF / 2309 файлов, ABI совместим с предыдущим и включает запланированный экспорт. Пакет установлен на телефон и считан заново: 2309/2309, 0 изменённых, 63 зависимости проверены; политика и отпечатки строгой проверки подписей восстановлены. Исправленный opt-in включён. Поведение жестов, клавиатуры и прокрутки ещё предстоит проверить в общей сессии.

### English: 27 December device and engineering checkpoints

- #120 was written and read back byte-for-byte, but the phone encountered a fatal SecurityStubDxe error before the common menu; the R120 TXT/BIN pair did not appear. Verified U-Boot was restored. Linux v9 reached KDE, the user confirmed Semco Wi-Fi discovery and connection, and the device report confirmed active DECON and Panfrost. The user observed no ripple and faster rendering. CPU6/trip2 binding is confirmed; full stress testing and resolution switching are not. Auto-rotation, adequate volume and global gestures failed. The logo appeared between visible diagnostic lines. Windows #41 (~50 GB) remains intact, and Windows has never started.
- #121 with the standard crypto provider was built (63 PE), written and exactly read back. Recovery, GPT, BCD/WBM remained unchanged. It passed the earlier failing SecurityStubDxe stage but stopped with a fatal UfsDxe address-translation fault before the common menu; no R121 pair or OS launch. Both file systems and the earlier working Linux are retained. The next step is a complete stage-by-stage boot-chain audit, not another blind write.
- Follow-up fixes are not hardware acceptance: physical configuration readback verified disabling global mouse emulation while preserving Dolphin double-click and camera safe-area settings, native Dolphin actions, signed sensor package reinstallation and version-limited module loading, initial audio volume 50% and conditional BLS profile, and disabling on-screen Plymouth debug. KWin 3.2 first free CI attempt stopped at HTTP 404 before compile, not a source error. Retry #7 succeeded (source dc19fc1e; artifact 5ba4e713…), 62 ELF / 2309 files, compatible ABI and intended export. Installation/readback 2309/2309, 0 altered, 63 dependencies checked; strict signature policy and fingerprints restored. Fixed opt-in enabled; gestures, keyboard and scroll require runtime validation.
- #122 is offline review only: complete TWRP audit found GPT and Recovery unchanged; ESP 218 files, 3 expected differences, Linux ext4 e2fsck RC0, full Windows #41 SHA-256 matched again. Separate EDK2 build with standard image verification returned RC0 (63 PE, FD 2 MiB); 11 source files verified after build. UFS/board selector/bounded errors/BlockIO tests: 36; memory preflight: 13; explicit selection: 13 plus fixture PASS. These are offline contract tests; #122 was not deployed or hardware-ready. Same-boot DT/RAM confirmation, Windows DMA/UFS ownership and normal EFI admission remain unresolved.


## Прогресс проекта / Project progress — 26.12.2026

Не общий «процент готовности»: один квадрат — одна строка фиксированной матрицы ниже. Синие квадраты не засчитываются как аппаратный PASS. / Each square is one listed milestone, not an overall percentage. Blue is never counted as hardware PASS. **Hardware evidence includes the earlier verified Linux installation, historic UEFI checks and current setup/readback milestones (partition metadata, image bytes, BOOT bytes). It does not show Windows functionality; #120 failed before the common menu and was rolled back.**

**Linux / KDE:** 🟩🟩🟩🟩🟩🟩🟩🟩🟥🟦🟨🟨🟩🟨

Hardware / аппаратно: **9/14** · Offline verified / офлайн: **1/14** · In progress / в работе: **3/14** · Blocked / не подтверждено: **1/14**

**Windows ARM64 / dual boot:** 🟩🟩🟩🟩🟩🟨🟩🟥🟥

Hardware / аппаратно: **6/9** · Offline verified / офлайн: **0/9** · In progress / в работе: **1/9** · Blocked / не подтверждено: **2/9**

[Единая матрица и история статусов / Milestone ledger](https://github.com/pomsfgend/samsung-s10/blob/main/PROJECT-PROGRESS.md) · [Нужна помощь / Contributors wanted](https://github.com/pomsfgend/samsung-s10/blob/main/CONTRIBUTING.md)

> Русский перевод аудита и двуязычные этапы: [PROJECT-PROGRESS.md](PROJECT-PROGRESS.md).
>
> Исторические результаты ниже сохранены с исходными датами. / The historical results below retain their original dates.

Дата: 25.12.2026, вечер. Термины: **аппаратно** — наблюдалось на реальном G973F; **офлайн** — проверено сборкой/тестом без телефона; **не готово** — нет нужной реализации или проверки.

| Компонент / Component | Состояние / State | Доказательство / Evidence and limitation |
|---|---|---|
| UEFI и GOP | Аппаратно | Устройство запускает UEFI, встроенный экран показывает интерфейс |
| UFS / ESP | Аппаратно в UEFI | Чтение накопителя и файлов; скорость измерялась порядка 56 МБ/с; это не Windows storage driver |
| Полный образ Windows 26300.9457 | Записан, метаданные проверены | Раздел NTFS распознан, BPB совпал с исходным образом; полной сквозной хеш-проверки всех байтов не заявляем |
| №111 BootMgr | Аппаратно, приём EFI | Подписанный BootMgr LoadImage/LoadedImage/Unload; BCD и NTFS BPB подтверждены. StartImage в этом тесте не выполнялся |
| №114 | Офлайн PASS | [Контрольная сборка](versions/recovery-114-offline/README.md), RC0, 63 образа; структурный BOOT v1 PASS, ещё не прошит |
| №113 | Офлайн FAIL | [Сравнительная компиляция](versions/recovery-113-offline/README.md): все объекты криптобиблиотеки собраны, несовместимость интерфейсов при линковке, новый BOOT отсутствует |
| №112 | Офлайн PASS; аппаратный FAIL | [Полная компиляция](versions/recovery-112-offline/README.md) RC0; 63 образа проверены. Пользователь установил BOOT; Видео подтверждает исключение SecurityStubDxe (data abort) до меню. Причина исследуется, Windows не стартовала |
| Запуск Windows | Не готово | Переход за ExitBootServices в предыдущих версиях не привёл к подтверждённому ядру/рабочему столу |
| Windows 23H2 | Ранее записан, сейчас локальная копия сохранена | ISO 8 724 207 616 Б (UUP-конверсия), Windows 11 Pro ARM64 22631.2861 ru-RU, два EFI файла Microsoft Authenticode Valid; отдельный NTFS 99 999 547 392 Б, 13 668 110 336 Б занято, 4Kn, WIM index 2, apply RC0. 94 подтверждённых непрерывных участка, 99 999 547 392 Б записано; 107 штатных EFI-файлов размещены и сверены; GPT и Recovery сохранены. Windows не запускалась; затем владелец выбрал заменить системный раздел на Linux. |
| Ранний логотип | Аппаратно | Пользователь увидел новый логотип до UEFI после перезапуска; архив изменён только в согласованной части, readback совпал |
| Анимация UEFI v2 | Офлайн подготовка | Предпросмотр согласован только для теста. Первый кадр скомпилирован в №112; дельта полной анимации для следующей версии прошла изолированные тесты ([отчёт](versions/recovery-113-animation-delta/README.md)); новый образ не собран и не прошит |
| ACPI и драйверы | Частично офлайн | Таблицы/компоненты проверены отдельно; реальные владельцы ресурсов, IRQ и подписанные пакеты остаются необходимыми |

Нативный драйвер накопителя изучается отдельно. Штатный `storufs.sys` присутствует в 23H2, но требуемая аппаратная привязка G973F не доказана. Автор [wu4nk](https://github.com/wu4nk/exynos-woa/blob/55d548042a3078640c380923e1a9d7067f753f4e/driver_status_s10.md) сообщает о реальной Windows на SM-G973F с собственным miniport и ограничениями; чужая конфигурация не доказывает запуск этого образа. Проверка WDK ApiValidator подтверждает допустимость импортируемых интерфейсов, а не аппаратную работу. Подписанный стандартный BootMgr не доказывает доступ Windows к UFS после завершения UEFI.

По умолчанию сохраняется штатная проверка подписей, изоляция оборудования и самостоятельная диагностика обычными системными механизмами.

## Следующий Linux checkpoint v5: реальные результаты, не только установка

- Подтверждены ручная ориентация и горизонтальная блокировка/пробуждение KDE; начальный SDDM остался вертикальным, видны артефакты. Масштаб 225%. EN/RU и увеличенные визуальные кнопки/клавиатура физически подготовлены; ARM qmllint восьми точных исходников/кандидатов exit 0, но это не полноценная работа greeter. Dolphin touch double-tap исходный patch имеет 12 чистых тестов PASS, полноценная сборка приложения и аппаратное исправление не выполнены.
- В 22,7-секундном видео виден переход меню около 0,2–0,3 с **после видимого начала**, рывки прокрутки, пользователь не заметил существенного улучшения. Это не FPS или точная задержка касания. 20-секундный интерактивный замер подготовлен, ждём новый отчёт.
- v5 ранее выдал COMPLETE 4/4; отчёты и новый `display-ownership.txt`/`status.txt` в `~/.s10-diagnostics/reports`. Ранее подтверждены BT scan 3 устройства и переключение дисплея Power. Wi-Fi: ошибка regdb исчезла, точный CID модуля не виден в 15 исторических логах, два документированных stock варианта, инициализация остаётся неуспешной; не подбирать NVRAM наугад. Зарядка наблюдалась 5 V/~0,4 A, быстрая не подтверждена.
- 86 новых подписанных приложений/зависимостей установлены штатно, все Qk PASS и прежние версии неизменны. Пользовательское использование всех приложений отдельно не проверено. Точный публичный lock сохранён, бинарные пакеты не распространяются.
- **Панель: фактическая неудача.** После staged one-time изменения док слишком уменьшился, появились элементы редактирования/виджеты сверху, камера продолжает перекрывать содержимое. Планируется точный откат, ещё не подтверждён; исходник архивный, не применять. **Аудио v2: фактическая неудача:** режим mono даёт шипение, stereo/physical остаются очень тихими; ранее mono/physical RUNNING 100%/0dB не обеспечивали громкость. Стандартная опция 150% не является доказательством улучшения аппаратного звука. Не вводить новых произвольных усилений.
- Plymouth: signed package 512/512 Qk, новый initramfs 19 620 604 Б SHA-256 `11178895e464ab623d0c4034fd38e3f3f145ea29fd84db7aeeaf8db2c57ea853`, проверка CPIO 1108 записей, BLS default 10 с с сохранёнными тремя debug-профилями. После перезагрузки пользователь всё ещё видит стартовые строки; графическая заставка не подтверждена. Исходная статическая тема архивирована без приватной картинки.
- Дополнительный guarded DECON модуль/DTB/BLS физически staged, не выбран и не активирован; точный guard source сохранён. Нет нового режима/частоты/ускорения на аппаратном уровне. Не запускать спекулятивные изменения до измерений.

[Исходники v5, включая отчёты об unsuccessful candidates](https://github.com/pomsfgend/samsung-s10/tree/linux/native-kde-source/post-login-v5) — архив, не рекомендуемый универсальный установщик. Приватные отчёты, artwork, OEM и бинарники не публикуются.


### Historical status reading guide (25 December)

The original table is dated 25 December; later results above and the [milestone ledger](PROJECT-PROGRESS.md) take precedence. UEFI/GOP and UFS/ESP reads were verified on hardware (UEFI read speed around 56 MB/s, not a Windows storage-driver result). The earlier Windows image had metadata checks; #111 verified signed BootMgr admission only, without StartImage. #112 passed compilation and failed on-device before the menu; #113 comparison failed at link; #114 offline packaging passed. No Windows kernel/desktop had started. Earlier branding and animation observations distinguish a user-observed logo from offline animation candidates. ACPI and drivers were partly checked offline, not confirmed as platform-owned native devices. The author's reported SM-G973F Windows result does not establish a successful boot of this project image. WDK ApiValidator and signed BootMgr are not proof of working native UFS.
