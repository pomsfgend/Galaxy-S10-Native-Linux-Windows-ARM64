# Матрица драйверов

| Компонент | Реальный результат | Следующий барьер |
|---|---|---|
| UFS / StorPort | ARM64 SYS 51 712 Б, WDK API PASS, структурный каталог Inf2Cat PASS (без подписи); fail-closed | Подтверждённый холодный старт и ресурсный владелец после UEFI, полноценная верификация и подписанный пакет |
| HSI2C10/45 | ARM64 KMDF/SpbCx 16 896 Б, офлайн API PASS, жизненный цикл без реального обмена | Реальные power/clock/IRQ, точная ACPI/SPB привязка |
| Y771 touch | Офлайн pure parser и VHF-компонент | Штатный SPB транспорт, питание, FIFO, ориентация панели, активный HID |
| Battery | Нативный Battery Class/SPB, исправленная обработка байт/слов проверена офлайн | Реальный HSI2C45, ресурсные подключения, подпись, аппаратная телеметрия |
| Audio | ARM64 ACX оболочка 14 848 Б | ABOX/DSP/codec, настоящий звуковой маршрут |
| Mali-G76 | ARM64 WDDM reference 84 992 Б, базовая display-only архитектура | Реальный scanout, UMD/ICD, подписанный пакет и аппаратное ускорение |
| Wi-Fi BCM4375 | ARM64 WiFiCx reference 237 056 Б, API PASS | Точная разновидность модуля, PCIe/питание, корректная прошивка и подпись |
| Bluetooth BCM4375 | ARM64 BTHX reference 49 152 Б, API PASS | UART/питание, точный вариант HCD, подпись |
| USB3 / OTG / DP | Исследования и изолированные тесты | Реальный controller ownership, штатные Type-C роли/питание/phys, DP Alt Mode |
| CPU / ACPI | Одно ядро в UEFI, таблицы и SMP-кандидаты офлайн | Реальный запуск дополнительных ядер и контроллера прерываний |
| Sensors / GNSS | ARM64 SensorsCx и GNSS DDI компоненты офлайн | Реальный sensor-hub транспорт, события и измерения |
| Камеры / вспышка | Источники моделей и AVStream-компоненты изучены | ISP, питание, безопасная штатная вспышка, реальные кадры |
| Ранний logo | Аппаратно проверен | Отдельная анимация внутри UEFI ещё не внедрена |

Все упомянутые нативные лабораторные SYS — **неподписанные**, не распространяются в этой версии репозитория и не заявлены как готовые к установке.

---

## English — Driver matrix

| Component | Actual result | Next barrier |
|---|---|---|
| UFS / StorPort | ARM64 SYS 51,712 bytes; WDK API PASS, structural Inf2Cat catalog PASS (unsigned); fail-closed | Verified cold boot and resource ownership after UEFI, comprehensive verification and signed package |
| HSI2C10/45 | ARM64 KMDF/SpbCx 16,896 bytes, offline API PASS, lifecycle without actual communication | Actual power/clock/IRQ, precise ACPI/SPB binding |
| Y771 touch | Offline pure parser and VHF component | Standard SPB transport, power, FIFO, panel orientation, active HID |
| Battery | Native Battery Class/SPB, corrected byte/word processing verified offline | Actual HSI2C45, resource connections, signing and hardware telemetry |
| Audio | ARM64 ACX shell 14,848 bytes | ABOX/DSP/codec, actual audio path |
| Mali-G76 | ARM64 WDDM reference 84,992 bytes, basic display-only architecture | Real scanout, UMD/ICD, signed package and hardware acceleration |
| Wi-Fi BCM4375 | ARM64 WiFiCx reference 237,056 bytes, API PASS | Exact module variant, PCIe/power, correct firmware and signing |
| Bluetooth BCM4375 | ARM64 BTHX reference 49,152 bytes, API PASS | UART/power, exact HCD variant and signing |
| USB3 / OTG / DP | Research and isolated tests | Actual controller ownership, standard Type-C roles/power/PHYs, DP Alt Mode |
| CPU / ACPI | One core in UEFI, tables and SMP candidates offline | Actual startup of additional cores and interrupt controller |
| Sensors / GNSS | ARM64 SensorsCx and GNSS DDI components offline | Actual sensor-hub transport, events and measurements |
| Cameras / flash | Model sources and AVStream components reviewed | ISP, power, standard flash operation, real frames |
| Early logo | Hardware tested | Separate UEFI animation not yet integrated |

All referenced native laboratory SYS binaries are **unsigned**, not distributed in this repository version, and not claimed to be ready for installation.

## Актуальное уточнение / Current status clarification — 27.12.2026

**RU:** На SM-G973F Linux v9 загружается в KDE. Во втором общем испытании P/W/L подтверждены корректный автоповорот, Wi-Fi Semco (измерено 240,8 Мбит/с загрузка и 169,61 Мбит/с отдача; скорость соединения 260 Мбит/с), поиск Bluetooth и DECON/Panfrost с реальным OpenGL ES 3.1. Регулировка яркости OLED, отсутствие ряби, базовые касания, ручная ориентация и обычная зарядка подтверждены ранее. Смена физического разрешения, максимальная/разогнанная частота GPU, Vulkan, сравнение Murata и Bluetooth pairing пока не подтверждены. Звук, сенсорная прокрутка, UI при 225% и тихая загрузка/выключение требуют общего испытания новых исправлений.

**EN:** Linux v9 boots KDE on SM-G973F. The second integrated P/W/L test confirmed corrected auto-rotation, Semco Wi-Fi (240.8 Mb/s download, 169.61 Mb/s upload; link rate 260 Mb/s), Bluetooth discovery and DECON/Panfrost with actual OpenGL ES 3.1. OLED brightness adjustment, no ripple, basic touch, manual orientation and ordinary charging were confirmed earlier. Physical resolution switching, maximum/overclocked GPU rate, Vulkan, Murata comparison and Bluetooth pairing remain unconfirmed. Audio, touch scrolling, UI at 225% and quiet boot/shutdown require the next integrated test.

