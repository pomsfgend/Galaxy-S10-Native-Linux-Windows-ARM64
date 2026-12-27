# Galaxy S10 | Native Linux & Windows ARM64

[English section](#english-overview) · [Русский](README.md)


**Автор проекта / Project author:** [pomsfgend / g2gb2b](https://github.com/pomsfgend) · [Авторы / Credits](AUTHORS.md) · [Исходники / Upstream](UPSTREAM.md) · [AI assistance](AI-ASSISTANCE.md).

<p align="center"><img src="docs/assets/project-logo.png" width="144" height="144" alt="Galaxy S10 native Linux and Windows ARM64 project logo"></p>

> **Новое имя репозитория / Repository renamed:** `pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64`. Старые ссылки `pomsfgend/samsung-s10` перенаправляются GitHub; архивные снимки, контрольные суммы и исторические отчёты оставлены неизменными. / The former repository path redirects to this project; archived snapshots, receipts and original historical records remain unchanged.

> **Новым разработчикам / New contributors:** [START HERE / НАЧАТЬ ЗДЕСЬ](START-HERE.md) · [One-file bootstrap / Один файл сборки](build/README.md) · [Driver source map / Карта драйверов](drivers/README.md) · [Installation and reports / Установка и отчёты](docs/installation/README.md).


**Язык / Language:** [Русский / Russian page](README.md) ·  [Русский](#для-чего-создаётся-проект) · [English overview and current checkpoint](#english-overview) · [Билингвальная матрица / Bilingual milestone ledger](PROJECT-PROGRESS.md) · [Wiki / Вики](docs/wiki/README.md).

> **RU:** Ниже сохранена история предыдущих сборок. Последние результаты выделены в начале страницы; подробности и критерии аппаратной проверки находятся в матрице.
>
> **EN:** Earlier build history is retained below. The latest results are highlighted at the top; consult the milestone ledger for details and physical-device acceptance criteria.


## Нужны разработчики / Contributors welcome

**RU:** Помогите развить нативный Linux/KDE и Windows ARM64 для Galaxy S10 **SM-G973F (Exynos 9820, beyond1lte)**. Linux v9 уже загружается; запуск Windows и dual boot пока не подтверждены. Полезны разработчики ядра, KDE, UEFI/ACPI, Windows драйверов, авторы документации и владельцы точной модели. Начать можно с документации, анализа исходников или хостовых тестов без телефона и платных инструментов.

**EN:** Help develop native Linux/KDE and Windows ARM64 for **SM-G973F (Exynos 9820, beyond1lte)**. Linux v9 boots; Windows and dual boot remain unconfirmed. Kernel, KDE, firmware/ACPI and Windows-driver developers, documentation contributors and owners of the exact model are welcome. Documentation, source review and host testing are useful without a phone or paid tooling.

| Открытая задача / Open task | Как помочь / Contribution |
|---|---|
| [#1 Bootstrap docs / Проверка инструкции](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/issues/1) | Good first issue · clean PC/WSL2 reproduction |
| [#2 Linux v9 device reports / Отчёты](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/issues/2) | Model-specific observations · обезличенные результаты |
| [#3 KDE touch / Сенсорные жесты](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/issues/3) | Native scrolling, tap/selection UX · штатная прокрутка |
| [#4 Audio / Тихий звук](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/issues/4) | ALSA/PipeWire route review · звуковой маршрут |
| [#5 Windows StorPort/ACPI](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/issues/5) | Standards/source review · анализ штатных интерфейсов |

[Все задачи / All Issues](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/issues) · [Help wanted](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/issues?q=is%3Aissue%20is%3Aopen%20label%3A%22help%20wanted%22) · [Good first issues](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/issues?q=is%3Aissue%20is%3Aopen%20label%3A%22good%20first%20issue%22) · [Правила / Contributing](CONTRIBUTING.md) · [Обсуждения / Discussions](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/discussions) · [4PDA](https://4pda.to/forum/index.php?showtopic=1132543).

## Актуальный статус нашей сборки / Current status of our own build — 27.12.2026

**Актуальное дополнение / Latest update — 27.12.2026:** Dolphin ARM64 26.12.0-1.1: [GitHub CI #52099532838](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/actions/runs/52099532838) завершилась успешно (компиляция и упаковка PASS; 633/633 подписанные зависимости сверены). Сам пакет не выгружен, подпись пакета и аппаратная работа ещё не подтверждены. Видео: владелец наблюдал воспроизведение 2K, 4K с небольшими задержками, HDR не подтверждён. UFS R9 — 49 офлайн-тестов, не подтверждение драйвера на телефоне; Mu №123 полностью собрана (63 PE), новый согласованный кандидат таймера в сборке. / Dolphin ARM64 26.12.0-1.1 build and packaging passed; all 633 signed dependencies verified. Package upload skipped, package signature and device behavior unverified. Owner observed 2K playback and slight 4K stutter; HDR unverified. UFS R9: 49 offline tests, no hardware driver proof; full Mu #123 (63 PE) built, next coherent timer candidate being built. [Актуальная история / Current chronology](docs/wiki/Version-History.md).

**RU:** На SM-G973F Linux v9 загружается в KDE. Во втором общем испытании P/W/L подтверждены корректный автоповорот, Wi-Fi Semco (измерено 240,8 Мбит/с загрузка и 169,61 Мбит/с отдача; скорость соединения 260 Мбит/с), поиск Bluetooth и DECON/Panfrost с реальным OpenGL ES 3.1. Регулировка яркости OLED, отсутствие ряби, базовые касания, ручная ориентация и обычная зарядка подтверждены ранее. Смена физического разрешения, максимальная/разогнанная частота GPU, Vulkan, сравнение Murata и Bluetooth pairing пока не подтверждены. Звук, сенсорная прокрутка, UI при 225% и тихая загрузка/выключение требуют общего испытания новых исправлений.

**EN:** Linux v9 boots KDE on SM-G973F. The second integrated P/W/L test confirmed corrected auto-rotation, Semco Wi-Fi (240.8 Mb/s download, 169.61 Mb/s upload; link rate 260 Mb/s), Bluetooth discovery and DECON/Panfrost with actual OpenGL ES 3.1. OLED brightness adjustment, no ripple, basic touch, manual orientation and ordinary charging were confirmed earlier. Physical resolution switching, maximum/overclocked GPU rate, Vulkan, Murata comparison and Bluetooth pairing remain unconfirmed. Audio, touch scrolling, UI at 225% and quiet boot/shutdown require the next integrated test.

**Windows / dual boot:** образ Windows 23H2 (~50 GB) записан и считан обратно, ядро/рабочий стол Windows и полноценный dual boot не запущены; прежнее меню P/W/L реагирует. / The Windows 23H2 image (~50 GB) was written and read back; the prior P/W/L selector responds, but Windows kernel/desktop and complete dual boot are unconfirmed. [UFS r8](experiments/20261227-native-ufs-r8/README.md): 254/254 host fixture tests (inherited). [PnP observation review / проверка PnP](experiments/20261227-native-ufs-r8-pnp-review/README.md): actual WDK ARM64 compile-only RC0, separate 13-member COFF archive; no new runtime tests, linked SYS, real platform owner or device-level Windows PASS. / 254/254 хостовых тестов унаследованы; новый модуль наблюдения PnP скомпилирован WDK ARM64 RC0 (13 COFF в отдельной библиотеке); новых runtime-тестов, связанного SYS и реального владения нет. [StorPort lifetime review / проверка жизненного цикла](experiments/20261227-native-ufs-r8-resource-lifetime-review/README.md): actual WDK ARM64 compile + link RC0, analysis DLL only, not a driver / реальные компиляция и линковка WDK ARM64 RC0, только DLL анализа, не драйвер. [ACPI FSYS1/PHY data review / проверка данных](experiments/20261227-acpi-fsys1-phy-data-review/README.md): actual iasl compile RC0, 4 ACPICA evaluations PASS, data-only, no PnP owner or power service / компиляция iasl RC0, 4 проверки ACPICA PASS, только данные без владельца и службы питания. [FSYS1 clock consumer review / проверка потребителя](experiments/20261227-fsys1-clock-consumer-review/README.md): actual WDK ARM64 compile+link and separate callback fixture PASS; no actual shared clock provider, rail service or SYS / WDK ARM64 компиляция+линковка и отдельный хостовый fixture PASS; реального поставщика тактирования, питания и SYS нет. [FSYS1 shared provider core / логический общий поставщик](experiments/20261227-fsys1-shared-provider-review/README.md): actual WDK ARM64 compile+link and separate integrated two-lease host fixture PASS; simulated backend only / WDK ARM64 компиляция+линковка и отдельная интеграционная проверка двух запросов PASS; backend только имитированный. [FSYS1 ordinary gate observation / наблюдение состояния](experiments/20261227-fsys1-gate-observation-review/README.md): actual WDK ARM64 compile+link and separate simulated read fixture PASS; no writes, actual owner or SYS / WDK ARM64 компиляция+линковка и отдельный тест имитации чтения PASS; записи, реального владельца и SYS нет. [Integrated preboot FSYS1 review / предзагрузочное наблюдение](experiments/20261227-fsys1-preboot-integrated-review/README.md): actual full U-Boot ARM64 link and G973REV EFI build RC0, 34+40 host cases PASS; hardware mode unknown, no launch / полная линковка U-Boot ARM64 и сборка G973REV EFI RC0, 34+40 хостовых проверок PASS; аппаратный режим неизвестен, запуск не проверен. [WinPE check-only review / предварительная проверка](experiments/20261227-winpe-separate-preflight-review/README.md): actual ARM64 EFI build RC0, 36+42 host cases PASS, no StartImage or WinPE boot / сборка EFI ARM64 RC0, 36+42 хостовых проверок PASS, без StartImage и запуска WinPE.

**Historical first selector / Исторический первый аппаратный тест меню:** P/W/L responded in the earlier selector, duplicate redraw observed. P accepted BootMgr via normal LoadImage only (largest conventional RAM ~498 MiB; then-current WIM+SDI above the lower-bound capacity, ACPI absent); W recognized expected partitions but lacks verified GIC/platform owner; L reached Linux v9 login, sensor orientation wrong by 180°. New isolated [redraw correction](experiments/20261227-g973f-selector-redraw-review/README.md) compiled RC0, 78 host cases PASS; not physically verified at that earlier point. No Windows or WinPE boot. / P/W/L работают в прежнем меню, наблюдалась дублирующаяся перерисовка. P — LoadImage без запуска, крупнейший непрерывный диапазон обычной RAM около 498 МиБ, тогдашние WIM+SDI превышали нижнюю оценку вместимости, ACPI отсутствовала; W распознаёт разделы, но не подтверждены GIC/владелец; L дошёл до входа v9, ошибка ориентации датчика 180°. Новое [исправление перерисовки](experiments/20261227-g973f-selector-redraw-review/README.md) скомпилировано RC0, 78 хостовых проверок PASS; аппаратная проверка тогда ещё впереди. Windows и WinPE не запущены.

**Второй аппаратный прогон / Second physical P/W/L test:** меню и Linux работают, Windows EFI admission и предварительная оценка RAM WinPE подтверждены только как проверки загрузочной подготовки; фактический WIM/Windows kernel/desktop не запущены. ACPI/GIC и реальный владелец UFS остаются нерешёнными. / Menu and Linux work; Windows EFI admission and WinPE memory lower-bound checks establish preflight only. No actual WIM/Windows kernel/desktop boot. ACPI/GIC and native UFS ownership remain unresolved. [ADK26100 source review](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/main/experiments/20261227-adk26100-W-precheck-review).

**Новые офлайн-результаты / Latest offline milestones:** Mu №123 собран полностью (63 PE), тихий U-Boot слинкован; это не подтверждение нового запуска. MFCv13 слинкован как внешний ARM64 `.ko` (3 920 296 Б, точный vermagic v9, BTF, 122/122 CRC, SHA-256 `33e5cd05b3e8cf8328c12c3e83329f47d87a9083b57a2622ae2dec7ea8c252c8`); точная штатная прошивка HWC2 извлечена и проверена локально, выключенный DT-кандидат скомпилирован. Декодирование на нашей плате не проверено; прошивка и бинарник не распространяются. [Первичный источник MFCv13](https://github.com/omnipha/linux-samsung-s10-exynos9820/tree/f8041259983f16101087ac39fad4cf1fed0bd948). [DECON review patch2](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/06341a509ac35f09d9b5574f98f78329a464b4ec/graphics/decon-v9-modeset-review-20261227) слинкован с точной v9 ABI (111 CRC), 1080×2280 ещё не переключалось; два подписанных пакета PanVK подготовлены, Vulkan на телефоне не проверен. EQ15 пакеты подготовлены; Dolphin ARM64 собран CI, пакет не выгружен; Writer ожидает сборки. / Mu #123 full image built (63 PE), quiet U-Boot linked; no new boot claim. MFCv13 linked as an external ARM64 `.ko` (3,920,296 bytes, exact v9 vermagic, BTF, 122/122 CRC, SHA-256 as above); exact stock HWC2 firmware extracted and verified locally, disabled DT candidate compiled. Decode on our board is untested; firmware and binary are not distributed. [Primary MFCv13 source](https://github.com/omnipha/linux-samsung-s10-exynos9820/tree/f8041259983f16101087ac39fad4cf1fed0bd948). DECON patch2 linked with exact v9 ABI (111 CRC), no physical 1080×2280 switch; two signed PanVK packages acquired, Vulkan not tested on the phone. EQ15 packages prepared; Dolphin ARM64 CI build passed, package not uploaded; Writer awaits build.

**Отдельная исправная донорская плата / Separate healthy donor board:** штатный Android 13: 50/50 образцов регистрации состояния, два цикла отключения/повторного подключения дока, подтверждены DFP host + sink, USB-питание, мышь и восстановление HDMI 1080p60. Это не доказательство работы без CC, нативного Linux/Windows USB/HDMI или повреждённой основной платы. / Stock Android 13: 50/50 state observation samples, two dock unplug/replug cycles, DFP host + sink, USB power, mouse and recovered 1080p60 HDMI confirmed. This is not evidence of operation without CC, native Linux/Windows USB/HDMI, or the damaged main board. [USB2 extcon candidate and passive report / кандидат и пассивная диагностика](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/7441d2559e9b2e1ef8fd73bc814beaf059c71701/usb/normal-dock-role-review-20261227): офлайн 6 fixture-тестов, не активирован / 6 offline fixture tests, not activated.

**Дополнительные офлайн-проверки / Additional offline checks:** [Mu TimerDxe](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/main/experiments/20261227-mu123-timer-component-review) — 2 ARM64 component links, 5 getter fixtures; не полный BOOT / not full BOOT. [MAX77705 stage10](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/linux/usb/stage10-provider-error-review-20261227) — 18/18 mocked tests, selected object only; не включён / inactive. [MFCv13 closure](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/linux/media/mfc-v9-closure-review-20261227) — 5/5 exact ABI modules; hardware V4L2 not run / аппаратный V4L2 не запускался. [EQ/PanVK preflight](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/linux/userspace/package-preflight-review-20261227) — 17 archives, 2485 paths, 16 tests, LSP 1.2.38; не установка / no install. [OSK classifier](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/linux/userspace/osk-protocol-review-20261227) — 17 synthetic cases; не исправление и не реальная сессия / not a fix or live session.



**Разработка / Development:** [проверенный bootstrap / verified bootstrap](build/verified-checkpoint.md) — пять групп хостовых тестов и проверка обеих закреплённых веток / five host-test groups and both pinned branches checked. Это не готовый установщик. / Not a complete OS installer. [Матрица / Milestone ledger](PROJECT-PROGRESS.md) · [4PDA](https://4pda.to/forum/index.php?showtopic=1132543).

## Clean historical baseline builder audit / Аудит исторического сборщика — 26.12.2026

The locked cf43 Linux / dec4927b U-Boot baseline is separate from the historical 26 Dec v9/#120 physical kit. Signed Arch base and 594/594 packages verified, source 32/32 exact Git blobs. Clean kernel compile with 22/22 modules PASS; reference Image differs in 95 bytes, fully accounted for by build IDs, timestamp and initramfs epoch metadata (not bit-identical). Local offline U-Boot clean compile PASS; reference Android BOOT differs in 29 bytes: build date, FIT timestamp and derived header hash (not bit-identical). Optional fixed-metadata source-only proposal and focused fixture tests PASS; independent second full build and compat-vDSO target not run. Full isolated rootfs transaction deferred due to disk capacity; no hardware acceptance claim and no changes to original builder. [Public source/proof review](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/linux/builder/reviews/clean-baseline-20261226).

**27.12.2026 — фактический результат испытания:** №120 был записан и прошёл побайтовую проверку, но на телефоне произошла фатальная ошибка SecurityStubDxe до общего меню. Пара R120 TXT/BIN не появилась. Восстановлен проверенный U-Boot; Linux v9 загрузился, Semco Wi-Fi обнаружил сети и подключился (подтверждено пользователем), DECON и Panfrost активны по отчёту, рябь отсутствует и скорость выше по наблюдению пользователя. Привязка CPU6/trip2 подтверждена; полноценный нагрузочный тест и смена разрешения ещё не подтверждены. Автоповорот, полноценная громкость и глобальные жесты не прошли; логотип отображается между видимыми техническими строками. Раздел Windows #41 (~50 GB) сохранён, Windows ни разу не запущена. №121 со штатным криптопровайдером собран (63 PE), физически записан с точным readback префикса BOOT и всего раздела. Recovery, GPT, Windows BCD/WBM неизменны. Последующий запуск №121 прошёл ранее падавший этап SecurityStubDxe, но остановился до общего меню с фатальной ошибкой трансляции адреса в UfsDxe; R121 не появились. Ни Linux, ни Windows через №121 не запустились. Сохраняем обе файловые системы и ранее работающий Linux; следующий шаг — полный чек цепочки загрузки по этапам, а не повторная запись вслепую.

**27.12.2026 — №122, только офлайн-проверка:** полный контроль TWRP: GPT и Recovery без изменений; ESP — 218 файлов, 3 ожидаемых различия; Linux ext4 e2fsck RC0; повторная полная проверка SHA-256 Windows #41 (~50 GB) совпала. Отдельная EDK2-сборка со штатной проверкой образов завершена RC0 (63 PE, FD 2 MiB), 11 исходных файлов сверены после сборки. Тесты UFS/board selector/bounded errors/BlockIO — 36; memory preflight — 13; explicit selection — 13 и fixture PASS. Это офлайн-проверки контрактов, не аппаратный результат. №122 не записан и не готов к аппаратному тесту: остаются подтверждение DT/RAM в одной загрузке, DMA/UFS ownership Windows и штатное EFI admission.

**Следующие исправления (не аппаратный PASS):** физически проверены конфигурации отключения глобальной эмуляции мыши при сохранении двойного открытия Dolphin и защитного отступа, штатные действия Dolphin, переустановка подписанного пакета датчиков и ограниченный по версии запуск модуля, начальная громкость 50% и условный аудиопрофиль BLS, отключение экранного debug Plymouth. KWin 3.2: первый бесплатный CI остановился на HTTP 404 до компиляции; это не ошибка исходного кода. Повторный бесплатный [CI №7, запуск 52013862223](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/actions/runs/52013862223) завершён SUCCESS (исходники dc19fc1e; артефакт 5ba4e713…), 62 ELF / 2309 файлов, ABI совместим с предыдущим и включает запланированный экспорт. Пакет установлен на телефон и считан заново: 2309/2309, 0 изменённых, 63 зависимости проверены; политика и отпечатки строгой проверки подписей восстановлены. Исправленный opt-in включён. Поведение жестов, клавиатуры и прокрутки ещё предстоит проверить в общей сессии.

**Аудит сборщика (RU):** историческая база cf43 Linux / dec4927b U-Boot отличается от комплекта v9/№120. Проверены подписанная база Arch, 594/594 пакета, 32/32 Git-объекта; чистая сборка ядра и 22/22 модуля PASS. Отличия 95 байт Image и 29 байт Android BOOT объяснены метаданными, а не заявлены как побайтное совпадение. Предложение фиксации метаданных и тесты на моделях PASS; второй полный прогон и compat-vDSO не выполнены, сборка rootfs отложена из-за места. Исходный сборщик не изменён; аппаратного PASS нет.

**Документация / Documentation:** [GitHub Wiki](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/wiki) · [Полный справочник / Complete documentation](docs/wiki/README.md).

**Сообщить об ошибке / Report:** [Linux](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/issues/new?template=linux-bug.yml) · [Windows ARM64](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/issues/new?template=windows-bug.yml) · [Предложение](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/issues/new?template=feature.yml) · [Все Issues](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/issues) · [Инструкция и журналы](REPORTING.md).

<p align="center">
  <strong>Samsung Galaxy S10 SM-G973F · beyond1lte · Exynos 9820</strong><br>
  Исследовательский проект нативной загрузки двух настольных ОС на смартфоне.
</p>

![Platform](https://img.shields.io/badge/Platform-ARM64-2463eb)
![Device](https://img.shields.io/badge/Device-SM--G973F-16a34a)
![UEFI](https://img.shields.io/badge/UEFI-121%20pre--menu%20UFS%20fault-7c3aed)
![Windows](https://img.shields.io/badge/Windows-11%2023H2-0078D4)
![Linux](https://img.shields.io/badge/Linux-Arch%20ARM%20KDE-1793D1)
![Status](https://img.shields.io/badge/Status-Research%20%2F%20WIP-eab308)

**Galaxy-S10-Native-Linux-Windows-ARM64** — проект адаптации собственного экспериментального Galaxy S10 к нативной загрузке Windows 11 ARM64 и Arch Linux ARM с KDE Plasma. Это не Android-приложение, не Samsung DeX, не удалённый рабочий стол и не виртуальная машина на телефоне. Цель — запуск ОС непосредственно на процессоре Exynos 9820, с доступом к встроенному накопителю, дисплею и поддерживаемой периферии.

> [!IMPORTANT]
> Проект находится в активной разработке. Это **не готовый универсальный установщик** и не релиз прошивки. Рабочий запуск UEFI подтверждён на нашем устройстве; нативный Arch Linux/KDE подтверждён; нативный запуск Windows пока не подтверждён. Состояние конкретной экспериментальной платы отличается от исправного Galaxy S10.

| Направление | Ветка | Состояние на 26.12.2026 |
|---|---|---|
| Windows ARM64 и экспериментальный UEFI | [main](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/main) | Windows 23H2 записана в отдельный #41, 47/47 и полный SHA совпали; ядро Windows не запускалось |
| Arch Linux ARM / KDE Plasma | [linux](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/linux) | v9 успешно загружен через восстановленный U-Boot; Wi-Fi Semco и DECON подтверждены. |
| История UEFI | [HISTORY.md](HISTORY.md) | Ранний архив: 111 версий, 124 прогона; последние №123 и следующие в [актуальной истории](docs/wiki/Version-History.md); отдельно [№112 — офлайн PASS](versions/recovery-112-offline/README.md) |
| Исходники | [Файлы по версиям](versions/README.md) · [SOURCE-INDEX.md](SOURCE-INDEX.md) | Сохранившийся исходный код по контрольным точкам, SHA-256 и документированные пробелы |


**26.12.2026 — исторический этап:** физическая разметка 50/50 и запись #120 проверены; последующая ошибка и откат отражены выше. Актуальные сведения — [матрица проекта](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/main/PROJECT-PROGRESS.md).

## Прогресс проекта / Project progress — 26.12.2026

Не общий «процент готовности»: один квадрат — одна строка фиксированной матрицы ниже. Синие квадраты не засчитываются как аппаратный PASS. / Each square is one listed milestone, not an overall percentage. Blue is never counted as hardware PASS. **Hardware evidence includes the earlier verified Linux installation, historic UEFI checks and current setup/readback milestones (partition metadata, image bytes, BOOT bytes). It does not show Windows functionality; #120 failed before the common menu and was rolled back.**

**Linux / KDE:** 🟩🟩🟩🟩🟩🟩🟩🟩🟩🟦🟨🟨🟩🟨

Hardware / аппаратно: **10/14** · Offline verified / офлайн: **1/14** · In progress / в работе: **3/14** · Not confirmed / не подтверждено: **0/14**

**Windows ARM64 / dual boot:** 🟩🟩🟩🟩🟩🟨🟩🟥🟥

Hardware / аппаратно: **6/9** · Offline verified / офлайн: **0/9** · In progress / в работе: **1/9** · Blocked / не подтверждено: **2/9**

[Единая матрица и история статусов / Milestone ledger](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/main/PROJECT-PROGRESS.md) · [Нужна помощь / Contributors wanted](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/main/CONTRIBUTING.md)

## Контрольная точка 26.12.2026: UEFI №120 и ядро Linux v9

- [№120 — исходники и офлайн-проверка](versions/recovery-120-trace-gate-offline/README.md): полный EDK2 build, 63 PE, структурная упаковка PASS, исправление trace namespace 200–205; физическая запись BOOT и полный readback совпали. №119 не записан из-за найденного до записи дефекта; последующий аппаратный старт завершился ошибкой до общего меню; восстановлен U-Boot.
- [Linux v9 — исходники](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/linux/native-kde-source/post-login-v9): отдельное ядро с 24 модулями, 1400/1400 CRC. Позднейший запуск через восстановленный U-Boot подтвердил Linux v9, DECON, Panfrost и Wi-Fi Semco.
- UFS: достоверная авторская ветка для G973F найдена, но её частный механизм передачи владения контроллером не совместим с текущим штатным жизненным циклом. Отдельный инженерный тестовый пакет проходит WDK и каталог, но не является готовым драйвером для загрузки; сертификаты и ключи в репозитории отсутствуют. Разметка 50/50 физически проверена; нативный UFS в Windows не подтверждён.

## Продолжение разработки

[Инструкции для восстановления работы](CONTINUE.md) · [Подробный текущий отчёт от 25.12.2026](reports/2026-12-25-handoff.md) · [Исходники диагностической дельты №113](versions/recovery-113-diagnostic-delta/). Сохраняются точные версии, исходники, результаты, нерешённые ошибки и следующие шаги.

## Оглавление

1. [Для чего создаётся проект](#для-чего-создаётся-проект)
2. [Целевая аппаратная платформа](#целевая-аппаратная-платформа)
3. [Архитектура и цепочка загрузки](#архитектура-и-цепочка-загрузки)
4. [Что уже сделано](#что-уже-сделано)
5. [Матрица функций и драйверов](#матрица-функций-и-драйверов)
6. [История разработки и версии](#история-разработки-и-версии)
7. [Исходники и воспроизводимость](#исходники-и-воспроизводимость)
8. [План дальнейшей разработки](#план-дальнейшей-разработки)
9. [Использование и диагностика](#использование-и-диагностика)
10. [Авторы, источники и лицензии](#авторы-источники-и-лицензии)
11. [English overview](#english-overview)

## Для чего создаётся проект

Стремимся получить компактный компьютер на основе Galaxy S10. Основной сценарий — настольная система с полноценным рабочим столом, поддерживаемыми приложениями, клавиатурой, мышью, внешними накопителями и доступом к сети. Дополнительные направления: полноценное управление питанием, экраном и звуком, работа с док-станцией, а также возможность сравнить работу двух ОС на одном аппаратном экземпляре.

Проект строится по измеримым этапам: сначала минимальная предзагрузка и диагностика, затем стандартный доступ к памяти и накопителю, передача управления ОС, первый запуск ядра, после этого графика и периферия. Наличие скомпилированного драйвера — только подготовительный результат: настоящий функциональный статус определяется работой на точной модели. Требуемые функции не удаляются из списка только потому, что пока не реализованы.

**В перспективе Linux:** воспроизводимый автоматический сборщик Arch ARM/KDE с проверяемыми версиями зависимостей, образами и понятной процедурой установки для SM-G973F. Такой установщик будет разработан после подтверждённого запуска на реальном устройстве, а не до него.

## Целевая аппаратная платформа

| Параметр | Цель |
|---|---|
| Телефон | Samsung Galaxy S10, модель SM-G973F |
| Кодовое имя | beyond1lte |
| SoC | Samsung Exynos 9820, архитектура AArch64 |
| CPU | 8 физических ядер (разные кластеры); рабочий запуск всех вторичных ядер в ОС пока не подтверждён |
| ОЗУ | 8 ГБ у тестового экземпляра |
| Встроенный накопитель | UFS, 128 ГБ; логический сектор 4096 байт на тестовой плате |
| Экран | OLED Samsung, 1440 × 3040; базовый вывод подтверждён |
| Графика | Mali-G76; Panfrost активен в Linux v9, Windows 3D не проверен |
| Сенсорный экран | Контроллер семейства Samsung Y771 |
| Звуковая платформа | Exynos ABOX, кодек Cirrus и усилители семейства CS35L40 |
| Wi-Fi / Bluetooth | Broadcom BCM4375 |
| Питание | Samsung PMIC/ACPM и MAX77705 |
| Камеры | Три задних — цель реализации; фронтальная отсутствует на тестовом экземпляре |
| План сетевого режима | Wi-Fi и Bluetooth; сотовый модем исключён |

### Особенности именно нашей платы

На используемом в проекте экземпляре повреждены **CC1 и CC2 USB-C**, а сотовый модем неисправен. Из-за этого обычные автоматические USB-C роли, PD/PPS и DP Alt Mode не могут считаться работоспособными. Это физические ограничения именно данного устройства, не характеристика всех SM-G973F. Модем не входит в целевой набор функций проекта, передняя камера также не является целью данной платы. Исправный донор уже прошёл отдельный тест штатного Android 13 (см. актуальные результаты выше); он не подтверждает работоспособность повреждённой основной платы.

Проект не предназначен для SM-G970F (beyond0lte, S10e), SM-G975F (beyond2lte, S10+), S10 5G и Snapdragon-вариантов. Даже при совпадении SoC нельзя автоматически переносить таблицы разделов, панели, питание, DTB и драйверы другой модели.

## Архитектура и цепочка загрузки

```mermaid
flowchart TD
    A["Galaxy S10"] --> B["UEFI / Mu"]
    B --> C["GOP · BDS"]
    C --> D["UFS · ESP"]
    D --> E["Windows EFI"]
    D --> F["Linux EFI"]
    E --> G["Ядро Windows"]
    F --> H["Image · DTB · initrd"]
    G --> I["Windows desktop"]
    H --> J["Arch · systemd"]
    J --> K["KDE Plasma"]
```

Диаграмма показывает целевую архитектуру, не доказательство завершённой загрузки. У Windows и Linux разные контракты с аппаратной платформой. ACPI описывает ресурсы Windows, Device Tree — ресурсы Linux; корректный выбор и передача этих данных являются отдельным этапом. UEFI-чтение UFS не заменяет штатную инициализацию UFS внутри ОС после ExitBootServices.

В исторической сборке №111 сохранён рабочий путь графического вывода и чтения FAT/NTFS, но проверка подписанного Windows Boot Manager закончилась на LoadImage/LoadedImage/UnloadImage; выполнение ядра ещё не установлено. Для Linux отдельно подготовлены точный набор ядра, DTB, initramfs и системная файловая структура. Нужна согласованная загрузочная цепочка для данной платы.

### Основные слои проекта

| Слой | Задача | Как подтверждаем |
|---|---|---|
| Предзагрузка | UEFI, меню Recovery, экран, события запуска | Реальный экран и журнал телефона |
| Накопитель | UFS, GPT, EFI/NTFS, обычная передача управления ОС | Реальная читаемость, корректные метаданные и отдельный тест ОС |
| Описание аппаратуры | ACPI для Windows и DTB для Linux | Проверка таблиц, модели, ресурсов, соответствия драйверам |
| ОС | Ядро, загрузочные файлы, системная файловая система | Подтверждённое выполнение ядра и переход в пользовательское пространство |
| Интерфейс | Графический рабочий стол, тач, звук | Наблюдение работы на телефоне |
| Периферия | USB, сеть, заряд, камеры, датчики, док | Отдельный аппаратный результат по каждой функции |

## Что уже сделано

### Windows ARM64 / UEFI

| Этап | Результат | Уровень подтверждения |
|---|---|---|
| Старт UEFI | Пользовательский интерфейс на внутренней OLED-панели | Аппаратно |
| UFS / ESP | Накопитель и загрузочные метаданные читаются в UEFI; наблюдалась скорость порядка 56 МБ/с | Аппаратно в UEFI |
| Windows 26300.9457 | Образ записывался в выделенный раздел, NTFS BPB подтверждён | Аппаратно: запись/чтение метаданных, не запуск ОС |
| №111 | Подписанный BootMgr принят и выгружен, BCD/NTFS доступны, 164 записи диагностики | Аппаратно: EFI preflight |
| Windows 23H2 22631.2861 | ISO получен через пользовательскую UUP-конверсию, выбран Pro ARM64 ru-RU | Офлайн |
| Windows 23H2 NTFS | Отдельный образ 99 999 547 392 Б, фактически 13 668 110 336 Б выделено, сектор 4096 Б, WIM apply RC0 | Офлайн |
| Загрузочные EFI | Boot Manager и ARM64 EFI подписаны Microsoft; проверены системные файлы 23H2 | Офлайн |
| GPT тестовой платы | Заголовки основного и резервного GPT имеют размер 92 байта; известные границы целевых разделов совпали | Аппаратно: чтение метаданных, без записи |
| Windows 23H2 на телефоне | 99 999 547 392 Б записано, 94 непрерывных участка; 107 штатных EFI-файлов размещены и сверены | Аппаратно: подготовка разделов, не запуск ОС |
| №114 | [Контрольная сборка PASS](versions/recovery-114-offline/README.md), 63 образа модулей, Android BOOT v1 структурно проверен; аппаратный тест впереди | Офлайн PASS |
| №113 | [Сравнительная сборка: отказ линковки](versions/recovery-113-offline/README.md); библиотека 693/693, несовместимость интерфейсов, нового BOOT нет | Офлайн FAIL |
| №112 | [Полная офлайн-компиляция PASS](versions/recovery-112-offline/README.md), 63 образа модулей проверены; FD 2 МиБ, Android BOOT v1 упакован; первый запуск UEFI завершился исключением до меню | Офлайн PASS; аппаратный FAIL |
| Запуск нового Windows | Нет подтверждённой работы ядра через собственный драйвер накопителя | Не подтверждён |

Новый Windows-образ и штатные загрузочные файлы 23H2 записаны на телефон, старый образ сохранён отдельно. Этот результат относится к ранее записанному Windows. По последующему явному выбору владельца системный раздел заменён на Linux; локальная копия Windows сохранена. Windows не запускалась. Опубликованный отчёт другого автора о проблеме GPT HeaderSize 512 на его устройстве не следует воспринимать как установленную причину нашей проблемы: на нашей текущей разметке это значение 92.

### Linux ARM64 / KDE Plasma

| Этап | Результат | Уровень подтверждения |
|---|---|---|
| Arch ARM rootfs | Оригинальный архив проверен, базовая система распакована с метаданными | Офлайн PASS |
| KDE | 594/594 точных версий пакетов, из них 455 новых, 75 обновлённых, 64 уже актуальных; всего 618 пакетов | Офлайн PASS |
| Графическая среда | KDE Plasma 6.8.4, KWin 6.8.4, SDDM 0.21.0, Mesa 26.3.3 | Установлены в образе |
| ext4 | Отдельный 12 ГиБ образ; e2fsck, ACL/xattr и SHA256 подтверждены | Офлайн PASS |
| Ядро | Omnipha cf43bd497a4775d2adc996d1a97f0af552e5874c, Linux 7.2.0-rc2, точный DTB beyond1lte и 22 модуля | Компоненты проверены |
| Initramfs | RAM-only диагностический и отдельно системный Arch initramfs (15 784 144 Б) | Содержимое и инструменты проверены офлайн |
| Конфигурация ядра | Найдена несовместимость CONFIG_FHANDLE с systemd 262.3; подготовлен точный инструментарий LLVM 21.1.8/pahole 1.32, исправленный кандидат скомпилирован (21:55, RC0); готовится совпадающий initramfs | Офлайн PASS, подготовка запуска |
| DTB | Выявлено отличие встроенного DTB №111 от ядра Omnipha; готовится отдельный вариант с исключённым неисправным модемом | В работе |
| Нативный запуск | U-Boot реально начал выполнение, но UFS OCS 7 не позволил читать таблицу разделов и EFI; ядро/KDE не достигнуты. [Отчёт](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/linux/UBOOT-OFFLINE-RESULT.md) | Аппаратный FAIL до ядра |

Подробности: [Linux README](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/linux/README.md), [статус Linux](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/linux/STATUS.md), [аудит загрузочной цепочки](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/linux/BOOT-ROUTE.md).

### Графическое оформление UEFI

Статичная пользовательская заставка Windows + Linux в аниме-фурри-стиле установлена и реально отображается до UEFI. Изначальная анимация Silicium будет заменена согласованным тестовым роликом. Портативный проигрыватель, набор кадров и отдельный GOP-адаптер собраны и проверены изолированно. В восстановленном №112 скомпилирован кандидат первого кадра. Для следующего кандидата подготовлена [дельта всех девяти кадров](versions/recovery-113-animation-delta/README.md): изолированные тесты проигрывателя, тайминга и прерывания прошли. Полная компиляция следующего образа и тест на телефоне впереди; обычная диагностика и вывод важных ошибок сохраняются.

## Матрица функций и драйверов

Легенда / Legend: 🟢 подтверждено на нашей плате на указанном уровне / verified on our exact test board at the stated level; 🟡 отдельная реализация, проверка, компиляция или внешний референс — не готовая функция / partial implementation, build, review or external reference, not a fully working function; 🔴 не подтверждено / not confirmed; ⚪ исключено для данного экземпляра / excluded on this handset.

**Текущая сборка / Current build:** Linux v9 через восстановленный U-Boot; следующий объединённый запуск не подтверждён. / Linux v9 via restored U-Boot; the next combined boot is not confirmed.

| Функция / Function | UEFI / Windows | Linux |
|---|---|---|
| Встроенный экран / Internal OLED | 🟢 GOP в UEFI; 🟡 Windows базовый вывод ещё не проверен / UEFI GOP; Windows display unverified | 🟢 DECON, нативный экран, рябь отсутствует по наблюдению владельца / Native DECON and internal display; no ripple observed by owner; смена разрешения не проверена / mode switching unverified |
| Яркость OLED / OLED brightness | 🟡 Подготовлены данные панели, отдельный провайдер не интегрирован / Panel data prepared, separate provider not integrated | 🟢 В нашей Linux-сборке яркость меняется, это подтвердил владелец / Brightness adjustment works in our actual Linux build, confirmed by owner; полный диапазон не измерен / full range not measured |
| CPU, ACPI, SMP | 🟡 Таблицы/тесты подготовлены; полная аппаратная загрузка не подтверждена / Tables and tests prepared; full hardware boot unconfirmed | 🟢 Linux v9/KDE загружен; 🟡 полный стресс-тест всех ядер не завершён / Linux v9/KDE booted; full all-core stress test pending |
| Mali-G76 | 🟡 ARM64 WDDM-компоненты собраны изолированно; аппаратное ускорение неизвестно / Isolated ARM64 WDDM components only; hardware acceleration unknown | 🟢 Panfrost активен, отрисовка стала быстрее; 🟡 измеренный FPS, 702/754/806 MHz и максимальная частота не подтверждены / Panfrost active and faster rendering observed; measured FPS and higher GPU frequencies not verified |
| Встроенный UFS / Internal UFS | 🟢 чтение UEFI; 🟡 Windows 254/254 унаследованных хостовых тестов; PnP compile-only, отдельные 13 ARM64 COFF; StorPort lifetime compile+link RC0 (DLL анализа, не SYS), владелец и запуск не доказаны / UEFI reads; Windows host fixtures only, SYS/platform owner and boot unverified | 🟢 Arch rootfs и KDE реально загружаются с внутреннего накопителя; тесты производительности отдельно / Arch rootfs and KDE boot from internal storage; throughput tests separate |
| Клавиши / Recovery | 🟢 физические кнопки и ручной возврат наблюдались / Physical buttons and manual Recovery return observed | 🟢 Power переключал дисплей; остальные режимы отдельно / Power display switching observed; other modes pending |
| Сенсорный экран / Touchscreen | 🟡 Парсер и ARM64-тесты; нужен реальный HSI2C-провайдер / Parser and ARM64 tests; real HSI2C provider needed | 🟢 базовые касания, ручный поворот; 🟡 глобальные жесты v9 не прошли, раздельные действия Dolphin и новый KWin требуют проверки / Basic touch and manual orientation; global v9 gestures failed, updated KWin and Dolphin actions need verification |
| Батарея / PMIC | 🟡 Чтение отдельных показателей и протокольные тесты, полноценная Windows привязка впереди / Partial readings and protocol tests, full Windows integration pending | 🟢 обычная зарядка наблюдалась; 🟡 быстрое питание/полная телеметрия не подтверждены / Ordinary charging observed; fast charging/full telemetry unverified |
| Быстрая зарядка / PD | 🔴 Не доказано, CC повреждены / Not proven, damaged CC | 🔴 На данной плате отдельно не подтверждено / Not verified on this board |
| USB 2.0 / USB 3.0 / OTG | 🟢 USB gadget наблюдался; 🟡 USB3 host/OTG и повторное подключение в нативном порте требуют аппаратной проверки / USB gadget observed; native-port USB3 host/OTG and reconnection unverified | 🟡 Режимы USB ядра, проверка нашей платы впереди / Kernel USB modes; hardware test pending |
| HDMI / DP Alt Mode | 🔴 Нативный вывод на внешний экран не подтверждён; исправный донор с Android 13 восстановил HDMI 1080p60 / Native external output unverified; healthy Android 13 donor recovered 1080p60 HDMI | 🔴 Не подтверждён / Not confirmed |
| Динамики / микрофон / Speakers / microphone | 🟡 Маршрут PCM и отдельные ARM64-тесты; аппаратное воспроизведение не подтверждено / PCM path and isolated ARM64 tests; playback not verified | 🟡 Звук воспроизводится, но тихий; полная громкость, стерео и микрофон не подтверждены / Output audible but quiet; full volume, stereo and microphone unverified |
| Wi-Fi | 🟡 Собран ARM64 кандидат; нуждается в реальной проверке / ARM64 candidate; hardware test pending | 🟢 BCM4375 Semco: сети видны, подключение подтверждено владельцем; 5 ГГц: 240,8 Мбит/с приём, 169,61 отдача; Murata не проверен / 5 GHz: 240.8 Mb/s down, 169.61 up; alternate Murata calibration unverified |
| Bluetooth | 🟡 ARM64 кандидат, прошивка и аппаратный тест отдельно / ARM64 candidate; firmware and hardware test pending | 🟢 Сканирование устройств подтверждено; pairing/передача отдельно / Actual device discovery; pairing and transfer not verified |
| Три задние камеры / Rear cameras | 🔴 Ресурсы исследованы, полноценный ISP-стек не реализован / Resources researched; full ISP stack not implemented | 🟡 Внешние авторские тесты одиночных кадров, требуются точные таблицы и тест / External single-frame reports; own testing pending |
| GPS/GNSS, датчики / Sensors | 🟡 Исследованы отдельные интерфейсы; полная функциональность не доказана / Interfaces researched, full functionality unproven | 🟢 Исправленный автоповорот подтверждён во втором испытании P/W/L; GPS не подтверждён / Correct auto-rotation confirmed in second P/W/L test; GPS unverified |
| Интерфейс и заставка / UI and splash | 🟡 Прежнее P/W/L меню реагирует, новый redraw не проверен и Windows не запущена / Previous P/W/L selector responds; new redraw unverified, Windows not started | 🟡 225% масштаб, проблемы интерфейса, логотип появляется между строками, тихий запуск/выключение не достигнуты / 225% scale, UI issues; logo appears between console lines, quiet boot/shutdown not achieved |
| Сотовый модем / Cellular modem | ⚪ Исключён по состоянию конкретного устройства / Excluded on this device | ⚪ Исключён / Excluded |
| Фронтальная камера / Front camera | ⚪ Не установлена на данном экземпляре / Absent on reference phone | ⚪ Не является целью / Not a target |

Полная детальная матрица / Complete driver matrix: [DRIVERS.md](DRIVERS.md). Внешние отчёты не переводят наши строки в зелёный статус. / External reports do not by themselves establish green status for our build.

## История разработки и версии

Проект начался с серии диагностических UEFI-образов, затем последовательно развивались графический интерфейс, память, ACPI, UFS, USB и передача управления ОС. Нумерация отражает реальные прогоны, а не утверждение, что каждый образ удачно прошит и запустил ОС.

| Показатель | Сведения |
|---|---:|
| Исторические нумерованные сборки до №111 | 111 |
| Успешные записи компиляции по версиям | 102 |
| Неудачные | 8 |
| Смешанный результат | 1 |
| Всего отдельных запусков компиляции | 124 |
| Успешные отдельные прогоны | 114 |
| Неудачные отдельные прогоны | 10 |
| Записи проверки кандидатов | 66 |
| Отдельные подтверждения точного аппаратного образа | 8 |
| Сообщения о тестах без точного сопоставления образа | 5 |
| Подтверждения на уровне семейства | 3 |
| Версии без отдельного подтверждения точного аппаратного запуска | 95 |

**Важные семейства этапов:**

- Ранние DIAG: исследование UEFI, памяти, основных устройств и интерфейса диагностики.
- DIAG31–35: сохранены ранний снимок исходников, пополняющие изменения, эксперименты с контроллером UFS.
- DIAG44–53: последующие этапы подготовки UFS/EFI, логирования, аппаратных ресурсов и интерфейсов.
- №77–91: обнаружены семь архивов поздних диагностических исходников и промежуточных экспериментов, в том числе исходные файлы интерфейса.
- №94–110: диагностика ACPM, аудио, USB, ACPI, WinPE, подсистемы показа и дальнейшие образцы.
- №111: реальное подтверждение UEFI-чтения UFS, метаданных и подписанного BootMgr; не запуск Windows.
- №112: восстановленный кандидат, полная офлайн-компиляция RC0, 63 проверенных образа модулей. [Отчёт, хеши FD/FV и происхождение исходников](versions/recovery-112-offline/README.md). Не точный исходник №111. Аппаратный тест: UEFI запущена, затем исключение при инициализации SecurityStubDxe до меню; причина исследуется, Windows не запускалась.
- 25.12.2026: отдельно подготовлены Windows 23H2, Linux KDE rootfs, точные ядро/DTB/initramfs; это отдельные системные результаты, не искусственно пронумерованные как новая прошивка.

Полная хроника, включая отдельные неудачные попытки: [HISTORY.md](HISTORY.md). Для машинной обработки и статистики — [history.json](history.json). Каждая новая версия будет добавляться со своим набором изменений, результатом компиляции, статусом изолированной проверки и отдельно статусом аппаратного теста.

## Исходники и воспроизводимость

### Структура репозитория

| Файл / раздел | Назначение |
|---|---|
| [README.md](README.md) | Главная страница проекта |
| [STATUS.md](STATUS.md) | Последние проверенные факты и ограничения |
| [HISTORY.md](HISTORY.md) | Исторический архив до №111; [актуальная история до №123 и далее](docs/wiki/Version-History.md); [отчёт №112](versions/recovery-112-offline/README.md) |
| [history.json](history.json) | История в структурированном формате |
| [SOURCE-INDEX.md](SOURCE-INDEX.md) | Сопоставление версий и сохранившихся исходников |
| [SOURCE-RECOVERY.md](SOURCE-RECOVERY.md) | Восстановление архивов, точные соответствия прогонов и проверенные исходники |
| [source-recovery-manifest.csv](source-recovery-manifest.csv) | Размеры и контрольные суммы сохранённых архивов |
| [components/](components/) | Изолированные исходники touch, battery, splash, оригинальная раскладка меню и тесты |
| [DRIVERS.md](DRIVERS.md) | Детальная матрица реализации драйверов |
| [ROADMAP.md](ROADMAP.md) | План работ и зависимости этапов |
| [BUILD.md](BUILD.md) | Офлайн-сборка опубликованных компонентов, проверяемые тесты |
| [UPSTREAM.md](UPSTREAM.md) | Происхождение компонентов, авторы, ссылки и ревизии |
| [LICENSES.md](LICENSES.md) | Лицензии и границы распространения |
| [REPOSITORY-TOPICS.md](REPOSITORY-TOPICS.md) | Поисковые темы и описание репозитория |
| [linux](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/linux) | Отдельное дерево Linux и его документация |

### Что действительно сохранено

- Снимок семейства DIAG31 и архивы изменений DIAG33/34, локальные эксперименты DIAG35. Контрольные суммы проверены.
- Семь архивов контрольных точек DIAG53 с 822 записями исходников и патчей с учётом повторов; 1 184 записи размера/хеша проверены. Относятся к более ранним этапам, а не к полному №111.
- Восстановлены отдельные исходные файлы шрифта и раскладки меню. Их самостоятельные синтетические тесты прошли. Исходники и тесты доступны в [visual-layout-checkpoint-1700](components/visual-layout-checkpoint-1700/README.md); связь с №77–82 и №89–91 описана в [SOURCE-RECOVERY.md](SOURCE-RECOVERY.md). Сохранены также отдельные портативные компоненты touch, battery и splash.
- Точный исходный архив ядра Omnipha закреплён по полному коммиту cf43bd497a4775d2adc996d1a97f0af552e5874c и проверен; собственная конфигурация и изменения сохраняются отдельно.
- Финальный образ №111 и его отчёты сохранены, но **полный точный исходный снимок №111 отсутствует**. Два сохранённых финальных ZIP не содержат полного исходного дерева. Более ранний код не объявляется точным источником №111.

Основная политика: перед каждой новой сборкой сохранять полное дерево или точный базовый коммит с полным набором собственных изменений, конфигурацией, скриптами, версиями инструментов и манифестом результатов. После сборки добавлять контрольные суммы артефактов и журналы. Там, где исходник действительно утрачен или происхождение не установлено, это явно отмечается.

Архивы сторонних исходных деревьев, проприетарная прошивка, Windows ISO/WIM, приватные данные и необследованные бинарники не распространяются. Пользовательский код публикуется поэтапно с учётом происхождения и лицензии; перечень возможностей не является обещанием полной открытости всех сторонних компонентов.

## План дальнейшей разработки

| Приоритет | Следующее действие | Критерий окончания |
|---|---|---|
| 1 | Согласовать Linux-ядро, DTB и initramfs для точной модели | Подтверждённое выполнение ядра на нашей плате |
| 2 | Подтвердить рабочий UFS внутри ОС | ОС обнаруживает нужный раздел обычным драйвером |
| 3 | Запустить Arch/KDE и Windows 23H2 по отдельности | Стабильный рабочий стол и журнал загрузки |
| 4 | Достичь нормальной работы тача, яркости, звука, Wi-Fi и Bluetooth | Самостоятельный аппаратный тест каждой функции |
| 5 | Проверить USB, питание, док-станцию | Измеримые функциональные результаты на конкретной плате |
| 6 | Камеры и датчики, стабильность, дополнительные режимы | Реальная работа отдельно по компонентам |
| 7 | Собрать воспроизводимый автоматический установщик Linux | Воспроизводимая сборка после подтверждённого первого запуска |
| 8 | Завершить документацию и исходники | Проверяемая история, соответствие исходников и артефактов |

Приоритет между ОС может меняться: если Windows получит подходящий путь аппаратной проверки раньше Linux, проверяем Windows, пока Linux компилируется в фоне. Текущие этапы отслеживаются по фактическим журналам, не по предполагаемым процентам. Подробный план: [ROADMAP.md](ROADMAP.md).

## Использование и диагностика

**На текущем этапе репозиторий не предназначен для установки на чужой телефон.** Он документирует исследования и проверенные вычислительные модули. Пользователь может изучить источники, историю и воспроизводимые офлайн-тесты по [BUILD.md](BUILD.md). Устройства, совпадающие только по SoC или названию семейства, не следует считать совместимыми.

При оценке любого результата различайте:

1. Исходник найден — имеется реализация или описание в проверяемом репозитории.
2. Компиляция — код прошёл инструментарий для целевой архитектуры.
3. Офлайн-тест — отдельные функции или структура образа проверены.
4. Аппаратный тест — результат наблюдался на конкретном SM-G973F.
5. Рабочая ОС — после перехода к ядру работает пользовательская система.

Результаты одного уровня не заменяют следующий. В частности, удачная проверка EFI/PACMAN/WIM не доказывает полноценный рабочий стол. Новые тесты проводятся относительно конкретных хешей и конфигурации, с сохранением исходной сборки и проверяемых результатов. Не следует использовать сторонние схемы разделов или непроверенные установки как готовое решение.

## Авторы, источники и лицензии

Проект Samsung-S10 ведётся владельцем экспериментального устройства и состоит из собственной исследовательской работы, открытых референсов и обычных официальных инструментов. Кредиты сохраняются по исходным файлам, а не заменяются именем текущего проекта.

| Проект / автор | Область |
|---|---|
| [Project-Silicium/Mu-Silicium](https://github.com/Project-Silicium/Mu-Silicium) | Project Mu UEFI, платформенные реализации и документация |
| [Microsoft Project Mu](https://github.com/microsoft/mu_basecore), [TianoCore EDK II](https://github.com/tianocore/edk2) | Стандартная реализация и публичные интерфейсы UEFI |
| [wu4nk/exynos-woa](https://github.com/wu4nk/exynos-woa) | Отдельные авторские результаты Windows для G973F и модели семейства, драйверные референсы |
| [ilyatbn/exynos-woa](https://github.com/ilyatbn/exynos-woa) | Windows ARM и соседние платформы; нельзя переносить без проверки |
| [omnipha/linux-samsung-s10-exynos9820](https://github.com/omnipha/linux-samsung-s10-exynos9820) | Точное ядро Linux для beyond1lte, DTB и модули |
| [butztill/s10-linux](https://github.com/butztill/s10-linux) | Реальный исследовательский Linux-порт G973F и документация периферии |
| [chiffathefox/u-boot](https://github.com/chiffathefox/u-boot) | Экспериментальный U-Boot для семейства Exynos 9820 |
| [x13alx/ztOS-beyond1lte](https://github.com/x13alx/ztOS-beyond1lte) | Другой исследовательский Linux-порт для точной модели |
| [AurexDev/uefi-beyond1lte](https://github.com/AurexDev/uefi-beyond1lte) | Авторский экспериментальный Mu/Linux на G973F с отдельным DTB |
| [LineageOS/android_kernel_samsung_exynos9820](https://github.com/LineageOS/android_kernel_samsung_exynos9820) | Открытые исходники Linux для Exynos 9820 |
| [Samsung Open Source](https://opensource.samsung.com/) | Публичные исходники производителя |
| [Arch Linux ARM](https://archlinuxarm.org/) и [KDE](https://kde.org/) | Пользовательская система и графическая оболочка |
| [Microsoft Learn / WDK](https://learn.microsoft.com/windows-hardware/drivers/) | Официальная документация Windows-драйверов |

Точные закреплённые версии, команды проверяемых тестов и происхождение материалов перечислены в [UPSTREAM.md](UPSTREAM.md), [LICENSES.md](LICENSES.md), [BUILD.md](BUILD.md) и Linux [BOOT-ROUTE.md](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/linux/BOOT-ROUTE.md). Лицензия каждого исходного проекта и конкретного файла сохраняется. Размещение ссылки или совместимого формата не означает, что весь сторонний код входит в Samsung-S10. Внешние авторские результаты идентифицируются отдельно от собственных тестов проекта.

## English overview

### Current checkpoint — 27 December 2026

- Linux v9 reached KDE through restored U-Boot. The user confirmed Semco Wi-Fi discovery and connection; the device report confirmed native DECON and Panfrost. The user observed no ripple and faster rendering. CPU6/trip2 cooling binding is confirmed. No full stress test, measured FPS or mode-switching PASS yet. Auto-rotation, adequate volume and global gestures failed, and console lines remain visible before/after the logo.
- The 50/50 partition layout and full Windows #41 (~50 GB) image were written and read back. Windows has never started; a prepared image is not a running OS. #120 failed before the common menu in SecurityStubDxe. Verified U-Boot was restored. #121, using the standard crypto provider, passed that stage but failed in UfsDxe before the menu; no R120/R121 report pair or OS boot for those versions.
- #122 is an offline-only review. TWRP checks found GPT and Recovery unchanged, 218 ESP files with 3 expected differences, Linux ext4 e2fsck RC0, and the full Windows SHA-256 matched again. The EDK2 build completed RC0 (63 PE, FD 2 MiB), with 11 source files verified afterward. UFS/board selector/bounded errors/BlockIO: 36 tests; memory preflight: 13; explicit selection: 13 plus fixture PASS. Same-boot DT/RAM, Windows DMA/UFS ownership and normal EFI admission remain unresolved; the version was not deployed.
- The next Linux configuration removes global mouse emulation while retaining Dolphin double-click and the camera safe area, reinstalls the signed sensor package, uses conditional audio configuration with initial volume 50%, and removes on-screen Plymouth debug. KWin 3.2 retry #7 succeeded after the first free CI attempt's HTTP 404. Installation and readback matched 2309/2309 files, 0 altered, 63 dependencies checked; 62 ELF, ABI and intended export verified. The fixed opt-in is enabled, but gestures, keyboard and scroll require runtime confirmation.

### Project scope and navigation

- **Goal:** native desktop operating systems for the exact SM-G973F, including display, input, storage, network and audio; peripheral and power management remain development goals. Cellular modem is excluded. It is not DeX, an Android application, remote desktop or emulation.
- **Platform:** Exynos 9820/AArch64, eight CPU cores, 8 GB RAM and 128 GB UFS on the test device (4096-byte logical sector), OLED 1440 × 3040, Mali-G76, Samsung Y771 touch family, Exynos ABOX/Cirrus/CS35L40 audio, Broadcom BCM4375, Samsung PMIC/ACPM and MAX77705. The test device lacks a front camera and has damaged USB-C CC lines; these are not general S10 limitations.
- **Development stages:** firmware and diagnostic preflight, memory/storage and handoff, first OS kernel boot, then display and peripheral validation. Compilation and physical byte placement are distinct from functioning drivers. [Milestone ledger](PROJECT-PROGRESS.md), [driver matrix](DRIVERS.md), [roadmap](ROADMAP.md).
- **Source and provenance:** [build history](HISTORY.md), [source index](SOURCE-INDEX.md), [source recovery](SOURCE-RECOVERY.md), [upstream](UPSTREAM.md), [licenses](LICENSES.md), [build notes](BUILD.md). Historical build numbers preserve failures and evidence gaps; exact source recovery is not inferred from a compiled image.
- **Contribute or report (English or Russian):** [contributing](CONTRIBUTING.md), [public Issues](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/issues), [reporting and sanitized logs](REPORTING.md), [full documentation](docs/wiki/README.md). Provide exact model, build, observed result and sanitized evidence. See [Linux branch](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/linux) for the separate Linux work.

### Historical English overview (25 December, superseded by current checkpoint above)

**Samsung-S10** is an experimental native Windows on ARM64 and Arch Linux ARM/KDE Plasma research project specifically for the Samsung Galaxy S10 **SM-G973F / beyond1lte / Exynos 9820**. It aims to provide an actual desktop operating system on the smartphone, with internal storage, display, input, networking, audio and compatible peripherals. This is not a finished release, a universal installer, or a claim that both operating systems boot on our device.

The project has 111 numbered UEFI development builds and 124 recorded compilation runs. UEFI display, internal storage access and a signed Windows boot-manager preflight were observed on the test phone. A separate verified Windows 11 Pro ARM64 23H2 image and an Arch ARM KDE root filesystem have been prepared offline. A target-matched Linux kernel, DTB and initramfs are undergoing integration and compatibility checks. **At the time of this historical overview, operating system kernel/desktop boot was unverified on this particular phone.**

Our test phone has damaged USB-C CC lines and an inoperative cellular modem. Those are device-specific limitations, not a statement about all Galaxy S10 hardware. Source provenance, compilation records, isolated tests, and exact-device hardware evidence are maintained independently. See [HISTORY.md](HISTORY.md), [SOURCE-INDEX.md](SOURCE-INDEX.md), [DRIVERS.md](DRIVERS.md) and the separate [Linux branch](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/linux).

---

**Keywords:** Samsung Galaxy S10, SM-G973F, beyond1lte, Exynos 9820, Windows on ARM, Windows 11 ARM64, UEFI, Project Mu, Arch Linux ARM, KDE Plasma, native Linux on phone, device tree, UFS.

## Следующий Linux checkpoint v5: реальные результаты, не только установка

- Подтверждены ручная ориентация и горизонтальная блокировка/пробуждение KDE; начальный SDDM остался вертикальным, видны артефакты. Масштаб 225%. EN/RU и увеличенные визуальные кнопки/клавиатура физически подготовлены; ARM qmllint восьми точных исходников/кандидатов exit 0, но это не полноценная работа greeter. Dolphin touch double-tap исходный patch имеет 12 чистых тестов PASS, полноценная сборка приложения и аппаратное исправление не выполнены.
- В 22,7-секундном видео виден переход меню около 0,2–0,3 с **после видимого начала**, рывки прокрутки, пользователь не заметил существенного улучшения. Это не FPS или точная задержка касания. 20-секундный интерактивный замер подготовлен, ждём новый отчёт.
- v5 ранее выдал COMPLETE 4/4; отчёты и новый `display-ownership.txt`/`status.txt` в `~/.s10-diagnostics/reports`. Ранее подтверждены BT scan 3 устройства и переключение дисплея Power. Wi-Fi: ошибка regdb исчезла, точный CID модуля не виден в 15 исторических логах, два документированных stock варианта, инициализация остаётся неуспешной; не подбирать NVRAM наугад. Зарядка наблюдалась 5 V/~0,4 A, быстрая не подтверждена.
- 86 новых подписанных приложений/зависимостей установлены штатно, все Qk PASS и прежние версии неизменны. Пользовательское использование всех приложений отдельно не проверено. Точный публичный lock сохранён, бинарные пакеты не распространяются.
- **Панель: фактическая неудача.** После staged one-time изменения док слишком уменьшился, появились элементы редактирования/виджеты сверху, камера продолжает перекрывать содержимое. Планируется точный откат, ещё не подтверждён; исходник архивный, не применять. **Аудио v2: фактическая неудача:** режим mono даёт шипение, stereo/physical остаются очень тихими; ранее mono/physical RUNNING 100%/0dB не обеспечивали громкость. Стандартная опция 150% не является доказательством улучшения аппаратного звука. Не вводить новых произвольных усилений.
- Plymouth: signed package 512/512 Qk, новый initramfs 19 620 604 Б SHA-256 `11178895e464ab623d0c4034fd38e3f3f145ea29fd84db7aeeaf8db2c57ea853`, проверка CPIO 1108 записей, BLS default 10 с с сохранёнными тремя debug-профилями. После перезагрузки пользователь всё ещё видит стартовые строки; графическая заставка не подтверждена. Исходная статическая тема архивирована без приватной картинки.
- Дополнительный guarded DECON модуль/DTB/BLS физически staged, не выбран и не активирован; точный guard source сохранён. Нет нового режима/частоты/ускорения на аппаратном уровне. Не запускать спекулятивные изменения до измерений.

[Исходники v5, включая отчёты об unsuccessful candidates](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/linux/native-kde-source/post-login-v5) — архив, не рекомендуемый универсальный установщик. Приватные отчёты, artwork, OEM и бинарники не публикуются.
