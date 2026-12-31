# POCKETNEX — detailed driver and integration inventory

[Русский](DEVELOPER-GUIDE.md) · [Home](README.en.md) · [Report a result](REPORTING.md)

Updated 31 December 2026. **SM-G973F / beyond1lte / Exynos 9820, 128 GB UFS, 8 GB RAM.** This is an inventory of required and optional components, not a completion percentage. Linux v9 reached KDE on the previously prepared test board. Windows/WinPE did not reach the kernel on our board. The latest experimental candidates have NOT been tested on the phone. Other S10 models or storage capacities are not automatically compatible.

## Builds and branches

| Build | Source / evidence | Verified | Remaining |
|---|---|---|---|
| v9, historical working baseline | linux/native-kde-source/post-login-v9, release 7.2.0-rc2-gcf43bd497a47-fhandle-s10v9 | Native KDE boot on prepared G973F | Clean installation from the new kit |
| v9-R3 / MCLK2 | [CI 52122651426](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/actions/runs/52122651426), [CI 52201510237](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/actions/runs/52201510237) | 24 AA64 modules and 1400 CRCs; separate from R3 hardware observations | New profile hardware test |
| DriverLab combined 7.3.8 | Lab candidate, exact kit not published | 46 AA64 modules, 2450 CRCs, two DTBs | Integration and boot |
| HW2 | [CI 52423927351](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/actions/runs/52423927351) | 58 AA64, 3086 CRCs, four DTBs, separate initramfs | Hardware test |
| HW2Plus | [CI 52429370946](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/actions/runs/52429370946), ci/beyond1-738-arch-lab-20261228, commit 778ad3a99a08d72ce1c2768bab52c6fa49b4c83e | 58 AA64, 3089 CRCs, four DTBs, separate initramfs | Hardware test |
| HW2P2 | Final source pack with BC1.2/mount matrix/DSC + audio and comparator; CI not run | 29/29 manifest SHA-256 and CRC PASS; source and isolated offline tests | Full Image, Module.symvers, initramfs and ABI |
| Windows/Mu | main/bootloader, main/components/acpi-standard-publisher, main/experiments/20261227-native-ufs-r8 | R128 offline 63 PE, R9 49 fixtures; UEFI diagnostics | Windows kernel, UFS and ACPI |
| Installer 1.1 | Lab TEST/INSTALL for Windows and Linux hosts | A16: both full 12 GiB virtual installs, 512 MiB ESP, readback/rollback PASS; 171 checks, 86 Windows GUI captures, six GitHub forms | Physical ADB/boot untested, pre-installed BOOT R3/ExtremeROM Recovery v2 required; A16 Linux x64 not launched natively. No release |
| Installer 1.1 A17 | Lab candidate, five preparation stages | A17: both Linux v9/HW2Plus tracks passed full virtual disk write/readback/rollback (26:38 and 21:08); 16 unsuitable BOOT/Recovery combinations rejected with unchanged disk, 110 Windows GUI captures, both EXEs launched. Five stock-device preparation stages added; real writes to #1–33 remain prohibited. R3 contains a nonzero remainder of previous BOOT; stock vbmeta compatibility is not established. Native Linux x64 launch unconfirmed (WSL/E_ACCESSDENIED). No handset connection or release. | Exact stock BOOT/Recovery/vbmeta, native Linux x64 and physical test |

Select a kit by its complete manifest: Image, DTB, initramfs, modules, SHA256, logs and matching disk layout. Do not mix ABI across versions. Lab code is published only after review; never claim it is a ready release.



<details>
<summary><b>All 11 GitHub branches — purpose and checkpoint commits</b></summary>

| Branch | Purpose | HEAD as of 30 Dec 2026 |
|---|---|---|
| [main](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/main) | UEFI/Windows, documentation and shared status | current documentation |
| [linux](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/linux) | Linux v9 baseline and KDE sources | `594dcce6652c` |
| [ci/beyond1-738-arch-lab-20261228](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/ci/beyond1-738-arch-lab-20261228) | HW2/HW2Plus experimental CI | `778ad3a99a08` |
| [checkpoint/driverlab-hw2-20261228](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/checkpoint/driverlab-hw2-20261228) | DriverLab/HW2 checkpoint | `93dcf61eb077` |
| [ci/r3-linux-candidate-20261227](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/ci/r3-linux-candidate-20261227) | v9-R3 rebuild, CI only | `7f8e28376237` |
| [ci/r3-mclk2-candidate-20261228](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/ci/r3-mclk2-candidate-20261228) | MCLK2 candidate, CI only | `038d4b3a9b8b` |
| [ci/existing-tray-osk-toggle-20261228](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/ci/existing-tray-osk-toggle-20261228) | Separate tray/OSK test | `296e5f93c7b1` |
| [ci/plasma-keyboard-height-33pct-20261227](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/ci/plasma-keyboard-height-33pct-20261227) | Separate keyboard candidate | `30a31f0f0995` |
| [ci/upstream-0860-reference-only-20261227](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/ci/upstream-0860-reference-only-20261227) | Upstream reference, not a release | `1d5e54e553e7` |
| [review/kwin-v9-native-touch-3.2](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/review/kwin-v9-native-touch-3.2) | KWin touch review | `dc19fc1e1ac4` |
| [review-readme-linux-ru](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/review-readme-linux-ru) | Documentation review, not a binary release | `bf191606dfe5` |

