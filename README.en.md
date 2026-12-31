<p align="center"><img src="https://raw.githubusercontent.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/3150d491c53babf2c3541372d21eadb278015f91/docs/assets/project-logo.png" width="144" height="144" alt="Galaxy S10 project logo"></p>

# POCKETNEX (Pocket Next) | Galaxy S10 — Native Linux & Windows ARM64

[![DOWNLOAD POCKETNEX — coming soon](https://img.shields.io/badge/DOWNLOAD%20POCKETNEX-COMING%20SOON-2563EB?style=for-the-badge&logo=github&logoColor=white)](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/releases)

**Installer in development.** Windows and Linux downloads will appear here after validation. A complete installation release is not available yet.

[Installer version history →](INSTALLER-HISTORY.md#en) · [S10 family support →](DEVICE-SUPPORT.md#english)

**Project author:** [pomsfgend / g2gb2b](https://github.com/pomsfgend)

![Device](https://img.shields.io/badge/Device-SM--G973F-16a34a) ![Architecture](https://img.shields.io/badge/Architecture-AArch64-2463eb) ![Linux](https://img.shields.io/badge/Linux-Arch%20ARM%20KDE-1793D1) ![Windows](https://img.shields.io/badge/Windows-ARM64%20research-0078D4) ![KDE](https://img.shields.io/badge/Desktop-KDE%20Plasma-1d99f3)

[![Contributing](https://img.shields.io/badge/Help-Contribute-2563eb)](CONTRIBUTING.en.md) [![Credits](https://img.shields.io/badge/Credits-Contributors-7c3aed)](AUTHORS.en.md) [![Sources](https://img.shields.io/badge/Source-Upstream-ea580c)](UPSTREAM.en.md)

**Language:** [English](README.en.md) · [Русский](README.md)

> **Choose one guide:** [Beginner — preparation, PC test and device checklist](BEGINNER-GUIDE.en.md) · [Developer — feature matrix, source and build workflow](DEVELOPER-GUIDE.en.md).

## About the project

**POCKETNEX (Pocket Next)** — native Arch Linux ARM/KDE and Windows 11 ARM64 research for the exact **Samsung Galaxy S10 SM-G973F (beyond1lte, Exynos 9820)**. The goal is to turn the smartphone into a compact desktop computer, without Android, virtualization or remote desktop.

The test board is AArch64, eight CPU cores, 8 GB RAM, 128 GB UFS, Mali-G76 and a 1440 × 3040 OLED. The selector offers separate diagnostic Windows/WinPE entries and a Linux route using a device tree; Windows needs an appropriate UEFI/ACPI handoff and native UFS ownership. Linux v9 boots into KDE; the Windows kernel has not booted. There is no public complete installer from stock firmware.

## At a glance

**30 Dec 2026:** Linux v9 boots to KDE; display, touch, Wi-Fi, basic GPU acceleration and rotation were observed. Audio and gestures are partial. Windows/WinPE did not reach the kernel. New HW2Plus, HW2P2 and graphical installer candidates are **off-device tests only**.

**[Beginner — all in one place](BEGINNER-GUIDE.en.md)** · **[Developer — versions, source, compatibility matrix and help](DEVELOPER-GUIDE.en.md)** · [Development log](PROJECT-PROGRESS.en.md).

<details>
<summary>Detailed historical v9/R3 observations</summary>

### Feature and driver status — 28 December 2026

🟢 Verified on the device at the stated level · 🔵 Built or PC-tested · 🟡 Partial/in progress · 🔴 Not implemented or hardware operation unconfirmed · ⚪ Excluded on this device.

| Function | UEFI / Windows | Linux |
|---|---|---|
| P/W/L selector and OS boot | 🟢 In R3, the selector and P/W diagnostic checks return; 🔴 Windows 11 Pro ARM64 23H2 and WinPE kernel boot unconfirmed. | 🟢 L launches Linux v9 and KDE. |
| Internal UFS | 🟢 Reads in UEFI; ~50 GB Windows image written and read back; 🔵 UFS R9: 49 offline tests, Windows driver and ownership unconfirmed. | 🟢 Arch rootfs and KDE boot from internal storage; throughput and stability separate. |
| CPU, ACPI, GIC, timer | 🔵 Mu R128 full offline build RC0 (63 ARM64 PE); diagnostic only, R129 under development; actual Windows handoff unconfirmed. | 🟢 Kernel/KDE run; 🔵 v9-R3 rebuilt kernel: 24/24 AA64 modules, 1400/1400 imported CRCs, not installed; [MCLK2 CI candidate](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/actions/runs/52201510237) independently verified offline (24/24 modules, 1400/1400 CRCs), matching initramfs pending; neither candidate tested on the phone. 🟡 Full all-core stress unverified. |
| Internal OLED | 🟢 GOP in UEFI; 🔴 Windows display unconfirmed. | 🟢 Native DECON, no ripple observed; physical mode switching unverified. |
| OLED brightness | 🔵 Panel data and separate provider prepared, not validated in Windows. | 🟢 Brightness adjustment works on the phone; full range not measured. |
| Mali-G76 GPU | 🔵 Isolated ARM64 WDDM components; hardware 3D unverified. | 🟢 Panfrost, OpenGL ES 3.1, noticeable speedup; 🔵 PanVK installed in R3; Vulkan, FPS and 702/754/806 MHz unverified on phone. |
| Video playback | 🔴 Unconfirmed. | 🟢 2K confirmed again in R3; 🟡 earlier slight 4K stutter; 🔴 HDR not implemented; 🔵 Earlier external MFCv13 module linked (122/122 ABI CRCs); current supplier and actual hardware decode unverified. |
| Buttons / Recovery | 🟢 Physical buttons and manual recovery observed. | 🟢 Power display switching observed; other modes pending. |
| Touchscreen and gestures | 🔵 Parser and ARM64 tests; real HSI2C provider needed. | 🟢 Basic touch, scrolling in System Settings; 🟡 slight delay, system-wide scrolling and double taps still need work. |
| On-screen keyboard and Dolphin | 🔴 Not tested under Windows. | 🟡 Keyboard works but sometimes appears unsolicited. Dolphin ARM64 26.12.0-1.1 was [built and uploaded](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/actions/runs/52102006108), installed and tested in R3: single-tap selection works; opening sometimes needs three taps, double-tap opening not fixed. 🔵 Dolphin 26.12.0-1.2 built and signed; Plasma Keyboard 6.8.4-1.1 built for ARM64, unsigned; neither installed nor tested on the phone. |
| Battery / PMIC | 🔵 Partial readings and protocol tests, Windows integration unverified. | 🟢 Ordinary charging observed; 🟡 telemetry and temperature need checks. |
| Fast charge / PD | 🟡 TWRP reported Fast; actual power and PD negotiation unmeasured, test board has damaged CC. | 🔴 Fast charging under Linux unconfirmed. |
| USB 2.0 / USB 3.0 / OTG | 🟢 USB gadget observed; 🟡 native USB host and reconnection need testing. | 🔴 USB host/OTG did not work in R3; kernel modes researched. |
| HDMI / DP Alt Mode | 🔴 Native output unverified; a separate healthy Android 13 donor recovered 1080p60 HDMI. | 🔴 Native output on target board unverified. |
| Speakers / microphone | 🔵 PCM path and ARM64 tests; Windows playback unverified. | 🟡 Audible output, earlier flat tone; EasyEffects and equalizer installed in R3, effect, volume, stereo and recording need checks. |
| Wi-Fi | 🔵 ARM64 candidate; hardware test needed. | 🟢 BCM4375 Semco discovers and connects; earlier 5 GHz: 240.8/169.61 Mb/s; R3 signal −65 dBm, link rates 650/130 Mb/s (not internet throughput); Murata unverified. |
| Bluetooth | 🔵 ARM64 candidate; firmware and hardware work separate. | 🟢 Device discovery; pairing and transfer unverified. |
| Three rear cameras | 🔴 Resources researched; full ISP stack not implemented. | 🟡 External single-frame reports; own hardware validation pending. |
| GPS/GNSS and sensors | 🔵 Interfaces researched; full operation unproven. | 🟢 KDE auto-rotation confirmed again in R3; GPS unverified. |
| Splash and UI | 🟢 P/W/L responds, 🔴 Windows has not started. | 🟡 225% scaling, logo between console lines; SDDM and lock screen show a white area after rotation, logout led to power-off. Background fixes are source-only. |
| Cellular modem | ⚪ Excluded due to this handset condition. | ⚪ Excluded. |
| Front camera | ⚪ Absent on the test handset. | ⚪ Not a target. |


</details>

## Installation, testing and bug reports

- [Try the PC build without flashing a phone](build/README.en.md).
- [Test an existing device installation and find its log](docs/installation/README.en.md).
- [Report a problem with the example and sanitized logs](REPORTING.en.md) · [Linux form](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/issues/new?template=linux-bug-en.yml) · [Windows/WinPE form](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/issues/new?template=windows-bug-en.yml).

## Development and useful links

Kernel, display, touch, audio, Windows/ACPI and documentation reviewers are welcome. [Developer start](START-HERE.en.md) · [Source map](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/main/docs/en/README.md) · [Open issues](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/issues) · [Feature and milestone ledger](PROJECT-PROGRESS.en.md) · [Build chronology](docs/wiki/Version-History.en.md) · [Linux branch](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/linux/README.en.md) · [Handbook](docs/wiki/README.en.md) · [4PDA](https://4pda.to/forum/index.php?showtopic=1132543).

## Detailed reports by topic

<details>
<summary><b>Contributing and current technical results</b></summary>

## Contributors welcome

Help develop native Linux/KDE and Windows ARM64 for **SM-G973F (Exynos 9820, beyond1lte)**. Linux v9 boots; Windows and dual boot remain unconfirmed. Kernel, KDE, firmware/ACPI and Windows-driver developers, documentation contributors and owners of the exact model are welcome. Documentation, source review and host testing are useful without a phone or paid tooling.

| Open task | Contribution |
|---|---|
| [#1 Bootstrap docs](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/issues/1) | Good first issue · clean PC/WSL2 reproduction |
| [#2 Linux v9 device reports](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/issues/2) | Model-specific sanitized observations |
| [#3 KDE touch](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/issues/3) | Native scrolling, tap/selection UX |
| [#4 Audio](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/issues/4) | ALSA/PipeWire route review |
| [#5 Windows StorPort/ACPI](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/issues/5) | Standards/source review |

[All Issues](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/issues) · [Help wanted](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/issues?q=is%3Aissue%20is%3Aopen%20label%3A%22help%20wanted%22) · [Good first issues](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/issues?q=is%3Aissue%20is%3Aopen%20label%3A%22good%20first%20issue%22) · [Contributing](CONTRIBUTING.en.md) · [Discussions](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/discussions) · [4PDA](https://4pda.to/forum/index.php?showtopic=1132543).

## Current status of our own build — 27 December 2026

**Third physical P/W/L run (R3):** the selector, Linux v9 and KDE auto-rotation work; P and W remain diagnostic-only, with neither Windows nor WinPE kernel boot. Dolphin 26.12.0-1.1 was built and uploaded in CI #52102006108, then installed: single-tap selection works, but opening intermittently needs three taps. System Settings scrolling works with a slight delay. The SDDM/lock screen background still shows a white area after rotation; an observed logout led to power-off. PanVK and EasyEffects are installed, not confirmed functional. Wi-Fi signal −65 dBm and 650/130 Mb/s link rates are not Internet throughput. 2K playback works; HDR is not implemented. TWRP reported Fast charging, actual PD power was not measured, and Linux USB host was absent. The new background fixes remain source-only. **Offline only:** local v9-R3 kernel Image (39,430,656 B), 24/24 AA64 modules (1400/1400 imported CRCs), combined DTB (49,842 B), initramfs (19,955,564 B; seven hooks and 1,113 CPIO paths) verified. Independent [public GitHub candidate](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/actions/runs/52122651426) passed 24/24 modules, 1400/1400 CRCs, exact config and DTB; complete local source-tree equivalence is not proven. Plasma Keyboard 6.8.4-1.1 ARM64 package (329,904 B, four ELF, 16/16 dependencies, 562 archive members) built but unsigned; Dolphin 26.12.0-1.2 built and signed. [Passive diagnostics](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/linux/native-kde-source/post-login-v9/diagnostics/r3-passive-usb-power-review-20261227) reviewed offline. None of these new candidates have been installed or tested on the phone.

**Earlier offline update:** Dolphin ARM64 26.12.0-1.1: [GitHub CI #52099532838](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/actions/runs/52099532838) build and packaging passed; all 633 signed dependencies verified. Package upload skipped, package signature and device behavior unverified. Owner observed 2K playback and slight 4K stutter; HDR unverified. UFS R9: 49 offline tests, no hardware driver proof; full Mu #123 (63 PE) built; the subsequent coherent timer candidate completed full offline build RC0 (63 PE), not a hardware result. [Current chronology](docs/wiki/Version-History.md).

**EN:** Linux v9 boots KDE on SM-G973F. The second integrated P/W/L test confirmed corrected auto-rotation, Semco Wi-Fi (240.8 Mb/s download, 169.61 Mb/s upload; link rate 260 Mb/s), Bluetooth discovery and DECON/Panfrost with actual OpenGL ES 3.1. OLED brightness adjustment, no ripple, basic touch, manual orientation and ordinary charging were confirmed earlier. Physical resolution switching, maximum/overclocked GPU rate, Vulkan, Murata comparison and Bluetooth pairing remain unconfirmed. Audio, touch scrolling, UI at 225% and quiet boot/shutdown require the next integrated test.

</details>

<details>
<summary><b>Windows, boot selector, UEFI, ACPI and UFS</b></summary>

**Windows / dual boot:** The Windows 23H2 image (~50 GB) was written and read back; the prior P/W/L selector responds, but Windows kernel/desktop and complete dual boot are unconfirmed. [UFS r8](experiments/20261227-native-ufs-r8/README.md): 254/254 host fixture tests (inherited). [PnP observation review](experiments/20261227-native-ufs-r8-pnp-review/README.md): actual WDK ARM64 compile-only RC0, separate 13-member COFF archive; no new runtime tests, linked SYS, real platform owner or device-level Windows PASS. [StorPort lifetime review](experiments/20261227-native-ufs-r8-resource-lifetime-review/README.md): actual WDK ARM64 compile + link RC0, analysis DLL only, not a driver. [ACPI FSYS1/PHY data review](experiments/20261227-acpi-fsys1-phy-data-review/README.md): actual iasl compile RC0, 4 ACPICA evaluations PASS, data-only, no PnP owner or power service. [FSYS1 clock consumer review](experiments/20261227-fsys1-clock-consumer-review/README.md): actual WDK ARM64 compile+link and separate callback fixture PASS; no actual shared clock provider, rail service or SYS. [FSYS1 shared provider core](experiments/20261227-fsys1-shared-provider-review/README.md): actual WDK ARM64 compile+link and separate integrated two-lease host fixture PASS; simulated backend only. [FSYS1 gate observation](experiments/20261227-fsys1-gate-observation-review/README.md): actual WDK ARM64 compile+link and separate simulated read fixture PASS; no writes, actual owner or SYS. [Integrated preboot FSYS1 review](experiments/20261227-fsys1-preboot-integrated-review/README.md): full U-Boot ARM64 link and G973REV EFI build RC0, 34+40 host tests PASS; hardware mode unknown, no launch. [WinPE check-only review](experiments/20261227-winpe-separate-preflight-review/README.md): ARM64 EFI build RC0, 36+42 host tests PASS, no StartImage or WinPE boot.

**Historical first selector:** P/W/L responded in the earlier selector, duplicate redraw observed. P accepted BootMgr via normal LoadImage only (largest conventional RAM ~498 MiB; then-current WIM+SDI above the lower-bound capacity, ACPI absent); W recognized expected partitions but lacks verified GIC/platform owner; L reached Linux v9 login, sensor orientation wrong by 180°. New isolated [redraw correction](experiments/20261227-g973f-selector-redraw-review/README.md) compiled RC0, 78 host cases PASS; not physically verified at that earlier point. No Windows or WinPE boot.

**Second physical P/W/L test:** Menu and Linux work; Windows EFI admission and WinPE memory lower-bound checks establish preflight only. No actual WIM/Windows kernel/desktop boot. ACPI/GIC and native UFS ownership remain unresolved. [ADK26100 source review](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/main/experiments/20261227-adk26100-W-precheck-review).

</details>

<details>
<summary><b>Graphics, video and Linux packages</b></summary>

**Latest offline milestones:** Mu #123 full image built (63 PE), quiet U-Boot linked; no new boot claim. MFCv13 linked as an external ARM64 `.ko` (3,920,296 bytes, exact v9 vermagic, BTF, 122/122 CRC, SHA-256 `33e5cd05b3e8cf8328c12c3e83329f47d87a9083b57a2622ae2dec7ea8c252c8`); exact stock HWC2 firmware extracted and verified locally, disabled DT candidate compiled. Decode on our board is untested; firmware and binary are not distributed. [Primary MFCv13 source](https://github.com/omnipha/linux-samsung-s10-exynos9820/tree/f8041259983f16101087ac39fad4cf1fed0bd948). [DECON review patch2](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/06341a509ac35f09d9b5574f98f78329a464b4ec/graphics/decon-v9-modeset-review-20261227) linked with exact v9 ABI (111 CRC), no physical 1080×2280 switch; two signed PanVK packages acquired, Vulkan not tested on the phone. EQ15 packages prepared; Dolphin ARM64 CI build passed, package was not uploaded in that earlier run; Writer awaits build.

</details>

<details>
<summary><b>USB, dock, sensors and additional reviews</b></summary>

**Separate healthy donor board:** Stock Android 13: 50/50 state observation samples, two dock unplug/replug cycles, DFP host + sink, USB power, mouse and recovered 1080p60 HDMI confirmed. This is not evidence of operation without CC, native Linux/Windows USB/HDMI, or the damaged main board. [USB2 extcon candidate and passive report](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/7441d2559e9b2e1ef8fd73bc814beaf059c71701/usb/normal-dock-role-review-20261227): 6 offline fixture tests, not activated.

**Additional offline checks:** [Mu TimerDxe](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/main/experiments/20261227-mu123-timer-component-review) — 2 ARM64 component links, 5 getter fixtures; not full BOOT. [MAX77705 stage10](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/linux/usb/stage10-provider-error-review-20261227) — 18/18 mocked tests, selected object only; inactive. [MFCv13 closure](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/linux/media/mfc-v9-closure-review-20261227) — 5/5 exact ABI modules; hardware V4L2 not run. [EQ/PanVK preflight](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/linux/userspace/package-preflight-review-20261227) — 17 archives, 2485 paths, 16 tests, LSP 1.2.38; no install. [OSK classifier](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/linux/userspace/osk-protocol-review-20261227) — 17 synthetic cases; not a fix or live session.

**Development:** [Verified bootstrap](build/verified-checkpoint.md) — five host-test groups and both pinned branches checked. Not a complete OS installer. [Milestone ledger](PROJECT-PROGRESS.md) · [4PDA](https://4pda.to/forum/index.php?showtopic=1132543).

</details>

<details>
<summary><b>Build audit and 26–27 December checkpoints</b></summary>

## Clean historical baseline builder audit — 26 December 2026

The locked cf43 Linux / dec4927b U-Boot baseline is separate from the historical 26 Dec v9/#120 physical kit. Signed Arch base and 594/594 packages verified, source 32/32 exact Git blobs. Clean kernel compile with 22/22 modules PASS; reference Image differs in 95 bytes, fully accounted for by build IDs, timestamp and initramfs epoch metadata (not bit-identical). Local offline U-Boot clean compile PASS; reference Android BOOT differs in 29 bytes: build date, FIT timestamp and derived header hash (not bit-identical). Optional fixed-metadata source-only proposal and focused fixture tests PASS; independent second full build and compat-vDSO target not run. Full isolated rootfs transaction deferred due to disk capacity; no hardware acceptance claim and no changes to original builder. [Public source/proof review](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/linux/builder/reviews/clean-baseline-20261226).


- Linux v9 reached KDE through restored U-Boot. The user confirmed Semco Wi-Fi discovery and connection; the device report confirmed native DECON and Panfrost. The user observed no ripple and faster rendering. CPU6/trip2 cooling binding is confirmed. No full stress test, measured FPS or mode-switching PASS yet. Auto-rotation, adequate volume and global gestures failed, and console lines remain visible before/after the logo.
- The 50/50 partition layout and full Windows #41 (~50 GB) image were written and read back. Windows has never started; a prepared image is not a running OS. #120 failed before the common menu in SecurityStubDxe. Verified U-Boot was restored. #121, using the standard crypto provider, passed that stage but failed in UfsDxe before the menu; no R120/R121 report pair or OS boot for those versions.
- #122 is an offline-only review. TWRP checks found GPT and Recovery unchanged, 218 ESP files with 3 expected differences, Linux ext4 e2fsck RC0, and the full Windows SHA-256 matched again. The EDK2 build completed RC0 (63 PE, FD 2 MiB), with 11 source files verified afterward. UFS/board selector/bounded errors/BlockIO: 36 tests; memory preflight: 13; explicit selection: 13 plus fixture PASS. Same-boot DT/RAM, Windows DMA/UFS ownership and normal EFI admission remain unresolved; the version was not deployed.
- The next Linux configuration removes global mouse emulation while retaining Dolphin double-click and the camera safe area, reinstalls the signed sensor package, uses conditional audio configuration with initial volume 50%, and removes on-screen Plymouth debug. KWin 3.2 retry #7 succeeded after the first free CI attempt's HTTP 404. Installation and readback matched 2309/2309 files, 0 altered, 63 dependencies checked; 62 ELF, ABI and intended export verified. The fixed opt-in is enabled, but gestures, keyboard and scroll require runtime confirmation.

**Documentation:** [GitHub Wiki](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/wiki) · [Complete documentation](docs/wiki/README.md).

**Report:** [Linux](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/issues/new?template=linux-bug.yml) · [Windows ARM64](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/issues/new?template=windows-bug.yml) · [Feature](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/issues/new?template=feature.yml) · [All Issues](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/issues) · [Reporting guide](REPORTING.md).

<p align="center"><strong>Samsung Galaxy S10 SM-G973F · beyond1lte · Exynos 9820</strong><br>Research project for native boot of two desktop operating systems on a smartphone.</p>

![Platform](https://img.shields.io/badge/Platform-ARM64-2463eb)
![Device](https://img.shields.io/badge/Device-SM--G973F-16a34a)
![UEFI](https://img.shields.io/badge/UEFI-121%20pre--menu%20UFS%20fault-7c3aed)
![Windows](https://img.shields.io/badge/Windows-11%2023H2-0078D4)
![Linux](https://img.shields.io/badge/Linux-Arch%20ARM%20KDE-1793D1)
![Status](https://img.shields.io/badge/Status-Research%20%2F%20WIP-eab308)

**Galaxy-S10-Native-Linux-Windows-ARM64** adapts an experimental Galaxy S10 to native Windows 11 ARM64 and Arch Linux ARM with KDE Plasma. Not an Android application, Samsung DeX, remote desktop or virtual machine on the phone. The goal is execution directly on Exynos 9820, internal storage, display and supported peripherals.

> [!IMPORTANT]
> Active research, **not a universal installer** or firmware release. Firmware boot and native Linux/KDE are confirmed on our device. Native Windows execution remains unconfirmed. The experimental board differs from a healthy Galaxy S10.

| Area | Branch | Historical checkpoint 26 December |
|---|---|---|
| Windows ARM64 and experimental UEFI | [main](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/main) | Windows 23H2 written to separate #41; 47/47 and full SHA matched; Windows kernel not started |
| Arch Linux ARM / KDE Plasma | [linux](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/linux) | v9 booted via restored U-Boot; Wi-Fi Semco and DECON confirmed |
| UEFI history | [HISTORY.md](HISTORY.md) | Early archive: 111 versions, 124 runs; #123 and later in [current chronology](docs/wiki/Version-History.md); [#112 offline PASS](versions/recovery-112-offline/README.md) |
| Sources | [Files by version](versions/README.md) · [SOURCE-INDEX.md](SOURCE-INDEX.md) | Retained checkpoints, SHA-256 and documented gaps |

## Project progress — 26 December 2026

Each square is one listed milestone, not an overall percentage. Blue is never counted as hardware PASS. **Hardware evidence includes the earlier verified Linux installation, historic UEFI checks and current setup/readback milestones (partition metadata, image bytes, BOOT bytes). It does not show Windows functionality; #120 failed before the common menu and was rolled back.**

**Linux / KDE:** 🟩🟩🟩🟩🟩🟩🟩🟩🟩🟦🟨🟨🟩🟨
Hardware: **10/14** · Offline verified: **1/14** · In progress: **3/14** · Not confirmed: **0/14**

**Windows ARM64 / dual boot:** 🟩🟩🟩🟩🟩🟨🟩🟥🟥
Hardware: **6/9** · Offline verified: **0/9** · In progress: **1/9** · Not confirmed: **2/9**

[Milestone ledger](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/main/PROJECT-PROGRESS.md) · [Contributors wanted](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/main/CONTRIBUTING.md)

## 26 December checkpoint: UEFI #120 and Linux v9

- [#120 sources and offline review](versions/recovery-120-trace-gate-offline/README.md): full EDK2 build, 63 PE, structural packaging PASS, trace namespace 200–205 fixed; physical BOOT write and full readback matched. #119 was not written due to a pre-write defect; subsequent hardware start failed before the common menu and U-Boot was restored.
- [Linux v9 sources](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/linux/native-kde-source/post-login-v9): separate kernel with 24 modules, 1400/1400 CRC. Subsequent launch via restored U-Boot confirmed Linux v9, DECON, Panfrost and Semco Wi-Fi.
- UFS: author branch for G973F identified, but its handoff mechanism is not compatible with current ordinary lifecycle. A separate engineering test package passes WDK/catalog checks but is not a ready boot driver. Certificates/keys are absent. Equal partition layout verified physically; native Windows UFS is not confirmed.

## Development continuation

[Continuation instructions](CONTINUE.md) · [Detailed report 25 December](reports/2026-12-25-handoff.md) · [#113 diagnostic delta](versions/recovery-113-diagnostic-delta/). Preserve exact versions, sources, outcomes, unresolved faults and next steps.

</details>

<details>
<summary><b>Architecture and target hardware</b></summary>

## Contents

1. [Project purpose](#project-purpose)
2. [Target hardware](#target-hardware)
3. [Architecture and boot chain](#architecture-and-boot-chain)
4. [What has been done](#what-has-been-done)
5. [Feature and driver matrix](#feature-and-driver-matrix)
6. [Development history and versions](#development-history-and-versions)
7. [Sources and reproducibility](#sources-and-reproducibility)
8. [Roadmap](#roadmap)
9. [Use and diagnostics](#use-and-diagnostics)
10. [Authors, upstream and licenses](#authors-upstream-and-licenses)

## Project purpose

The goal is a compact Galaxy S10 computer with a full desktop, supported applications, keyboard, mouse, external storage and network. Further goals: power, display, sound, dock and comparing two operating systems on one device.

Development proceeds through measurable stages: minimal preboot and diagnosis, memory/storage and handoff, first kernel launch, then graphics and peripherals. Compiled drivers do not establish hardware functionality. Unimplemented features remain on the list.

**Linux goal:** reproducible Arch ARM/KDE automatic builder with verified dependencies, images and a clear procedure for SM-G973F. The installer is developed after confirmed hardware boot.

## Target hardware

| Parameter | Target |
|---|---|
| Phone | Samsung Galaxy S10 SM-G973F |
| Codename | beyond1lte |
| SoC | Samsung Exynos 9820, AArch64 |
| CPU | 8 physical cores, different clusters; at historical stage all secondary-core execution was not confirmed |
| RAM | 8 GB on test device |
| Internal storage | UFS, 128 GB; 4096-byte logical sector |
| Screen | Samsung OLED 1440 × 3040; basic output confirmed |
| GPU | Mali-G76; Panfrost active in Linux v9, Windows 3D unverified |
| Touchscreen | Samsung Y771 family |
| Audio | Exynos ABOX, Cirrus codec and CS35L40 amplifier family |
| Wi-Fi / Bluetooth | Broadcom BCM4375 |
| Power | Samsung PMIC/ACPM and MAX77705 |
| Cameras | Three rear cameras targeted; front absent on test device |
| Networking | Wi-Fi, Bluetooth; cellular modem excluded |

### Our board's particular limitations

Test phone's USB-C CC1/CC2 lines are damaged and modem inoperative. Automatic USB-C roles, PD/PPS and DP Alt Mode cannot be assumed functional. These are unit-specific, not properties of all SM-G973F. Modem and front camera excluded. Healthy Android 13 donor separately tested; not proof for the damaged board.

Not intended for SM-G970F (beyond0lte, S10e), SM-G975F (beyond2lte, S10+), S10 5G or Snapdragon devices. Shared SoC does not establish interchangeable partition tables, panels, power, DTB or drivers.

## Architecture and boot chain

```mermaid
flowchart TD
    A["Galaxy S10"] --> B["UEFI / Mu"]
    B --> C["GOP · BDS"]
    C --> D["UFS · ESP"]
    D --> E["Windows EFI"]
    D --> F["Linux EFI"]
    E --> G["Windows kernel"]
    F --> H["Image · DTB · initrd"]
    G --> I["Windows desktop"]
    H --> J["Arch · systemd"]
    J --> K["KDE Plasma"]
```


The diagram displays intended architecture, not proof of boot. Windows ACPI and Linux DT describe different platform resource contracts. UEFI UFS reads do not replace OS-owned UFS initialization after ExitBootServices. Historic #111 graphics and FAT/NTFS reads worked; signed Boot Manager review stopped at LoadImage/LoadedImage/UnloadImage. Linux separately received exact kernel, DTB, initramfs and rootfs.

### Main project layers

| Layer | Goal | Validation |
|---|---|---|
| Preboot | UEFI, recovery menu, screen, boot events | Physical screen and phone report |
| Storage | UFS, GPT, EFI/NTFS, normal OS handoff | Readability, metadata, separate OS test |
| Hardware description | ACPI Windows, DTB Linux | Tables, model, resources, driver matching |
| OS | Kernel, boot files, filesystem | Kernel execution and userspace |
| Interface | Desktop, touch, audio | Device observation |
| Peripherals | USB, networking, charging, cameras, sensors, dock | Individual device result |

</details>

<details>
<summary><b>Windows and Linux component results</b></summary>

## What has been done

### Windows ARM64 / UEFI (historical milestones)

| Stage | Result | Confirmation |
|---|---|---|
| UEFI launch | Interface on internal OLED | Hardware |
| UFS / ESP | Storage and metadata readable in UEFI; ~56 MB/s observed | UEFI hardware |
| Windows 26300.9457 | Image written to dedicated partition, NTFS BPB confirmed | Write/metadata, not OS |
| #111 | Signed BootMgr accepted/unloaded, BCD/NTFS available, 164 diagnostic entries | Hardware EFI preflight |
| Windows 23H2 22631.2861 | User UUP conversion, Pro ARM64 ru-RU | Offline |
| Windows 23H2 NTFS | 99,999,547,392-byte image, 13,668,110,336 bytes allocated, 4096-byte sector, WIM apply RC0 | Offline |
| EFI boot files | Microsoft-signed Boot Manager and ARM64 EFI; 23H2 system files checked | Offline |
| GPT test board | Primary and backup header size 92 bytes, known partition bounds match | Metadata read, no write |
| Windows 23H2 on phone | 99,999,547,392 bytes written, 94 continuous ranges; 107 EFI files placed and verified | Partition prep, not OS |
| #114 | [Offline PASS](versions/recovery-114-offline/README.md), 63 module images, BOOT v1 structurally verified | Offline PASS |
| #113 | [Comparative link failure](versions/recovery-113-offline/README.md), library 693/693, incompatible interfaces, no BOOT | Offline FAIL |
| #112 | [Full offline compile PASS](versions/recovery-112-offline/README.md), 63 images, 2 MiB FD, BOOT v1; hardware exception before menu | Offline PASS; hardware FAIL |
| Windows launch | No verified kernel operation through native storage driver | Unconfirmed |

Historical 23H2 image and stock boot files were written; earlier image separately retained. Later owner explicitly replaced the then-system partition with Linux; local Windows copy retained. Windows never started. Other author's GPT HeaderSize 512 issue is not our established cause: our recorded geometry uses 92.

### Linux ARM64 / KDE Plasma (historical milestones)

| Stage | Result | Confirmation |
|---|---|---|
| Arch ARM rootfs | Original archive verified and extracted preserving metadata | Offline PASS |
| KDE | 594/594 exact package versions, 455 new, 75 updated, 64 already current; 618 total | Offline PASS |
| Graphical environment | KDE Plasma 6.8.4, KWin 6.8.4, SDDM 0.21.0, Mesa 26.3.3 | In image |
| ext4 | Separate 12 GiB image; e2fsck, ACL/xattr and SHA256 verified | Offline PASS |
| Kernel | Omnipha cf43bd497a4775d2adc996d1a97f0af552e5874c Linux 7.2.0-rc2, exact beyond1lte DTB, 22 modules | Components checked |
| Initramfs | Separate RAM-only diagnostic and system Arch initramfs (15,784,144 B) | Offline contents/tools |
| Kernel configuration | CONFIG_FHANDLE incompatibility with systemd 262.3; LLVM 21.1.8/pahole 1.32, corrected candidate compile 21:55 RC0; matching initramfs pending at that stage | Offline PASS |
| DTB | #111 embedded DTB differs from Omnipha; separate modem-exclusion candidate then prepared | In progress then |
| Native launch | U-Boot execution reached UFS OCS 7, no partition/EFI reads or kernel/KDE on that early attempt. [Report](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/linux/UBOOT-OFFLINE-RESULT.md) | Historical pre-kernel FAIL |

[Linux README](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/linux/README.en.md), [Linux status](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/linux/STATUS.md), [boot-route audit](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/linux/BOOT-ROUTE.md).

### UEFI graphics

Custom static Windows + Linux anime/furry splash installed and observed before UEFI. The original Silicium animation was planned to be replaced with approved video. Portable player/frame set/GOP adapter built and isolated-tested. Restored #112 included first-frame candidate; [nine-frame delta](versions/recovery-113-animation-delta/README.md) player/timing/interruption isolated tests passed. Full next image and phone test were pending; ordinary diagnostics and important errors preserved.

</details>

<details>
<summary><b>Complete feature and driver matrix</b></summary>

## Feature and driver matrix

> Earlier detailed matrix retained for technical context. Current device evidence is shown above.

🟢 Verified on our exact board at stated level; 🟡 partial implementation/build/review/reference, not a working function; 🔴 unconfirmed; ⚪ excluded for this handset.

**Current build:** Linux v9 via restored U-Boot; next combined boot unconfirmed.

| Function | UEFI / Windows | Linux |
|---|---|---|
| Internal OLED | 🟢 GOP; 🟡 Windows display unverified | 🟢 Native DECON, no ripple observed; mode switching unverified |
| OLED brightness | 🟡 Panel data; provider not integrated | 🟢 Owner-confirmed brightness; full range not measured |
| CPU / ACPI / SMP | 🟡 Tables and tests; full boot unconfirmed | 🟢 KDE boots; all-core stress pending |
| Mali-G76 | 🟡 ARM64 WDDM components only; acceleration unknown | 🟢 Panfrost and faster rendering; FPS and 702/754/806 MHz unverified |
| Internal UFS | 🟢 UEFI reads; 🟡 Windows inherited 254/254 host fixtures, PnP compile-only 13 COFF, StorPort lifetime linked RC0 analysis DLL, not SYS; owner/OS unproven | 🟢 Rootfs/KDE boot from internal storage; throughput tests separate |
| Buttons / Recovery | 🟢 Physical buttons and manual Recovery | 🟢 Power display switching; other modes pending |
| Touchscreen | 🟡 Parser/ARM64 tests; real HSI2C provider needed | 🟢 Basic touch and manual orientation; global v9 gestures failed, updated KWin and Dolphin actions need verification |
| Battery / PMIC | 🟡 Partial readings and protocol tests, integration pending | 🟢 Ordinary charging; fast charge/full telemetry unverified |
| Fast charge / PD | 🔴 Damaged CC, not confirmed | 🔴 Not verified |
| USB2 / USB3 / OTG | 🟢 Gadget observed; 🟡 native-port host/OTG and reconnection unverified | 🟡 Kernel USB modes; hardware test pending |
| HDMI / DP Alt Mode | 🔴 Native output unverified; healthy Android 13 donor recovered 1080p60 | 🔴 Unconfirmed |
| Speakers / microphone | 🟡 PCM path and isolated ARM64 tests; playback unverified | 🟡 Audible but quiet; full volume, stereo/mic unverified |
| Wi-Fi | 🟡 ARM64 candidate, hardware pending | 🟢 BCM4375 Semco discovered and connected; 5 GHz 240.8 Mb/s down, 169.61 up; Murata unverified |
| Bluetooth | 🟡 ARM64 candidate, firmware/hardware separate | 🟢 Discovery confirmed; pairing/transfer unverified |
| Three rear cameras | 🔴 Resources researched; ISP stack absent | 🟡 External single-frame reports, own tables/test pending |
| GPS/GNSS, sensors | 🟡 Interfaces researched, full functionality unproven | 🟢 Corrected auto-rotation second P/W/L; GPS unverified |
| UI / splash | 🟡 Earlier P/W/L responds; redraw unverified, Windows not started | 🟡 225% scaling/UI issues, logo between console lines, quiet boot/shutdown not achieved |
| Cellular modem | ⚪ Excluded | ⚪ Excluded |
| Front camera | ⚪ Absent | ⚪ Not a target |

[Complete driver matrix](DRIVERS.md). External reports do not establish green status for our build.

</details>

<details>
<summary><b>Build history and reproducible sources</b></summary>

## Development history and versions

The project progressed from diagnostic UEFI images to graphics, memory, ACPI, UFS, USB and OS handoff. Version numbers describe actual runs, not proof each was flashed or booted.

| Historical metric through #111 | Count |
|---|---:|
| Numbered builds | 111 |
| Successful version compile records | 102 |
| Failed | 8 |
| Mixed | 1 |
| Individual compilation runs | 124 |
| Successful runs | 114 |
| Failed runs | 10 |
| Candidate validation records | 66 |
| Exact hardware image confirmations | 8 |
| Reports without exact image mapping | 5 |
| Family-level confirmations | 3 |
| Versions without separate exact hardware boot evidence | 95 |

- Early DIAG: UEFI, memory, devices, diagnostic interface. DIAG31–35 snapshot/deltas and UFS experiments; DIAG44–53 UFS/EFI, logging, resources/interfaces; #77–91 seven later source archives including interface; #94–110 ACPM, audio, USB, ACPI, WinPE and display research.
- #111: UEFI UFS reads, metadata and signed BootMgr preflight, not Windows launch. #112 restored candidate full offline RC0, 63 PE, [source/hash report](versions/recovery-112-offline/README.md); not exact #111 source; exception in SecurityStubDxe before menu, Windows not started.
- 25 December: Windows 23H2, KDE rootfs, exact kernel/DTB/initramfs prepared separately; not artificial firmware versions.

[HISTORY.md](HISTORY.md) · [history.json](history.json). Preserve failures, isolated validation and separate hardware status.

## Sources and reproducibility

### Repository structure

| File / section | Purpose |
|---|---|
| [README.md](README.md) | Russian homepage |
| [STATUS.md](STATUS.md) | Verified facts and limits |
| [HISTORY.md](HISTORY.md) | Archive through #111; [current history](docs/wiki/Version-History.md); [#112](versions/recovery-112-offline/README.md) |
| [history.json](history.json) | Structured history |
| [SOURCE-INDEX.md](SOURCE-INDEX.md) | Source/version mapping |
| [SOURCE-RECOVERY.md](SOURCE-RECOVERY.md) | Archive recovery and exact matching |
| [source-recovery-manifest.csv](source-recovery-manifest.csv) | Archived sizes and checksums |
| [components/](components/) | Isolated touch, battery, splash, layout/test source |
| [DRIVERS.md](DRIVERS.md) | Driver matrix |
| [ROADMAP.md](ROADMAP.md) | Roadmap, dependencies |
| [BUILD.md](BUILD.md) | Offline component build/tests |
| [UPSTREAM.en.md](UPSTREAM.en.md) | Source provenance and credits |
| [LICENSES.en.md](LICENSES.en.md) | Distribution terms |
| [REPOSITORY-TOPICS.md](REPOSITORY-TOPICS.md) | Search topics |
| [linux](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/linux) | Separate Linux tree |

### What is actually preserved

- DIAG31 family snapshot, DIAG33/34 deltas and DIAG35 experiments with verified hashes. Seven DIAG53 checkpoint archives: 822 source and patch entries including repeats; 1,184 size/hash entries checked; earlier checkpoints, not full #111.
- Recovered font/menu source and isolated synthetic PASS. [Visual layout checkpoint 1700](components/visual-layout-checkpoint-1700/README.md) and [mapping #77–82/#89–91](SOURCE-RECOVERY.md). Touch/battery/splash portable components retained separately.
- Exact Omnipha cf43bd497a4775d2adc996d1a97f0af552e5874c kernel archive verified; local changes separate.
- Final #111 image/reports retained; **full exact #111 source snapshot absent**. Two retained ZIPs are not complete source. Earlier code is not attributed as exact #111 input.

Before each build retain full tree or exact commit + deltas, configuration, scripts, tool versions, result manifest. After build retain hashes and logs. Explicitly document provenance gaps. No third-party trees, proprietary firmware, Windows ISO/WIM, private data or unreviewed binaries distributed. [Mu #123 source reproducibility](build/mu123-reproducibility-review-20261227/README.md) records exact historical upstream pins, 5/5 + 3/3 subset verification; not complete public source closure.

</details>

<details>
<summary><b>Roadmap, use and diagnostics</b></summary>

## Roadmap

| Priority | Next action | Completion |
|---|---|---|
| 1 | Match Linux kernel/DTB/initramfs | Actual kernel on exact board |
| 2 | OS-owned UFS | Standard driver discovers intended partition |
| 3 | Arch/KDE and Windows 23H2 separately | Stable desktop and boot logs |
| 4 | Touch, brightness, audio, Wi-Fi, Bluetooth | Individual hardware tests |
| 5 | USB, power, dock | Measured physical functionality |
| 6 | Cameras, sensors, stability, extra modes | Component-specific real outcomes |
| 7 | Reproducible automatic Linux installer | Independent build following first boot |
| 8 | Documentation/source | Verifiable source/artifact history |

OS priorities may change with admissible hardware checks. Track actual reports, not speculative percentages. [ROADMAP.md](ROADMAP.md).

## Use and diagnostics

**Not intended for installation on other phones at this stage.** Research and offline modules are documented in [BUILD.md](BUILD.md). Shared SoC/family does not establish compatibility.

1. Source identified: implementation or description exists in a traceable repository.
2. Compilation: target tools accepted source.
3. Offline test: isolated behavior or image structure checked.
4. Hardware: observed on exact SM-G973F.
5. Working OS: kernel handoff and operating userspace.

One level does not substitute for the next. Successful EFI/PACMAN/WIM checks do not prove a desktop. Test exact hashes/config and retain original build/evidence. Do not treat other partition layouts or unverified deployment as a solution.

</details>

<details>
<summary><b>Credits and additional historical checkpoints</b></summary>

## Authors, upstream and licenses

Project author/maintainer [pomsfgend / g2gb2b](https://github.com/pomsfgend). Independent original researchers retain attribution. [Authors](AUTHORS.en.md) · [Upstream](UPSTREAM.en.md) · [Licenses](LICENSES.en.md) · [AI Assistance](AI-ASSISTANCE.en.md).

| Project / author | Scope |
|---|---|
| [Project-Silicium/Mu-Silicium](https://github.com/Project-Silicium/Mu-Silicium) | Project Mu UEFI, platforms/documentation |
| [Microsoft Project Mu](https://github.com/microsoft/mu_basecore), [TianoCore EDK II](https://github.com/tianocore/edk2) | Standard UEFI implementation/interfaces |
| [wu4nk/exynos-woa](https://github.com/wu4nk/exynos-woa) | Author results for G973F/family, driver references |
| [ilyatbn/exynos-woa](https://github.com/ilyatbn/exynos-woa) | Windows ARM nearby platforms, not automatically portable |
| [omnipha/linux-samsung-s10-exynos9820](https://github.com/omnipha/linux-samsung-s10-exynos9820) | Exact beyond1lte kernel, DTB/modules |
| [butztill/s10-linux](https://github.com/butztill/s10-linux) | G973F Linux research and peripheral docs |
| [chiffathefox/u-boot](https://github.com/chiffathefox/u-boot) | Experimental Exynos9820 U-Boot |
| [x13alx/ztOS-beyond1lte](https://github.com/x13alx/ztOS-beyond1lte) | Independent exact-model Linux research |
| [AurexDev/uefi-beyond1lte](https://github.com/AurexDev/uefi-beyond1lte) | G973F Mu/Linux experiment with separate DTB |
| [LineageOS/android_kernel_samsung_exynos9820](https://github.com/LineageOS/android_kernel_samsung_exynos9820) | Open Exynos9820 kernel |
| [Samsung Open Source](https://opensource.samsung.com/) | Manufacturer sources |
| [Arch Linux ARM](https://archlinuxarm.org/) / [KDE](https://kde.org/) | Userspace and graphical shell |
| [Microsoft Learn/WDK](https://learn.microsoft.com/windows-hardware/drivers/) | Official Windows driver documentation |

[Build](BUILD.md) · [Linux boot-route](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/linux/BOOT-ROUTE.md). Preserve specific file licenses and distinguish other authors' results from our own.

### Historical English overview (25 December; superseded by current status)

**Samsung-S10** is an experimental native Windows on ARM64 and Arch Linux ARM/KDE Plasma research project specifically for the Samsung Galaxy S10 **SM-G973F / beyond1lte / Exynos 9820**. It aims to provide an actual desktop operating system on the smartphone, with internal storage, display, input, networking, audio and compatible peripherals. This is not a finished release, a universal installer, or a claim that both operating systems boot on our device.

The project has 111 numbered UEFI development builds and 124 recorded compilation runs. UEFI display, internal storage access and a signed Windows boot-manager preflight were observed on the test phone. A separate verified Windows 11 Pro ARM64 23H2 image and an Arch ARM KDE root filesystem have been prepared offline. A target-matched Linux kernel, DTB and initramfs are undergoing integration and compatibility checks. **At the time of this historical overview, operating system kernel/desktop boot was unverified on this particular phone.**

Our test phone has damaged USB-C CC lines and an inoperative cellular modem. Those are device-specific limitations, not a statement about all Galaxy S10 hardware. Source provenance, compilation records, isolated tests, and exact-device hardware evidence are maintained independently. See [HISTORY.md](HISTORY.md), [SOURCE-INDEX.md](SOURCE-INDEX.md), [DRIVERS.md](DRIVERS.md) and the separate [Linux branch](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/linux).

---

**Keywords:** POCKETNEX, Pocket Next, Samsung Galaxy S10, SM-G973F, beyond1lte, Exynos 9820, Windows on ARM, Windows 11 ARM64, UEFI, Project Mu, Arch Linux ARM, KDE Plasma, native Linux on phone, device tree, UFS.

## Linux checkpoint v5: actual results, not just installation (historical)

- Manual orientation and landscape lock/wake verified; initial SDDM vertical with artifacts, 225% scaling. EN/RU and enlarged buttons/keyboard prepared physically; ARM qmllint eight exact source/candidate items exit 0, not greeter runtime. Dolphin double-tap patch 12 tests PASS; full application then not built and hardware fix not confirmed.
- 22.7-second video showed menu transition ~0.2–0.3 s **after visible start**, jerky scrolling, no substantial improvement noticed. Not FPS or exact touch latency. 20-second interactive audit prepared.
- v5 COMPLETE 4/4; reports plus display-ownership.txt/status.txt in `~/.s10-diagnostics/reports`. Three BT devices and display Power switching confirmed earlier. Wi-Fi regdb error resolved, exact CID absent from 15 historic logs, two stock variants; initialization unsuccessful then. Charging 5 V/~0.4 A, fast unconfirmed.
- 86 new signed apps/dependencies installed normally, Qk PASS and prior versions unchanged; individual app usage not all verified. Public lock retained; binaries omitted.
- **Panel failure:** one-time staged dock too small; edit controls/widgets above, camera still overlaps. Exact rollback pending then; archived source not for application. **Audio v2 failure:** mono hiss, stereo/physical very quiet; earlier RUNNING 100%/0 dB not sufficient. 150% software option is not proof of hardware volume gain.
- Plymouth signed package 512/512 Qk, new initramfs 19,620,604 bytes SHA-256 `11178895e464ab623d0c4034fd38e3f3f145ea29fd84db7aeeaf8db2c57ea853`; CPIO 1,108 entries, default BLS 10 s, three debug profiles retained. Startup lines still seen; graphic splash not established then. Static theme archived without private image.
- Guarded DECON module/DTB/BLS physically staged, not selected/activated at that point. Exact guard source preserved; no new mode/frequency/speed evidence.

[v5 archive](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/linux/native-kde-source/post-login-v5/) contains source and reports of unsuccessful candidates, not a universal installer. Private reports/artwork/OEM/binaries omitted.

**Exact original full historical README (immutable):** [main ed1c875](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/ed1c875/README.md). Original detailed tables and links preserved there.

</details>


