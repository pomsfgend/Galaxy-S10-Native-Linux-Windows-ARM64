# Drivers and help wanted

[Русский](DRIVERS.md)

**The current 110-item inventory, versions, tests, source paths and help wanted are in the [consolidated developer guide](DEVELOPER-GUIDE.en.md).** The short historical summary follows.

| Source area | Observed result and next task |
|---|---|
| [Linux DECON/Panfrost](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/linux/native-kde-source/post-login-v9/kernel) | Display and GLES 3.1 work; PanVK installed, Vulkan and physical mode switching unverified. |
| [BCM4375](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/linux/native-kde-source/post-login-v9/wifi) | Semco Wi-Fi connects; R3 −65 dBm, link rates 650/130 Mb/s (not internet throughput). No Murata comparison. Bluetooth discovery, not pairing, is confirmed. |
| [Linux/KDE](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/linux/native-kde-source/post-login-v7/kwin) | System Settings scrolling works with a slight delay; Dolphin selects on one tap and intermittently needs three to open. Double-tap and SDDM/lock-screen background fixes are not hardware-verified. |
| [IIO](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/linux/native-kde-source/post-login-v9/sensor) | KDE auto-rotation confirmed again in R3. |
| [ALSA/PipeWire](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/linux/native-kde-source/post-login-v9/audio) | Audible output; EasyEffects and equalizer installed in R3, effect unconfirmed. Profile, volume and distortion still need listening tests. |
| [Windows UFS](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/main/experiments/20261227-native-ufs-r8) | Fixture tests do not establish native OS ownership of the real controller and DMA queues. |
| [UEFI/ACPI](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/main/bootloader) | Check GIC, timer, tables and handoff before claiming kernel entry. |
| [Windows SPB/HID](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/main/components) | Touch and battery have isolated checks, not working hardware drivers. |

[Detailed historical peripheral and driver inventory](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/3150d491c53babf2c3541372d21eadb278015f91/DRIVERS.md) · [developer tasks](START-HERE.en.md) · [submit a test](REPORTING.en.md).