No release tags were present at the check. CI and review branches are not stable installation releases. Record the base commit, profile, ABI and test evidence for each new branch; preserve previous results.

</details>

## Evidence legend

**HW** — observed on our board, only at the stated level. **P** — partial hardware result. **CI** — compiled or checked offline candidate (not installed). **LAB** — isolated source, library, prototype or simulation, not a complete driver. **REF** — reference or standard interface, integration not confirmed. **?** — implementation or evidence not established. **EX** — excluded from current run. **N/A** — no separate component required for that OS. HW on baseline v9 does not carry over to HW2Plus. No verified drivers running in Windows because the kernel has not booted. P0 blocks boot, P1 basic functionality, P2 extended functionality.

<details>
<summary><b>1. Boot, SoC, platform (29 items)</b></summary>

| ID | Component / code | Linux: implementation and test | Windows/UEFI: implementation and test | Next test / help |
|---|---|---|---|---|
| B01 | Boot route, U-Boot, P/W/L | HW: L→KDE v9 | HW: diagnostic P/W, not OS boot | P0: repeat independently with log |
| B02 | ExtremeROM Recovery | HW: recovery used | HW: recovery return observed | P0: exact revision, normal transition and recovery |
| B03 | GPT primary/backup CRC, UFS LBA | HW: checked 50/50 GB GPT | HW: NTFS write and readback | P0: preserve factory partitions and verify rollback |
| B04 | ESP FAT32, EFI Boot Services | HW: Linux EFI/DTB | HW: EFI accepted Boot Manager; LAB EBS/flush | P0: stable handoff with accurate status |
| B05 | UEFI PE/COFF, DXE/BDS | REF: existing U-Boot | CI: diagnostic Mu R128 63 AA64 PE | P0: complete platform, first kernel boot |
| B06 | Exact beyond1lte Device Tree | HW: v9; CI: HW2Plus four DTBs | N/A: Windows uses ACPI | P0: matching DTB/kernel/initramfs/ABI |
| B07 | ACPI RSDP/XSDT, FADT/DSDT/SSDT | N/A: DT | LAB: tables/publisher, Windows acceptance not proven | P0: validate AML and tables visible to Loader |
| B08 | MADT GICC/GICD, GICv2 | HW: Linux boot; no independent IRQ test | LAB: Mu/GIC, BSP owner unresolved | P0: IRQ routing and normal ownership |
| B09 | GTDT, ARM arch timer | HW: basic Linux operation | LAB: Mu 26 MHz diagnostic | P0: Windows kernel timer and IRQ |
| B10 | Memory map, DMA, UEFI allocation | HW: Linux desktop | LAB: RAM/page-table diagnostics, EBS not finished | P0: contiguous WinPE memory, correct Boot Services exit |
| B11 | CPU SMP, topology, hotplug | HW: Linux, all cores under load unproven | REF/LAB: ACPI CPU topology, no boot | P0: CPU online count/load/IRQ affinity |
| B12 | CPUFreq/OPP, three clusters | CI: DriverLab/HW2Plus, no hardware sweep | ?: complete processor/power driver | P1: stock frequency map and thermal stability |
| B13 | CPUidle, PSCI, suspend/resume | ?: complete sleep cycle | REF: Windows power contract, not integrated | P1: sleep/wake, device retention, consumption |
| B14 | CMU/CCF/QCH clocks | CI: HW2Plus MFC/provider fixes | REF: OEM clocks; Windows provider unproven | P0: clock dependencies and runtime PM |
| B15 | Power domains, genpd | CI: domain adaptation | ?: Windows provider | P0: domain on/off and feedback |
| B16 | ACPM IPC/exynos-speedy | REF/HW: basic Linux platform | LAB: ACPM/ACPI mapping, no complete provider | P0: PMIC IPC normal contract |
| B17 | PMIC S2MPS19, MFD/regulators | REF/HW: baseline works, telemetry separate | LAB: battery/resources, no integrated driver | P0: supplies and real errors |
| B18 | HSI2C controller, I2C/SPB | HW: Linux input; CI isolated candidates | LAB: ARM64 HSI2C SYS, no hardware test | P0/P1: resources, IRQ and exact bus transactions |
| B19 | GPIO/pinctrl, IRQ mapping | HW: basic devices, pinctrl matrix unverified | REF: ACPI GPIO resources, not integrated | P0: map real pins and IRQ |
| B20 | SysMMU/IOMMU, DMA mapping | CI: HW2Plus guard; MFC closure | LAB: resources/approaches; Windows DMA unproven | P0: DMA ownership and fault logs |
| B21 | Thermal zones/trips/fanless policy | P: v9 observations | ?: Windows thermal integration | P1: sensors and throttling under load |
| B22 | RTC, clocks, alarm | ?: no separate result | ?: | P2: time after power off and wake alarm |
| B23 | Watchdog/reset/poweroff | P: shutdown instead of logout observed | HW: manual reboot/return, no OS | P1: correct shutdown/restart/wake |
| B24 | UFS controller/PHY, power/clock | HW: Linux rootfs | LAB: UFS R9, 49 offline tests; PHY bounds/ownership unresolved | P0: normal StorPort lifecycle, real controller/PHY handoff |
| B25 | UFS BlockIO cache flush | HW: filesystem works, durability unmeasured | HW: UEFI read; LAB FlushBlocks DEVICE_ERROR | P0: correct flush/sync cache/queue |
| B26 | Storage ext4 | HW: v9; CI/LAB clean ARM64 rootfs | N/A for Windows NTFS | P0: e2fsck, clean install boot |
| B27 | NTFS/MSR/WinRE | N/A for Linux root | HW: image readback, kernel not booted | P0: Windows real read/write and recovery |
| B28 | WinPE WIM/SDI RAM boot | N/A | LAB: PowerShell scenario parses, WinPE not booted | P0: independent WIM build, valid RAM, kernel log |
| B29 | ACPI enumeration/INF SYS CAT | N/A | LAB: individual SYS/INF and tests, full package unproven | P0: normal hardware IDs/package, not G970F transplant |

