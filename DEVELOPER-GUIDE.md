# POCKETNEX — детальная карта драйверов и интеграции

[English](DEVELOPER-GUIDE.en.md) · [Главная](README.md) · [Как прислать результат](REPORTING.md)

Актуально: 31.12.2026. **SM-G973F / beyond1lte / Exynos 9820, 128 ГБ UFS, 8 ГБ RAM.** Это инвентаризация обязательных и дополнительных компонентов, а не процент готовности. Linux v9 уже загружался на подготовленной тестовой плате. Windows/WinPE до ядра на нашей плате не дошли. Для последних экспериментальных кандидатов аппаратных тестов НЕ БЫЛО. Другие S10, 512 ГБ и иные конфигурации не считаются автоматически совместимыми.

## Версии и ветки

| Версия | Где искать | Доказано | Что осталось |
|---|---|---|---|
| v9, исторически рабочая | ветка linux, native-kde-source/post-login-v9; release 7.2.0-rc2-gcf43bd497a47-fhandle-s10v9 | Нативная загрузка KDE на подготовленном G973F | Чистая установка из нового комплекта |
| v9-R3 / MCLK2 | [v9-R3 CI 52122651426](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/actions/runs/52122651426), [MCLK2 CI 52201510237](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/actions/runs/52201510237) | 24 AA64 модуля, 1400 CRC; отдельно от аппаратного R3 | Установить и измерить новый профиль |
| DriverLab combined 7.3.8 | Лабораторная сборка, точный комплект не опубликован | 46 AA64 модулей, 2450 CRC, два DTB | Интеграция и запуск |
| HW2 | [CI 52423927351](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/actions/runs/52423927351) | 58 AA64, 3086 CRC, 4 DTB, отдельный initramfs | Аппаратная проверка |
| HW2Plus | [CI 52429370946](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/actions/runs/52429370946), ветка ci/beyond1-738-arch-lab-20261228, commit 778ad3a99a08d72ce1c2768bab52c6fa49b4c83e | 58 AA64, 3089 CRC, 4 DTB, отдельный initramfs | Аппаратная проверка |
| HW2P2 | Итоговый исходный комплект BC1.2/mount matrix/DSC + audio, comparator, CI ещё не запущен | 29/29 SHA-256 манифеста, CRC PASS; отдельные исходники и тесты вне телефона | Полный Image, Module.symvers, initramfs и ABI |
| Windows/Mu | main/bootloader, main/components/acpi-standard-publisher, main/experiments/20261227-native-ufs-r8 | R128 offline 63 PE, R9 49 fixtures; UEFI диагностика | Ядро Windows, UFS и ACPI |
| Installer 1.1 | Лабораторные TEST/INSTALL для Windows и Linux | A16: обе полные виртуальные установки 12 GiB, ESP 512 MiB, чтение/откат PASS; 171 проверка, 86 снимков Windows, 6 форм GitHub | Физический ADB/загрузка не проверены, нужен заранее установленный BOOT R3/ExtremeROM Recovery v2; Linux x64 A16 нативно не запущен. Релиза нет |
| Installer 1.1 A17 | Лабораторный кандидат, пять этапов подготовки | A17: обе ветки Linux v9/HW2Plus прошли полный цикл на виртуальном накопителе с записью, чтением и откатом (26:38 и 21:08); 16 комбинаций неподходящих BOOT/Recovery отвергнуты без изменения диска, 110 снимков Windows, обе версии EXE запущены. Пять этапов подготовки заводского аппарата добавлены в мастер, реальная запись №1–33 не разрешена. R3 содержит ненулевой остаток предыдущего BOOT; совместимость заводского vbmeta ещё не доказана. Нативный Linux x64 не подтверждён: WSL/E_ACCESSDENIED. Телефон не подключался, релиза нет. | Точные заводские BOOT/Recovery/vbmeta, нативный Linux x64 и физический тест |

Комплект выбирается по полному манифесту: Image, DTB, initramfs, модули, SHA256, журнал и совместимая разметка. Не смешивайте ABI разных версий. Исходники лабораторных комплектов публикуются отдельно после сверки, не выдавайте их за готовый релиз.



<details>
<summary><b>Карта всех 11 веток GitHub — назначение и контрольные коммиты</b></summary>

| Ветка | Назначение | HEAD на 30.12.2026 |
|---|---|---|
| [main](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/main) | UEFI/Windows, документация и общий статус | текущая публикация |
| [linux](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/linux) | База Linux v9 и отдельные исходники KDE | `594dcce6652c` |
| [ci/beyond1-738-arch-lab-20261228](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/ci/beyond1-738-arch-lab-20261228) | HW2/HW2Plus, экспериментальная линия CI | `778ad3a99a08` |
| [checkpoint/driverlab-hw2-20261228](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/checkpoint/driverlab-hw2-20261228) | Контрольная точка DriverLab/HW2 | `93dcf61eb077` |
| [ci/r3-linux-candidate-20261227](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/ci/r3-linux-candidate-20261227) | Пересборка v9-R3, только CI | `7f8e28376237` |
| [ci/r3-mclk2-candidate-20261228](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/ci/r3-mclk2-candidate-20261228) | Кандидат MCLK2, только CI | `038d4b3a9b8b` |
| [ci/existing-tray-osk-toggle-20261228](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/ci/existing-tray-osk-toggle-20261228) | Отдельная проверка tray/OSK | `296e5f93c7b1` |
| [ci/plasma-keyboard-height-33pct-20261227](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/ci/plasma-keyboard-height-33pct-20261227) | Отдельный кандидат клавиатуры | `30a31f0f0995` |
| [ci/upstream-0860-reference-only-20261227](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/ci/upstream-0860-reference-only-20261227) | Справочная ветка upstream, не релиз | `1d5e54e553e7` |
| [review/kwin-v9-native-touch-3.2](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/review/kwin-v9-native-touch-3.2) | Ревью KWin touch | `dc19fc1e1ac4` |
| [review-readme-linux-ru](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/review-readme-linux-ru) | Ревью документации, не бинарная версия | `bf191606dfe5` |

