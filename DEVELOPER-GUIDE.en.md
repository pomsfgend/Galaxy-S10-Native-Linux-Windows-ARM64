# POCKETNEX — developer guide

[Русский](DEVELOPER-GUIDE.md) · [Beginner guide](BEGINNER-GUIDE.en.md) · [Home](README.en.md)

This is the single entry point for reviewing source, validating the baseline or working on an individual component. The hardware baseline is native Arch Linux ARM/KDE v9 on **Samsung Galaxy S10 SM-G973F (beyond1lte), Exynos 9820, ARM64**, third physical run on 27 December 2026. **Do not confuse the physical run number R3 with a later rebuilt candidate kernel.** Neither a newer offline kit nor another author's tests count as our device result. Windows and WinPE remain diagnostic-only; the kernel has not booted.

Project author/maintainer: [pomsfgend / g2gb2b](https://github.com/pomsfgend). [Licensing](LICENSES.en.md): MIT only for original standalone documentation and tools the owner has rights to license; derivative Linux/U-Boot/Mu patches and external materials retain their own licenses and copyright.

## 1. Baseline and evidence levels

- Hardware target: eight CPU cores, 8 GB RAM, 128 GB UFS, 1440 × 3040 OLED, Mali-G76. This is not a fully functioning feature list. [Model data](https://github.com/LineageOS/lineage_wiki/blob/main/_data/devices/beyond1lte.yml).
- Test layout: FAT EFI System Partition (ESP) 512 MiB, separate ext4 Linux and NTFS Windows of about 50 GB each, factory/Recovery entries retained. This is a lab layout, not universal partition numbering. The NTFS image was written and read back; the Windows kernel was not reached.
- **Larger UFS capacity:** hardware validation covers only the SM-G973F with 128 GB UFS and 8 GB RAM. [Samsung lists a Galaxy S10 variant with 512 GB storage and 8 GB RAM](https://www.samsung.com/uk/support/mobile-devices/key-differences-between-the-galaxy-s10-phones/), but its layout and POCKETNEX installation have not been qualified. For a future verified 512 GB installation the intended allocations remain roughly 50 GB for Linux and 50 GB for Windows, not half of the total storage for each OS; no automatic expansion of these partitions or modification of remaining space is planned. Do not clone the 128 GB device's GPT or infer sizes automatically. The 1 TB/12 GB option belongs to Galaxy S10+ and is outside this project's target model.
- The documented v9 release line is `7.2.0-rc2-gcf43bd497a47-fhandle-s10v9`. [v9 source and offline checkpoint](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/linux/native-kde-source/post-login-v9/README.md) · [file manifest](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/linux/native-kde-source/post-login-v9/manifest.json) · [recorded Linux observations](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/linux/STATUS.en.md) · [Windows checks](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/main/STATUS.en.md). Byte identity of published source/fresh build and actual booted artifacts needs separate verification.
- Evidence levels: **source** (reviewed/prepared), **build** (compiler/linker success), **host test** (isolated/simulated), **hardware test** (measured on a specified phone). Keep them separate. A logo, a fixture `PASS`, or a device-tree node is not a working driver.

## 2. What is observed and what needs work

| Component | v9 baseline observation or limitation | Open task / acceptance criterion | Source areas |
|---|---|---|---|
| Selector and Linux boot | Confirmed: L reaches KDE v9; P/W return check results. | Validate the separate U-Boot → EFI → kernel with DTB → initramfs → rootfs chain. Clean installation still needs qualification. | [U-Boot](https://github.com/chiffathefox/u-boot/tree/dec4927b4ad5b789b0854050096fc80250627de7) · [EFI/BLS](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/linux/BOOT-ROUTE.md) |
| Windows 11 Pro ARM64 23H2 / WinPE | Diagnostics only, not a working OS. EFI file accepted; kernel and desktop not reached. | Need proper handoff, ACPI/GIC/timer and UFS; an NTFS image written to storage is not driver proof. | [ACPI](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/main/components/acpi-standard-publisher) · [GIC/timer](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/main/experiments/20261227-handoff-review/firmware/gic-timer) · [UFS](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/main/experiments/20261227-native-ufs-r8) |
| Internal UFS / ext4 | Linux boots from UFS; UEFI reads observed. | Storage/USB throughput, long-term stability and native Windows UFS operation not established. | [Linux](https://github.com/omnipha/linux-samsung-s10-exynos9820/tree/cf43bd497a4775d2adc996d1a97f0af552e5874c/drivers/ufs) · [UFS](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/main/experiments/20261227-native-ufs-r8) |
| CPU, scheduler, memory | Linux runs on the eight-core platform; full measurements/stress not completed. | Require exact OPPs, clock/thermal and stability evidence; a requested clock is not measured operation. | [Linux](https://github.com/omnipha/linux-samsung-s10-exynos9820/tree/cf43bd497a4775d2adc996d1a97f0af552e5874c) · [Thermal](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/linux/native-kde-source/post-login-v7/thermal) |
| Internal OLED | DECON, display and brightness observed; no previous ripple in the test. | Physical resolution/refresh switching, full brightness range and stability unverified. KDE scale is not a panel mode. | [DECON/DT](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/linux/native-kde-source/post-login-v9/kernel) · [Panel](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/linux/native-kde-source/post-login-v7/panel) |
| Mali-G76 GPU | Panfrost and OpenGL ES 3.1 observed. PanVK installed, Vulkan unproven. | Need actual GPU/MIF telemetry, performance, OPP transitions, power and thermal measurements. Maximum clock unconfirmed. | [Kernel GPU](https://github.com/omnipha/linux-samsung-s10-exynos9820/tree/cf43bd497a4775d2adc996d1a97f0af552e5874c/drivers/gpu/drm/panfrost) · [Benchmark](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/linux/native-kde-source/post-login-v7/benchmark) |
| Video and HDR | 2K playback observed; earlier slight 4K stutter, incorrect HDR picture. | Subjective smoothness does not prove MFC/V4L2 hardware decoding. Validate the codec pipeline, dropped frames and HDR path. | [Kernel media](https://github.com/omnipha/linux-samsung-s10-exynos9820/tree/cf43bd497a4775d2adc996d1a97f0af552e5874c/drivers/media/platform/samsung/s5p-mfc) · [Media review](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/linux/media/mfc-v9-closure-review-20261227) |
| Touch and gestures | Basic touch and System Settings scrolling work; lag, LibreOffice and Dolphin still behave incorrectly. | Need appropriate input classification, single/double tap and scrolling without text selection; test individual apps. | [KWin](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/linux/native-kde-source/post-login-v7/kwin) · [Touch fixtures](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/main/components/touch-parser) |
| Dolphin | Single tap selects; opening sometimes needs three taps. | Repeat selection, opening, multi-select and scrolling; an application build does not prove gestures. | [UI](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/linux/native-kde-source/post-login-v7/kwin) · [KDE test report](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/linux/STATUS.en.md) |
| On-screen keyboard | Partial; the icon sometimes opens settings, height/focus need verification. | Validate opening at text input, layout, height and panel launcher. | [KDE status](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/linux/STATUS.en.md) · [KWin](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/linux/native-kde-source/post-login-v7/kwin) |
| Login, lock, logout, splash | KDE boots; white area/misalignment on rotation, logout led to power-off, console lines around logo. | Need rotation geometry, all four orientations, lock/logout and early boot log checks. | [SDDM](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/linux/native-kde-source/post-login-v7/sddm) · [Splash host fixture](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/main/components/splash-player) |
| Sensors and rotation | KDE auto-rotation confirmed; other sensors not individually qualified. | Measure real orientation and axes; one sensor does not prove the entire hub. | [BCM4773](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/linux/native-kde-source/post-login-v9/sensor) |
| BCM4375 Wi-Fi | Semco discovery and association; R3 −65 dBm and 650/130 Mb/s link rate; previous down/up test 240.8/169.61 Mb/s. | Murata comparison pending; distinguish calibration, RSSI, link data rate and Internet throughput. | [BCM4375](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/linux/native-kde-source/post-login-v9/wifi) |
| Bluetooth | Discovery observed; pairing and transfer unconfirmed. | Validate profile/firmware, pairing, input and audio separately. | [Linux Bluetooth](https://github.com/omnipha/linux-samsung-s10-exynos9820/tree/cf43bd497a4775d2adc996d1a97f0af552e5874c/drivers/bluetooth) · [Status](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/linux/STATUS.en.md) |
| Speakers, microphone, audio | Output audible but quiet/distorted under gain; EasyEffects installed, effect unconfirmed. | Need exact routing, calibration, ordinary volume, stereo/mono, mic and measurement. Software gain is not amplifier power. | [ALSA/audio](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/linux/native-kde-source/post-login-v9/audio) · [Kernel audio](https://github.com/omnipha/linux-samsung-s10-exynos9820/tree/cf43bd497a4775d2adc996d1a97f0af552e5874c/sound) |
| Battery and ordinary charging | Ordinary charging observed; full power/thermal telemetry unavailable. | Check normal readings and actual power with battery condition accounted for. Windows decoder is a separate test only. | [Power](https://github.com/omnipha/linux-samsung-s10-exynos9820/tree/cf43bd497a4775d2adc996d1a97f0af552e5874c/drivers/power/supply) · [Battery fixture](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/main/components/battery-decoder) |
| Type-C, PD, fast charging | TWRP showed Fast charging; actual power not measured. Linux fast charging unconfirmed; test board has damaged CC lines. | Need normal controller lifecycle and negotiation on intact hardware, actual current/voltage. Do not spoof CC or override protection. | [Linux Type-C](https://github.com/omnipha/linux-samsung-s10-exynos9820/tree/cf43bd497a4775d2adc996d1a97f0af552e5874c/drivers/usb/typec) · [Status](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/linux/STATUS.en.md) |
| USB host / OTG | In R3 the dock supplied charge but mouse and storage did not enumerate. | Qualify normal role-switch, PHY, host/gadget and idle timeout behavior. Test USB2 and USB3 separately. | [DWC3](https://github.com/omnipha/linux-samsung-s10-exynos9820/tree/cf43bd497a4775d2adc996d1a97f0af552e5874c/drivers/usb/dwc3) · [Type-C](https://github.com/omnipha/linux-samsung-s10-exynos9820/tree/cf43bd497a4775d2adc996d1a97f0af552e5874c/drivers/usb/typec) |
| HDMI / DisplayPort Alt Mode | Unproven in Linux/Windows on the target board; a separate healthy Android board showed 1080p60 HDMI. | Need a proven USB-C/DP path (orientation, HPD, AUX, modes, role) using normal providers. | [DRM](https://github.com/omnipha/linux-samsung-s10-exynos9820/tree/cf43bd497a4775d2adc996d1a97f0af552e5874c/drivers/gpu/drm) · [Type-C](https://github.com/omnipha/linux-samsung-s10-exynos9820/tree/cf43bd497a4775d2adc996d1a97f0af552e5874c/drivers/usb/typec) |
| Three rear cameras | Unconfirmed in our work; external frame reports belong to their builds. | Need normal power/clock/bus providers, complete ISP, exact sensors and actual capture tests. | [Linux media](https://github.com/omnipha/linux-samsung-s10-exynos9820/tree/cf43bd497a4775d2adc996d1a97f0af552e5874c/drivers/media) · [Status](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/linux/STATUS.en.md) |
| GNSS, proximity, fingerprint and other sensors | GNSS and remaining functions unproven; rotation is independently confirmed. | Validate the specific interface/dependencies and observed result; a DT node is not a driver. | [Sensor hub](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/linux/native-kde-source/post-login-v9/sensor) · [Kernel IIO](https://github.com/omnipha/linux-samsung-s10-exynos9820/tree/cf43bd497a4775d2adc996d1a97f0af552e5874c/drivers/iio) |
| Suspend/resume, deep sleep, thermal management | Long-duration tests not qualified. | Measure active/sleep power and temperature, repeated transitions and function restoration. | [Thermal](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/linux/native-kde-source/post-login-v7/thermal) · [Kernel PM](https://github.com/omnipha/linux-samsung-s10-exynos9820/tree/cf43bd497a4775d2adc996d1a97f0af552e5874c/drivers/base/power) |
| Modem and front camera | Excluded on this test-board configuration (hardware condition). | Do not activate these nodes on the damaged board; do not generalize the exclusion to other variants. | [Source lock](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/linux/linux-autobuilder/sources.lock.json) |

Windows specifically: because kernel boot has not been validated, **no Windows driver has been confirmed on the target hardware inside Windows**. Isolated components and protocol tests exist: [components](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/main/components), [touch parser](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/main/components/touch-parser), [battery decoder](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/main/components/battery-decoder), [UFS R8](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/main/experiments/20261227-native-ufs-r8), [ACPI](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/main/components/acpi-standard-publisher). Windows video, Wi-Fi/BT, audio, touch and USB remain hardware integration work, not working features.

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

[Helper and tests](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/b0f12d7a9702212aa592d64f9a034d00ef140a3e/beginner-v9) · [source ZIP](https://raw.githubusercontent.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/b0f12d7a9702212aa592d64f9a034d00ef140a3e/beginner-v9/POCKETNEX-v9-host-prepare.zip) (16,024 B, SHA256 `d4137d76a6afbfd6c44a61138d5279a44accc1ef5fa71eb7800182af785fceed`). Windows Python 3 / `START-WINDOWS.cmd`, Linux Python 3 / `sh start-linux.sh`; 24/24 offline tests in both environments and both ordinary status launchers checked. Explicit commands after checking the archive checksum:

```text
python3 beginner-v9.py status
python3 beginner-v9.py preflight
python3 beginner-v9.py fetch-source
```

On Windows use `py -3` in place of `python3`. `preflight` reads the model of one ordinarily authorized ADB device and does not qualify flashing; `fetch-source` is intended to fetch pinned revision `1a7e7d6f9cf6de690e490c2339e30ded83529931`, launches no build, and the complete network run remains untested. `verify` / `stage` check four local ingredients (Image, DTB, initramfs, modules) against a separately trusted catalogue and its SHA256; the catalogue and OEM ingredients are not in the public package. Stop on mismatch. Staging creates only a new regular PC directory and receipt, not a phone write. The full fresh-install procedure remains incomplete.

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

- [Linux issue](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/issues/new?template=linux-bug-en.yml) · [Windows/WinPE issue](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/issues/new?template=windows-bug-en.yml) · [feature request](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/issues/new?template=feature-en.yml) · [accessibility](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/issues/new?template=accessibility-en.md).
- [Reporting example](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/main/REPORTING.en.md) · [Discussions](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/discussions) · [4PDA project thread](https://4pda.to/forum/index.php?showtopic=1132543).
- [Security reporting policy](SECURITY.en.md) — do not disclose vulnerability details publicly.

Include model, commit, environment, expected/observed behavior, reproduction steps, repetitions, what was tested and what remains untested. Share the minimum sanitized excerpt. Do not post personal data, private paths, keys, complete logs or device images. A diagnostic P/W selection is not entry to a Windows kernel.

[Beginner practical preparation and v9 test](BEGINNER-GUIDE.en.md) · [Historical versions (not an installer)](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/main/docs/wiki/Version-History.en.md)
