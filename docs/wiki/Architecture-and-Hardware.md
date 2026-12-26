# Архитектура и аппаратная платформа

[Home](Home.md) · [Drivers](Driver-Matrix-and-Help-Wanted.md)

## Целевая модель

| Параметр | Значение |
|---|---|
| Model | Samsung Galaxy S10 SM-G973F, beyond1lte |
| Board | EUR OPEN 26 |
| SoC | Exynos 9820, ARM64, 8 CPU cores |
| Memory/storage | 8 GB RAM; UFS 128 GB, 4 KiB logical sectors observed |
| Graphics | Mali-G76; Panfrost; S6E3HA9 display; native DECON pending |
| Wi-Fi/BT | BCM4375; Wi-Fi not working, Bluetooth discovery observed |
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

🟩 Real device result, 🟦 offline checked, 🟨 work in progress, 🟥 unresolved. The native DECON path must be tested separately from Panfrost rendering. Fixed 60 Hz native panel modes 1440×3040 and 1080×2280 have source evidence, not a Linux mode-switch PASS. Current measured GPU range is 156–433 MHz; 702 MHz Android reference is not a Linux stability result.

[Main architecture and sources](https://github.com/pomsfgend/samsung-s10/blob/main/README.md) · [Linux README](https://github.com/pomsfgend/samsung-s10/blob/linux/README.md) · [Current ledger](https://github.com/pomsfgend/samsung-s10/blob/main/PROJECT-PROGRESS.md)
