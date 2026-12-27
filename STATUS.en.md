# Linux v9 — 27 Dec 2026 14:26 UTC+3

[Русский](STATUS.md)

| Component | Current phone evidence | Next test |
|---|---|---|
| Arch Linux ARM / KDE v9 | 🟢 Desktop boots via L. | Repeat integrated run after combining changes. |
| OLED | 🟢 DECON, brightness control, corrected auto-rotation; no ripple observed. | Physical mode switching and boot logo without console lines. |
| GPU | 🟢 Panfrost, OpenGL ES 3.1. | Vulkan, clock rate and performance measurements. |
| Semco Wi-Fi / Bluetooth | 🟢 5 GHz: 240.8 Mb/s down, 169.61 up in one test. Bluetooth discovers devices. | Compare Murata; confirm Bluetooth pairing. |
| Video | 🟢 2K; 🟡 slight 4K stutter, as observed by the owner. | Confirm hardware decoding and HDR. |
| Touch / keyboard | 🟡 Basic touch works; scrolling and unwanted keyboard appearance need fixes. | Dolphin, browser and editor gestures; keyboard only when entering text. |
| Audio | 🟡 Audible and louder; owner still requests improved volume and tone. | Mixer, equalizer and speakers. |
| USB / HDMI | ⚪ Not proven in Linux on the target board; a separate healthy Android board showed dock and 1080p60 HDMI. | Normal dock recognition on the target board. |

[Details](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/main/PROJECT-PROGRESS.en.md) · [Sources](README.en.md).
