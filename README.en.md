<p align="center"><img src="https://raw.githubusercontent.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/3150d491c53babf2c3541372d21eadb278015f91/docs/assets/project-logo.png" width="144" height="144" alt="Galaxy S10 project logo"></p>

# POCKETNEX (Pocket Next) | Galaxy S10 Native Linux & Windows ARM64 — Linux branch • Arch Linux ARM & KDE Plasma

**Project author:** [pomsfgend / g2gb2b](https://github.com/pomsfgend)

![Device](https://img.shields.io/badge/Device-SM--G973F-16a34a) ![Architecture](https://img.shields.io/badge/Architecture-AArch64-2463eb) ![Linux](https://img.shields.io/badge/Linux-Arch%20ARM%20KDE-1793D1) ![Windows](https://img.shields.io/badge/Windows-ARM64%20research-0078D4) ![KDE](https://img.shields.io/badge/Desktop-KDE%20Plasma-1d99f3)

[![Contributing](https://img.shields.io/badge/Help-Contribute-2563eb)](CONTRIBUTING.en.md) [![Credits](https://img.shields.io/badge/Credits-Contributors-7c3aed)](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/main/AUTHORS.en.md) [![Sources](https://img.shields.io/badge/Source-Upstream-ea580c)](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/main/UPSTREAM.en.md)

**Language:** [English](README.en.md) · [Русский](README.md)

> **Current POCKETNEX guides:** [Beginner — installation and testing](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/main/BEGINNER-GUIDE.en.md) · [Developer — detailed component matrix, versions and help](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/main/DEVELOPER-GUIDE.en.md). This branch retains Linux v9 sources and historical records.

## About the project

**POCKETNEX (Pocket Next)** — native Arch Linux ARM/KDE and Windows 11 ARM64 research for the exact **Samsung Galaxy S10 SM-G973F (beyond1lte, Exynos 9820)**. The goal is to turn the smartphone into a compact desktop computer, without Android, virtualization or remote desktop.

The test board is AArch64, eight CPU cores, 8 GB RAM, 128 GB UFS, Mali-G76 and a 1440 × 3040 OLED. The selector offers separate diagnostic Windows/WinPE entries and a Linux route using a device tree; Windows needs an appropriate UEFI/ACPI handoff and native UFS ownership. Linux v9 boots into KDE; the Windows kernel has not booted. There is no public complete installer from stock firmware.

## Feature and driver status — 28 December 2026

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

## Installation, testing and bug reports

- [Try the PC build without flashing a phone](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/main/build/README.en.md).
- [Test an existing device installation and find its log](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/main/docs/installation/README.en.md).
- [Report a problem with the example and sanitized logs](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/main/REPORTING.en.md) · [Linux form](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/issues/new?template=linux-bug-en.yml) · [Windows/WinPE form](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/issues/new?template=windows-bug-en.yml).

## Development and useful links

Kernel, display, touch, audio, Windows/ACPI and documentation reviewers are welcome. [Developer start](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/main/START-HERE.en.md) · [Source map](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/main/docs/en/README.md) · [Open issues](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/issues) · [Feature and milestone ledger](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/main/PROJECT-PROGRESS.en.md) · [Build chronology](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/main/docs/wiki/Version-History.en.md) · [Windows/main branch](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/main/README.en.md) · [Handbook](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/main/docs/wiki/README.en.md) · [4PDA](https://4pda.to/forum/index.php?showtopic=1132543).

## Detailed reports by topic

<details>
<summary><b>Current technical evidence</b></summary>

## Current status of our own build — 27 December 2026

**Third physical P/W/L run (R3):** the selector, Linux v9 and KDE auto-rotation work; P and W remain diagnostic-only, with neither Windows nor WinPE kernel boot. Dolphin 26.12.0-1.1 was built and uploaded in CI #52102006108, then installed: single-tap selection works, but opening intermittently needs three taps. System Settings scrolling works with a slight delay. The SDDM/lock screen background still shows a white area after rotation; an observed logout led to power-off. PanVK and EasyEffects are installed, not confirmed functional. Wi-Fi signal −65 dBm and 650/130 Mb/s link rates are not Internet throughput. 2K playback works; HDR is not implemented. TWRP reported Fast charging, actual PD power was not measured, and Linux USB host was absent. The new background fixes remain source-only. **Offline only:** local v9-R3 kernel Image (39,430,656 B), 24/24 AA64 modules (1400/1400 imported CRCs), combined DTB (49,842 B), initramfs (19,955,564 B; seven hooks and 1,113 CPIO paths) verified. Independent [public GitHub candidate](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/actions/runs/52122651426) passed 24/24 modules, 1400/1400 CRCs, exact config and DTB; complete local source-tree equivalence is not proven. Plasma Keyboard 6.8.4-1.1 ARM64 package (329,904 B, four ELF, 16/16 dependencies, 562 archive members) built but unsigned; Dolphin 26.12.0-1.2 built and signed. [Passive diagnostics](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/linux/native-kde-source/post-login-v9/diagnostics/r3-passive-usb-power-review-20261227) reviewed offline. None of these new candidates have been installed or tested on the phone.

**Earlier offline update:** Dolphin ARM64 26.12.0-1.1: [GitHub CI #52099532838](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/actions/runs/52099532838) build and packaging passed; all 633 signed dependencies verified. Package upload skipped, package signature and device behavior unverified. Owner observed 2K playback and slight 4K stutter; HDR unverified. UFS R9: 49 offline tests, no hardware driver proof; full Mu #123 (63 PE) built; the subsequent coherent timer candidate completed full offline build RC0 (63 PE), not a hardware result. [Current chronology](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/main/docs/wiki/Version-History.md).

**EN:** Linux v9 boots KDE on SM-G973F. The second integrated P/W/L test confirmed corrected auto-rotation, Semco Wi-Fi (240.8 Mb/s download, 169.61 Mb/s upload; link rate 260 Mb/s), Bluetooth discovery and DECON/Panfrost with actual OpenGL ES 3.1. OLED brightness adjustment, no ripple, basic touch, manual orientation and ordinary charging were confirmed earlier. Physical resolution switching, maximum/overclocked GPU rate, Vulkan, Murata comparison and Bluetooth pairing remain unconfirmed. Audio, touch scrolling, UI at 225% and quiet boot/shutdown require the next integrated test.

</details>

<details>
<summary><b>Windows, UEFI and boot validation</b></summary>

**Windows / dual boot:** The Windows 23H2 image (~50 GB) was written and read back; the prior P/W/L selector responds, but Windows kernel/desktop and complete dual boot are unconfirmed. [UFS r8](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/main/experiments/20261227-native-ufs-r8/README.md): 254/254 host fixture tests (inherited). [PnP observation review](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/main/experiments/20261227-native-ufs-r8-pnp-review/README.md): actual WDK ARM64 compile-only RC0, separate 13-member COFF archive; no new runtime tests, linked SYS, real platform owner or device-level Windows PASS. [StorPort lifetime review](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/main/experiments/20261227-native-ufs-r8-resource-lifetime-review/README.md): actual WDK ARM64 compile + link RC0, analysis DLL only, not a driver. [ACPI FSYS1/PHY data review](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/main/experiments/20261227-acpi-fsys1-phy-data-review/README.md): actual iasl compile RC0, 4 ACPICA evaluations PASS, data-only, no PnP owner or power service. [FSYS1 clock consumer review](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/main/experiments/20261227-fsys1-clock-consumer-review/README.md): actual WDK ARM64 compile+link and separate callback fixture PASS; no actual shared clock provider, rail service or SYS. [FSYS1 shared provider core](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/main/experiments/20261227-fsys1-shared-provider-review/README.md): actual WDK ARM64 compile+link and separate integrated two-lease host fixture PASS; simulated backend only. [FSYS1 gate observation](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/main/experiments/20261227-fsys1-gate-observation-review/README.md): actual WDK ARM64 compile+link and separate simulated read fixture PASS; no writes, actual owner or SYS. [Integrated preboot FSYS1 review](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/main/experiments/20261227-fsys1-preboot-integrated-review/README.md): full U-Boot ARM64 link and G973REV EFI build RC0, 34+40 host tests PASS; hardware mode unknown, no launch. [WinPE check-only review](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/main/experiments/20261227-winpe-separate-preflight-review/README.md): ARM64 EFI build RC0, 36+42 host tests PASS, no StartImage or WinPE boot.

**Historical first selector:** P/W/L responded in the earlier selector, duplicate redraw observed. P accepted BootMgr via normal LoadImage only (largest conventional RAM ~498 MiB; then-current WIM+SDI above the lower-bound capacity, ACPI absent); W recognized expected partitions but lacks verified GIC/platform owner; L reached Linux v9 login, sensor orientation wrong by 180°. New isolated [redraw correction](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/main/experiments/20261227-g973f-selector-redraw-review/README.md) compiled RC0, 78 host cases PASS; not physically verified at that earlier point. No Windows or WinPE boot.

**Second physical P/W/L test:** Menu and Linux work; Windows EFI admission and WinPE memory lower-bound checks establish preflight only. No actual WIM/Windows kernel/desktop boot. ACPI/GIC and native UFS ownership remain unresolved. [ADK26100 source review](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/main/experiments/20261227-adk26100-W-precheck-review).

</details>

<details>
<summary><b>Graphics, video and packages</b></summary>

**Latest offline milestones:** Mu #123 full image built (63 PE), quiet U-Boot linked; no new boot claim. MFCv13 linked as an external ARM64 `.ko` (3,920,296 bytes, exact v9 vermagic, BTF, 122/122 CRC, SHA-256 `33e5cd05b3e8cf8328c12c3e83329f47d87a9083b57a2622ae2dec7ea8c252c8`); exact stock HWC2 firmware extracted and verified locally, disabled DT candidate compiled. Decode on our board is untested; firmware and binary are not distributed. [Primary MFCv13 source](https://github.com/omnipha/linux-samsung-s10-exynos9820/tree/f8041259983f16101087ac39fad4cf1fed0bd948). [DECON review patch2](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/06341a509ac35f09d9b5574f98f78329a464b4ec/graphics/decon-v9-modeset-review-20261227) linked with exact v9 ABI (111 CRC), no physical 1080×2280 switch; two signed PanVK packages acquired, Vulkan not tested on the phone. EQ15 packages prepared; Dolphin ARM64 CI build passed, package was not uploaded in that earlier run; Writer awaits build.

</details>

<details>
<summary><b>USB, radio and peripheral reviews</b></summary>

**Separate healthy donor board:** Stock Android 13: 50/50 state observation samples, two dock unplug/replug cycles, DFP host + sink, USB power, mouse and recovered 1080p60 HDMI confirmed. This is not evidence of operation without CC, native Linux/Windows USB/HDMI, or the damaged main board. [USB2 extcon candidate and passive report](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/7441d2559e9b2e1ef8fd73bc814beaf059c71701/usb/normal-dock-role-review-20261227): 6 offline fixture tests, not activated.

**Additional offline checks:** [Mu TimerDxe](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/main/experiments/20261227-mu123-timer-component-review) — 2 ARM64 component links, 5 getter fixtures; not full BOOT. [MAX77705 stage10](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/linux/usb/stage10-provider-error-review-20261227) — 18/18 mocked tests, selected object only; inactive. [MFCv13 closure](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/linux/media/mfc-v9-closure-review-20261227) — 5/5 exact ABI modules; hardware V4L2 not run. [EQ/PanVK preflight](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/linux/userspace/package-preflight-review-20261227) — 17 archives, 2485 paths, 16 tests, LSP 1.2.38; no install. [OSK classifier](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/linux/userspace/osk-protocol-review-20261227) — 17 synthetic cases; not a fix or live session.

**Development:** [Verified bootstrap](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/main/build/verified-checkpoint.md) — five host-test groups and both pinned branches checked. Not a complete OS installer. [Milestone ledger](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/main/PROJECT-PROGRESS.md) · [4PDA](https://4pda.to/forum/index.php?showtopic=1132543).

</details>

<details>
<summary><b>Device observations and historical milestones</b></summary>

## Current evidence — 27 December 2026

- #120 was written and byte-verified, but failed in SecurityStubDxe before the common menu. No R120 TXT/BIN pair appeared. Verified U-Boot was restored; Linux v9 then booted. Semco Wi-Fi found networks and connected (owner-confirmed); DECON and Panfrost were active per report. The owner observed no display ripple and improved performance. CPU6/trip2 binding was confirmed; full load testing and native resolution switching are still unconfirmed.
- Auto-rotation, full speaker volume and global touch gestures did not pass. The logo appeared between visible technical output. Windows #41 (~50 GB) remains intact; Windows has not booted.
- #121 with the standard crypto provider built (63 PE) and was physically written with exact BOOT readback; Recovery, GPT, BCD/WBM unchanged. It passed the earlier failing SecurityStubDxe stage but stopped with a fatal UfsDxe address translation error before the menu; no R121 logs. Neither OS booted via #121.
- #122 is an **offline-only** checkpoint. TWRP checks: GPT and Recovery unchanged; ESP 218 files, three expected differences; ext4 e2fsck RC0; Windows #41 full SHA-256 matched. Standard image verification retained, EDK2 RC0 (63 PE, FD 2 MiB), 11 source files verified after build. Contract test counts: UFS/board selector/bounded errors/BlockIO 36, memory preflight 13, explicit selection 13 and fixture PASS. #122 was not flashed or ready for device testing. Open: DT/RAM validation in one boot, Windows UFS ownership and standard EFI admission.
- Subsequent fixes are preparation, not hardware PASS: global mouse emulation disabled while retaining the Dolphin double-open setting and camera-safe inset, signed sensor package reinstalled, version-bounded module start, starting volume 50% and conditional BLS audio profile, Plymouth screen debug disabled. KWin 3.2 initial CI HTTP 404 was before compilation; free retry [CI #7](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/actions/runs/52013862223) SUCCESS, 62 ELF / 2,309 files. Package installation/readback 2,309/2,309, zero changed, 63 dependencies checked; corrected opt-in enabled. Touch, keyboard and scroll behavior remain to be tested.

## Historical Linux milestones

The original dated reports below retain their data, tables, exact checksums and source links. Ten primary preparation/first-boot milestones were completed, including authenticated Arch ARM rootfs, extraction/metadata, ext4 checks, 594/594 KDE packages and signatures, exact kernel/DTB, corrected kernel/initramfs, rootfs/EFI transfer, and verified KDE desktop login. They are not an overall device readiness percentage.

- Hardware observed: eight CPU cores and ~7.2 GiB RAM; native KDE desktop at 60 Hz, touch and login, Panfrost render/DRM; both speakers produce sound but earlier levels required work. Microphone, complete charging modes, cameras, GNSS, USB/dock, sensors, power management and sleep require their individual evidence. Bluetooth scan saw three devices; display power button off/on passed. Wi-Fi history progressed from missing firmware and initialization failure to owner-confirmed Semco connection in v9 (latest outcome above).
- Official post-login packages and diagnostic checkpoints v2–v4 installed/checked separately; the diagnostics save local reports. Sound, touch, charging and interface adjustments are not hardware PASS simply because their files were installed.
- Latency audit: earlier animation and blur adjustments did not resolve lag by user report. Idle CPU 3.0→2.8%, iowait zero; devfreq 156–433 MHz, idle samples only initially. Later active measurement and display ownership findings remain in dated record. FPS was not inferred from user video alone. Subsequent DECON activation explains improved presentation observed in v9, but actual native mode switching and full load scores remain outstanding.
- v5/v6: manual orientation and landscape lock/wake verified; initial SDDM vertical with artifacts, enlarged controls and EN/RU keyboard prepared. Signed stress/glmark2 tools were installed, but actual benchmark results unavailable. The early SSP sensor module and disabled DT candidates were offline-only. v6 diagnostic completed 5/5, and the owner did not see Plymouth graphics despite successful service logs.
- v7/v8: historical diagnostic updates, guarded display/thermal candidates, gesture/camera-safe layout tests, sound fixture and firmware evidence were prepared independently. Their counts and source references remain below. KWin candidate testing, audio listening, actual load results and Windows ownership were not established at those historical stages.
- Equal partition preparation was physically verified later: 49,999,249,408 B Linux, 50,000,297,984 B Windows; 39 other entries preserved byte-exact and header/entry CRCs PASS. Linux v9 subsequently ran via restored U-Boot; current dual-boot progress and limitations appear at the top.

- v9: matching Image, initramfs, 24 modules / 1400 CRC checked. Profiles staged but initially inactive; ESP 214 retained files, six firmware A/B paths read back. KWin 6.8.4 package 2309 files, 63 dependencies checked; gestures initially untested. Equal Linux/Windows geometry recorded separately, later actual result above.
- v8: touch/drag and camera safe-area patches apply/reverse, 15 gesture and 11 geometry tests PASS (4 orientations, 7 invalid inputs); full KWin initially pending. v7 diagnostics 6/6 found serial console and forced Plymouth text mode. CPUCL2 max_state11 and missing trip2 binding, two inactive candidates, trips/OPP unchanged. Guard 10/10 PASS; no actual benchmark. 19.067-second speech WAV byte-verified, listening pending then. Windows 50 GB built offline, common U-Boot compile/link RC0 and 15 synthetic tests; Windows provider/UFS ownership absent then.

</details>

<details>
<summary><b>Build audit and v9 integration history</b></summary>

## Clean historical baseline builder audit — 26 December

The locked cf43 Linux / dec4927b U-Boot baseline is separate from the historical 26 Dec v9/#120 physical kit. Signed Arch base and 594/594 packages verified, source 32/32 exact Git blobs. Clean kernel compile with 22/22 modules PASS; reference Image differs in 95 bytes, fully accounted for by build IDs, timestamp and initramfs epoch metadata (not bit-identical). Local offline U-Boot clean compile PASS; reference Android BOOT differs in 29 bytes: build date, FIT timestamp and derived header hash (not bit-identical). Optional fixed-metadata source-only proposal and focused fixture tests PASS; independent second full build and compat-vDSO target not run. Full isolated rootfs transaction deferred due to disk capacity; no hardware acceptance claim and no changes to original builder. [Public source/proof review](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/linux/builder/reviews/clean-baseline-20261226).

## 26 December — v9-integrated kernel

[Native KDE v9 checkpoint](native-kde-source/post-login-v9/README.md): `7.2.0-rc2-gcf43bd497a47-fhandle-s10v9`, 24/24 ELF modules, 1400/1400 CRC. Initially placed 26 December; Linux v9 booted 27 December via restored U-Boot.

</details>

<details>
<summary><b>Target hardware and boot architecture</b></summary>

## 1. Purpose and hardware limits

| Parameter | Project data |
|---|---|
| Model | SM-G973F Samsung Galaxy S10 Exynos |
| Codename | beyond1lte |
| SoC | Exynos 9820 ARM64 |
| RAM/UFS | 8 GB / 128 GB |
| Screen | OLED 1440 × 3040, Y771 touchscreen |
| GPU | Mali-G76, Panfrost/Mesa |
| Networking | BCM4375 Wi-Fi and Bluetooth |
| Audio | Exynos ABOX/Cirrus, speakers/mics |
| Power | Samsung ACPM/MFD S2MPS19, MAX77705 |
| USB-C | CC1/CC2 damage limits role/DP negotiation |
| Modem | Faulty and excluded |
| Cameras | Three rear targeted; front absent |

Not intended for S10e, S10+, or Snapdragon. Common SoC does not establish interchangeable board, panel, power or USB resources.

## 2. Boot architecture

```mermaid
flowchart TD
    A["U-Boot · Linux-first"] --> B["EFI entry"]
    B --> C["Image · DTB"]
    C --> D["Initramfs"]
    D --> E["UFS · ext4"]
    E --> F["Arch · systemd"]
    F --> G["SDDM"]
    G --> H["KDE Plasma"]
    H --> I["Peripherals"]
```


This Linux-first U-Boot path reached KDE physically: ordinary EFI, exact kernel/DTB/initramfs and UFS ext4. Earlier Mu #111 confirmed UFS/FAT reads, not complete Linux launch. Common Windows/Linux route remains a separate investigation.

## 3. Actual results — 25 December (historical)

| Milestone | Artifact / result | State |
|---|---|---|
| Rootfs authenticity | Original Arch ARM archive GPG verified | PASS |
| Extraction | 35,290 files preserving metadata | PASS |
| Base ext4 | 8,589,934,592 B; e2fsck, ACL/xattr and SHA256 | PASS |
| KDE packages | 594/594 official archives, signatures and hashes | PASS |
| ARM64 preparation | Isolated QEMU userspace, normal pacman | PASS |
| KDE installation | 455 new, 75 upgraded, 64 current; 594/594 exact versions, 618 total | PASS |
| Final ext4 | 12,884,901,888 B logical, 4,670,926,848 B allocated | PASS |
| Exact kernel and DTB | Linux 7.2.0-rc2-gcf43bd497a47, 22/22 matched modules | Offline PASS |
| Minimal initramfs | Diagnostic RAM-only, no disk mount | Offline PASS |
| System initramfs | 15,784,144 B, standard mkinitcpio systemd/udev/ext4/fsck | Offline PASS |
| Exact config | CONFIG_FHANDLE and EXPORTFS enabled; source, LLVM21.1.8/pahole1.32 | Compile PASS |
| Corrected kernel | Linux 7.2.0-rc2-gcf43bd497a47-fhandle, 22/22 matched modules | Offline PASS |
| DTB | Published exact DTB matched; separate modem-disabled DTB | Offline PASS |
| Matching initramfs | New 15,425,558 B, contents/module versions checked | Offline PASS |
| Linux rootfs and EFI | 12 GiB + 6 EFI files written, hashes/GPT checked | Physical prep PASS |
| Initial U-Boot | UFS OCS 7 before EFI read | Historical FAIL |
| Linux-first U-Boot | BOOT SHA-256 `9b7904b4cb8075f9c6c1c04126dce778e41fd3ebb307418a0f3f72c573eced46`, ESP #37 and Linux ext4 #39 boot | Hardware PASS |
| Native KDE | Kernel, systemd, SDDM and user login on device | Hardware PASS |
| Peripherals | 8 CPU, ~7.2 GiB RAM, 60 Hz, Panfrost, touch; others separately | Partial hardware |

### Prepared filesystem

KDE Plasma 6.8.4, KWin 6.8.4, SDDM 0.21.0, Mesa 26.3.3. NetworkManager/systemd-resolved/SDDM enabled, ModemManager disabled. Package cache separate, signature/free-space controls retained. Original rootfs preserved; 594 versions, 618 pacman DB directories, 10 ACL/xattr records; e2fsck passed. Final ext4 SHA-256 `2210ece35ed8f6ebad260b38ccda596837f4104c4536674603dc151cac4341e0`.

### Kernel, DTB and initramfs

[Exact release](https://github.com/omnipha/linux-samsung-s10-exynos9820/releases/tag/beyond1lte-kernel-cf43bd497a47), commit `cf43bd497a4775d2adc996d1a97f0af552e5874c`: original Image 39,363,072 B, DTB 46,444 B verified, modules same release. System initramfs built with mkinitcpio 41-4 and systemd 262.3-1, SHA-256 `ab206e020427eeff1cdb2f8ce0622788c4ddfcf8d6e1fad076ced207bf8024d6`; PID1, udev, fsck.ext4/root transition included, UUID mount generator synthetic verified. Later matching archive really booted UFS.

Original kernel config lacked CONFIG_FHANDLE required by [systemd v262.3](https://github.com/systemd/systemd/blob/v262.3/README). Exact source/config retained; LLVM 21.1.8 and pahole 1.32 retained config with FHANDLE and standard EXPORTFS dependency; compile RC0, [result](KERNEL-FHANDLE-RESULT.md).

### DTB findings

#111 had different platform tree (UFS, compatibles, links). DTB within firmware container does not establish handoff. Separate Linux-first U-Boot passed exact tree; common Mu path remains independent. Modem-disabled variant preserved without replacing original or reserved memory. [Boot-route](BOOT-ROUTE.md).

</details>

<details>
<summary><b>Peripheral and driver evidence</b></summary>

## 4. Peripherals: goals and evidence

| Component | State of our build | Next evidence |
|---|---|---|
| UFS | ext4 #39 booted via U-Boot/EFI | Stability/throughput |
| Display | KDE 60 Hz | Brightness/rotation/sleep/modes individually |
| GPU | Panfrost/DRM observed | Performance, stability and power |
| Y771 touch | Owner confirmed touch; SDDM Breeze Qt OSK login | Gestures/stability |
| Wi-Fi | OEM bin/CLM read back, Semco scan/connect and 5 GHz 240.8/169.61 Mb/s verified v9 | Murata pending |
| Bluetooth | OEM HCD/readback and separate initramfs | Discovery confirmed; pairing/transfer pending |
| Sound | Both speakers audible but quiet; mic listed | Route/volume and recording |
| Battery | UI/readings need correction | Power metrics/temperature |
| USB | Separate hardware test | CC/dock limits |
| HDMI/DP | Native output unproven | Separate direction |
| Cameras | Exact models/references studied | External single frames; full video unverified |
| GNSS/sensors | Separate tests | Lawful components and observed hardware |
| Modem | Excluded | Separate donor if needed |

[Main driver matrix](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/main/DRIVERS.md). External reports do not establish our PASS.

</details>

<details>
<summary><b>Branch structure, source history and credits</b></summary>

## 5. Branch structure and history

| File | Contents |
|---|---|
| [STATUS.md](STATUS.md) | Current result and ten initial milestones |
| [BOOT-ROUTE.md](BOOT-ROUTE.md) | Primary source, boot path, DTB and compatibility audit |
| [HISTORY.md](HISTORY.md) | Rootfs, KDE, package work and tests |
| [ROADMAP.md](ROADMAP.md) | Next stages and automated build |
| [BUILD.md](BUILD.md) | Documented offline operations |
| [UPSTREAM.md](UPSTREAM.md) | Upstream projects and exact refs |
| [LICENSES.md](LICENSES.md) | Distribution terms |
| [REPOSITORY-TOPICS.md](REPOSITORY-TOPICS.md) | Search topics |

Earlier 111 diagnostic UEFI builds stored separately; [current chronology](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/main/docs/wiki/Version-History.md); [main history](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/main/HISTORY.md), [source index](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/main/SOURCE-INDEX.md), [recovered checkpoints](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/main/SOURCE-RECOVERY.md). Offline Linux image is not another confirmed physical UEFI build.

## 6. Roadmap

- Kernel, DTB, matched modules and initramfs executed; [build output](KERNEL-FHANDLE-RESULT.md) and [source deltas](native-kde-source/).
- Record working Linux-first boot and preserve configuration.
- Continue peripheral tests, radio NVRAM for second profile, sound, charge and other drivers.
- Separate common selection for two filesystems, retaining working Linux.
- Stability, sleep, charging and dock on corresponding hardware.
- Reproducible automated build developed following confirmed native boot; independently verify installer, dependencies, exact model/partition selection.
- Preserve exact source/config/artifact/hash and validation history.

Installer is not ready. Linux-first U-Boot booted kernel, ext4, systemd and KDE. [Historical visual diagnosis](uboot-visual-diagnostic/README.md). Automated builder and dual boot remain separate.

## 7. Authors, upstream and licenses

Project author/maintainer [pomsfgend / g2gb2b](https://github.com/pomsfgend). Thanks to upstream projects:

- [Omnipha](https://github.com/omnipha/linux-samsung-s10-exynos9820/tree/cf43bd497a4775d2adc996d1a97f0af552e5874c): exact kernel/DTB revision.
- [butztill/s10-linux](https://github.com/butztill/s10-linux/tree/d8135b2465b3a9f1c0e7f1f6be71451ad185b303): G973F results, Plasma Mobile.
- [chiffathefox/U-Boot](https://github.com/chiffathefox/u-boot/tree/dec4927b4ad5b789b0854050096fc80250627de7): Exynos research launch.
- [pmaports](https://gitlab.postmarketos.org/postmarketOS/pmaports), [ztOS](https://github.com/x13alx/ztOS-beyond1lte/tree/f7c94c863513b10ae1e17716c87fafe03ca2fcd8), [AurexDev](https://github.com/AurexDev/uefi-beyond1lte/tree/8a2741bae5ed30af89421e1426cfef162e1e0411): separate references.
- [Arch Linux ARM](https://archlinuxarm.org/), [KDE](https://kde.org/), [TianoCore](https://github.com/tianocore/edk2), [Project-Silicium](https://github.com/Project-Silicium/Mu-Silicium).

Original references are not claimed as our own. [Upstream](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/main/UPSTREAM.en.md) / [licenses](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/main/LICENSES.en.md) / [AI assistance](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/main/AI-ASSISTANCE.en.md).

</details>

<details>
<summary><b>Reproducible build</b></summary>

## Reproducible Linux build

[Builder and pinned dependencies](linux-autobuilder/README.md) · [build recipe](linux-autobuilder/BUILD-RECIPE.md): 32 files, 594 package archives and 618 expected installed packages. Actual source, signature and hash verification preserved. Separate clean build evidence in [builder review](builder/reviews/clean-baseline-20261226).

</details>

<details>
<summary><b>Historical user diagnostics</b></summary>

## Historical post-login diagnostics, v3–v8

- Signed alsa-utils 1.2.16-1 (121/121) and plasma-keyboard 6.8.4-1 (559/559), KWin InputMethod and VirtualKeyboardMode=1; original configs retained.
- Earlier BT HCD build 0173/hci0 appeared; BlueZ initially absent. Wi-Fi firmware/CLM found, dongle init failed; NVRAM unknown then. Panfrost active. Six signed packages: wireless-regdb 2026.09.03-1, iw 6.17-1, bluez and bluez-utils 5.88-1, bluez-qt 6.33.0-1, bluedevil 1:6.8.4-1, 736/736 files and service links checked. [v3 source](native-kde-source/post-login-v3/). New BT/regdb initramfs 15,571,011 B SHA-256 `8bbd7e69a80f44ca1eb13ca5fc813319f9ea6b6a86e289e868a9cad2c077c2fa`, regulatory.db signature checked.
- BT scan 3 devices, Power off/on PASS; lower speaker louder after test, earpiece quiet; mic unverified. Diagnostic v4 moved to local hidden folder; 3-report/no visible-temp mocks passed. KScreen 6.8.4-1 / kimageformats 6.33.0-2 434/434 files; ARM qmllint 6.12.1 four exit 0 same warnings. Native DECON f804 source produced ARM64 .ko 630,152 B SHA-256 `8b445254889c3abcec743be894900957a197e1af7117a8a8c9668291075cc42c`; ABI matched, disabled DT compiled; inactive then.
- Latency: animation 1→0.5 and blur loaded/active→false did not solve lag, idle CPU 3.0→2.8%, iowait 0→0, GPU 156–433 MHz range (four idle samples 156 MHz). Later interactive 20.061 s: idle CPU 1.93%, menu 6.81%, app 4.77%, scroll 6.13%, overall peak 17.63%, single-core peak 41.58%; GPU 156 initially, then 433/325 MHz. Scanout ownership before native DECON was simpledrm; later physical DECON result supersedes.
- v5 COMPLETE 4/4; manual rotation and landscape lock/wake verified; SDDM portrait/artifacts, 225% scaling; EN/RU larger controls/keyboard prepared, eight ARM qmllint exit0. Dolphin double-tap patch 12 tests PASS; 22.7 s video menu transition 0.2–0.3 s after visible start, not touch latency/FPS. 86 signed apps/dependencies Qk PASS. Panel dock shrank, edit/widgets appeared and camera overlap remained; mono hiss, quiet stereo; 150% software volume not hardware gain. Plymouth 512/512 Qk, initramfs 19,620,604 B SHA-256 `11178895e464ab623d0c4034fd38e3f3f145ea29fd84db7aeeaf8db2c57ea853`, CPIO 1108, default 10 s and three debug profiles; visible logs remained. [v5 source](native-kde-source/post-login-v5/).
- v6 panel rollback exact Panel22 width/225%; candidate top layout staged. Audio rollback previous mono/stereo unity, physical default98%, no physical gain increase. Quiet U-Boot 958,464 B SHA-256 `1a5d62aa0886db71e6520b3928307911b83bb01e4ab5374527b72670f159b0e7`, BOOT readback PASS. Wayland SDDM staged with X11 rollback, manual OSK / optional Writer launcher. Signed stress1.0.7-3 and glmark2 2023.01-2 175/175; no benchmark/FPS/temp. Native433 cap retained. SSP 711,152 B ARM64 compile/disabled DT only, not confirmed USI16 provider/board/IIO. Equal geometry offline Linux49,999,249,408 B/Windows50,000,297,984 B, real GPT unchanged then. [v6 source](native-kde-source/post-login-v6/).
- v7 reports 5/5, graphical splash absent despite successful Plymouth service; v7 six stages shutdown/thermal physically prepared. SDDM central stack above footer ARM qmllint 0 errors/72 same warnings. ButtonVeryLarge standard. Landscape panel size unwanted; compact thickness92→46 and existing tray visibility only. Two thermal DT candidates compile PASS, CPUCL2 bind -22, trips/OPPs unchanged, inactive; GPU433 remains. Windows route/ACPI compile-only then. [v7 source](native-kde-source/post-login-v7/).
- v8 consolidated source archive preserves measured evidence. [v8 source](native-kde-source/post-login-v8/).

Exact original historical README (all details, hashes and source links): [linux 5cc3391 immutable original](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/5cc3391/README.md). Each archived report retains original date; latest status at top supersedes earlier pending results.

</details>


