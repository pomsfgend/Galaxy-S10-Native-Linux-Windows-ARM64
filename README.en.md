# Arch Linux ARM — Galaxy S10

[Русский](README.md)

**SM-G973F · beyond1lte · Exynos 9820**. Updated 27 Dec 2026 14:26 UTC+3.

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

## Built, not yet validated on the handset

- [Mu #123](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/main/build/mu123-reproducibility-review-20261227/README.md): full RC0 build, 63 ARM64 PE components; no successful full-image device boot established. The next coherent timer candidate is being built.
- UFS R9: 49 offline tests reported by the development pass; a working Windows driver with controller ownership is unconfirmed. The [public preceding R8 source](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/main/experiments/20261227-native-ufs-r8) is not presented as R9.
- [Linux MFCv13](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/linux/media/mfc-v9-closure-review-20261227): linked module, 122/122 ABI CRCs and separate five-module closure review; hardware decoding has not yet been validated.

[Kernel and v9](native-kde-source/post-login-v9/) · [Graphics](graphics/) · [Video](media/) · [USB](usb/) · [Applications](userspace/) · [Builder](linux-autobuilder/)

[PC test](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/main/build/README.en.md) · [Test an existing v9 installation](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/main/docs/installation/README.en.md) · [Report a result](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/main/REPORTING.en.md) · [Windows and overall project](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/main/README.en.md)

Project author: [pomsfgend / g2gb2b](https://github.com/pomsfgend). [Credits and sources](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/main/AUTHORS.en.md).