Теги релизов на момент проверки отсутствуют. Отдельные CI/review-ветки не являются стабильными версиями для установки. Для новой ветки указывайте исходный commit, профиль, ABI и результаты; не перезаписывайте уже сохранённые результаты.

</details>

## Как читать таблицы

- **HW** — функция наблюдалась на нашей плате; предел наблюдения указан. **P** — частичная аппаратная работа. **CI** — скомпилированный/проверенный вне телефона кандидат (не установлен). **LAB** — отдельный исходник, библиотека, прототип или моделирование; не полноценный драйвер. **REF** — публичный референс/штатный интерфейс, интеграция не подтверждена. **?** — реализация или проверка не установлена. **EX** — исключено из текущего прогона. **N/A** — для этой ОС отдельная реализация не требуется.
- Статус HW у базового v9 не переносится на HW2Plus. Для Windows отсутствие аппаратного запуска означает отсутствие подтверждённых аппаратных драйверов внутри Windows. «Помощь» описывает критерий приёмки/конкретную задачу; P0 — блокирует загрузку, P1 — базовые функции, P2 — комфорт/расширение.

<details>
<summary><b>1. Загрузка, SoC, базовая платформа (29 пунктов)</b></summary>

| ID | Компонент / код | Linux: реализация и тест | Windows/UEFI: реализация и тест | Следующий тест / помощь |
|---|---|---|---|---|
| B01 | Загрузочный маршрут, U-Boot, P/W/L | HW: L→KDE v9 | HW: диагностика P/W, не загрузка ОС | P0: независимый повтор с журналом |
| B02 | Recovery ExtremeROM | HW: Recovery применялась | HW: возврат наблюдался | P0: точная ревизия, штатный переход, восстановление |
| B03 | GPT primary/backup CRC, UFS LBA | HW: 50/50 ГБ, GPT сверена | HW: запись и обратное чтение NTFS | P0: проверка сохранённых заводских разделов и отката |
| B04 | ESP FAT32, EFI Boot Services | HW: Linux EFI/DTB | HW: EFI принял Boot Manager, LAB EBS/flush | P0: стабильный handoff, не подменять итоговый статус |
| B05 | UEFI PE/COFF, DXE/BDS | REF: существующий U-Boot | CI: Mu R128 63 AA64 PE, диагностический | P0: полная платформа, первый запуск ядра |
| B06 | Device Tree: exact beyond1lte | HW: v9; CI: HW2Plus 4 DTB | N/A: Windows требует ACPI | P0: совпадение DTB/ядро/initramfs/ABI |
| B07 | ACPI RSDP/XSDT, FADT/DSDT/SSDT | N/A: DT | LAB: таблицы/публикация, не доказано принятие Windows | P0: валидация AML и фактическое наличие таблиц у Loader |
| B08 | MADT GICC/GICD, GICv2 | HW: загрузка Linux; отдельный тест IRQ нет | LAB: Mu/GIC, BSP owner unresolved | P0: маршрутизация IRQ и штатный владелец |
| B09 | GTDT, ARM arch timer | HW: Linux базово | LAB: Mu 26 МГц, диагностика | P0: таймер ядра Windows и прерывания |
| B10 | Memory map, DMA, UEFI allocation | HW: Linux рабочий стол | LAB: RAM/page-table диагностика, EBS не завершён | P0: непрерывная память WinPE, корректное освобождение Boot Services |
| B11 | CPU SMP, topology, CPU hotplug | HW: Linux; все ядра под нагрузкой не доказаны | REF/LAB: ACPI CPU topology, запуск не доказан | P0: число онлайн CPU, нагрузка, IRQ affinity |
| B12 | CPUFreq / OPP, три кластера | CI: DriverLab/HW2Plus, аппаратный sweep нет | ?: полноценный power/processor driver | P1: штатная частотная карта, температурная стабильность |
| B13 | CPUidle, PSCI, suspend/resume | ?: полноценный цикл сна | REF: Windows power contract, не интегрирован | P1: sleep/wake, потеря устройств и расход |
| B14 | CMU / CCF / QCH clocks | CI: исправления MFC/поставщиков HW2Plus | REF: OEM тактирование; Windows provider не доказан | P0: зависимости тактирования, runtime PM |
| B15 | Power domains (genpd) | CI: адаптация domains | ?: Windows provider | P0: включение/выключение доменов с обратной связью |
| B16 | ACPM IPC / exynos-speedy | REF/HW: Linux базовая платформа | LAB: ACPM/ACPI mapping, нет полноценного provider | P0: PMIC IPC штатным контрактом |
| B17 | PMIC S2MPS19, MFD/regulators | REF/HW: базовая работа, телеметрия отдельно | LAB: battery и ресурсы, нет связанного драйвера | P0: питания и реальные ошибки |
| B18 | HSI2C controller, I2C/SPB | HW: Linux input; CI: отдельные кандидаты | LAB: ARM64 HSI2C SYS, не аппаратный | P0/P1: ресурс, IRQ, bus transaction на точных контроллерах |
| B19 | GPIO/pinctrl, IRQ mapping | HW: базовые устройства; отдельной матрицы pinctrl нет | REF: ACPI resources/GPIO stack, не интегрирован | P0: привязка всех реальных pin/IRQ |
| B20 | SysMMU/IOMMU, DMA mapping | CI: HW2Plus guard; MFC closure | LAB: ресурсы/подходы; не доказан DMA Windows | P0: DMA ownership, fault logs |
| B21 | Thermal zones/trips/fanless policy | P: наблюдения v9 | ?: Windows thermal integration | P1: датчики, throttling под нагрузкой |
| B22 | RTC, часы, alarm | ?: отдельная проверка не зафиксирована | ?: | P2: время после отключения питания и wake alarm |
| B23 | Watchdog/reset/poweroff | P: наблюдалось выключение вместо выхода | HW: возврат/ручная перезагрузка, ОС нет | P1: корректный shutdown/restart/wake |
| B24 | UFS controller/PHY, power/clock | HW: Linux rootfs | LAB: UFS R9, 49 офлайн-тестов; PHY границы/владение остаются | P0: штатный StorPort lifecycle, реальное контроллер/PHY принятие |
| B25 | UFS BlockIO cache flush | HW: файловая система работает; durability не измерена | HW: чтение UEFI; LAB FlushBlocks DEVICE_ERROR | P0: корректный flush, sync cache, очередь |
| B26 | Storage filesystem ext4 | HW: v9; CI/LAB clean ARM64 rootfs | N/A для Windows NTFS | P0: e2fsck, загрузка чистой установки |
| B27 | NTFS / MSR / WinRE | N/A для Linux root | HW: образ считан; ядро не запущено | P0: реальная read/write Windows и recovery |
| B28 | WinPE WIM/SDI и RAM boot | N/A | LAB: сценарий PowerShell парсится, WinPE не запущен | P0: независимый сбор WIM, валидная память, журнал ядра |
| B29 | ACPI enumeration / INF SYS CAT | N/A | LAB: отдельные SYS/INF и тесты, полный совместимый комплект не доказан | P0: штатные hardware IDs и установочный пакет, не переносить от G970F |

