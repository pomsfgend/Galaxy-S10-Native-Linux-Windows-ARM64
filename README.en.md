# Galaxy S10 Native Linux & Windows ARM64 | Linux branch • Arch Linux ARM & KDE Plasma

[English section](#english-summary) · [Русский](README.md)


**Автор проекта / Project author:** [pomsfgend / g2gb2b](https://github.com/pomsfgend) · [Авторы / Credits](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/main/AUTHORS.md) · [Исходники / Upstream](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/main/UPSTREAM.md) · [AI assistance](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/main/AI-ASSISTANCE.md).

> **Start here / Начать здесь:** [общая карта проекта](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/main/START-HERE.md) · [единый проверенный bootstrap и подготовка Ubuntu/WSL](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/main/build/README.md) · [Linux autobuilder](linux-autobuilder/README.md) · [проверенный аудит сборки](builder/reviews/clean-baseline-20261226).


[Русский / Russian page](README.md)

## Project overview / О проекте

EN: The Linux branch of Galaxy S10 Native Linux & Windows ARM64 researches a native Arch Linux ARM + KDE Plasma desktop on the exact Samsung Galaxy S10 SM-G973F (beyond1lte, Exynos 9820). It is not an Android container, VNC or a remote PC desktop. Native Linux and KDE login are verified on the physical test board; a universal installer is not available. The defective CC1/CC2 USB-C lines and modem are particular to this development device. Hardware capability and offline development checkpoints are tracked separately.

RU: Ветка Linux описывает настоящий нативный Arch Linux ARM + KDE Plasma на Samsung Galaxy S10 SM-G973F (beyond1lte, Exynos 9820), а не контейнер Android, VNC или удалённый рабочий стол. Нативный Linux и вход KDE подтверждены на физической тестовой плате; универсального установщика нет. Неисправные линии CC1/CC2 USB-C и модем относятся к этому экземпляру. Аппаратные возможности и офлайн-контрольные точки учитываются отдельно.

## Navigation / Навигация

| English | Русский | Document |
|---|---|---|
| Project status and measured evidence | Статус и фактические результаты | [STATUS.md](STATUS.md) |
| Native boot architecture and historical checkpoints | Нативная загрузочная архитектура и история | [BOOT-ROUTE.md](BOOT-ROUTE.md) |
| Linux history | История Linux | [HISTORY.md](HISTORY.md) |
| Published offline test | Опубликованный офлайн-тест | [BUILD.md](BUILD.md) |
| Historical roadmap | План развития | [ROADMAP.md](ROADMAP.md) |
| Kernel and initramfs evidence | Отчёт ядра и initramfs | [KERNEL-FHANDLE-RESULT.md](KERNEL-FHANDLE-RESULT.md) |
| U-Boot offline evidence | Офлайн-сборка U-Boot | [UBOOT-OFFLINE-RESULT.md](UBOOT-OFFLINE-RESULT.md) |
| Licenses and upstream authors | Лицензии и авторство | [LICENSES.md](LICENSES.md) · [UPSTREAM.md](UPSTREAM.md) |
| Reporting issues | Сообщить об ошибке | [REPORTING.md](REPORTING.md) |

## 27.12.2026 — Latest verified development status / Последние подтверждённые результаты

**Актуальное дополнение / Latest update — 27.12.2026:** Dolphin ARM64 26.12.0-1.1: [GitHub CI #52099532838](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/actions/runs/52099532838) завершилась успешно (компиляция и упаковка PASS; 633/633 подписанные зависимости сверены). Сам пакет не выгружен, подпись пакета и аппаратная работа ещё не подтверждены. Видео: владелец наблюдал воспроизведение 2K, 4K с небольшими задержками, HDR не подтверждён. UFS R9 — 49 офлайн-тестов, не подтверждение драйвера на телефоне; Mu №123 полностью собрана (63 PE), новый согласованный кандидат таймера в сборке. / Dolphin ARM64 26.12.0-1.1 build and packaging passed; all 633 signed dependencies verified. Package upload skipped, package signature and device behavior unverified. Owner observed 2K playback and slight 4K stutter; HDR unverified. UFS R9: 49 offline tests, no hardware driver proof; full Mu #123 (63 PE) built, next coherent timer candidate being built. [Актуальная история / Current chronology](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/main/docs/wiki/Version-History.md).

| Component / Компонент | English | Русский |
|---|---|---|
| Linux v9 / KDE | Native login passed via restored U-Boot. | Нативная загрузка и вход в KDE подтверждены через восстановленный U-Boot. |
| Wi-Fi | Semco scan, connection and speed observed: 240.8/169.61 Mb/s download/upload, link 260 Mb/s. Murata comparison pending. | Семко: поиск, подключение и скорость 240,8/169,61 Мбит/с загрузка/отдача, соединение 260 Мбит/с. Сравнение с Murata впереди. |
| Display / GPU | DECON and Panfrost actual GLES 3.1; no ripple, brightness adjustment confirmed. Linked DECON patch2 (111 CRC) and signed PanVK packages offline only; physical 1080 mode, Vulkan, max GPU and load scores unconfirmed. | DECON/Panfrost с реальным GLES 3.1; ряби нет, яркость регулируется. DECON patch2 (111 CRC) слинкован, PanVK подписан, только офлайн; 1080, Vulkan, максимальная частота GPU и нагрузочные результаты ещё не подтверждены. |
| Touch / UI | Basic touch, manual and corrected automatic rotation confirmed. UI at 225% and native scroll remain to be tested with further fixes; Dolphin ARM64 CI build passed, package not uploaded; Writer awaits build. | Базовый тач, ручной и исправленный автоматический поворот подтверждены. UI при 225% и нативную прокрутку ещё предстоит проверить с новыми исправлениями; Dolphin ARM64 собран CI, пакет не выгружен; Writer ожидает сборки. |
| Bluetooth | Scan previously observed; actual pairing not confirmed. | Поиск устройств ранее подтверждён; полноценное соединение не подтверждено. |
| Audio and logo | Speaker volume remains too low; logo appears but technical text remains visible. | Громкость динамиков недостаточна; логотип отображается, но технические строки остаются видимыми. |
| Dual boot / Windows | ~50 GB Windows image readback passed; second P/W/L: EFI admission and WinPE memory lower-bound preflight only. ACPI/GIC/UFS unresolved, no WIM/kernel/desktop boot. | Раздел Windows ~50 ГБ считан и проверен; второй P/W/L: только допуск EFI и нижняя оценка RAM WinPE. ACPI/GIC/UFS не решены, WIM/ядро/рабочий стол не запускались. |
| Windows storage research | 229/229 isolated UFS tests passed; ARM64 COFF library with 11 objects, no complete SYS or verified resource owner. Offline evidence only. | 229/229 изолированных тестов UFS прошли; библиотека ARM64 COFF из 11 объектов, без полноценного SYS и подтверждённого владельца ресурсов. Только офлайн-доказательство. |
| Public bootstrap | Both pinned branch checkouts and five host test groups verified. This is not a device installer. | Проверены закреплённые версии обеих веток и пять групп хостовых тестов. Это не установщик для телефона. |

**Второй аппаратный прогон / Second physical P/W/L test:** меню и Linux работают, Windows EFI admission и предварительная оценка RAM WinPE подтверждены только как проверки загрузочной подготовки; фактический WIM/Windows kernel/desktop не запущены. ACPI/GIC и реальный владелец UFS остаются нерешёнными. / Menu and Linux work; Windows EFI admission and WinPE memory lower-bound checks establish preflight only. No actual WIM/Windows kernel/desktop boot. ACPI/GIC and native UFS ownership remain unresolved. [ADK26100 source review](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/main/experiments/20261227-adk26100-W-precheck-review).

**Новые офлайн-результаты / Latest offline milestones:** Mu №123 собран полностью (63 PE), тихий U-Boot слинкован; это не подтверждение нового запуска. MFCv13 слинкован как внешний ARM64 `.ko` (3 920 296 Б, точный vermagic v9, BTF, 122/122 CRC, SHA-256 `33e5cd05b3e8cf8328c12c3e83329f47d87a9083b57a2622ae2dec7ea8c252c8`); точная штатная прошивка HWC2 извлечена и проверена локально, выключенный DT-кандидат скомпилирован. Декодирование на нашей плате не проверено; прошивка и бинарник не распространяются. [Первичный источник MFCv13](https://github.com/omnipha/linux-samsung-s10-exynos9820/tree/f8041259983f16101087ac39fad4cf1fed0bd948). [DECON review patch2](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/06341a509ac35f09d9b5574f98f78329a464b4ec/graphics/decon-v9-modeset-review-20261227) слинкован с точной v9 ABI (111 CRC), 1080×2280 ещё не переключалось; два подписанных пакета PanVK подготовлены, Vulkan на телефоне не проверен. EQ15 пакеты подготовлены; Dolphin ARM64 собран CI, пакет не выгружен; Writer ожидает сборки. / Mu #123 full image built (63 PE), quiet U-Boot linked; no new boot claim. MFCv13 linked as an external ARM64 `.ko` (3,920,296 bytes, exact v9 vermagic, BTF, 122/122 CRC, SHA-256 as above); exact stock HWC2 firmware extracted and verified locally, disabled DT candidate compiled. Decode on our board is untested; firmware and binary are not distributed. [Primary MFCv13 source](https://github.com/omnipha/linux-samsung-s10-exynos9820/tree/f8041259983f16101087ac39fad4cf1fed0bd948). DECON patch2 linked with exact v9 ABI (111 CRC), no physical 1080×2280 switch; two signed PanVK packages acquired, Vulkan not tested on the phone. EQ15 packages prepared; Dolphin ARM64 CI build passed, package not uploaded; Writer awaits build.

**Отдельная исправная донорская плата / Separate healthy donor board:** штатный Android 13: 50/50 образцов регистрации состояния, два цикла отключения/повторного подключения дока, подтверждены DFP host + sink, USB-питание, мышь и восстановление HDMI 1080p60. Это не доказательство работы без CC, нативного Linux/Windows USB/HDMI или повреждённой основной платы. / Stock Android 13: 50/50 state observation samples, two dock unplug/replug cycles, DFP host + sink, USB power, mouse and recovered 1080p60 HDMI confirmed. This is not evidence of operation without CC, native Linux/Windows USB/HDMI, or the damaged main board. [USB2 extcon candidate and passive report / кандидат и пассивная диагностика](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/7441d2559e9b2e1ef8fd73bc814beaf059c71701/usb/normal-dock-role-review-20261227): офлайн 6 fixture-тестов, не активирован / 6 offline fixture tests, not activated.

**Дополнительные офлайн-проверки / Additional offline checks:** [Mu TimerDxe](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/main/experiments/20261227-mu123-timer-component-review) — 2 ARM64 component links, 5 getter fixtures; не полный BOOT / not full BOOT. [MAX77705 stage10](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/linux/usb/stage10-provider-error-review-20261227) — 18/18 mocked tests, selected object only; не включён / inactive. [MFCv13 closure](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/linux/media/mfc-v9-closure-review-20261227) — 5/5 exact ABI modules; hardware V4L2 not run / аппаратный V4L2 не запускался. [EQ/PanVK preflight](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/linux/userspace/package-preflight-review-20261227) — 17 archives, 2485 paths, 16 tests, LSP 1.2.38; не установка / no install. [OSK classifier](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/linux/userspace/osk-protocol-review-20261227) — 17 synthetic cases; не исправление и не реальная сессия / not a fix or live session.

[Build / Сборка](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/main/build/README.md) · [Project ledger / Матрица проекта](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/main/PROJECT-PROGRESS.md). Historical numbers and earlier candidate states below remain unchanged. / Исторические счётчики и состояния предыдущих кандидатов ниже сохранены без изменений.

## 27.12.2026 — Current evidence / Актуальная сводка

### English — actual hardware outcome

- #120 was written and byte-verified, but failed in SecurityStubDxe before the common menu. No R120 TXT/BIN pair appeared. Verified U-Boot was restored; Linux v9 then booted. Semco Wi-Fi found networks and connected (owner-confirmed); DECON and Panfrost were active per report. The owner observed no display ripple and improved performance. CPU6/trip2 binding was confirmed; full load testing and native resolution switching are still unconfirmed.
- Auto-rotation, full speaker volume and global touch gestures did not pass. The logo appeared between visible technical output. Windows #41 (~50 GB) remains intact; Windows has not booted.
- #121 with the standard crypto provider built (63 PE) and was physically written with exact BOOT readback; Recovery, GPT, BCD/WBM unchanged. It passed the earlier failing SecurityStubDxe stage but stopped with a fatal UfsDxe address translation error before the menu; no R121 logs. Neither OS booted via #121.
- #122 is an **offline-only** checkpoint. TWRP checks: GPT and Recovery unchanged; ESP 218 files, three expected differences; ext4 e2fsck RC0; Windows #41 full SHA-256 matched. Standard image verification retained, EDK2 RC0 (63 PE, FD 2 MiB), 11 source files verified after build. Contract test counts: UFS/board selector/bounded errors/BlockIO 36, memory preflight 13, explicit selection 13 and fixture PASS. #122 was not flashed or ready for device testing. Open: DT/RAM validation in one boot, Windows UFS ownership and standard EFI admission.
- Subsequent fixes are preparation, not hardware PASS: global mouse emulation disabled while retaining the Dolphin double-open setting and camera-safe inset, signed sensor package reinstalled, version-bounded module start, starting volume 50% and conditional BLS audio profile, Plymouth screen debug disabled. KWin 3.2 initial CI HTTP 404 was before compilation; free retry [CI #7](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/actions/runs/52013862223) SUCCESS, 62 ELF / 2,309 files. Package installation/readback 2,309/2,309, zero changed, 63 dependencies checked; corrected opt-in enabled. Touch, keyboard and scroll behavior remain to be tested.

### Русский — аудит исторического сборщика

Закреплённая базовая сборка Linux cf43 / U-Boot dec4927b отделена от физического комплекта v9/#120 от 26.12. Подлинная база Arch и 594/594 пакета проверены, 32/32 точных Git-блобы исходников сверены. Чистая сборка ядра (22/22 модуля) PASS. Image отличается от эталона на 95 байт, объяснённых build IDs, временем и epoch initramfs (не побайтное совпадение). Чистая офлайн-сборка U-Boot PASS; Android BOOT отличается на 29 байт из-за даты сборки, времени FIT и производного хеша заголовка (не побайтное совпадение). Отдельное предложение фиксированной метаинформации только в исходниках и узкие fixture-тесты PASS; второй полный независимый build и compat-vDSO не запускались. Полная изолированная транзакция rootfs отложена из-за места; аппаратная готовность не заявляется, исходный сборщик не изменён. [Публичный отчёт](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/linux/builder/reviews/clean-baseline-20261226).

### Project status / Матрица проекта

[Canonical milestone ledger / Единая матрица](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/main/PROJECT-PROGRESS.md) · [Contributors wanted / Нужна помощь](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/main/CONTRIBUTING.md) · [Report guide / Инструкция для отчётов](REPORTING.md)

The milestone colors count listed evidence, not an overall percentage of OS/device readiness. Historical records below retain their original dates; the current result above supersedes earlier pending radio/display observations. / Цвета отражают отдельные подтверждённые вехи, а не процент готовности ОС и устройства. Исторические результаты сохраняют исходные даты; текущая сводка выше заменяет ранние заявления об ожидании проверки радио и экрана.

## English — Guide to historical Linux milestones

The original dated reports below retain their data, tables, exact checksums and source links. Ten primary preparation/first-boot milestones were completed, including authenticated Arch ARM rootfs, extraction/metadata, ext4 checks, 594/594 KDE packages and signatures, exact kernel/DTB, corrected kernel/initramfs, rootfs/EFI transfer, and verified KDE desktop login. They are not an overall device readiness percentage.

- Hardware observed: eight CPU cores and ~7.2 GiB RAM; native KDE desktop at 60 Hz, touch and login, Panfrost render/DRM; both speakers produce sound but earlier levels required work. Microphone, complete charging modes, cameras, GNSS, USB/dock, sensors, power management and sleep require their individual evidence. Bluetooth scan saw three devices; display power button off/on passed. Wi-Fi history progressed from missing firmware and initialization failure to owner-confirmed Semco connection in v9 (latest outcome above).
- Official post-login packages and diagnostic checkpoints v2–v4 installed/checked separately; the diagnostics save local reports. Sound, touch, charging and interface adjustments are not hardware PASS simply because their files were installed.
- Latency audit: earlier animation and blur adjustments did not resolve lag by user report. Idle CPU 3.0→2.8%, iowait zero; devfreq 156–433 MHz, idle samples only initially. Later active measurement and display ownership findings remain in dated record. FPS was not inferred from user video alone. Subsequent DECON activation explains improved presentation observed in v9, but actual native mode switching and full load scores remain outstanding.
- v5/v6: manual orientation and landscape lock/wake verified; initial SDDM vertical with artifacts, enlarged controls and EN/RU keyboard prepared. Signed stress/glmark2 tools were installed, but actual benchmark results unavailable. The early SSP sensor module and disabled DT candidates were offline-only. v6 diagnostic completed 5/5, and the owner did not see Plymouth graphics despite successful service logs.
- v7/v8: historical diagnostic updates, guarded display/thermal candidates, gesture/camera-safe layout tests, sound fixture and firmware evidence were prepared independently. Their counts and source references remain below. KWin candidate testing, audio listening, actual load results and Windows ownership were not established at those historical stages.
- Equal partition preparation was physically verified later: 49,999,249,408 B Linux, 50,000,297,984 B Windows; 39 other entries preserved byte-exact and header/entry CRCs PASS. Linux v9 subsequently ran via restored U-Boot; current dual-boot progress and limitations appear at the top.

## Русский — историческая подготовка v9 и v8

- v9: согласованные Image, initramfs, 24 модуля и 1400 CRC проверены; при этом историческом этапе профили были размещены, но не активированы. ESP 214 файлов сохранены, шесть файлов путей firmware A/B сверены. Компиляция KWin 6.8.4 и целостность пакета 2309 файлов подтверждены, 63 зависимости проверены; на тот момент тест жестов не проводился. Равная геометрия Linux/Windows подтверждена отдельно, окончательная запись образа и фактические результаты указаны выше.
- v8: исходные дельты touch/drag и отступа камеры прошли apply/reverse, 15 тестов жестов и 11 тестов геометрии PASS (4 ориентации и 7 ошибочных вводов). Начальная полная сборка KWin тогда ещё ожидалась. Диагностика v7 6/6 подтвердила обнаружение serial console и принудительный текстовый режим Plymouth; новый профиль только подготовлен. CPUCL2 max_state11 и отсутствие привязки trip2 установлены; две отдельные конфигурации не активированы, trips/OPP не изменены. Guard 10/10 PASS, не реальные оценки нагрузки. Речевой стерео-тест 19,067 с проверен по байтам, прослушивание ещё не выполнено. Изображение Windows 50 GB собрано офлайн, общий U-Boot compile/link RC0, 15 синтетических тестов; реальный Windows provider/UFS ownership на том этапе отсутствовал.

---



## Clean historical baseline builder audit — 26.12.2026

The locked cf43 Linux / dec4927b U-Boot baseline is separate from the historical 26 Dec v9/#120 physical kit. Signed Arch base and 594/594 packages verified, source 32/32 exact Git blobs. Clean kernel compile with 22/22 modules PASS; reference Image differs in 95 bytes, fully accounted for by build IDs, timestamp and initramfs epoch metadata (not bit-identical). Local offline U-Boot clean compile PASS; reference Android BOOT differs in 29 bytes: build date, FIT timestamp and derived header hash (not bit-identical). Optional fixed-metadata source-only proposal and focused fixture tests PASS; independent second full build and compat-vDSO target not run. Full isolated rootfs transaction deferred due to disk capacity; no hardware acceptance claim and no changes to original builder. [Public source/proof review](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/linux/builder/reviews/clean-baseline-20261226).

**27.12.2026 — фактический результат испытания:** №120 был записан и прошёл побайтовую проверку, но на телефоне произошла фатальная ошибка SecurityStubDxe до общего меню. Пара R120 TXT/BIN не появилась. Восстановлен проверенный U-Boot; Linux v9 загрузился, Semco Wi-Fi обнаружил сети и подключился (подтверждено пользователем), DECON и Panfrost активны по отчёту, рябь отсутствует и скорость выше по наблюдению пользователя. Привязка CPU6/trip2 подтверждена; полноценный нагрузочный тест и смена разрешения ещё не подтверждены. Автоповорот, полноценная громкость и глобальные жесты не прошли; логотип отображается между видимыми техническими строками. Раздел Windows #41 (~50 GB) сохранён, Windows ни разу не запущена. №121 со штатным криптопровайдером собран (63 PE), физически записан с точным readback префикса BOOT и всего раздела. Recovery, GPT, Windows BCD/WBM неизменны. Последующий запуск №121 прошёл ранее падавший этап SecurityStubDxe, но остановился до общего меню с фатальной ошибкой трансляции адреса в UfsDxe; R121 не появились. Ни Linux, ни Windows через №121 не запустились. Сохраняем обе файловые системы и ранее работающий Linux; следующий шаг — полный чек цепочки загрузки по этапам, а не повторная запись вслепую.

**27.12.2026 — №122, только офлайн-проверка:** полный контроль TWRP: GPT и Recovery без изменений; ESP — 218 файлов, 3 ожидаемых различия; Linux ext4 e2fsck RC0; повторная полная проверка SHA-256 Windows #41 (~50 GB) совпала. Отдельная EDK2-сборка со штатной проверкой образов завершена RC0 (63 PE, FD 2 MiB), 11 исходных файлов сверены после сборки. Тесты UFS/board selector/bounded errors/BlockIO — 36; memory preflight — 13; explicit selection — 13 и fixture PASS. Это офлайн-проверки контрактов, не аппаратный результат. №122 не записан и не готов к аппаратному тесту: остаются подтверждение DT/RAM в одной загрузке, DMA/UFS ownership Windows и штатное EFI admission.

**Следующие исправления (не аппаратный PASS):** физически проверены конфигурации отключения глобальной эмуляции мыши при сохранении двойного открытия Dolphin и защитного отступа, штатные действия Dolphin, переустановка подписанного пакета датчиков и ограниченный по версии запуск модуля, начальная громкость 50% и условный аудиопрофиль BLS, отключение экранного debug Plymouth. KWin 3.2: первый бесплатный CI остановился на HTTP 404 до компиляции; это не ошибка исходного кода. Повторный бесплатный [CI №7, запуск 52013862223](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/actions/runs/52013862223) завершён SUCCESS (исходники dc19fc1e; артефакт 5ba4e713…), 62 ELF / 2309 файлов, ABI совместим с предыдущим и включает запланированный экспорт. Пакет установлен на телефон и считан заново: 2309/2309, 0 изменённых, 63 зависимости проверены; политика и отпечатки строгой проверки подписей восстановлены. Исправленный opt-in включён. Поведение жестов, клавиатуры и прокрутки ещё предстоит проверить в общей сессии.

**Сообщить об ошибке / Report:** [Linux](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/issues/new?template=linux-bug.yml) · [Windows ARM64](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/issues/new?template=windows-bug.yml) · [Предложение](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/issues/new?template=feature.yml) · [Все Issues](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/issues) · [Инструкция и журналы](REPORTING.md).

![Device](https://img.shields.io/badge/Device-SM--G973F-16a34a)
![Architecture](https://img.shields.io/badge/Architecture-AArch64-2463eb)
![Arch Linux ARM](https://img.shields.io/badge/Arch%20Linux-ARM-1793D1)
![Desktop](https://img.shields.io/badge/Desktop-KDE%20Plasma-1d99f3)
![Status](https://img.shields.io/badge/Status-Native%20KDE%20boot-16a34a)

**Samsung Galaxy S10 SM-G973F — beyond1lte — Exynos 9820**

Отдельная Linux-ветка [Galaxy S10 Native Linux & Windows ARM64](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/main) исследует запуск настоящей нативной настольной системы **Arch Linux ARM + KDE Plasma** на процессоре телефона. Не Android-контейнер, не VNC рабочего стола другого ПК, не удалённая система. Цель — запуск собственного ядра Linux, системной файловой структуры, графической среды и периферии на точном Samsung S10.

> [!IMPORTANT]
> Проект экспериментальный. **Нативный Arch Linux ARM и рабочий стол KDE Plasma реально запущены на нашем SM-G973F; владелец вошёл в систему.** Это аппаратный результат одной платы, не готовый универсальный порт или установщик. У тестовой платы повреждены CC1/CC2 USB-C и неисправен модем, который исключён из реализации; это не является ограничением исправных S10.

**Быстрые ссылки:** [Основная ветка Windows/UEFI](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/main) · [Статус](STATUS.md) · [Загрузочная цепочка](BOOT-ROUTE.md) · [История Linux](HISTORY.md) · [План](ROADMAP.md) · [Сборка](BUILD.md) · [Авторы](UPSTREAM.md).


**26.12.2026 — исторический этап:** физическая разметка 50/50 и запись #120 проверены; последующая ошибка и откат отражены выше. Актуальные сведения — [матрица проекта](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/main/PROJECT-PROGRESS.md).

## Прогресс проекта / Project progress — 26.12.2026

Не общий «процент готовности»: один квадрат — одна строка фиксированной матрицы ниже. Синие квадраты не засчитываются как аппаратный PASS. / Each square is one listed milestone, not an overall percentage. Blue is never counted as hardware PASS. **Hardware evidence includes the earlier verified Linux installation, historic UEFI checks and current setup/readback milestones (partition metadata, image bytes, BOOT bytes). It does not show Windows functionality; #120 failed before the common menu and was rolled back.**

**Linux / KDE:** 🟩🟩🟩🟩🟩🟩🟩🟩🟩🟦🟨🟨🟩🟨

Hardware / аппаратно: **10/14** · Offline verified / офлайн: **1/14** · In progress / в работе: **3/14** · Not confirmed / не подтверждено: **0/14**

**Windows ARM64 / dual boot:** 🟩🟩🟩🟩🟩🟨🟩🟥🟥

Hardware / аппаратно: **6/9** · Offline verified / офлайн: **0/9** · In progress / в работе: **1/9** · Blocked / не подтверждено: **2/9**

[Единая матрица и история статусов / Milestone ledger](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/main/PROJECT-PROGRESS.md) · [Нужна помощь / Contributors wanted](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/main/CONTRIBUTING.md)

## 26.12.2026 — v9: объединённое ядро, физически подготовлено
 
Контрольная точка: [native-kde-source/post-login-v9](native-kde-source/post-login-v9/README.md). Отдельное ядро `7.2.0-rc2-gcf43bd497a47-fhandle-s10v9`, 24/24 ELF modules, 1400/1400 CRC. Первоначально размещено 26 декабря; 27 декабря Linux v9 успешно загружен через восстановленный U-Boot. Фактический результат указан выше.
 

## 1. Цель и аппаратные ограничения

| Параметр | Данные проекта |
|---|---|
| Модель | SM-G973F, Galaxy S10 Exynos |
| Кодовое имя | beyond1lte |
| SoC | Exynos 9820 (ARM64) |
| ОЗУ / UFS | 8 ГБ / 128 ГБ на тестовой плате |
| Экран | OLED 1440 × 3040, сенсор Y771 |
| GPU | Mali-G76, целевой открытый драйвер Panfrost/Mesa |
| Сеть | BCM4375 Wi-Fi и Bluetooth |
| Аудио | Exynos ABOX / Cirrus, динамики и микрофоны |
| Питание | Samsung ACPM/MFD S2MPS19, MAX77705 |
| USB-C | CC1/CC2 повреждены; автоматическое согласование ролей/DP имеет физическое ограничение |
| Модем | Неисправен, намеренно исключён |
| Камеры | Три задние — цель исследования; фронтальная отсутствует |

Проект не предназначен для beyond0lte (S10e), beyond2lte (S10+) и Snapdragon. Исходники общего SoC используются только после отдельного сопоставления платы. Состояние питания, экранной панели и USB на конкретном экземпляре нельзя переносить на все устройства.

## 2. Загрузочная архитектура

```mermaid
flowchart TD
    A["U-Boot · Linux-first"] --> B["EFI entry"]
    B --> C["Image · DTB"]
    C --> D["Initramfs"]
    D --> E["UFS · ext4"]
    E --> F["Arch · systemd"]
    F --> G["SDDM"]
    G --> H["KDE Plasma"]
    H --> I["Периферия"]
```

Эта цепочка реально пройдена до KDE на тестовом телефоне через Linux-first U-Boot. Используется обычный EFI-путь, точное ядро/DTB/initramfs и Linux ext4 на UFS. Прежняя Mu-Silicium ветка №111 отдельно доказала чтение своего накопителя и FAT, но не полный запуск Linux. Общая Windows/Linux загрузочная архитектура ещё исследуется.

## 3. Реальные результаты 25.12.2026

| Веха | Артефакт / результат | Состояние |
|---|---|---|
| Подлинность rootfs | Оригинальный Arch ARM архив проверен GPG | PASS |
| Распаковка | 35 290 файлов с сохранением метаданных исходной системы | PASS |
| Базовый ext4 | 8 589 934 592 Б; e2fsck, ACL/xattr и SHA256 | PASS |
| Пакеты KDE | 594/594 официальных архивов, подписи и контрольные суммы | PASS |
| ARM64 сборочная среда | Изолированная QEMU userspace, штатный pacman | PASS |
| Установка KDE | 455 новых, 75 обновлённых, 64 уже актуальных; 594/594 точных версий, всего 618 пакетов | PASS |
| Окончательный ext4 | 12 884 901 888 Б логически, 4 670 926 848 Б выделено | PASS |
| Точное ядро и DTB | Linux 7.2.0-rc2-gcf43bd497a47, 22 из 22 совпадающих модулей | Офлайн PASS |
| Минимальный initramfs | Диагностический RAM-only вариант; не монтирует диск | Офлайн PASS |
| Системный initramfs | 15 784 144 Б; штатный mkinitcpio, компоненты systemd/udev/ext4/fsck | Офлайн PASS |
| Точная конфигурация | Обязательный для systemd CONFIG_FHANDLE и штатный EXPORTFS включены; точный исходник, LLVM 21.1.8/pahole 1.32 | Сборка PASS |
| Исправленное ядро | Скомпилирован Linux 7.2.0-rc2-gcf43bd497a47-fhandle, 22/22 модулей совпали | Офлайн PASS |
| DTB | Точный DTB совпал с опубликованным релизом; отдельно сохранён DTB с отключённым неисправным модемом | Офлайн PASS |
| Совпадающий системный initramfs | Новый 15 425 558 Б, содержимое и версия модулей проверены | Офлайн PASS |
| Запись Linux rootfs и EFI | 12 ГиБ и 6 EFI-файлов записаны, хеши и GPT проверены | Аппаратная подготовка PASS |
| Первый U-Boot | Историческая попытка: ранний UFS OCS 7 до чтения EFI | Исторический FAIL |
| Linux-first U-Boot | BOOT SHA-256 `9b7904b4cb8075f9c6c1c04126dce778e41fd3ebb307418a0f3f72c573eced46`, чтение ESP #37 и запуск Linux на ext4 #39 | Аппаратный PASS |
| Нативный запуск и KDE | Ядро, systemd, SDDM, вход пользователя в KDE Plasma на самой плате | Аппаратный PASS |
| Периферия | 8 CPU, около 7,2 ГиБ RAM, экран 60 Гц, Panfrost render, тач; остальное по таблице ниже | Частичная аппаратная проверка |

### Готовая файловая система

- KDE Plasma 6.8.4, KWin 6.8.4, SDDM 0.21.0, Mesa 26.3.3.
- NetworkManager, systemd-resolved и SDDM включены; ModemManager отключён.
- Пакетный кэш сохранён отдельно, подписи и контроль свободного места не отключались.
- Первоначальный rootfs сохранён. Основные файлы подготовлены в новом образе, а не поверх базового.
- Проверены 594 точных версии, 618 директорий базы pacman, 10 ACL/xattr записей; e2fsck завершён без ошибок.
- SHA-256 финального ext4: `2210ece35ed8f6ebad260b38ccda596837f4104c4536674603dc151cac4341e0`.

### Ядро, DTB и initramfs

Исходный релиз [omnipha / beyond1lte-kernel-cf43bd497a47](https://github.com/omnipha/linux-samsung-s10-exynos9820/releases/tag/beyond1lte-kernel-cf43bd497a47) предназначен именно для SM-G973F. Его точная ревизия `cf43bd497a4775d2adc996d1a97f0af552e5874c`; оригинальный Image длиной 39 363 072 Б и DTB 46 444 Б проверены. Модули относятся к одному релизу.

Отдельно сформирован системный initramfs на Arch ARM с обычным mkinitcpio 41-4 и systemd 262.3-1. Его SHA-256 `ab206e020427eeff1cdb2f8ce0622788c4ddfcf8d6e1fad076ced207bf8024d6`. В архиве подтверждены штатный PID1, udev, fsck.ext4 и переход к корню; генератор монтирования по UUID проверен на синтетических данных. Это описание раннего офлайн-результата; позднее совпадающий системный initramfs реально запустил Linux с UFS.

В ходе проверки обнаружено, что исходный конфиг ядра не содержит CONFIG_FHANDLE, требуемый [systemd v262.3](https://github.com/systemd/systemd/blob/v262.3/README). Поэтому нужна новая воспроизводимая сборка обычного ядра. Сохранена точная исходная ревизия, проверенный архив и исходный конфиг. Повторный Kconfig с точным LLVM 21.1.8 и pahole 1.32 сохранил оригинальные параметры, добавив FHANDLE и его штатную зависимость EXPORTFS. Компиляция нового варианта завершилась RC0; [точные артефакты и результат initramfs](KERNEL-FHANDLE-RESULT.md). Оригинальные артефакты сохранены.

### Что выяснили о DTB

В прежнем UEFI №111 присутствует другое аппаратное дерево, чем в точном Linux-ядре Omnipha: различается описание UFS, совместимые идентификаторы и часть связей устройств. Наличие DTB в контейнере прошивки не доказывает его передачу в Linux. Обычная передача точного DTB реализована в отдельном проверенном Linux-first U-Boot пути; общая Mu-Silicium цепочка остаётся самостоятельным направлением. В оригинальном Linux DTB включён модем; для нашей неисправной платы подготовлен отдельный вариант с выключенным узлом, без подмены оригинала и без изменения зарезервированной памяти.

Подробные источники, метаданные и точные ограничения: [BOOT-ROUTE.md](BOOT-ROUTE.md).

## 4. Периферия: цели и проверяемые реализации

| Компонент | Состояние нашей сборки | Внешний источник / следующий этап |
|---|---|---|
| UFS | Linux реально загрузил ext4 root на #39 через U-Boot/EFI | Проверка стабильности и скорости отдельно |
| Экран | KDE реально отображается, 60 Гц | Яркость, поворот, сон и дополнительные режимы отдельно |
| GPU | Panfrost render и DRM наблюдались на реальном Linux | Производительность/стабильность и предупреждение питания отдельно |
| Тач Y771 | Пользователь подтвердил касания; экранная клавиатура SDDM Breeze + Qt позволила войти | Дальнейшие жесты и стабильность отдельно |
| Wi-Fi BCM4375 | Первоначально firmware отсутствовал; штатные OEM bin/CLM добавлены, байты прочитаны обратно точно | Semco: сети, подключение и 240,8/169,61 Мбит/с в сети 5 ГГц подтверждены на v9; второй профиль не тестировался |
| Bluetooth | Штатный OEM HCD добавлен и проверен чтением; отдельный initramfs подготовлен | Поиск устройств Bluetooth подтверждён; сопряжение и передача не проверены |
| Звук | Оба динамика воспроизводят звук, но тихо; микрофон перечислен | Настройка штатного маршрута/громкости и отдельная проверка записи |
| Батарея | Интерфейс/показания зарядки требуют исправления | Сверка фактического питания, текущих показателей и температуры |
| USB | Требуется отдельный аппаратный тест | Учитывать физическое состояние CC и ограничения дока |
| HDMI / DP | Нативный вывод не доказан | Отдельное направление после основной ОС |
| Камеры | Точные модели и референсы исследованы | Внешние авторы показали отдельные кадры; полное видео не квалифицировано |
| GNSS / датчики | Будут проверяться отдельно | Зависимости от легально доступных компонентов и аппаратных тестов |
| Модем | Исключён у текущего телефона | Отдельная донорская плата при необходимости |

Внешнее подтверждение работы устройства не переносится автоматически на проект. Состояние сравнивается с [DRIVERS.md основной ветки](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/main/DRIVERS.md).

## 5. Структура ветки и история

| Файл | Содержание |
|---|---|
| [STATUS.md](STATUS.md) | Текущий результат и десять основных вех |
| [BOOT-ROUTE.md](BOOT-ROUTE.md) | Первичные источники, конкретная загрузочная цепочка, точный DTB и аудит совместимости |
| [HISTORY.md](HISTORY.md) | История Linux: rootfs, KDE, пакетная подготовка и тесты |
| [ROADMAP.md](ROADMAP.md) | Последующие этапы и автоматическая сборка после первого запуска |
| [BUILD.md](BUILD.md) | Документированные офлайн-операции и проверки |
| [UPSTREAM.md](UPSTREAM.md) | Авторские проекты и точные ревизии |
| [LICENSES.md](LICENSES.md) | Условия распространения |
| [REPOSITORY-TOPICS.md](REPOSITORY-TOPICS.md) | Тематические теги |

Ранний архив 111 диагностических прошивок UEFI хранится отдельно; актуальная хронология до №123 и далее — [контрольные точки](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/main/docs/wiki/Version-History.md). Архив: [HISTORY.md в main](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/main/HISTORY.md), [источник каждой версии](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/main/SOURCE-INDEX.md), [восстановленные контрольные точки](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/main/SOURCE-RECOVERY.md). Офлайн-образ Linux не является очередной подтверждённой аппаратной прошивкой UEFI.

## 6. План работ

- Ядро, DTB, согласованные модули и initramfs реально загрузились; [результаты сборки](KERNEL-FHANDLE-RESULT.md) и [точные исходные дельты](native-kde-source/).
- Зафиксировать подтверждённую Linux-first цепочку и сохранить рабочую конфигурацию.
- Продолжить реальные проверки периферии: новые штатные Wi-Fi/BT firmware добавлены, требуется проверка NVRAM и аппаратный тест; затем звук, зарядка и остальные драйверы.
- Подготовить отдельный план двух файловых систем и штатной общей EFI-загрузки Windows/Linux, не переписывая рабочий Linux.
- Проверить стабильность, дополнительные режимы сна, зарядки и док-станции на соответствующей аппаратуре.
- После подтверждённого нативного запуска начата разработка воспроизводимой автоматической сборки; отдельно проверить установщик, зависимости, точную модель и выбор поддерживаемого раздела.
- Для каждой версии сохранить точные исходники, конфигурацию, артефакты, хеши и журнал проверки.

**Установщик ещё не готов.** Linux-first U-Boot запустил ядро, ext4, systemd и рабочий стол KDE на тестовом телефоне. [Историческая визуальная диагностика](uboot-visual-diagnostic/README.md) сохранена. Автоматический сборщик и dual boot — последующие самостоятельные задачи. Пока проект не публикует готовых образов для прошивки. Исходники и документированные тесты не обещают универсальную поддержку. Изолированные тесты не подменяют результаты на реальном SM-G973F.

## 7. Авторы, источники и лицензии

Благодарность разработчикам открытых проектов:

- [Omnipha — Linux Samsung S10 Exynos 9820](https://github.com/omnipha/linux-samsung-s10-exynos9820/tree/cf43bd497a4775d2adc996d1a97f0af552e5874c): точная ревизия исходного ядра и DTB.
- [butztill / s10-linux](https://github.com/butztill/s10-linux/tree/d8135b2465b3a9f1c0e7f1f6be71451ad185b303): документированные результаты на G973F, включая Plasma Mobile.
- [chiffathefox / U-Boot](https://github.com/chiffathefox/u-boot/tree/dec4927b4ad5b789b0854050096fc80250627de7): исследовательская загрузочная цепочка Exynos.
- [pmaports](https://gitlab.postmarketos.org/postmarketOS/pmaports): развитие поддержки Galaxy S10.
- [x13alx / ztOS beyond1lte](https://github.com/x13alx/ztOS-beyond1lte/tree/f7c94c863513b10ae1e17716c87fafe03ca2fcd8): отдельный экспериментальный порт.
- [AurexDev / UEFI beyond1lte](https://github.com/AurexDev/uefi-beyond1lte/tree/8a2741bae5ed30af89421e1426cfef162e1e0411): независимый опыт Mu/Linux на точном G973F.
- [Arch Linux ARM](https://archlinuxarm.org/) / [KDE](https://kde.org/), [TianoCore](https://github.com/tianocore/edk2) и [Project-Silicium](https://github.com/Project-Silicium/Mu-Silicium).

Никакой чужой референс не объявляется нашим собственным исходником. Точные ссылки и лицензии — [UPSTREAM.md](UPSTREAM.md) и [LICENSES.md](LICENSES.md); сторонние закрытые ресурсы в репозитории не распространяются. Собственная история Windows/UEFI и Linux сохраняется отдельно.

## English summary

Native Arch Linux ARM + KDE Plasma for Samsung Galaxy S10 SM-G973F (beyond1lte, Exynos 9820), as part of the Galaxy S10 Native Linux & Windows ARM64 research project. The verified 12 GiB ext4 rootfs contains 594 exact KDE package versions. A model-specific Omni­pha 7.2.0-rc2 kernel, device tree, matching modules and two separate initramfs candidates have been prepared. The corrected kernel and matching system initramfs have now been built and checked offline. Native U-Boot/EFI boot, storage handoff, systemd/SDDM and the KDE desktop are now **confirmed on the physical test device**. The owner logged in; display/touch/Panfrost and selected hardware observations are recorded separately. Three stock Wi-Fi/Bluetooth firmware files have been added to the device and read back exactly, but the variant and actual radio operation remain unverified. Audio level, charging UI, remaining drivers and Windows dual boot are still work in progress. The device's damaged USB-C CC lines and failed modem are specific to this unit.

---

**Keywords:** Samsung Galaxy S10 Linux, SM-G973F, beyond1lte, Exynos 9820, Arch Linux ARM, KDE Plasma, UEFI, device tree, native Linux, UFS, Panfrost.

## Воспроизводимая сборка Linux

[Исходный сборщик и зафиксированные зависимости](linux-autobuilder/README.md) и [рецепт сборки](linux-autobuilder/BUILD-RECIPE.md) опубликованы: 32 файла, 594 архива пакетов, 618 ожидаемых установленных пакетов. Точные исходники upstream, подписи и контрольные суммы сохранены в lock-файлах. Проверены 17 пакетов toolchain, конфигурация ядра, регулярный ext4-тестовый образ и подготовка EFI/BLS из проверенных эталонных артефактов. Полный чистый запуск нового сборщика (компиляция ядра и транзакция rootfs) ещё не выполнен. Установщика телефона пока нет: сборщик создаёт только локальные файлы. Нативный запуск KDE на тестовом телефоне подтверждён отдельно ранее.

## Штатные пакеты и диагностика после первого KDE-входа

На физической Linux-системе установлены подписанные штатные пакеты `alsa-utils` 1.2.16-1 (121/121 файлов) и `plasma-keyboard` 6.8.4-1 (559/559 файлов). KWin настроен штатными параметрами InputMethod и VirtualKeyboardMode=1, прежняя конфигурация сохранена. Доработан локальный диагностический запуск версии 2: окно Konsole остаётся открытым, журнал сохраняется и при ошибке; добавлен [пассивный аудит аудио/графики](native-kde-source/audio-graphics-review/audio-graphics-audit.sh). Этот аудит не записывает звук, не меняет микшер и не форсирует графику. Перед передачей результатов их нужно проверить на персональные данные. Перезагрузка из recovery выполнена штатно; функциональная проверка экранной клавиатуры в KDE, аудио и графики пока ожидается. Установка пакета не равна аппаратному PASS.

## Следующий аппаратный этап Linux (26.12)

- В предыдущем живом отчёте: Bluetooth HCD build 0173 и `hci0` появились; BlueZ в тот момент отсутствовал. Wi-Fi видит firmware/CLM, но `dongle init failed`, точный NVRAM ещё неизвестен. KWin реально использует Panfrost. Аналоговые регуляторы усиления были 0, входы микрофона None; громкость и запись ещё не подтверждены.
- Затем штатно установлены шесть подписанных пакетов: wireless-regdb 2026.09.03-1, iw 6.17-1, bluez и bluez-utils 5.88-1, bluez-qt 6.33.0-1, bluedevil 1:6.8.4-1. Проверка 736/736 файлов и нормальных ссылок службы прошла. KDE PowerDevil получил действие переключения экрана 128 во всех трёх профилях, резервная копия сохранена. Это не аппаратный PASS сна.
- [Диагностика v3 и точные обратимые настройки KDE/ALSA](native-kde-source/post-login-v3/): локальные журналы, пассивная проверка радио/сна, отдельные действия проверки/восстановления звука. Моки обычной конфигурации ALSA и PowerDevil повторно PASS. Применение звуковой конфигурации не автоматическое.
- Новый отдельный initramfs BT+regdb 15 571 011 Б, SHA-256 `8bbd7e69a80f44ca1eb13ca5fc813319f9ea6b6a86e289e868a9cad2c077c2fa`; целостность проверена, подпись regulatory.db проверена по встроенным сертификатам, подготовлена BLS-запись по умолчанию. OEM-файлы не распространяются. Штатная перезагрузка из recovery выполнена (exit 0); функциональный тест после неё ожидается.

## Подтверждённая периферия и следующий этап (26.12)

- **Bluetooth scan PASS:** владелец видит три устройства. **Power button off/on PASS:** экран переключается. После явной проверки аудио нижний динамик стал громче, разговорный остаётся тихим; запись микрофона не подтверждена. Wi-Fi: ошибка отсутствующего regulatory.db исчезла, но dongle init остаётся неуспешным. Сопоставление известных stock CID-вариантов имеется, фактический ID физического модуля не получен; не выбирать NVRAM наугад.
- Диагностический набор v4 перемещён в скрытый каталог `~/.s10-diagnostics`, отчёты в `~/.s10-diagnostics/reports`; прежние созданные инструментом файлы сохранены в резервной копии на компьютере. Мок три отчёта/no visible temp PASS. [Точные исходники v4 и новые кандидаты](native-kde-source/post-login-v4/).
- KScreen 6.8.4-1 и kimageformats 6.33.0-2 штатно установлены, 434/434 файлов присутствуют. Точные исходные и изменённые QML визуальных отступов прошли реальный ARM qmllint 6.12.1, все четыре exit 0 с одинаковыми предупреждениями; визуальный runtime ещё ждём. PipeWire virtual mono/stereo staged, 25 тестовых пар PASS офлайн; граф/default в работе не подтверждены. Оптимизационный пресет KDE staged, 7 моков PASS; замер и фактическое изменение в пользовательской сессии ещё не выполнены. Штатная перезагрузка exit 0, функциональный тест после последних изменений пока ожидается.
- Нативный DECON: точный открытый reference f804 скомпилирован отдельным ARM64 .ko 630 152 Б SHA-256 `8b445254889c3abcec743be894900957a197e1af7117a8a8c9668291075cc42c`, vermagic совпадает. Отдельная disabled DT дельта прошла dtc, DECON/IOMMU не активировались, framebuffer сохранён. Источник точного S6E3HA9: 1440×3040 и 1080×2280@60 настроены в stock, 720×1520 есть как таблица, но mres_number=2 исключает её из настроенных режимов. Нет подтверждения 90/120 Гц. Текущий вывод остаётся 1440×3040@60, нативное переключение не подтверждено.

## Проверка задержки KDE

После фактического применения animation1→0.5 и blur loaded/active→false владелец всё ещё наблюдает задержки. 3-секундные спокойные замеры CPU 3.0→2.8%, iowait 0→0, GPU devfreq **присутствует** (156–433 МГц), четыре точки 156 МГц только в покое. KWin реально использует Panfrost; FPS/представление кадров не измерялись. Подготовлен [пассивный интерактивный замер 20 секунд](native-kde-source/kde-latency-audit/): частоты, residency, CPU/память/pressure, root UFS counters и наблюдаемые обычные приложения, без синтетической нагрузки или изменения параметров. Моки PASS; аппаратный активный результат ещё не получен. Основная гипотеза для проверки — отдельный simpledrm CPU/damage-blit scanout при 1440×3040@60 и/или динамика GPU/CPU под интерфейсом; нативная DECON работа не активирована. Никаких заявлений о фиксированной частоте под нагрузкой или улучшении FPS.

## Следующий Linux checkpoint v5: реальные результаты, не только установка

- Подтверждены ручная ориентация и горизонтальная блокировка/пробуждение KDE; начальный SDDM остался вертикальным, видны артефакты. Масштаб 225%. EN/RU и увеличенные визуальные кнопки/клавиатура физически подготовлены; ARM qmllint восьми точных исходников/кандидатов exit 0, но это не полноценная работа greeter. Dolphin touch double-tap исходный patch имеет 12 чистых тестов PASS, полноценная сборка приложения и аппаратное исправление не выполнены.
- В 22,7-секундном видео виден переход меню около 0,2–0,3 с **после видимого начала**, рывки прокрутки, пользователь не заметил существенного улучшения. Это не FPS или точная задержка касания. 20-секундный интерактивный замер подготовлен, ждём новый отчёт.
- v5 ранее выдал COMPLETE 4/4; отчёты и новый `display-ownership.txt`/`status.txt` в `~/.s10-diagnostics/reports`. Ранее подтверждены BT scan 3 устройства и переключение дисплея Power. Wi-Fi: ошибка regdb исчезла, точный CID модуля не виден в 15 исторических логах, два документированных stock варианта, инициализация остаётся неуспешной; не подбирать NVRAM наугад. Зарядка наблюдалась 5 V/~0,4 A, быстрая не подтверждена.
- 86 новых подписанных приложений/зависимостей установлены штатно, все Qk PASS и прежние версии неизменны. Пользовательское использование всех приложений отдельно не проверено. Точный публичный lock сохранён, бинарные пакеты не распространяются.
- **Панель: фактическая неудача.** После staged one-time изменения док слишком уменьшился, появились элементы редактирования/виджеты сверху, камера продолжает перекрывать содержимое. Планируется точный откат, ещё не подтверждён; исходник архивный, не применять. **Аудио v2: фактическая неудача:** режим mono даёт шипение, stereo/physical остаются очень тихими; ранее mono/physical RUNNING 100%/0dB не обеспечивали громкость. Стандартная опция 150% не является доказательством улучшения аппаратного звука. Не вводить новых произвольных усилений.
- Plymouth: signed package 512/512 Qk, новый initramfs 19 620 604 Б SHA-256 `11178895e464ab623d0c4034fd38e3f3f145ea29fd84db7aeeaf8db2c57ea853`, проверка CPIO 1108 записей, BLS default 10 с с сохранёнными тремя debug-профилями. После перезагрузки пользователь всё ещё видит стартовые строки; графическая заставка не подтверждена. Исходная статическая тема архивирована без приватной картинки.
- Дополнительный guarded DECON модуль/DTB/BLS физически staged, не выбран и не активирован; точный guard source сохранён. Нет нового режима/частоты/ускорения на аппаратном уровне. Не запускать спекулятивные изменения до измерений.

[Исходники v5, включая отчёты об unsuccessful candidates](native-kde-source/post-login-v5/) — архив, не рекомендуемый универсальный установщик. Приватные отчёты, artwork, OEM и бинарники не публикуются.

## Фактический активный тест задержки и идентификация Wi-Fi

20,061 с на физическом KDE: CPU средний idle 1,93%, menu 6,81%, app 4,77%, scroll 6,13%; общий пик 17,63%, максимальная секундная загрузка отдельного ядра 41,58%. GPU devfreq 156 МГц в первых отсчётах, затем достиг 433 и 325 МГц; **не зафиксирован на 156**. Зафиксированная residency неполная (4560 мс из20 с), поэтому нельзя считать её процентом загрузки. Активный iowait 0, память/IO pressure без значимых stalls, чтений накопителя в этом коротком тесте не было; это не измерение холодного запуска/UFS скорости. FPS и touch-to-frame не измерены, новых процессов приложения не обнаружено. Свежий отчёт прямо подтверждает card0 simple-framebuffer/fb0 simpledrmdrmfb 1440×3040 и отдельный Panfrost card1; native DECON не активирован. Пользователь продолжает наблюдать лаги/смазывание. [Обезличенный активный замер](native-kde-source/kde-latency-audit/ACTUAL-LATENCY-20261226.md); гипотеза scanout/presentation timing, а не доказанная перегрузка CPU/диска или GPU fixed clock. Не форсировать частоты.

Wi-Fi: просмотр 15 ранее предоставленных логов не выявил точный stock CID. В старых TWRP/Crecker/ExtremeKernel логах были обычные DHD init/attach и последующий WLAN OFF, но не полноценный нормальный Wi-Fi-on startup. Текущий TWRP не показал экспортированный параметр NVRAM; существующие резервные компоненты не доказывают полноценный stock Android boot для нынешней разметки. [Источник и точный локальный классификатор](native-kde-source/bcm4375-cid-review/) — 13 синтетических тестов PASS, без обращения к телефону или выбора/установки прошивки. Нужен уже разрешённый точный CID из штатного stock startup той же платы либо независимо подтверждённая маркировка модуля; без этого не выбирать калибровку наугад. Не восстанавливать Android без отдельного проверенного плана и решения владельца.

## Последний этап v6: подтверждённое состояние и следующий тест

- **PASS откат**: прежняя неудачная панель удалена, исходные настройки совпали побайтово; одна нижняя Panel22 вновь полной ширины, 225% без изменений. Новый согласованный профиль только staged: одноразовая проверка полной верхней панели в текущем ландшафте с автоматическим rollback при ошибке геометрии, без второго виджета/панели и без динамического watcher. Четыре ориентации подтверждены mock-тестами, не аппаратным результатом.
- **Audio rollback**: v2 mono hiss → предыдущий mono (двухканальный capture) и stereo unity; физический default98%, физический gain не повышали. Тестовый синтетический WAV готов, прослушивание ещё впереди.
- **BOOT**: Quiet U-Boot dec4927b, полный обычный compile/pack PASS; 958464 B SHA256 `1a5d62aa0886db71e6520b3928307911b83bb01e4ab5374527b72670f159b0e7`. Физическая запись только BOOT и точный readback PASS, полный прежний backup сохранён. Логи обычных операций сокращены, ошибки/меню сохранены. Фактический результат заставки после перезагрузки ещё не получен.
- **Графический вход**: обычный Wayland SDDM candidate staged с точным профилем текущего пользователя и X11, сохранённым для отката. Ручное OSK меню и optional Writer Wayland launcher поставлены. Результат физического входа pending. Диагностика v6 теперь 5 этапов включает boot-splash audit, исходники readback exact; новый отчёт ещё не получен.
- **Производительность**: штатные signed stress1.0.7-3 и glmark2 2023.01-2 физически установлены, 175/175 файлов проверено. Ограниченный ручной benchmark wrapper готов, результатов/FPS/temperature ещё нет. Текущий native GPU cap433 MHz — тепловой выбор источника; Android stock OPP702 не равнозначен доказанной устойчивости нативного Linux. Guarded DECON пока не выбран.
- **Датчики**: обычный изолированный SSP ARM64 module 711152B compile PASS, disabled DT skeleton dtc PASS. Нет фактического USI16 clock provider и подтверждённых board revision/ESW; IIO автоповорот не готов.
- **Двойная загрузка**: равное разделение только offline geometry proof, Linux49,999,249,408 B, Windows50,000,297,984 B; реальная GPT неизменна. Старый более крупный Windows image не помещается, нужен новый меньший; единое рабочее меню и Windows desktop не подтверждены. #115 offline PASS не означает запуск.
- Один фактический reboot exit0, Recovery disconnected. Ждём пользовательский тест; не выдаём подготовленные кандидаты за исправленные проблемы.

[Исходники v6 и точные hashes](native-kde-source/post-login-v6/) — только проверенные source/config/test и пакетные metadata, без private reports/OEM/бинарников.

Wi-Fi: в точном cf43 нормальная регистрация rfkill происходит после старта BCM4375 firmware/NVRAM. Отсутствие scan/association и soft rfkill не доказывают, что радио было блокировано при начальной настройке; результат запуска с загруженным вариантом NVRAM не подтверждает независимый CID. Не выбирать калибровку по слепой последовательной пробе. Владелец отказался от Bluetooth PAN fallback, не установлен.

## v7: новый точный источник и состояние тестов

- Реальный v6 отчёт завершён 5/5, quiet+splash присутствуют, Plymouth start/quit успешны, но пользователь графику не видит. v7 (6 этапов) добавляет shutdown и passive thermal, физические файлы readback exact; новый тест ещё не запускался. Новый BLS с обычными статус-флагами и plymouth.debug, прежние DT/initramfs и старые профили сохранены. Физический результат splash всё ещё открыт.
- SDDM v3 одна граница central stack выше footer, аппаратный ARM qmllint 0 ошибок/72 одинаковых предупреждения, exact source installed; визуальный login ждём. Breeze ButtonVeryLarge штатная настройка. KWin tap/scroll touchpad-like интеграция source-only apply/reverse PASS, default OFF, полный compositor не скомпилирован; новый drag delta source-only apply/reverse PASS и чистый state helper 15 синтетических тестов PASS, default OFF, не выдаём его за готовую системную реализацию.
- Полная ландшафтная панель геометрически прошла, но размер не понравился. Новый compact candidate физически изменил только thickness92→46 и видимость существующего keyboard tray; runtime ждём, исходный порядок/одна панель сохранены. Synthetic stereo WAV/shortcut и штатный signed mpv (9 новых,2 уже актуальных) установлены, проверка воспроизведения впереди.
- Thermal map: прежний CPUCL2 bind -22; две изолированные DT candidate компиляции PASS, один исправляемый индекс, trips/OPPs unchanged. Не активированы, действующий native 433MHz max сохраняется. Benchmark v2 требует все реальные cooling links и нормальные датчики; до предъявления этих показателей нагрузка не считается разрешённой, никакого hardware score пока нет.
- Windows: новый общий route source/ACPI compile-only checkpoint отдельно, равная геометрия только offline; новый меньший image ещё применяется offline, физическая разметка unchanged, запуск не подтверждён.

[Исходники v7, provenance и hashes](native-kde-source/post-login-v7/) — без OEM/бинарных пакетов/личных данных. Только подтверждённые этапы, физическая проверка новых кандидатов ещё впереди.

## Consolidated v8 preparation — source and measured evidence

- KWin source-only independent touch/drag and cutout-workarea deltas apply/reverse PASS; 15 gesture tests and11 cutout host tests (4 rotations +7 invalid guards), default OFF. Signed 20-package toolchain metadata verified, full actual KWin compile pending emulator/package issue. No deployment claim.
- Physical v7 diagnostics6/6 complete; Plymouth debug reports serial consoles detected/details forced and then built-in theme loaded. This is measured reason graphic not selected. New ordinary presentation candidate uses supported serial-console-ignore and file debug (normal console/error path retained); v8 two read-only audit scripts physical readback, not run. Existing selected profile unchanged until consolidated test, no incremental reboot.
- CPUCL2 actual max_state11 and missing trip2 bind confirmed; offline one-property correction normal/optional DECON profiles physically readback PASS, BOTH INACTIVE, prior default unchanged; no activation, no clock/thermal-trip/OPP change. Benchmark v2 guard10/10 synthetic PASS; no actual load or scores.
- Original spoken stereo test19.067s PCM with isolated left/right/both fixture, −12dBFS; actual WAV replacement/readback PASS with old tone backup, metadata only, listening test not completed. Centered U-Boot graphic source-only exact two ARM64 TU compiles PASS; no private art included or new hardware test.
- Windows equal 50GB offline image complete, apply/finalize RC0/0 (logical50,000,297,984 B; allocated13,666,463,744 B), no actual GPT modification. Common U-Boot selected route compile/link RC0 and15 synthetic tests; default FDT unchanged, no genuine Windows provider registered. Actual Windows native UFS signed package/owner unresolved.

[Исходники consolidated v8](native-kde-source/post-login-v8/) — exact public-safe source/proof/metadata; no raw private logs or binary assets. User requests one consolidated next round; prepared is not equivalent to tested.
