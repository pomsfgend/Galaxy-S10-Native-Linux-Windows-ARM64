# Linux v9 — 27 Dec 2026 — R3

[Русский](STATUS.md)

| Component | Current phone evidence | Next test |
|---|---|---|
| Arch Linux ARM / KDE v9 | 🟢 Desktop boots via L again in R3. 🔵 v9-R3 candidate kernel and initramfs built offline (24/24 AA64 modules, 1400/1400 imported CRCs); independent [CI candidate](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/actions/runs/52122651426) passed, full local source-tree equivalence not proven. The additional camera regulator module was built for exact R3 ABI (34/34 CRCs, 33/33 imports); 7/7 base camera modules are already built for R3, provider not activated. Not installed. | Repeat integrated run after combining changes. |
| OLED | 🟢 DECON, brightness control, KDE auto-rotation; no ripple observed earlier. White area after SDDM/lock screen rotation. | Mode switching, background and logout fixes, boot logo without console lines. |
| GPU | 🟢 Panfrost, OpenGL ES 3.1; 🔵 PanVK installed in R3. | Vulkan, clock rate and performance measurements. |
| Semco Wi-Fi / Bluetooth | 🟢 5 GHz: earlier 240.8 Mb/s down, 169.61 up; R3 −65 dBm, link rates 650/130 Mb/s (not internet throughput). Bluetooth discovers devices. | Compare Murata; confirm Bluetooth pairing. |
| Video | 🟢 2K again in R3; 🟡 earlier slight 4K stutter; 🔴 HDR not implemented. 🔵 MFCv13 rebuilt for exact R3 ABI (122/122 CRCs, 121/121 imports, 5/5 dependency modules); not activated. | Confirm hardware decoding, implement HDR. |
| Touch / keyboard | 🟡 Basic touch and System Settings scrolling work (slight delay). Dolphin 26.12.0-1.1 selects on one tap, sometimes opens only on three; unwanted keyboard and double-tap opening remain unresolved. 🔵 Dolphin 26.12.0-1.2 built and signed, Plasma Keyboard 6.8.4-1.1 ARM64 built unsigned; not installed. | Dolphin, browser and editor gestures; keyboard only when entering text. |
| Audio | 🟡 Audible and louder; 🔵 EasyEffects and equalizer installed in R3, effect unconfirmed. | Mixer, equalizer and speakers. |
| USB / HDMI | 🔴 Linux R3 USB host did not work; HDMI unproven. A separate healthy Android board showed dock and 1080p60 HDMI; target board TWRP reported Fast charging (not measured power). 🔵 Type-C MAX77705 module built for exact R3 ABI (67/67 CRCs), provider and DT not activated. | Normal dock recognition on the target board. |

**Reference build only, not for the handset:** upstream [7.3.8-g0860dabd419c](https://github.com/omnipha/linux-samsung-s10-exynos9820/tree/0860dabd419c9e1bf5b5606ee6750e9ce1478ec5), independent [CI #52141877686](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/actions/runs/52141877686) completed; 48/48 ARM64 modules, BTF/vermagic, 2546/2546 CRCs, DTB 67,097 bytes. The DTB model is G973F, but the modem is enabled and CONFIG_FHANDLE is unset: this kit is not suitable for our board and is not installed. Matching the author's reported module count and DTB size does not establish binary identity.

[Details](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/main/PROJECT-PROGRESS.en.md) · [Sources](README.en.md).