</details>

<details open>
<summary><b>2. Экран, графика, мультимедиа, ввод (23 пунктов)</b></summary>

| ID | Компонент / код | Linux: реализация и тест | Windows/UEFI: реализация и тест | Следующий тест / помощь |
|---|---|---|---|---|
| D01 | DECON display controller | HW: изображение, рябь не наблюдалась в R3 | HW: GOP в UEFI; Windows вывод ? | P1: modeset/commit, корректный handoff |
| D02 | DSIM/MIPI DSI, D-PHY | HW: внутренний экран в нативном Linux; интерфейс отдельно не измерен | REF: основной OLED | P1: link state, возврат из sleep |
| D03 | OLED panel initialization/reset/ESD | HW: изображение, P: остаточные артефакты | REF: GOP только | P1: предсказуемая инициализация и восстановление |
| D04 | DSC encoder/PPS, DPP scaling | LAB/CI: OEM C + header и патч 0003; два ARM64 объекта W=1, 0 сообщений об ошибках/предупреждениях в журнале; mock переключения/отката PASS | ?: интеграция | P1: полный линк ядра, физическая смена режима |
| D05 | 1440×3040 60 Гц | HW: нативное изображение; реальная частота отдельно | ?: Windows | P1: измерить физический режим, не KDE масштаб |
| D06 | 1080×2280 60 Гц | LAB/CI: патч 0003 DSIM/DECON/DSC/DPP, opt-in, mock возврата и ошибки панели PASS; на телефоне не проверено | ?: | P2: реальное переключение туда и обратно |
| D07 | 30–90 Гц / дополнительные частоты | ?: не реализовано/не измерено | ?: | P2: документированные режимы и аппаратное подтверждение |
| D08 | Регулировка яркости | HW: регулируется, диапазон не измерен | LAB: отдельный кандидат/данные панели | P1: весь диапазон и реакция на resumed state |
| D09 | Color management/HDR | P: HDR картинка неверна; полноценный системный HDR нет | ?: | P2: HDR сигнал/тонмаппинг, браузер и видео |
| D10 | Mali-G76 / Panfrost DRM | HW: OpenGL ES 3.1 | LAB: WDDM компоненты, не полноценный работающий драйвер | P1: аппаратный 3D, стабильность и perf |
| D11 | GPU DVFS / MIF reserve | CI: HW2Plus сохраняет MIF guard, частоты не проверены | ?: | P1: 156–702 МГц штатные OPP, счётчики и нагрузка |
| D12 | Mesa PanVK Vulkan | P: установлен, использование не доказано | ?: Direct3D/WDDM | P2: Vulkan device/features, rendering дымовой тест |
| D13 | MFCv13, s5p-mfc/V4L2 | CI: clock/alias/IOMMU, 122 CRC у раннего кандидата | ?: Windows codec stack | P1: реальный аппаратный декодер H.264/HEVC |
| D14 | 2K воспроизведение | HW: видимый результат | ?: | P1: мгновения dropped frames, путь декодирования |
| D15 | 4K воспроизведение | P: небольшие задержки | ?: | P2: аппаратный decode и измеренные потери |
| D16 | Y771 touchscreen, firmware | HW: базовые касания | LAB: parser/HID, ARM64 SYS, HSI2C10 интеграция нет | P1: multitouch, координаты, latency |
| D17 | Клавиши power/volume | P: Power переключал дисплей | HW: кнопки в UEFI/Recovery; Windows ? | P1: power, volume, long press |
| D18 | Жесты KWin/libinput | P: прокрутка Settings, остальные приложения не полностью | ?: HID gestures | P1: свайп без выделения текста и эмуляции мыши |
| D19 | Dolphin/KDE touch interaction | P: 1.1 одинарный выбор, открытие иногда тройным; CI 1.2 | N/A | P1: двойное касание, scroll, multi-select |
| D20 | Экранная клавиатура | P: значок иногда открывает настройки; CI пакет-кандидат | ?: Windows OSK | P1: EN/RU, размер, фокус, tray |
| D21 | Поворот desktop/KScreen | HW: автоповорот KDE | ?: | P1: все 4 ориентации |
| D22 | SDDM/lockscreen geometry | P: белая область при повороте | ?: | P1: фон, центрирование, cutout |
| D23 | Plymouth/early console splash | P: логотип, строки до/после | HW: UEFI GOP, Windows ? | P2: заставка без строк, журнал сохранить |