</details>

<details open>
<summary><b>2. Display, graphics, multimedia, input (23 items)</b></summary>

| ID | Component / code | Linux: implementation and test | Windows/UEFI: implementation and test | Next test / help |
|---|---|---|---|---|
| D01 | DECON display controller | HW: image, R3 no ripple observed | HW: UEFI GOP; Windows output ? | P1: modeset/commit and normal handoff |
| D02 | DSIM/MIPI DSI, D-PHY | HW: internal Linux display, interface not independently measured | REF: internal OLED | P1: link state, wake |
| D03 | OLED panel initialization/reset/ESD | HW: image; P: earlier artifacts | REF: GOP only | P1: predictable initialization and recovery |
| D04 | DSC encoder/PPS, DPP scaling | LAB/CI: OEM C + header and patch 0003; two ARM64 W=1 objects, zero reported error/warning lines; mock switching/rollback PASS | ?: integration | P1: full kernel link, physical mode switching |
| D05 | 1440×3040 60 Hz | HW: native image; actual refresh separate | ?: Windows | P1: physical mode, not KDE scale |
| D06 | 1080×2280 60 Hz | LAB/CI: patch 0003 DSIM/DECON/DSC/DPP, opt-in; mock return/panel failure PASS; not tested on phone | ?: | P2: physical switch and return |
| D07 | 30–90 Hz / extra refresh rates | ?: no implementation/measurement | ?: | P2: documented modes, physical confirmation |
| D08 | Brightness control | HW: adjustable, full range unmeasured | LAB: separate candidate/panel data | P1: full range/resume |
| D09 | Color management/HDR | P: incorrect HDR image; no complete system HDR | ?: | P2: HDR signal/tone mapping, browser/video |
| D10 | Mali-G76/Panfrost DRM | HW: OpenGL ES 3.1 | LAB: WDDM components, not complete driver | P1: real 3D/stability/performance |
| D11 | GPU DVFS/MIF reserve | CI: HW2Plus retains MIF guard, frequency untested | ?: | P1: stock 156–702 MHz OPP, counters/load |
| D12 | Mesa PanVK Vulkan | P: installed, actual operation unproven | ?: Direct3D/WDDM | P2: Vulkan device/features, rendering test |
| D13 | MFCv13, s5p-mfc/V4L2 | CI: clock/alias/IOMMU; 122 CRCs earlier candidate | ?: Windows codec stack | P1: real H.264/HEVC hardware decode |
| D14 | 2K playback | HW: visible result | ?: | P1: dropped frames and actual decode path |
| D15 | 4K playback | P: slight stutter | ?: | P2: hardware decode and measured losses |
| D16 | Y771 touchscreen, firmware | HW: basic touch | LAB: parser/HID ARM64 SYS, HSI2C10 integration missing | P1: multitouch, coordinates, latency |
| D17 | Power/volume keys | P: Power toggled display | HW: UEFI/Recovery buttons; Windows ? | P1: power, volume, long press |
| D18 | KWin/libinput gestures | P: Settings scroll, other apps incomplete | ?: HID gestures | P1: swipe without selection or mouse emulation |
| D19 | Dolphin/KDE touch interaction | P: 1.1 selects on single, sometimes triple to open; CI 1.2 | N/A | P1: double tap, scroll, multi-select |
| D20 | On-screen keyboard | P: icon sometimes opens settings; CI candidate package | ?: Windows OSK | P1: EN/RU, size, focus, tray |
| D21 | Desktop/KScreen rotation | HW: KDE autorotation | ?: | P1: all four orientations |
| D22 | SDDM/lockscreen geometry | P: white area after rotation | ?: | P1: background, centering, cutout |
| D23 | Plymouth/early console splash | P: logo with text before/after | HW: UEFI GOP, Windows ? | P2: logo-only view with logs retained |

