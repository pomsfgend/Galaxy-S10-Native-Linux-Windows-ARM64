# Current milestones — 27 Dec 2026 — R3

[Русский](PROJECT-PROGRESS.md)

## 30 Dec 2026 — new offline development stage

**None of the new candidates below have been written to or tested on the phone.** v9/R3 remains the most recent physically observed baseline.

| Item | Implementation / off-device evidence | Next validation |
|---|---|---|
| HW2P2 — source package | 31 Dec 05:45 MSK: complete three-patch source pack, OEM DSU generator, UCM/filters, CI and tests received; 29/29 manifest SHA-256 and archive CRC passed. Claude reported 1440/1080 mock switch/rollback, two W=1 objects and five injected comparator faults. | Full Image/Module.symvers/initramfs not built; CI and isolated candidate branch under review. GPS, 3M3/3P9 and S2MPB02 remain outstanding; no hardware tests. |
| HW2Plus Linux | [CI 52429370946](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/actions/runs/52429370946), 58 ARM64 modules, 3089 CRC checks, 4 DTBs, separate initramfs. | Integrate matching ABI and image; physical test. |
| BC1.2 / MAX77705 | Candidate detects seven charger types; ordinary 5 V up to 1.5 A on the appropriate port, not AFC/PD. Isolated checks; integrated kernel image not confirmed. | Full kernel build and actual power measurements. |
| Sensors | Candidate orientation matrix for two DTBs; axis alignment unverified. | Rotation, lock screen, login and camera alignment. |
| Display | 14:45 MSK: patch 0003 DSIM/DECON/DSC/DPP and OEM C/header for 1440×3040/1080×2280 at 60 Hz; git apply OK, two ARM64 W=1 objects (0 error/warning lines), mock switch/rollback on panel failure PASS, comparator rejects five injected faults. | Full CI/link and physical mode validation; not tested on phone. |
| HW2P2 audio | 31 Dec 01:15 MSK: ALSA UCM/PipeWire candidate: bottom-only mono (FR, TDM slot 1), FL/FR stereo, microphones and headset. Nine control names checked against HW2Plus source, four UCM files parsed by alsa-lib, PipeWire 1.0.5 created four filter nodes. No session bus in isolated host; actual levels and routing untested. | Integrate and verify playback/capture, volume and distortion on handset. |
| WinPE | RAM WinPE preparation script, syntax checked; image build and boot not established. | Build separate environment and validate standard boot. |
| Linux diagnostics | Log collection tool, 20 files in a sample host report. | Verify on the exact build. |
| Graphical installer | 31 Dec 00:11 MSK: A16 full TEST of both tracks on two 127.94 GB virtual disks; 12 GiB ext4 write/readback, 512 MiB ESP verification and rollback PASS. 171 checks (57 recovery, 37 regression, 49 transport, 28 import), 86 Windows screenshots; six diagnostic forms checked against ten YAML fields. | Real ADB/UFS/boot untested; BOOT R3 and ExtremeROM Recovery v2 must be prepared first, partitions #1–33 protected. A16 Linux x64 built but native launch unconfirmed. No public release. |
| Graphical installer A17 | 31 Dec 20:55 MSK: A17: both Linux v9/HW2Plus tracks passed full virtual disk write/readback/rollback (26:38 and 21:08); 16 unsuitable BOOT/Recovery combinations rejected with unchanged disk, 110 Windows GUI captures, both EXEs launched. Five stock-device preparation stages added; real writes to #1–33 remain prohibited. R3 contains a nonzero remainder of previous BOOT; stock vbmeta compatibility is not established. Native Linux x64 launch unconfirmed (WSL/E_ACCESSDENIED). No handset connection or release. | Physical acceptance; stock BOOT, Recovery and vbmeta provenance; Linux host launch. |
| Clean v9 rootfs | ARM64 environment: exact 743 packages, 23 scripts processed, clean e2fsck and package database; image SHA-256 `bbe8dd988958687aac6e82c8830f77de548e672b502b87e4ec07f9e8ecbc2a4d`. | BOOT/ESP chain, boot and desktop on test board. |

[Plain-language user status](USER-STATUS.en.md).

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