</details>

<details open>
<summary><b>3. USB, питание, радио (18 пунктов)</b></summary>

| ID | Компонент / код | Linux: реализация и тест | Windows/UEFI: реализация и тест | Следующий тест / помощь |
|---|---|---|---|---|
| P01 | MAX77705 charger/power_supply | P: обычная зарядка | LAB: battery decoder/SYS, аппаратно нет | P1: напряжение, ток, температура, detach |
| P02 | BC1.2 SDP/CDP/DCP | LAB: Claude host tests 7 типов, отдельный патч 5В/1.5А | ?: | P1: интеграция в ядро, измерение 5В/1.5А |
| P03 | Type-C CC / PD negotiation | P: линии CC тестовой платы повреждены, штатного результата нет | HW: TWRP Fast label, мощность неизвестна | P1: отдельно исправная плата, реальные договоры PD |
| P04 | AFC/быстрая зарядка 9В | ?: не доказана | ?: | P2: точное штатное согласование, не считать BC1.2 AFC |
| P05 | Fuel gauge, battery capacity | P: сведения неполны | LAB: ARM64 батарея | P1: SoC, voltage, charge/discharge rates |
| P06 | Type-C role-switch / USB OTG | CI: KDE timer; аппаратный host не работал | ?: Windows | P1: host/device, таймаут без подключения, возврат роли |
| P07 | DWC3 / USB 2.0 host | P: R3 не распознал мышь/флешку | ?: Windows stack | P1: клавиатура/мышь/массовый накопитель |
| P08 | USB 3.0/PHY/SuperSpeed | ?: отдельный нативный тест | ?: | P1: скорость, replug, suspend |
| P09 | USB gadget/ADB | HW: recovery/гаджет наблюдался; в Linux штатный USB data отдельно | HW: UEFI/Recovery диагностический, Windows ? | P1: стабильное переключение без потери устройства |
| P10 | Powered hub / USB dock | P: R3 питание без host; Android donor dock работал отдельно | ?: | P1: периферия одновременно с питанием |
| P11 | DP Alt Mode / mux / orientation | ?: нативный путь не доказан | ?: | P1: AUX/HPD, ориентация, штатный mux |
| P12 | HDMI / DP audio & display | ?: Linux; отдельный Android donor 1080p60 | ?: | P2: устойчивый внешний рабочий стол и звук |
| P13 | Wi-Fi BCM4375/brcmfmac Semco | HW: сеть подключается; RSSI/rate не интернет-скорость | LAB: ARM64 candidate | P1: throughput, suspend, регуляторный домен |
| P14 | Wi-Fi Murata 1RH / calibration | REF: второй board variant, ещё не сравнен | REF: board info pending | P1: точно определить модуль, сравнение без смешивания NVRAM |
| P15 | Bluetooth transport/HCI firmware | HW: scan, pairing не подтверждён | LAB: ARM64 candidate | P1: сопряжение, ввод и аудио, replug |
| P16 | NFC | ?: отдельная проверка не установлена | ?: | P2: идентификация контроллера, чтение тега |
| P17 | Модем/телефония/SIM | EX: отключён для текущего прогона | EX | P2 позднее: отдельный опциональный профиль, по умолчанию выключен |
| P18 | Wireless charging / reverse charge | ?: отдельный тест | ?: | P2: идентификация, мощность, температура |

</details>

<details open>
<summary><b>4. Звук, камера, датчики и прочая периферия (28 пунктов)</b></summary>

