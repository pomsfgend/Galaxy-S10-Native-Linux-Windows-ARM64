# Current milestones — 27 Dec 2026 — R3

[Русский](PROJECT-PROGRESS.md)

🟢 Observed on the device; 🟡 partial; 🔵 offline evidence; 🔴 hardware result unconfirmed; ⚪ excluded.

| Component | State | Next check |
|---|---|---|
| P/W/L | 🟢 Selector and P/W diagnostic checks return; L starts Linux v9 again in R3. | Test the next integrated kit. |
| Windows 11 Pro ARM64 23H2 | 🟡 ~50 GB image written and read back; EFI accepted Boot Manager in diagnostics. | Kernel handoff and a working desktop. |
| WinPE | 🟡 EFI file and memory preflight only; no WIM or kernel boot. | Validate the environment and boot on the board. |
| UFS / ACPI / GIC / timer | 🔵 Component sources and host tests exist; Windows UFS operation not proven. | Native OS storage ownership, correct ACPI and interrupts. |

| Component | Current phone evidence | Next test |
|---|---|---|
| Arch Linux ARM / KDE v9 | 🟢 Desktop boots via L again in R3. | Repeat integrated run after combining changes. |
| OLED | 🟢 DECON, brightness control, KDE auto-rotation; no ripple observed earlier. White area after SDDM/lock screen rotation. | Mode switching, background and logout fixes, boot logo without console lines. |
| GPU | 🟢 Panfrost, OpenGL ES 3.1; 🔵 PanVK installed in R3. | Vulkan, clock rate and performance measurements. |
| Semco Wi-Fi / Bluetooth | 🟢 5 GHz: earlier 240.8 Mb/s down, 169.61 up; R3 −65 dBm, link rates 650/130 Mb/s (not internet throughput). Bluetooth discovers devices. | Compare Murata; confirm Bluetooth pairing. |
| Video | 🟢 2K again in R3; 🟡 earlier slight 4K stutter; 🔴 HDR not implemented. | Confirm hardware decoding, implement HDR. |
| Touch / keyboard | 🟡 Basic touch and System Settings scrolling work (slight delay). Dolphin 26.12.0-1.1 selects on one tap, sometimes opens only on three; unwanted keyboard and double-tap opening remain unresolved. | Dolphin, browser and editor gestures; keyboard only when entering text. |
| Audio | 🟡 Audible and louder; 🔵 EasyEffects and equalizer installed in R3, effect unconfirmed. | Mixer, equalizer and speakers. |
| USB / HDMI | 🔴 Linux R3 USB host did not work; HDMI unproven. A separate healthy Android board showed dock and 1080p60 HDMI; target board TWRP reported Fast charging (not measured power). | Normal dock recognition on the target board. |

## Built, not yet validated on the handset

- [Mu #123](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/main/build/mu123-reproducibility-review-20261227/README.md): full RC0 build, 63 ARM64 PE components; no successful full-image device boot established. The next coherent timer candidate Mu R124 (63 PE) completed a full RC0 offline build; hardware boot remains unconfirmed.
- UFS R9: 49 offline tests reported by the development pass; a working Windows driver with controller ownership is unconfirmed. The [public preceding R8 source](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/main/experiments/20261227-native-ufs-r8) is not presented as R9.
- [Linux MFCv13](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/linux/media/mfc-v9-closure-review-20261227): linked module, 122/122 ABI CRCs and separate five-module closure review; hardware decoding has not yet been validated.

[Version chronology](docs/wiki/Version-History.en.md) · [Full prior ledger](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/3150d491c53babf2c3541372d21eadb278015f91/PROJECT-PROGRESS.md) · [Driver matrix](DRIVERS.en.md).