</details>

<details open>
<summary><b>3. USB, power, radio (18 items)</b></summary>

| ID | Component / code | Linux: implementation and test | Windows/UEFI: implementation and test | Next test / help |
|---|---|---|---|---|
| P01 | MAX77705 charger/power_supply | P: ordinary charge | LAB: battery decoder/SYS, no hardware | P1: voltage/current/temp/detach |
| P02 | BC1.2 SDP/CDP/DCP | LAB: Claude host tests seven types, 5 V/1.5 A patch | ?: | P1: kernel integration and measured power |
| P03 | Type-C CC/PD negotiation | P: damaged CC on test board, no normal result | HW: TWRP Fast label, power unmeasured | P1: separate intact board, real PD negotiation |
| P04 | AFC/9 V fast charging | ?: unproven | ?: | P2: normal negotiation, BC1.2 is not AFC |
| P05 | Fuel gauge/capacity | P: incomplete telemetry | LAB: ARM64 battery | P1: SoC, voltage, charge/discharge rates |
| P06 | Type-C role-switch/USB OTG | CI: KDE timer; hardware host failed | ?: Windows | P1: host/device, idle timeout, role return |
| P07 | DWC3/USB 2.0 host | P: R3 did not detect mouse/flash drive | ?: Windows stack | P1: keyboard/mouse/storage |
| P08 | USB 3.0/PHY/SuperSpeed | ?: separate native test | ?: | P1: throughput, replug, suspend |
| P09 | USB gadget/ADB | HW: recovery/gadget observed; Linux data separate | HW: UEFI/Recovery diagnostic; Windows ? | P1: stable role switch without loss |
| P10 | Powered hub/USB dock | P: R3 power, no host; Android donor dock separately worked | ?: | P1: peripheral operation with power |
| P11 | DP Alt Mode/mux/orientation | ?: native path unproven | ?: | P1: AUX/HPD, orientation, normal mux |
| P12 | HDMI/DP audio and display | ?: Linux; Android donor separately 1080p60 | ?: | P2: stable external desktop/audio |
| P13 | Wi-Fi BCM4375/brcmfmac Semco | HW: connects; RSSI/rate not internet throughput | LAB: ARM64 candidate | P1: throughput, suspend, regulatory domain |
| P14 | Wi-Fi Murata 1RH/calibration | REF: second board variant not compared | REF: board info pending | P1: exact module ID, compare without mixing NVRAM |
| P15 | Bluetooth transport/HCI firmware | HW: scan, pairing unconfirmed | LAB: ARM64 candidate | P1: pairing, input/audio, replug |
| P16 | NFC | ?: separate test unestablished | ?: | P2: identify controller, read tag |
| P17 | Modem/telephony/SIM | EX: disabled in current run | EX | P2 later: optional separate default-off profile |
| P18 | Wireless/reverse charging | ?: independent test | ?: | P2: identification, power, temperature |

</details>

<details open>
<summary><b>4. Audio, camera, sensors and peripherals (28 items)</b></summary>