| ID | Компонент / код | Linux: реализация и тест | Windows/UEFI: реализация и тест | Следующий тест / помощь |
|---|---|---|---|---|
| A01 | ABOX audio DSP/IPC | P: звук есть, vol_factor низкий | LAB: PCM route/ARM64 fixtures | P1: штатный DSP route и корректный диапазон |
| A02 | Madera/Cirrus codec, CS35L40 amp | P: звук тихий/искажённый на усилении | REF/LAB: ресурсы, hardware нет | P1: gain calibration, clock/route, отсутствие перегруза |
| A03 | Нижний динамик, моно | P: ранее шипение/тихая громкость; LAB: кандидат mono EQ FR/TDM1, узел PipeWire создан в изолированной среде, без повышения gain | ?: | P1: только нижний динамик, чистый звук на плате |
| A04 | Разговорный динамик, стерео | P: тихо, клиппинг при усилении; LAB: кандидат FL/FR EQ, узлы созданы, реальный баланс не проверен | ?: | P1: нижний+разговорный, баланс, стерео |
| A05 | Микрофоны, запись | LAB: кандидат UCM capture DMIC1/2, гарнитура; имена сверены, аппаратная запись не подтверждена | ?: | P1: capture, уровень и шум |
| A06 | ALSA/UCM/PipeWire/WirePlumber | LAB: 9 контролов по исходникам, 4 UCM parsed, 4 PipeWire 1.0.5 nodes; session bus отсутствует, интеграция в образ и телефон не проверены | N/A; Windows audio stack отдельно | P1: профили mono/stereo/mic, смена маршрута |
| A07 | EasyEffects/EQ | P: установлен, эффект не доказан | ?: | P2: измерение frequency response, без искусственного clipping |
| A08 | Bluetooth audio A2DP/HFP | ?: | ?: | P2: реальное сопряжение и воспроизведение |
| A09 | 3.5 мм наушники / jack detect | LAB: кандидат UCM наушники/гарнитура, имена контролов проверены, сигнал jack не испытан | ?: | P1: detect, playback, headset mic |
| C01 | Камера: такты, питание, reset | CI: HW2Plus DTB, два camera wiring; не снимки | LAB: AVStream .lib, не SYS | P1: реальные сенсоры/регуляторы/IRQ |
| C02 | CSI/MIPI, camera ISP | REF/LAB: точный ISP стек не реализован полноценно | ?: | P1: stream on/off, DMA buffers, media graph |
| C03 | Основная задняя камера | ?: собственный кадр не подтверждён | ?: | P1: определение сенсора, снимок и видео |
| C04 | Широкоугольная камера | ?: | ?: | P2: отдельный сенсор/режим |
| C05 | Телефото | ?: | ?: | P2: отдельный сенсор/режим |
| C06 | Фокус/OIS/flash LED | ?: | ?: | P2: аппаратный тест каждого механизма |
| C07 | Front camera | EX: отсутствует на этой плате | EX | P2: отдельный совместимый экземпляр в будущем |
| C08 | Camera userspace (V4L2/libcamera/KDE) | CI: инструменты capture, не кадр | LAB: AVStream outline | P1: открытие устройства обычным приложением |
| S01 | BCM4773 сенсорный hub | CI: HW2Plus sensor modules + OEM firmware prerequisite | REF/LAB | P1: загрузка firmware, enumerate IIO |
| S02 | Акселерометр, матрица осей | HW: KDE поворот; LAB новый mount-matrix | ?: Windows sensor class | P1: реальные оси/четыре положения |
| S03 | Гироскоп | ?: | ?: | P2: xyz и timestamp |
| S04 | Магнитометр/компас | ?: | ?: | P2: heading и калибровка |
| S05 | Освещённость/автояркость | ?: | ?: | P2: lux и policy |
| S06 | Датчик приближения | ?: | ?: | P2: наличие/порог |
| S07 | Барометр/прочие датчики | ?: точный состав чипов уточнить | ?: | P2: идентификация и реальные показания |
| S08 | Fingerprint | ?: | ?: | P2: native interface, не обходить проверку |
| S09 | GNSS/GPS | LAB: BCM4773/инструменты, fix не подтверждён | LAB: ARM64 GNSS .lib, не полноценный пакет | P1: fix/outdoor, время и координаты |
| S10 | Haptic/vibrator | ?: | ?: | P2: идентификация и обычные эффекты |
| S11 | microSD/host card reader | ?: | ?: | P2: обнаружение, read/write, eject |

</details>

<details open>
<summary><b>5. Пользовательская система, установка, тесты (12 пунктов)</b></summary>

| ID | Компонент / код | Linux: реализация и тест | Windows/UEFI: реализация и тест | Следующий тест / помощь |
|---|---|---|---|---|
| I01 | Kernel v9 / modules ABI | HW: исторический v9; CI: 24 AA64 / 1400 CRC | N/A | P0: exact matching Image/DTB/initramfs/module set |
| I02 | HW2Plus experimental 7.3.8 | CI: 58 AA64/3089 CRC/4 DTB, отдельный initramfs | N/A | P0: независимое подтверждение точных хешей, физический тест |
| I03 | HW2P2 merged BC1.2/sensor/display | LAB: итоговый комплект (29/29 SHA), три патча, обновлённый workflow/comparator; comparator отвергает 5 внесённых ошибок; полного CI ещё нет | N/A | P0: CI, полный Module.symvers сравнить с точным HW2Plus |
| I04 | Arch ARM rootfs/package lock | HW: исторический 743 inventory; LAB: новый ext4 12 GiB, ARM64 обработаны 23 скрипта, 743 пакета, e2fsck PASS | N/A | P0: загрузка чистой системы на реальной плате |
| I05 | Native host installer TEST/INSTALL Windows x64 | LAB: оба A17 EXE запущены, 110 снимков GUI; оба полных виртуальных прогона и откат PASS | N/A: хост, не Windows на телефоне | P0: физическая приёмка ADB/UFS и подготовка BOOT/Recovery/vbmeta |
| I06 | Native host installer TEST/INSTALL Linux x64 | LAB: оба пакета A17 собраны, ELF/XAWT/JAR проверены; нативный запуск не подтверждён (WSL/E_ACCESSDENIED) | N/A | P0: нативная приёмка Linux x64 |
| I07 | ADB, host dependencies / recovery | LAB: тестовые проверки SDK/модели/AUTH | LAB: тот же движок хоста | P0: чистая установка на другом ПК и тест подключения |
| I08 | Согласие и диагностический отчёт | LAB: 6 синтетических форм, 10 YAML-полей, квитанция UTC/версия/сборка, кириллица/переносы, обезличивание, восстановление | N/A | P1: ручная проверка формы и поведения при реальном отказе/сбое |
| I09 | Backup/rollback test | LAB: 12 GiB TEST verified readback+rollback, не реальная плата | LAB: виртуальная GPT/FS | P0: подтверждение отката на реальном G973F до релиза |
| I10 | Экспериментальный profile selection | LAB: A17 отдельные v9/HW2Plus rootfs/ESP, 28 проверок импорта, оба полных виртуальных отката, 16 отказов BOOT/Recovery без изменения диска; новый Claude профиль требует манифеста | N/A | P0: физический тест обеих веток; заводская цепочка требует проверенных BOOT/Recovery/vbmeta |
| I11 | Windows physical install / reboot | N/A | ?: Windows не запускается; недоступна в beginner installer | P0: сначала доказать штатный boot chain, затем установка |
| I12 | Обезличенная диагностика | P: исторические журналы v9; LAB: новые сборщики | LAB: WinPE/EFI/SYS diagnostics | P1: stage id, журнал до/после, hardware run ID |