**Второй аппаратный прогон / Second physical P/W/L test:** меню и Linux работают, Windows EFI admission и предварительная оценка RAM WinPE подтверждены только как проверки загрузочной подготовки; фактический WIM/Windows kernel/desktop не запущены. ACPI/GIC и реальный владелец UFS остаются нерешёнными. / Menu and Linux work; Windows EFI admission and WinPE memory lower-bound checks establish preflight only. No actual WIM/Windows kernel/desktop boot. ACPI/GIC and native UFS ownership remain unresolved. [ADK26100 source review](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/main/experiments/20261227-adk26100-W-precheck-review).

**Новые офлайн-результаты / Latest offline milestones:** Mu №123 собран полностью (63 PE), тихий U-Boot слинкован; это не подтверждение нового запуска. MFCv13 слинкован как внешний ARM64 `.ko` (3 920 296 Б, точный vermagic v9, BTF, 122/122 CRC, SHA-256 `33e5cd05b3e8cf8328c12c3e83329f47d87a9083b57a2622ae2dec7ea8c252c8`); точная штатная прошивка HWC2 извлечена и проверена локально, выключенный DT-кандидат скомпилирован. Декодирование на нашей плате не проверено; прошивка и бинарник не распространяются. [Первичный источник MFCv13](https://github.com/omnipha/linux-samsung-s10-exynos9820/tree/f8041259983f16101087ac39fad4cf1fed0bd948). [DECON review patch2](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/06341a509ac35f09d9b5574f98f78329a464b4ec/graphics/decon-v9-modeset-review-20261227) слинкован с точной v9 ABI (111 CRC), 1080×2280 ещё не переключалось; два подписанных пакета PanVK подготовлены, Vulkan на телефоне не проверен. EQ15 пакеты подготовлены; Dolphin/Writer исходники ожидают полной сборки. / Mu #123 full image built (63 PE), quiet U-Boot linked; no new boot claim. MFCv13 linked as an external ARM64 `.ko` (3,920,296 bytes, exact v9 vermagic, BTF, 122/122 CRC, SHA-256 as above); exact stock HWC2 firmware extracted and verified locally, disabled DT candidate compiled. Decode on our board is untested; firmware and binary are not distributed. [Primary MFCv13 source](https://github.com/omnipha/linux-samsung-s10-exynos9820/tree/f8041259983f16101087ac39fad4cf1fed0bd948). DECON patch2 linked with exact v9 ABI (111 CRC), no physical 1080×2280 switch; two signed PanVK packages acquired, Vulkan not tested on the phone. EQ15 packages prepared; Dolphin/Writer source awaits full build.

**Отдельная исправная донорская плата / Separate healthy donor board:** штатный Android 13: 50/50 образцов регистрации состояния, два цикла отключения/повторного подключения дока, подтверждены DFP host + sink, USB-питание, мышь и восстановление HDMI 1080p60. Это не доказательство работы без CC, нативного Linux/Windows USB/HDMI или повреждённой основной платы. / Stock Android 13: 50/50 state observation samples, two dock unplug/replug cycles, DFP host + sink, USB power, mouse and recovered 1080p60 HDMI confirmed. This is not evidence of operation without CC, native Linux/Windows USB/HDMI, or the damaged main board. [USB2 extcon candidate and passive report / кандидат и пассивная диагностика](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/7441d2559e9b2e1ef8fd73bc814beaf059c71701/usb/normal-dock-role-review-20261227): офлайн 6 fixture-тестов, не активирован / 6 offline fixture tests, not activated.

**Офлайн / Offline:** последний UFS-кандидат / latest UFS candidate — 254/254 inherited host tests PASS; [PnP review](experiments/20261227-native-ufs-r8-pnp-review/README.md) actual WDK ARM64 compile-only RC0, separate 13-object COFF archive, no new runtime checks or installable SYS/owner / 254/254 унаследованных хостовых проверок; PnP — компиляция WDK ARM64 RC0, отдельная библиотека 13 COFF-объектов, новых runtime-тестов, устанавливаемого SYS и подтверждённого нативного владельца нет. [StorPort lifetime review](experiments/20261227-native-ufs-r8-resource-lifetime-review/README.md): actual WDK ARM64 compile+link RC0, analysis DLL only / реальные компиляция и линковка WDK ARM64 RC0, только DLL анализа, не SYS. [FSYS1 consumer review](experiments/20261227-fsys1-clock-consumer-review/README.md): actual WDK ARM64 compile+link and separate host fixture PASS, no FSYS1 provider or power service / компиляция+линковка WDK ARM64 и отдельный хостовый fixture PASS, поставщик FSYS1 и служба питания отсутствуют. [FSYS1 shared provider core](experiments/20261227-fsys1-shared-provider-review/README.md): actual WDK compile+link + integrated simulated two-lease fixture PASS / реальные компиляция+линковка WDK и интеграционный тест двух запросов с имитацией PASS; hardware backend unverified / аппаратный backend не подтверждён. [FSYS1 gate observation](experiments/20261227-fsys1-gate-observation-review/README.md): actual WDK compile+link + independent read simulation PASS / компиляция+линковка WDK и отдельный тест имитации чтения PASS; no writes or hardware owner / без записи и подтверждённого владельца. Публичный bootstrap проверен на 5 группах хостов и обеих ветках / public bootstrap tested across 5 host groups and both branches. Это не результат запуска Windows и не допуск к записи / this is not Windows boot evidence or deployment admission.