| ID | Component / code | Linux: implementation and test | Windows/UEFI: implementation and test | Next test / help |
|---|---|---|---|---|
| A01 | ABOX audio DSP/IPC | P: sound, low vol_factor | LAB: PCM route/ARM64 fixtures | P1: normal DSP routing and volume |
| A02 | Madera/Cirrus codec, CS35L40 amp | P: quiet/distorted with gain | REF/LAB: resources, no hardware | P1: gain calibration, clock/route, no clipping |
| A03 | Bottom speaker mono | P: prior hiss/quiet; LAB: FR/TDM1 mono EQ candidate, PipeWire node created off-device, no gain boost | ?: | P1: bottom only, clean sound on handset |
| A04 | Earpiece + bottom stereo | P: quiet, clipping with gain; LAB: FL/FR EQ candidate nodes created, actual balance untested | ?: | P1: balance and real stereo |
| A05 | Microphones/capture | LAB: DMIC1/2 and headset UCM candidate, control names checked; physical capture unconfirmed | ?: | P1: capture levels/noise |
| A06 | ALSA/UCM/PipeWire/WirePlumber | LAB: nine source control names, four UCM parsed, four PipeWire 1.0.5 nodes; session bus absent, image integration/device untested | N/A; Windows audio separate | P1: mono/stereo/mic and route change |
| A07 | EasyEffects/EQ | P: installed, effect unproven | ?: | P2: measured frequency response, no artificial clipping |
| A08 | Bluetooth A2DP/HFP audio | ?: | ?: | P2: pairing and playback |
| A09 | 3.5 mm headphone/jack detect | LAB: headset/headphone UCM candidate, control names checked; physical jack detection untested | ?: | P1: detect, playback, headset mic |
| C01 | Camera clocks/power/reset | CI: HW2Plus DTB, two camera wirings, not frames | LAB: AVStream .lib, not SYS | P1: actual sensor/regulator/IRQ |
| C02 | CSI/MIPI, camera ISP | REF/LAB: full ISP incomplete | ?: | P1: stream on/off, DMA buffers, media graph |
| C03 | Main rear camera | ?: own frame unproven | ?: | P1: identify sensor, capture/video |
| C04 | Ultrawide camera | ?: | ?: | P2: separate sensor/mode |
| C05 | Telephoto | ?: | ?: | P2: separate sensor/mode |
| C06 | Focus/OIS/flash LED | ?: | ?: | P2: individual hardware tests |
| C07 | Front camera | EX: absent on test board | EX | P2: another compatible board later |
| C08 | Camera userspace (V4L2/libcamera/KDE) | CI: capture tools, not frames | LAB: AVStream outline | P1: open in normal app |
| S01 | BCM4773 sensor hub | CI: HW2Plus modules, OEM firmware prerequisite | REF/LAB | P1: firmware load, IIO enumeration |
| S02 | Accelerometer/mount matrix | HW: KDE rotation; LAB new matrix | ?: Windows sensor class | P1: real axes/four orientations |
| S03 | Gyroscope | ?: | ?: | P2: xyz/timestamp |
| S04 | Magnetometer/compass | ?: | ?: | P2: heading/calibration |
| S05 | Ambient light/auto brightness | ?: | ?: | P2: lux and policy |
| S06 | Proximity sensor | ?: | ?: | P2: detect/threshold |
| S07 | Barometer/other sensors | ?: exact chips pending | ?: | P2: ID and readings |
| S08 | Fingerprint | ?: | ?: | P2: native interface, preserve verification |
| S09 | GNSS/GPS | LAB: BCM4773/tools, fix unconfirmed | LAB: ARM64 GNSS .lib, not full package | P1: outdoor fix, time/location |
| S10 | Haptic/vibrator | ?: | ?: | P2: ID and normal effects |
| S11 | microSD/card reader | ?: | ?: | P2: detect, read/write, eject |

</details>

<details open>
<summary><b>5. Userspace, installation, testing (12 items)</b></summary>

| ID | Component / code | Linux: implementation and test | Windows/UEFI: implementation and test | Next test / help |
|---|---|---|---|---|
| I01 | Kernel v9/modules ABI | HW: historical v9; CI 24 AA64/1400 CRCs | N/A | P0: exact matching Image/DTB/initramfs/modules |
| I02 | HW2Plus experimental 7.3.8 | CI: 58 AA64/3089 CRCs/four DTBs, its own initramfs | N/A | P0: verify exact hashes, hardware test |
| I03 | HW2P2 merged BC1.2/sensor/display | LAB: final source pack (29/29 SHA), three patches, updated workflow/comparator; comparator rejects five injected faults; full CI not run | N/A | P0: CI, full Module.symvers comparison with exact HW2Plus |
| I04 | Arch ARM rootfs/package lock | HW: historical 743 inventory; LAB clean ext4 12 GiB, ARM64 processed 23 scripts, 743 packages, e2fsck PASS | N/A | P0: clean boot on physical board |
| I05 | Native TEST/INSTALL Windows x64 host | LAB: both A17 EXEs launched, 110 GUI captures; both full virtual installs and rollback PASS | N/A: host, not Windows on phone | P0: physical ADB/UFS and BOOT/Recovery/vbmeta preparation |
| I06 | Native TEST/INSTALL Linux x64 host | LAB: both A17 packages built, ELF/XAWT/JAR checked; native launch unconfirmed (WSL/E_ACCESSDENIED) | N/A | P0: native Linux x64 acceptance |
| I07 | ADB/host prerequisites/recovery | LAB: SDK/model/AUTH tests | LAB: same host engine | P0: clean installation on another PC, connection test |
| I08 | Consent and diagnostic report | LAB: six synthetic forms, ten YAML fields, consent receipt UTC/version/build, Cyrillic/newlines, anonymization, recovery | N/A | P1: manually verify form fields and real failure behaviour |
| I09 | Backup/rollback | LAB: 12 GiB TEST verified readback+rollback, not phone | LAB: virtual GPT/FS | P0: physical G973F rollback before release |
| I10 | Experimental profile selector | LAB: A17 separate v9/HW2Plus rootfs/ESP, 28 import checks, full virtual rollback both tracks, 16 BOOT/Recovery negatives unchanged disk; new Claude profile needs pinned manifest | N/A | P0: physical validation of both tracks; stock chain requires verified BOOT/Recovery/vbmeta |
| I11 | Windows physical install/reboot | N/A | ?: not booted, unavailable to beginner installer | P0: normal boot chain first, then installation |
| I12 | Anonymized diagnostics | P: historic v9 logs; LAB new collectors | LAB: WinPE/EFI/SYS diagnostics | P1: stage ID, before/after logs, hardware run ID |