</details>

## Откуда брать доказательства и исходники

| Область | Прямой путь к исходникам |
|---|---|
| Boot/ACPI/UEFI | [bootloader](bootloader), [ACPI publisher](components/acpi-standard-publisher), [GIC/timer](experiments/20261227-handoff-review/firmware/gic-timer) |
| UFS | [R8 (предшественник R9)](experiments/20261227-native-ufs-r8), [Linux UFS](https://github.com/omnipha/linux-samsung-s10-exynos9820/tree/cf43bd497a4775d2adc996d1a97f0af552e5874c/drivers/ufs) |
| Устройства и ядро | [v9 kernel](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/linux/native-kde-source/post-login-v9/kernel), [upstream pinned kernel](https://github.com/omnipha/linux-samsung-s10-exynos9820/tree/cf43bd497a4775d2adc996d1a97f0af552e5874c) |
| Экран, ввод | [Linux panel](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/linux/native-kde-source/post-login-v7/panel), [KWin](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/linux/native-kde-source/post-login-v7/kwin), [touch parser](components/touch-parser), [SDDM](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/linux/native-kde-source/post-login-v7/sddm) |
| Медиа | [MFC](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/linux/media/mfc-v9-closure-review-20261227), [Panfrost](https://github.com/omnipha/linux-samsung-s10-exynos9820/tree/cf43bd497a4775d2adc996d1a97f0af552e5874c/drivers/gpu/drm/panfrost) |
| USB/power | [DWC3](https://github.com/omnipha/linux-samsung-s10-exynos9820/tree/cf43bd497a4775d2adc996d1a97f0af552e5874c/drivers/usb/dwc3), [Type-C](https://github.com/omnipha/linux-samsung-s10-exynos9820/tree/cf43bd497a4775d2adc996d1a97f0af552e5874c/drivers/usb/typec), [Battery fixture](components/battery-decoder) |
| Audio, Wi-Fi, сенсоры | [audio](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/linux/native-kde-source/post-login-v9/audio), [wifi](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/linux/native-kde-source/post-login-v9/wifi), [sensor](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/linux/native-kde-source/post-login-v9/sensor) |
| Отчёты и происхождение | [Linux v9](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/linux/STATUS.md), [Windows/UEFI](STATUS.md), [источники](UPSTREAM.md), [сборка](build/README.md), [лицензии](LICENSES.md) |

Последние Claude и host installer лабораторные работы ещё не опубликованы: здесь указаны этапы и фактические результаты проверок вне телефона, не архивы и не права на сторонние файлы. Не переносить статус внешних портов на POCKETNEX; исходники и лицензии сохранять.

## Как внести вклад

Для каждого ID укажите: версия/точный commit и SHA, модель и конфигурация платы, ОС, исходник/путь модуля, уровень испытания (компиляция / фикстура / виртуальная среда / реальное устройство), воспроизведение, ожидаемое/фактическое и обезличенный лог. Для драйвера отдельный тест IRQ, clocks/regulators, DMA/ошибка/откат; затем интеграция. Не объявляйте работающей функцию по одному DT-узлу или компиляции. [Открытые задачи](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/issues) · [Как прислать отчёт](REPORTING.md) · [Как отправить PR](CONTRIBUTING.md).

<details>
<summary><b>Воспроизводимая сборка, точные команды, отправка исправления (развернуть)</b></summary>

## 3. Точные исходники и сборочный маршрут

Репозиторий хранит документацию, исходные дополнения, испытательные компоненты и манифесты. Полные деревья upstream получаются по закреплённым ревизиям ниже; само наличие исходного фрагмента в проекте не определяет полный состав точного загруженного v9.

| Участок | Закреплённая исходная ревизия / правило |
|---|---|
| Ядро | [omnipha cf43bd497a4775d2adc996d1a97f0af552e5874c](https://github.com/omnipha/linux-samsung-s10-exynos9820/tree/cf43bd497a4775d2adc996d1a97f0af552e5874c); это историческая база, не готовый v9-установщик. |
| U-Boot | [chiffathefox dec4927b4ad5b789b0854050096fc80250627de7](https://github.com/chiffathefox/u-boot/tree/dec4927b4ad5b789b0854050096fc80250627de7); [связанный порт butztill](https://github.com/butztill/s10-linux/tree/d8135b2465b3a9f1c0e7f1f6be71451ad185b303); внешние результаты отмечаются отдельно. |
| Android BOOT | [AOSP mkbootimg 7f8539f198317801620466035e04268541296758](https://android.googlesource.com/platform/system/tools/mkbootimg/+/7f8539f198317801620466035e04268541296758/); стандартный формат образа и обычный допустимый загрузочный путь. |
| Rootfs и пакеты | [Arch Linux ARM: подписи](https://archlinuxarm.org/about/package-signing); [исторический lock-файл](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/linux/linux-autobuilder/arch-packages.lock.json) — 594 архива закреплённых версий, ожидаемая установочная транзакция 618 пакетов. |
| EFI-выбор Linux | [Boot Loader Specification](https://uapi-group.org/specifications/specs/boot_loader_specification/); точное сочетание ядро/DTB/initramfs/модули той же версии, корневой раздел со своим идентификатором, не копия чужого. |
| Windows ARM64 | [WDK Microsoft](https://learn.microsoft.com/windows-hardware/drivers/download-the-wdk); исторически в отчётах WDK 10.0.26100.4204. Хостовая сборка и проверка ARM64/INF не означают загрузку на телефоне. |
| Публичные доказательства | [Офлайн-проверки чистой исторической сборки ядра и U-Boot](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/linux/builder/reviews/clean-baseline-20261226); [v9 source-only](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/linux/native-kde-source/post-login-v9/README.md). **Отдельные успешные этапы, не подтверждение чистой установки конечного v9.** |

Историческое ядро собиралось с LLVM/Clang/LLD 21.1.8, pahole 1.32 и AArch64 sysroot; U-Boot — AArch64 GCC 13.3 на Ubuntu 24.04. Не смешивайте ABI модулей разных релизов. Воспроизведение общего исторического ядра отдельно от rootfs не воссоздаёт весь аппаратно проверенный v9.

## 4. Первый воспроизводимый тест на ПК

Ubuntu 24.04 x86-64; на Windows подойдёт [Ubuntu 24.04 WSL2](https://learn.microsoft.com/windows/wsl/install) (`wsl --install -d Ubuntu-24.04` из PowerShell). В терминале Ubuntu:

```bash
sudo apt update && sudo apt install git curl python3 clang-19 gnupg gpgv util-linux e2fsprogs
mkdir -p ~/s10-check && cd ~/s10-check
curl -fL https://raw.githubusercontent.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/3150d491c53babf2c3541372d21eadb278015f91/build/s10-bootstrap.py -o s10-bootstrap.py &&
printf '%s  %s\n' fd96c3fec600c3ae1f84ed1fff13e9046ea917f9886bf7e36c09c11cd5a64d84 s10-bootstrap.py | sha256sum -c - &&
python3 s10-bootstrap.py &&
cd s10-build-workspace/linux/linux-autobuilder &&
python3 builder.py plan &&
python3 test-builder.py &&
python3 test-adapters.py
```

Первая проверка скачивает точный файл, проверяет SHA256 и выгружает закреплённые версии main `b2a2840799ff2d6c3de6551b804b4174b57da334` и linux `fb46bfb17a0563be0e4e51394cfd191371feb625`. Скрипт проверяет touch, battery decoder, splash/visual, UFS fixture и сборочный план. [Подтверждённый результат bootstrap](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/main/build/verified-checkpoint.md). Clang 19 используется для этих хостовых тестов, а не как замена основного исторического toolchain. Не запускайте Python от root. `PASS` сообщает о хостовых проверках; `STOP` означает, что надо выяснить первую ошибку.

Отдельно — большой исторический pipeline **локальных обычных файлов, без реального телефона**:

1. Сверить закреплённые ревизии, подписанный архив Arch, пакеты, хеши и лицензии. Исторический кеш может быть недоступен; нельзя заменять его случайными актуальными пакетами. Не импортировать личные конфигурации.
2. В изолированной среде подготовить точный toolchain, разрешённый Kconfig, Image, точный DTB и модули. Сверить `kernelrelease`, `vermagic`, BTF и CRC импортов там, где применимо; имена/версии — строго одного комплекта.
3. Сформировать Arch rootfs в выделенной ARM64-среде обычными подписанными пакетами, сохранив метаданные; полный воспроизводимый чистый итоговый v9-проход пока не подтверждён. Не извлекать rootfs в `/` компьютера.
4. Создать соответствующий initramfs, обычный файловый ext4-образ с новым собственным UUID, проверить e2fsck, состав пакетов/модулей и контрольные суммы. Staging EFI/BLS — отдельный каталог, не реальный ESP.
5. Сохранить отчёт с source SHA, config, компиляторами, модулями, размерами, SHA256, тестами и ограничениями. [Полный точный рецепт и параметры](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/linux/linux-autobuilder/BUILD-RECIPE.md) · [реализация builder.py](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/linux/linux-autobuilder/builder.py) · [adapters.py](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/linux/linux-autobuilder/adapters.py). Файлы текущих испытаний и исторические контрольные суммы сохраняются отдельно. Нет универсальной установки с нуля, не публикуются закрытые OEM-прошивки, личные данные, ISO Windows и частные образы.

### Локальная подготовка v9 (без телефонной записи)

[Помощник и тесты](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/9372c752cdb4c5009fc180995fc44bfcf3e98155/beginner-v9) · [скачать исходный ZIP](https://raw.githubusercontent.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/9372c752cdb4c5009fc180995fc44bfcf3e98155/beginner-v9/POCKETNEX-v9-host-prepare.zip) (40 075 Б, SHA256 `330f796c675f5532a620444f20b78af95c7db496e7d0cc722056c8e5309e8b97`). Windows Python 3 / `START-WINDOWS.cmd`, Linux Python 3 / `sh start-linux.sh`; 53/53 тестов в обеих средах; реальное скачивание и проверка Recovery на ПК прошли. Явные команды после сверки хеша архива:

```text
python3 beginner-v9.py status
python3 beginner-v9.py preflight
python3 beginner-v9.py fetch-source
```

В Windows вместо `python3` используйте `py -3`. `preflight` читает модель одного штатно авторизованного ADB-устройства, не подтверждает возможность прошивки; `fetch-source` предназначен для получения закреплённой ревизии `1a7e7d6f9cf6de690e490c2339e30ded83529931`, не выполняет сборку, полный сетевой запуск ещё не проверен. `verify`/ `stage` сверяют четыре локальных компонента (Image, DTB, initramfs, модули) с отдельно доверенным каталогом и его SHA256; такого каталога и OEM-компонентов в публичном пакете нет. При несовпадении остановка. Staging создаёт только новый обычный каталог ПК и отчёт, ничего не пишет на телефон. Полный рецепт чистой установки ещё не готов.

Пункт 7 — имитация из 11 этапов с необязательным звуком и локальным JSON-отчётом, с проверкой макета геометрии для фиксированных 50 ГБ Linux + 50 ГБ резерва Windows. Она не подтверждает пригодность реального телефона и не записывает его. Запуск: `START-WINDOWS.cmd guided --interactive --audible --mock-geometry --report` или `sh start-linux.sh guided --interactive --audible --mock-geometry --report`. [Предыдущий ZIP исходников v1](https://raw.githubusercontent.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/b0f12d7a9702212aa592d64f9a034d00ef140a3e/beginner-v9/POCKETNEX-v9-host-prepare.zip) остаётся доступен для воспроизводимости.

Пункт 8 (CLI: `START-WINDOWS.cmd recovery fetch` / `sh start-linux.sh recovery fetch`) получает закреплённый архив издателя OneROM, проверяет и сохраняет только проверенный сжатый исторический файл Recovery в новую личную папку ПК. Пункт 9 сверяет локальный оригинальный архив. Реальное скачивание проверено на ПК (SHA256 архива 39 305 728 Б и Recovery 39 299 187 Б; [точные сведения и закреплённый источник](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/9372c752cdb4c5009fc180995fc44bfcf3e98155/beginner-v9/RECOVERY-IDENTITY.md)). Нет подтверждения байтов установленной Recovery, записи телефона или подготовки vbmeta.

## 5. Внести исправление

1. Выберите строку матрицы, найдите [открытую задачу](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/issues) либо заведите [предложение](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/issues/new?template=feature.yml) с критериями теста. Ветка `linux` содержит Linux/KDE, `main` — Windows/UEFI и общие материалы. Работайте в своей копии, не в чужом текущем сборочном каталоге. Например:

```bash
git clone --branch linux https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64.git pocketnex-linux
cd pocketnex-linux
git switch -c review/display-docs
git rev-parse HEAD
```

Для Windows/UEFI выберите `main` вместо `linux`. Конкретный базовый коммит зафиксируйте в отчёте; для воспроизводимого теста отделите новый коммит от рабочего v9 и кандидатов.

2. Сведите изменение к конкретному участку, сохраните происхождение, SPDX и notices; не копируйте закрытые драйверы/прошивки и не меняйте проверки/ключи доверия. Проведите минимальные воспроизводимые тесты, сохраните исходники и вывод компиляции. Не активируйте непроверенные поставщики ресурсов на рабочем устройстве; аппаратные действия требуют отдельного точного комплекта и явного согласования владельца.
3. Для PR приложите базовый commit SHA, модель, изменение, результат исходников/сборки/ПК, аппаратный протокол (если проводился), несовместимости, проверки отказов и как вернуться к известному рабочему состоянию. Если телефон не испытан, прямо напишите «не проверено на телефоне». [Открыть PR](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/compare) · [Шаблон PR](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/main/.github/PULL_REQUEST_TEMPLATE.md) · [Кодекс поведения](CODE_OF_CONDUCT.md).

## 6. Передайте результат напрямую

- [Все задачи GitHub Issues](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/issues) · прямая связь (по желанию): Telegram [@g2gb2b](https://t.me/g2gb2b).
- [Ошибка Linux](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/issues/new?template=linux-bug.yml) · [ошибка Windows/WinPE](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/issues/new?template=windows-bug.yml) · [предложение](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/issues/new?template=feature.yml) · [доступность](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/issues/new?template=accessibility.md).
- [Отчётность и пример](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/main/REPORTING.md) · [обсуждения](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/discussions) · [проект на 4PDA](https://4pda.to/forum/index.php?showtopic=1132543).
- [Политика сообщения об уязвимости](SECURITY.md) — не публикуйте детали уязвимостей в открытом доступе.

Указывайте точную модель (не серийный номер), сборку/версию или коммит, среду, номер/название этапа, точный код или текст ошибки, ожидаемое/фактическое поведение, способ повторения, число попыток, что реально проверили и что нет. Прикладывайте минимально необходимый обезличенный отрывок журнала или скриншот. Не публикуйте личные данные, приватные пути, ключи, полные журналы или образы. В Telegram используйте тот же формат. Не выдавайте диагностический P/W выбор за старт ядра Windows.

[Новичку: практическая подготовка и тест v9](BEGINNER-GUIDE.md) · [Архив истории (не установщик)](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/main/docs/wiki/Version-History.md)


</details>

Автор: [pomsfgend / g2gb2b](https://github.com/pomsfgend).
