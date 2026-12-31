# POCKETNEX — what works and what is in development

[Русский](USER-STATUS.md) · [Home](README.en.md) · [Development log](PROJECT-PROGRESS.en.md)

**Updated 31 Dec 2026. Samsung Galaxy S10 SM-G973F only (Exynos 9820, beyond1lte, 8/128 GB).**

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
- **Next HW2P2:** experimental BC1.2 detection (5 V, up to 1.5 A on appropriate ports), sensor orientation changes and a 1440×3040/1080×2280 60 Hz switching patch; two components compiled and simulated switch/rollback passed. The source package is prepared; full build and physical validation remain pending.
- **New audio candidate:** 31 Dec 01:15 MSK: ALSA UCM/PipeWire candidate: bottom-only mono (FR, TDM slot 1), FL/FR stereo, microphones and headset. Nine control names checked against HW2Plus source, four UCM files parsed by alsa-lib, PipeWire 1.0.5 created four filter nodes. No session bus in isolated host; actual levels and routing untested. Not tested on the phone.
- **New graphical installer:** A16 passed full virtual installation and rollback for both v9/HW2Plus tracks on PC. Windows TEST and INSTALL launched; Linux package built but A16 native launch is still unconfirmed. Physical installation currently requires prior BOOT/Recovery preparation. No phone tests or public release yet.

</details>

**A complete public one-click installer for an unprepared phone is not available yet.** The next agreed test package and instructions will be linked here. All new candidates above have been evaluated only off-device. The next step is a combined physical test after integration and validation.

[Detailed progress](PROJECT-PROGRESS.en.md) · [Developer guide](DEVELOPER-GUIDE.en.md) · [Report an issue](REPORTING.en.md)