</details>

## Direct source and evidence locations

| Area | Direct source path |
|---|---|
| Boot/ACPI/UEFI | [bootloader](bootloader), [ACPI publisher](components/acpi-standard-publisher), [GIC/timer](experiments/20261227-handoff-review/firmware/gic-timer) |
| UFS | [R8 (predecessor to R9)](experiments/20261227-native-ufs-r8), [Linux UFS](https://github.com/omnipha/linux-samsung-s10-exynos9820/tree/cf43bd497a4775d2adc996d1a97f0af552e5874c/drivers/ufs) |
| Devices and kernel | [v9 kernel](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/linux/native-kde-source/post-login-v9/kernel), [upstream pinned kernel](https://github.com/omnipha/linux-samsung-s10-exynos9820/tree/cf43bd497a4775d2adc996d1a97f0af552e5874c) |
| Display and input | [Linux panel](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/linux/native-kde-source/post-login-v7/panel), [KWin](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/linux/native-kde-source/post-login-v7/kwin), [touch parser](components/touch-parser), [SDDM](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/linux/native-kde-source/post-login-v7/sddm) |
| Media | [MFC](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/linux/media/mfc-v9-closure-review-20261227), [Panfrost](https://github.com/omnipha/linux-samsung-s10-exynos9820/tree/cf43bd497a4775d2adc996d1a97f0af552e5874c/drivers/gpu/drm/panfrost) |
| USB/power | [DWC3](https://github.com/omnipha/linux-samsung-s10-exynos9820/tree/cf43bd497a4775d2adc996d1a97f0af552e5874c/drivers/usb/dwc3), [Type-C](https://github.com/omnipha/linux-samsung-s10-exynos9820/tree/cf43bd497a4775d2adc996d1a97f0af552e5874c/drivers/usb/typec), [Battery fixture](components/battery-decoder) |
| Audio, Wi-Fi, sensors | [audio](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/linux/native-kde-source/post-login-v9/audio), [wifi](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/linux/native-kde-source/post-login-v9/wifi), [sensor](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/linux/native-kde-source/post-login-v9/sensor) |
| Reports and provenance | [Linux v9](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/linux/STATUS.md), [Windows/UEFI](STATUS.md), [sources](UPSTREAM.md), [build](build/README.md), [licenses](LICENSES.md) |

Latest Claude and host installer lab work is not yet published: only stages and observed offline test results are listed here, not archives or third-party redistribution rights. Do not transfer other ports' results to POCKETNEX; retain source and copyright/license information.

## Contribute

For each ID include build/commit/SHA, device model/configuration, OS, source/module path, evidence level (compile / fixture / virtual environment / hardware), reproduction, expected/observed result and anonymized logs. For drivers, test IRQ, clock/regulator, DMA, error/rollback separately before integration. A DT node or successful compilation does not establish hardware support. [Issues](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/issues) · [Reporting](REPORTING.md) · [Contributing](CONTRIBUTING.md).

<details>
<summary><b>Reproducible build, exact commands and contributing a fix</b></summary>

## 3. Exact source revisions and build route

This repository contains documentation, source additions, test components and manifests. Obtain complete upstream trees at the pinned revisions below; a source excerpt in the project does not define the complete exact hardware-booted v9 composition.

| Area | Pinned source revision / rule |
|---|---|
| Kernel | [omnipha cf43bd497a4775d2adc996d1a97f0af552e5874c](https://github.com/omnipha/linux-samsung-s10-exynos9820/tree/cf43bd497a4775d2adc996d1a97f0af552e5874c); historical baseline, not a ready v9 installer. |
| U-Boot | [chiffathefox dec4927b4ad5b789b0854050096fc80250627de7](https://github.com/chiffathefox/u-boot/tree/dec4927b4ad5b789b0854050096fc80250627de7); [related butztill port](https://github.com/butztill/s10-linux/tree/d8135b2465b3a9f1c0e7f1f6be71451ad185b303); external tests attributed separately. |
| Android BOOT | [AOSP mkbootimg 7f8539f198317801620466035e04268541296758](https://android.googlesource.com/platform/system/tools/mkbootimg/+/7f8539f198317801620466035e04268541296758/); standard image format and normal accepted boot route. |
| Rootfs and packages | [Arch Linux ARM package signing](https://archlinuxarm.org/about/package-signing); [historical lock](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/linux/linux-autobuilder/arch-packages.lock.json) — 594 pinned packages, expected installation transaction 618 packages. |
| Linux EFI selection | [Boot Loader Specification](https://uapi-group.org/specifications/specs/boot_loader_specification/); matching kernel, DTB, initramfs and modules of one release; own root partition identifier, not someone else's. |
| Windows ARM64 | [Microsoft WDK](https://learn.microsoft.com/windows-hardware/drivers/download-the-wdk); historical reports used 10.0.26100.4204. Host build and ARM64/INF checks do not prove phone boot. |
| Public evidence | [Clean historical kernel and U-Boot build checks](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/linux/builder/reviews/clean-baseline-20261226); [v9 source-only checkpoint](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/linux/native-kde-source/post-login-v9/README.md). **Separate successful stages, not a qualified fresh installation of final v9.** |

The historical kernel toolchain is LLVM/Clang/LLD 21.1.8, pahole 1.32 and AArch64 sysroot; U-Boot uses AArch64 GCC 13.3 on Ubuntu 24.04. Do not mix module ABIs between releases. Reproducing a historical kernel separately from rootfs does not recreate the complete hardware-booted v9.

## 4. First reproducible host test

Ubuntu 24.04 x86-64; on Windows use [Ubuntu 24.04 WSL2](https://learn.microsoft.com/windows/wsl/install) (`wsl --install -d Ubuntu-24.04` in PowerShell). In the Ubuntu terminal:

```bash
sudo apt update && sudo apt install git curl python3 clang-19 gnupg gpgv util-linux e2fsprogs
mkdir -p ~/s10-check && cd ~/s10-check
curl -fL https://raw.githubusercontent.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/3150d491c53babf2c3541372d21eadb278015f91/build/s10-bootstrap.py -o s10-bootstrap.py &&
printf '%s  %s\n' fd96c3fec600c3ae1f84ed1fff13e9046ea917f9886bf7e36c09c11cd5a64d84 s10-bootstrap.py | sha256sum -c - &&
python3 s10-bootstrap.py &&
cd s10-build-workspace/linux/linux-autobuilder &&
python3 builder.py plan &&
python3 test-builder.py &&
python3 test-adapters.py
```

The first check downloads an exact file, checks SHA256, then fetches both pinned revisions main `b2a2840799ff2d6c3de6551b804b4174b57da334` and linux `fb46bfb17a0563be0e4e51394cfd191371feb625`. Tests cover touch, battery decoder, splash/visual, UFS fixture and build plan. [Verified bootstrap record](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/main/build/verified-checkpoint.md). Clang 19 is the host test compiler, not a substitute for the historical kernel toolchain. Do not run Python as root. `PASS` signifies host tests; on `STOP`, investigate the first error.

Separate historical pipeline for **ordinary local files, not a real phone**:

1. Verify pinned revisions, signed Arch base, packages, hashes and licenses. Historical cache may be unavailable; do not substitute arbitrary rolling packages. Do not import personal configuration.
2. In an isolated environment, prepare the exact toolchain, resolved Kconfig, Image, exact DTB and modules. Check `kernelrelease`, `vermagic`, BTF and imported-symbol CRCs as applicable; one matching release throughout.
3. Assemble Arch rootfs in a dedicated ARM64 environment with normal signature-enforced packages and preserved metadata; a complete reproducible fresh v9 end-to-end pass remains unconfirmed. Never extract a rootfs into host `/`.
4. Generate the matching initramfs, regular-file ext4 image and new own UUID; verify e2fsck, packages/modules and hashes. EFI/BLS staging is a separate local directory, not a live ESP.
5. Save source SHA, config, compilers, modules, lengths, SHA256, tests and limitations. [Exact recipe and parameters](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/linux/linux-autobuilder/BUILD-RECIPE.md) · [builder.py](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/linux/linux-autobuilder/builder.py) · [adapters.py](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/linux/linux-autobuilder/adapters.py). Current tests and historical checksums remain separate. No universal clean installation; restricted OEM firmware, personal data, Windows ISO and private images are not distributed.

### Local v9 preparation (no device write)

[Helper and tests](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/9372c752cdb4c5009fc180995fc44bfcf3e98155/beginner-v9) · [source ZIP](https://raw.githubusercontent.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/9372c752cdb4c5009fc180995fc44bfcf3e98155/beginner-v9/POCKETNEX-v9-host-prepare.zip) (40,075 B, SHA256 `330f796c675f5532a620444f20b78af95c7db496e7d0cc722056c8e5309e8b97`). Windows Python 3 / `START-WINDOWS.cmd`, Linux Python 3 / `sh start-linux.sh`; 53/53 tests on both Windows and Linux; real PC recovery download and verification passed. Explicit commands after checking the archive checksum:

```text
python3 beginner-v9.py status
python3 beginner-v9.py preflight
python3 beginner-v9.py fetch-source
```

On Windows use `py -3` in place of `python3`. `preflight` reads the model of one ordinarily authorized ADB device and does not qualify flashing; `fetch-source` is intended to fetch pinned revision `1a7e7d6f9cf6de690e490c2339e30ded83529931`, launches no build, and the complete network run remains untested. `verify` / `stage` check four local ingredients (Image, DTB, initramfs, modules) against a separately trusted catalogue and its SHA256; the catalogue and OEM ingredients are not in the public package. Stop on mismatch. Staging creates only a new regular PC directory and receipt, not a phone write. The full fresh-install procedure remains incomplete.

Menu item 7 is an eleven-stage guided simulation with optional sound and a local JSON report, and mock geometry admission for a fixed 50 GB Linux + 50 GB Windows reservation. It cannot admit any real phone or write to it. Run `START-WINDOWS.cmd guided --interactive --audible --mock-geometry --report` or `sh start-linux.sh guided --interactive --audible --mock-geometry --report`. The [previous v1 source ZIP](https://raw.githubusercontent.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/b0f12d7a9702212aa592d64f9a034d00ef140a3e/beginner-v9/POCKETNEX-v9-host-prepare.zip) remains immutable for reproducibility.

Menu 8 (CLI: `START-WINDOWS.cmd recovery fetch` / `sh start-linux.sh recovery fetch`) gets the pinned OneROM publisher asset, verifies the archive and retains only the checked compressed historical recovery member in a new private PC folder. Menu 9 checks a local original archive. Real fetch verified on PC (39,305,728-byte archive SHA256 and 39,299,187-byte recovery member SHA256; [exact receipt and pinned source](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/9372c752cdb4c5009fc180995fc44bfcf3e98155/beginner-v9/RECOVERY-IDENTITY.md)). No installed recovery bytes/phone write proof or vbmeta staging.

## 5. Make a contribution

1. Pick a matrix row, find an [open issue](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/issues) or file a [feature proposal](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/issues/new?template=feature-en.yml) with acceptance criteria. The `linux` branch contains Linux/KDE; `main` contains Windows/UEFI and shared materials. Work in a separate checkout rather than someone else's ongoing build directory. Example:

```bash
git clone --branch linux https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64.git pocketnex-linux
cd pocketnex-linux
git switch -c review/display-docs
git rev-parse HEAD
```

For Windows/UEFI use `main` instead of `linux`. Record the exact base commit; distinguish new changes from working v9 and candidate builds.

2. Scope the change to one component, preserve provenance, SPDX and notices; do not copy restricted drivers/firmware or change verification or trust keys. Run minimal reproducible tests and retain source and compiler output. Do not activate unverified resource suppliers on the working device; hardware action needs a separate exact kit and explicit owner coordination.
3. Include a base commit SHA, device model, change, source/build/host outcome, hardware protocol (if performed), incompatibilities, failure checks and rollback to a known-good state in the PR. If it was not run on the phone, state that explicitly. [Open a PR](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/compare) · [PR template](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/main/.github/PULL_REQUEST_TEMPLATE.en.md) · [Code of Conduct](CODE_OF_CONDUCT.en.md).

## 6. Submit evidence directly

- [All GitHub Issues](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/issues) · direct support (optional): Telegram [@g2gb2b](https://t.me/g2gb2b).
- [Linux issue](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/issues/new?template=linux-bug-en.yml) · [Windows/WinPE issue](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/issues/new?template=windows-bug-en.yml) · [feature request](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/issues/new?template=feature-en.yml) · [accessibility](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/issues/new?template=accessibility-en.md).
- [Reporting example](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/main/REPORTING.en.md) · [Discussions](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/discussions) · [4PDA project thread](https://4pda.to/forum/index.php?showtopic=1132543).
- [Security reporting policy](SECURITY.en.md) — do not disclose vulnerability details publicly.

Include exact model (not serial number), build/version or commit, environment, stage number/name, exact error code or message, expected/observed behavior, reproduction steps, repetitions, what was tested and what remains untested. Share the minimum sanitized log excerpt or screenshot. Do not post personal data, private paths, keys, complete logs or device images. Use the same reporting format in Telegram. A diagnostic P/W selection is not entry to a Windows kernel.

[Beginner practical preparation and v9 test](BEGINNER-GUIDE.en.md) · [Historical versions (not an installer)](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/main/docs/wiki/Version-History.en.md)


</details>

Project author: [pomsfgend / g2gb2b](https://github.com/pomsfgend).
