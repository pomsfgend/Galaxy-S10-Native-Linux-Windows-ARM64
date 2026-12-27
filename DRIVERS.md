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

**RU:** На SM-G973F Linux v9 запускает KDE. Semco BCM4375 обнаруживает сети и подключается; Murata ещё не проверена. DECON/Panfrost активны, пользователь отметил отсутствие ряби, ускорение и подтвердил регулировку яркости OLED. Базовые касания и ручная ориентация работают; обнаружение Bluetooth подтверждено, фактическое сопряжение ещё нет. При масштабе 225% остаются ошибки интерфейса. Автоповорот отсутствует, звук тихий, глобальная эмуляция сенсорного ввода не прошла; логотип отображается между техническими строками. Максимальная частота GPU и разгон не подтверждены. Windows занимает проверенный раздел ~50 ГБ, но запуск ядра и рабочего стола не подтверждён.

**EN:** Linux v9 boots KDE on the SM-G973F. BCM4375 Semco finds networks and connects; Murata remains untested. DECON/Panfrost are active, the user observed no ripple, better responsiveness and confirmed OLED brightness adjustment. Basic touch and manual orientation work; Bluetooth discovery is confirmed, actual pairing remains unconfirmed. UI defects remain at 225% scaling. Auto-rotation is absent, audio is quiet, global touch emulation failed, and the logo appears between technical lines. GPU maximum frequency and overclocking are not confirmed. Windows occupies the verified ~50 GB partition but kernel and desktop boot are unconfirmed.

**Офлайн / Offline:** последний UFS-кандидат / latest UFS candidate — 254/254 inherited host tests PASS; [PnP review](experiments/20261227-native-ufs-r8-pnp-review/README.md) actual WDK ARM64 compile-only RC0, separate 13-object COFF archive, no new runtime checks or installable SYS/owner / 254/254 унаследованных хостовых проверок; PnP — компиляция WDK ARM64 RC0, отдельная библиотека 13 COFF-объектов, новых runtime-тестов, устанавливаемого SYS и подтверждённого нативного владельца нет. [StorPort lifetime review](experiments/20261227-native-ufs-r8-resource-lifetime-review/README.md): actual WDK ARM64 compile+link RC0, analysis DLL only / реальные компиляция и линковка WDK ARM64 RC0, только DLL анализа, не SYS. [FSYS1 consumer review](experiments/20261227-fsys1-clock-consumer-review/README.md): actual WDK ARM64 compile+link and separate host fixture PASS, no FSYS1 provider or power service / компиляция+линковка WDK ARM64 и отдельный хостовый fixture PASS, поставщик FSYS1 и служба питания отсутствуют. [FSYS1 shared provider core](experiments/20261227-fsys1-shared-provider-review/README.md): actual WDK compile+link + integrated simulated two-lease fixture PASS / реальные компиляция+линковка WDK и интеграционный тест двух запросов с имитацией PASS; hardware backend unverified / аппаратный backend не подтверждён. [FSYS1 gate observation](experiments/20261227-fsys1-gate-observation-review/README.md): actual WDK compile+link + independent read simulation PASS / компиляция+линковка WDK и отдельный тест имитации чтения PASS; no writes or hardware owner / без записи и подтверждённого владельца. Публичный bootstrap проверен на 5 группах хостов и обеих ветках / public bootstrap tested across 5 host groups and both branches. Это не результат запуска Windows и не допуск к записи / this is not Windows boot evidence or deployment admission.
