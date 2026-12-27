# Подготовка устройства, установка и тестирование / Device preparation, installation and testing

> **Текущее состояние / Current state:** Linux v9/KDE boots; OLED brightness adjustment and Semco Wi-Fi confirmed, Windows image written/read back but no Windows kernel/desktop or combined boot. / Linux v9/KDE загружается; яркость и Wi-Fi Semco подтверждены, Windows записана и считана обратно, но запуск ядра/рабочего стола и общее меню не подтверждены.

**Target: SM-G973F / beyond1lte only.** A public reproducible combined installer for Linux and Windows is not ready yet. Do not copy another model's partition layout. Стоковый Android, обычная разблокировка загрузчика и подходящее TWRP — отдельные этапы, не доказательство работы ОС.

## 1. Stock phone / Стоковый телефон

- Confirm model, software revision and bootloader in Android and Download Mode; back up owned data.
- Follow the model-specific ordinary OEM unlock procedure in [4PDA guide #7100](https://4pda.to/forum/index.php?showtopic=963457&view=findpost&p=139612353). OEM unlock resets data and may trip Knox. Odin is for flashing, not PIN/FRP removal.
- [ExtremeROM G973 OdinPack reference #5994](https://4pda.to/forum/index.php?showtopic=963457&view=findpost&p=133465198), [Crecker Extreme TWRP v2 download directory](https://disk.yandex.ru/d/JQtcGzZu8231SA), [Odin](https://4pda.to/forum/index.php?showtopic=648344), [Samsung USB drivers](https://developer.samsung.com/android-usb-driver), [Android Platform-Tools](https://developer.android.com/tools/releases/platform-tools). The v2 folder has `ExtremeROM_Nexus_G973_TWRP_OdinPack_v2.tar`; byte identity with the installed reference Recovery has not been proven. Check exact version and source guide.
- [Full stock preparation steps, polling and report template on 4PDA](https://4pda.to/forum/index.php?showtopic=1132543#entry146690581). Do not use another model or the old Android ROM/repartition instructions for this project.

## 2. Build / Сборка

Follow [PC setup and bootstrap](../../build/README.md), then the [Linux builder recipe](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/linux/linux-autobuilder/BUILD-RECIPE.md) or [Windows development](../../windows/README.md). Verify source hashes and expected artifacts. This stage never writes the phone.

## 3. Flash / Установка

**PENDING:** the complete release-specific installation procedure must name the exact tested source and image hashes, model, eligible boot route, partition layout, required tools, recovery method and actual test result. Linux rootfs and Windows storage image are different artifacts; a successful image write does not prove a boot. Do not apply a generic flash recipe before these details are released. Подробные команды записи будут опубликованы после аппаратной проверки согласованного комплекта.

## 4. Tests / Тестирование

- Linux: KDE login, Wi-Fi association/data, Bluetooth, touch/keyboard/gestures, display and rotation, speakers, charging, sensors, reboot. GPU load only once the version's thermal support is verified.
- Windows: selection menu, boot manager, kernel/desktop, drivers/device manager, storage visibility, return to Linux.
- Logs: Linux project report `~/.s10-diagnostics/reports/`; `journalctl -b -p warning --no-pager` for current warnings. TWRP recovery log, if present: `adb pull /tmp/recovery.log ./recovery.log`. Windows Event Viewer system events if Windows starts. UEFI logs only from a successfully created project report; note any missing logs. Remove credentials, serial/IMEI/MAC, identifiers and private data first.
- Submit [Issues](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/issues) or [4PDA](https://4pda.to/forum/index.php?showtopic=1132543) with model, revision, exact commit, step, expected/observed, PASS/FAIL/NOT TESTED and sanitized logs. [Recovery and rollback](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/wiki/Recovery-and-Rollback).
