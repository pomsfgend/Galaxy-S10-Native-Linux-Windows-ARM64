# POCKETNEX — what works and what is in development

[Русский](USER-STATUS.md) · [Home](README.en.md) · [Development log](PROJECT-PROGRESS.en.md)

**Updated 30 Dec 2026. Samsung Galaxy S10 SM-G973F only (Exynos 9820, beyond1lte, 8/128 GB).**

## Observed on the prepared test board

| Feature | Status |
|---|---|
| Native Linux / KDE desktop | ✅ v9 booted on the specific phone. |
| Display, brightness, touch, rotation | ✅ Basic operation observed. |
| Wi-Fi and internet connection | ✅ Semco configuration; alternatives still to be compared. |
| Bluetooth | 🟡 Device discovery; pairing and transfer unverified. |
| GPU acceleration | ✅ Panfrost/OpenGL ES 3.1; Vulkan and clocks unverified. |
| Video | ✅ 2K; 🟡 earlier 4K with minor stutter. |
| Audio | 🟡 Audible output; volume, stereo, distortion and microphone require tests. |
| On-screen keyboard and gestures | 🟡 Partial operation. |
| Charging | 🟡 Basic charging; fast charging, PD and OTG unverified. |
| Cameras, GPS, external displays, HDR | 🔴 Working result on our board not established. |
| Windows 11 / WinPE | 🔴 Kernel not booted in our configuration. Not a working OS option. |
| Modem and front camera | ⚪ Excluded from current hardware testing. |

## What's coming next

- Improvements to charging, display, audio, sensors and cameras.
- A new installation wizard: one file, two build choices, automated preparation and guidance.
- Windows does not boot yet; development continues.

<details>
<summary>Technical details for developers</summary>

- **Linux HW2Plus:** 58 ARM64 modules compiled, 3089 CRC checks, four DTBs and a separate initramfs. [CI run](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/actions/runs/52429370946).
- **Next HW2P2:** experimental BC1.2 detection (5 V, up to 1.5 A on appropriate ports), sensor orientation changes and a 1440×3040/1080×2280 60 Hz switching patch; two components compiled and simulated switch/rollback passed. Full build and physical validation remain pending.
- **New graphical installer:** A15 built for Windows/Linux PCs, 22 integrity checks, 37 engine regressions and 14 admission checks. Full 12 GiB v9 TEST write/readback/rollback passed. Clean Arch ARM: 743 packages, 23 scripts, ext4 PASS. Current physical writer targets preconfigured v9; clean install and experimental track remain incomplete.

</details>

**A complete public one-click installer for an unprepared phone is not available yet.** The next agreed test package and instructions will be linked here. All new candidates above have been evaluated only off-device. The next step is a combined physical test after integration and validation.

[Detailed progress](PROJECT-PROGRESS.en.md) · [Developer guide](DEVELOPER-GUIDE.en.md) · [Report an issue](REPORTING.en.md)
