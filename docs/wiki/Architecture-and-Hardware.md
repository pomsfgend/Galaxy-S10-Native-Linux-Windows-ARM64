# Архитектура и аппаратная платформа

[Home](Home.md) · [Drivers](Driver-Matrix-and-Help-Wanted.md)

## Целевая модель

| Параметр | Значение |
|---|---|
| Model | Samsung Galaxy S10 SM-G973F, beyond1lte |
| Board | EUR OPEN 26 |
| SoC | Exynos 9820, ARM64, 8 CPU cores |
| Memory/storage | 8 GB RAM; UFS 128 GB, 4 KiB logical sectors observed |
| Graphics | Mali-G76; Panfrost; S6E3HA9 display; native DECON and Panfrost active in Linux v9; OLED brightness adjustment confirmed; mode switching pending |
| Wi-Fi/BT | BCM4375; Semco Wi-Fi scans and connects; Murata untested; Bluetooth discovery observed, pairing unconfirmed |
| Audio | Exynos ABOX, Cirrus codec and CS35L40 family amplifiers |
| Power | ACPM, Samsung PMIC, MAX77705 Type-C/charging |
| Sensors | SSP/IIO candidates, automatic rotation pending |

Do not infer compatibility with S10e, S10+, Snapdragon or a different board. The experimental unit has known USB-C hardware limitations. The cellular modem is outside project scope.

## Boot layers

1. Platform firmware and supported bootloader initialize CPU/memory, display and storage.
2. Linux path: EFI entries, exact kernel Image, DTB and initramfs; systemd, Arch ARM and KDE userspace. This path reached desktop previously.
3. Windows path: standard UEFI/ACPI, Microsoft boot manager, native kernel and drivers. Early EFI reading of UFS does not prove Windows storage ownership.
4. A common selection menu, independent verified OS partitions, durable logs and conventional handoff are future prerequisites for dual boot.

## What counts as evidence

🟩 Real device result, 🟦 offline checked, 🟨 work in progress, 🟥 unresolved. The native DECON path must be tested separately from Panfrost rendering. Fixed 60 Hz native panel modes 1440×3040 and 1080×2280 have source evidence, not a Linux mode-switch PASS. Historical measured GPU range is 156–433 MHz; maximum GPU frequency and overclocking remain unverified. The 702 MHz Android reference is not a Linux stability result.

[Main architecture and sources](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/main/README.md) · [Linux README](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/linux/README.md) · [Current ledger](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/main/PROJECT-PROGRESS.md)


---

## Русский — аппаратная платформа

| Параметр | Значение |
|---|---|
| Модель | Samsung Galaxy S10 SM-G973F, beyond1lte |
| Плата | EUR OPEN 26 |
| SoC | Exynos 9820, ARM64, 8 ядер CPU |
| Память и накопитель | 8 ГБ ОЗУ; UFS 128 ГБ, наблюдались логические секторы по 4 КиБ |
| Графика | Mali-G76; Panfrost; дисплей S6E3HA9; native DECON и Panfrost активны в Linux v9, регулировка яркости OLED подтверждена; переключение режима ожидается |
| Wi-Fi/BT | BCM4375; Semco видит сети и подключается, Murata ещё не проверена; Bluetooth видит устройства, сопряжение не подтверждено |
| Звук | Exynos ABOX, кодек Cirrus и усилители семейства CS35L40 |
| Питание | ACPM, Samsung PMIC, MAX77705 Type-C/зарядка |
| Датчики | Кандидаты SSP/IIO, автоповорот ожидает проверки |

Не следует предполагать совместимость с S10e, S10+, Snapdragon или другой платой. У экспериментального экземпляра есть известные аппаратные ограничения USB-C. Сотовый модем находится вне рамок проекта. Текущее состояние этапов — в канонической матрице.

### Уровни загрузки

1. Прошивка платформы и поддерживаемый загрузчик инициализируют CPU, память, дисплей и накопитель.
2. Linux: EFI-записи, точные Image, DTB и initramfs ядра; systemd, Arch ARM и KDE. Этот маршрут ранее достиг рабочего стола.
3. Windows: стандартные UEFI/ACPI, Microsoft Boot Manager, нативное ядро и драйверы. Чтение UFS на раннем этапе EFI не доказывает управление накопителем из Windows.
4. Общее меню выбора, независимые проверенные разделы ОС, долговременные журналы и штатная передача управления — будущие условия dual boot.

### Статусы доказательств

🟩 Результат на устройстве, 🟦 офлайн-проверка, 🟨 в работе, 🟥 нерешённый вопрос. Нативный DECON проверяется отдельно от рендеринга Panfrost. Нативные режимы панели 1440×3040 и 1080×2280 при 60 Гц подтверждаются исходниками, но переключение режима Linux ещё не подтверждено. Исторически измеренный диапазон GPU — 156–433 МГц; максимум и разгон не проверены. Ориентир Android 702 МГц не доказывает стабильность Linux.

