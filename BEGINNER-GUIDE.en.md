# POCKETNEX — for beginners

[![DOWNLOAD POCKETNEX — coming soon](https://img.shields.io/badge/DOWNLOAD%20POCKETNEX-COMING%20SOON-2563EB?style=for-the-badge&logo=github&logoColor=white)](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/releases)

**Installer in development.** Windows and Linux downloads will appear here after validation. A complete installation release is not available yet.

[Русский](BEGINNER-GUIDE.md) · [Developer guide](DEVELOPER-GUIDE.en.md) · [Home](README.en.md)

Want to try desktop Linux on the Galaxy S10? **Linux v9 has booted on our test board. Windows has not.** Verified model SM-G973F (Exynos, 128 GB/8 GB); other variants are unverified.

## Download and install

**The complete automatic installer is still in development.** A public package for a clean phone is not available yet. Once validation finishes, this page will offer one download for Windows and one for Linux.

Planned installation flow:

1. Download and run one file for your computer.
2. Choose **verified v9** or an **experimental build** with its change notes.
3. Connect the phone via USB. Enable debugging: Settings → About phone → Software information → tap Build number seven times → Developer options → USB debugging. Approve on the phone.
4. The wizard checks compatibility, downloads required files and guides installation. It displays any manual step and asks for consent to data loss before writing. Back up files beforehand.

**The installer is still being tested on computers.** It has not yet been tested on an unprepared phone. Downloads will be available after validation.

## What already works?

| Feature | Status |
|---|---|
| Native Linux / KDE desktop | ✅ v9 booted on the specific phone. |
| Display, brightness, touch, rotation | ✅ Basic operation observed. |
| Wi-Fi and internet connection | ✅ Semco configuration; alternatives still to be compared. |
| Bluetooth | 🟡 Device discovery; pairing and transfer unverified. |
| GPU acceleration | ✅ Panfrost/OpenGL ES 3.1; Vulkan and clocks unverified. |
| Video | ✅ 2K; 🟡 earlier 4K with minor stutter. |
| Audio | 🟡 Audible output; volume, stereo, distortion and microphone require tests. |
| On-screen keyboard and gestures | 🟡 Partial operation. |
| Charging | 🟡 Basic charging; fast charging, PD and OTG unverified. |
| Cameras, GPS, external displays, HDR | 🔴 Working result on our board not established. |
| Windows 11 / WinPE | 🔴 Kernel not booted in our configuration. Not a working OS option. |
| Modem and front camera | ⚪ Excluded from current hardware testing. |

If Linux is already installed, see the [phone checklist on this page](#phone-test). Report version, stage and error on [GitHub Issues](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/issues) or [Telegram @g2gb2b](https://t.me/g2gb2b).

<a id="pc-test"></a>

## Legacy PC preparation helper (not an installer)

<details>
<summary>Download details — checksums, modes and helper tests</summary>

Download [POCKETNEX-v9-host-prepare.zip](https://raw.githubusercontent.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/9372c752cdb4c5009fc180995fc44bfcf3e98155/beginner-v9/POCKETNEX-v9-host-prepare.zip) (40,075 bytes, SHA256 `330f796c675f5532a620444f20b78af95c7db496e7d0cc722056c8e5309e8b97`). This is source for a preparation helper, not an OS image or flasher. Check SHA256 in PowerShell with `Get-FileHash .\POCKETNEX-v9-host-prepare.zip -Algorithm SHA256` or Linux with `sha256sum POCKETNEX-v9-host-prepare.zip`. Compare the displayed hash, then extract into a new directory.

- Windows: install [official Python 3](https://www.python.org/downloads/), open `START-WINDOWS.cmd`.
- Linux: use Python 3 from the distribution and run `sh start-linux.sh` in the extracted directory.
- Menu item 2 reads model information from exactly one normally authorized ADB device without printing its serial or writing anything. A model mismatch or unknown state halts preparation.
- Item 4 can obtain pinned historical source, not a finished v9. Checks/local staging require a separately trusted catalogue and four ingredients not in the public ZIP. Windows is explicitly unavailable in the menu.
- Menu item 7 offers an eleven-stage guided simulation, optional audible hints and a local JSON report. It checks a mock geometry for fixed 50 GB + 50 GB, not the real phone's storage. No phone operations are performed.
- Menu 8 fetches and verifies the exact historical ExtremeROM recovery archive from the pinned public publisher, and keeps only the verified compressed recovery member in a new private PC folder. Menu 9 compares a local original archive. No phone writes, no staging of vbmeta, and no proof of the installed recovery's bytes. [Recovery details](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/9372c752cdb4c5009fc180995fc44bfcf3e98155/beginner-v9/RECOVERY-IDENTITY.md).

Helper tests on Windows and Linux: 53/53 tests passed on both platforms; an actual recovery download and verification also passed on the PC. End-to-end source retrieval and a fresh phone installation with this helper have not been tested. [Source and tests](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/9372c752cdb4c5009fc180995fc44bfcf3e98155/beginner-v9).

Previous source archive (version 1, for reproducible checks only): [v1 ZIP](https://raw.githubusercontent.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/b0f12d7a9702212aa592d64f9a034d00ef140a3e/beginner-v9/POCKETNEX-v9-host-prepare.zip).

</details>
<details>
<summary>Model compatibility, backup and future installation</summary>

The target is **SM-G973F (beyond1lte, Exynos 9820, ARM64)**. The test phone has 8 GB RAM and 128 GB UFS. S10e, S10+, Snapdragon S10 and other model numbers are not confirmed by this project. In Android's About phone and Software information, check the exact model, OS version, firmware build and bootloader revision; the S10 brand alone is insufficient.

If USB debugging is already authorized on your own phone, these commands read model properties without writing anything:

```text
adb devices
adb shell getprop ro.product.model
adb shell getprop ro.product.device
adb shell getprop ro.build.version.release
```

Run on the PC with [official Android Platform Tools](https://developer.android.com/tools/releases/platform-tools). Windows may require [Samsung USB drivers](https://developer.samsung.com/android-usb-driver). If the device is not authorized, the model is uncertain or another device is attached, stop. Do not publish the identifier printed by `adb devices`.

## 3. Preparing your own phone (before any installation)

**Experimental work only.** By choosing to modify your own test device you accept the risk of data loss and an unbootable system. The project is not a consumer-ready release. The PC-only checks below do not require flashing.

1. Back up the data you want to keep to another physical drive or backup service and verify it opens ([official Samsung backup guidance](https://www.samsung.com/us/support/answer/ANS10002780/)). Have the account credentials required after recovery. Obtain matching stock firmware for the exact model, region and accepted bootloader revision, and identify a standard recovery method beforehand.
2. If the bootloader is locked, **unlocking is not needed for the PC test**. For a future installation, the owner must have the ordinary OEM Unlock option. The [LineageOS documentation for this exact model](https://lineageos.github.io/lineage_wiki/devices/beyond1lte/install/) describes the normal pre-install/OEM unlock procedure; consult that part only, not the LineageOS installation steps. Android's [bootloader documentation](https://source.android.com/docs/core/architecture/bootloader/locking_unlocking) explains OEM Unlock and the required data reset.
3. Only when you are ready for data loss and a verified installation kit exists: enable Developer Options via the build number in Settings, then enable OEM Unlock if the firmware offers it. On this model, Samsung Download Mode is entered by powering off and holding Volume Down and Bixby while connecting USB to the computer. Use only the unlock confirmation offered by the device itself and follow its on-screen instructions. **This wipes userdata; after reboot, complete the regular Android setup and confirm the normal OEM Unlock/unlocked status shown by the system.** If the option is unavailable before unlocking or unknown account credentials are requested, do not bypass restrictions; consult the owner or official support.
4. The previously working test phone used **custom TWRP from the ExtremeROM Odin package** (not an official Team Win release). Two local copies of `ExtremeROM_Nexus_G973_TWRP_OdinPack_v2.tar` matched byte-for-byte; the compressed recovery image also matched a separately archived recovery-only copy. The currently installed recovery's hash and a reproducible fresh installation have not yet been verified. See the [public archive release with matching SHA-256](https://github.com/DaDevMikey/OneROM/releases/tag/v9.5.0.4), the [original ExtremeROM project](https://github.com/ExtremeXT/ExtremeROM), [model list](https://github.com/ExtremeXT/ExtremeROM/wiki/Supported-models) and [original recovery source tree](https://github.com/ExtremeXT/android_device_samsung_exynos9820) for provenance, not as instructions to install a random recovery. Do not select or download another recovery manually. The helper now retrieves and checks the exact historical archive automatically on the PC (menu 8); it does not install it or identify the installed bytes. Binaries cannot be redistributed without rights.
5. Modified firmware may permanently change the [Knox Warranty Bit](https://docs.samsungknox.com/admin/fundamentals/whitepaper/samsung-knox-mobile-security/system-security/hw-backed-security/) and affect attestation-dependent apps, warranty service, data access and recovery. Do not use your primary phone without an independent backup. Proceed to system installation only with the procedure for an actual verified release.

**What cannot yet be downloaded and installed from stock:** a complete v9 kit validated on a clean device (prepared boot chain, exact kernel + DTB + matching initramfs and modules, Arch rootfs, SHA256 manifest, target-layout check, installation and rollback procedure) has not been published. The [Releases page](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/releases) has no qualified installation release. Source and separately checked build materials exist; the [v9 offline checkpoint](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/linux/native-kde-source/post-login-v9/README.md) is not an install image. **Wait for the complete kit; do not combine arbitrary versions.**

### The test phone's partition layout

On the experimental 128 GB storage, the layout included a separate FAT EFI System Partition (ESP, 512 MiB), Linux ext4 and Windows NTFS of approximately 50 GB each, with factory and Recovery partitions preserved. This is a laboratory example, not a universal template. Never copy physical partition numbers or sizes to another handset. A future installer must first verify the actual model, capacity, free space, current partition table, independent backup and recovery path, then obtain confirmation of the selected layout. Do not use partition deletion or formatting commands from historical reports.

**Larger UFS capacity:** hardware validation covers only the SM-G973F with 128 GB UFS and 8 GB RAM. [Samsung lists a Galaxy S10 variant with 512 GB storage and 8 GB RAM](https://www.samsung.com/uk/support/mobile-devices/key-differences-between-the-galaxy-s10-phones/), but its layout and POCKETNEX installation have not been qualified. For a future verified 512 GB installation the intended allocations remain roughly 50 GB for Linux and 50 GB for Windows, not half of the total storage for each OS; no automatic expansion of these partitions or modification of remaining space is planned. Do not clone the 128 GB device's GPT or infer sizes automatically. The 1 TB/12 GB option belongs to Galaxy S10+ and is outside this project's target model.

</details>
<details>
<summary>Optional deeper PC source test (for advanced users)</summary>

Use normal Ubuntu 24.04 x86-64. On Windows 10/11, you can install [Ubuntu 24.04 under WSL2](https://learn.microsoft.com/windows/wsl/install) with `wsl --install -d Ubuntu-24.04` in PowerShell. Run the following in the Ubuntu terminal. Internet access is needed for two pinned source revisions.

```bash
sudo apt update && sudo apt install git curl python3 clang-19 gnupg gpgv util-linux e2fsprogs
mkdir -p ~/s10-check && cd ~/s10-check
curl -fL https://raw.githubusercontent.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/3150d491c53babf2c3541372d21eadb278015f91/build/s10-bootstrap.py -o s10-bootstrap.py &&
printf '%s  %s\n' fd96c3fec600c3ae1f84ed1fff13e9046ea917f9886bf7e36c09c11cd5a64d84 s10-bootstrap.py | sha256sum -c - &&
python3 s10-bootstrap.py
```

The checksum is checked before execution. Do not run Python as root. The script does not install a phone OS: it builds and runs five groups of tests on the PC. The last line `PASS: published offline host tests...` means those checks passed. If you see `STOP:` or checksum verification fails, do not substitute files: record the first meaningful error, Ubuntu version and command. [Verified bootstrap record](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/main/build/verified-checkpoint.md).

</details>

<a id="phone-test"></a>

## Complete checklist — only if Linux v9 is already installed

1. Record the exact model and current build. Use only its documented menu. P and W are WinPE/Windows checks; record the last line and whether the menu returns. A logo or accepted EFI file is not a Windows boot. Select L and wait for login and KDE.
2. If a Linux diagnostics launcher exists on the desktop, run it once. In Dolphin open `~/.s10-diagnostics/reports/`, check fresh timestamps including `status.txt`. If the launcher/report is absent or closes immediately, say so. An old log does not prove a new test result.
3. Check each feature permitted by your configuration manually:

<details>
<summary>1–4. Startup, lock, input, keyboard</summary>

| What to test | What is known on v9 | How to observe and record |
|---|---|---|
| Menu, boot, login and splash | L reaches KDE; P/W are checks only. Technical console lines appeared before and after the logo. | Capture the menu and last line; note whether L reaches password entry and desktop, how long boot takes, and lines around the splash. |
| Lock, logout, rotation | KDE auto-rotation confirmed. Login/lock background can turn partly white and elements shift; logout led to power-off. | Rotate in all four orientations in KDE and on the lock screen; check centered buttons/background, then ordinary logout and whether login appears or device powers off. |
| Touch and gestures | Basic touch and Settings scrolling work with some lag. Dolphin single tap selects, sometimes three taps are needed to open; a Writer swipe sometimes selects text. | Select a file with one tap, open with two, try selecting three files and one-finger scrolling in a list/document. Record the gesture and app where it failed. |
| On-screen keyboard | Partial; panel icon sometimes opened settings instead of the keyboard. | Tap a text field, invoke keyboard using its icon, type sample text, switch layout and close; note unwanted opening, size and button accessibility. |

</details>

<details>
<summary>5–8. Display, video, graphics and performance</summary>

| What to test | What is known on v9 | How to observe and record |
|---|---|---|
| OLED, brightness, display | Native DECON, brightness and no earlier ripple observed. Physical display modes/refresh are not validated. | Change brightness through regular settings and check screen edges/artifacts. Save displayed mode information; KDE interface scale is not actual panel resolution. |
| Video, 2K/4K/HDR | 2K playback observed; earlier slight 4K stutter, HDR had overexposed image. Hardware decoder unproven. | Play an ordinary clip; record browser/player, selected quality, dropped frames/FPS if shown, audio, and HDR separately. Mark unavailable material/settings as not tested. |
| GPU and responsiveness | Panfrost and OpenGL ES 3.1 confirmed; PanVK installed, Vulkan unproven. 702 MHz and overclocking unconfirmed. | Open several windows, menu and scroll a webpage; if System Information shows graphics, record driver/version. Perceived responsiveness is not measured FPS. |
| CPU, RAM, thermal, power saving | KDE works; full stress/power-saving and frequency measurements remain unqualified. | Use the normal system monitor to note CPU/RAM at idle and opening apps, displayed temperature if available. Record slowdown/heat and presence of power-saving controls without changing clocks or power limits. |

</details>

<details>
<summary>9–12. Network, sound, storage and apps</summary>

| What to test | What is known on v9 | How to observe and record |
|---|---|---|
| Wi-Fi | Semco connects; previous test 240.8/169.61 Mb/s, R3 −65 dBm and 650/130 Mb/s link rate, not Internet speed. | Connect to your own network, record band/signal and separate Internet speed test. Do not expose network name or addresses. |
| Bluetooth | Device discovery confirmed; pairing and transfer unproven. | Check discovery and pairing to your own accessory separately; note audio/input if connected. |
| Speakers, microphone, EQ | Audio audible but quiet on lower speaker at 100%; artificial stereo gain caused distortion. EasyEffects installed, effect unproven; microphone not confirmed. | At normal volume test mono (bottom speaker), stereo and speech audibility; if recording is available, record brief sample voice. Note volume/EQ; do not force gain. |
| Storage and apps | KDE boots from UFS; full speed measurements not validated. | Create a small disposable file in your home directory, copy/open it; launch Dolphin, browser and LibreOffice. Note hangs; do not modify partitions. |

</details>

<details>
<summary>13–16. Charging, peripherals, sensors and Windows</summary>

| What to test | What is known on v9 | How to observe and record |
|---|---|---|
| Battery, ordinary/fast charge | Ordinary charging observed; TWRP displayed Fast charging but PD power was not measured. Linux fast charge unconfirmed. | Attach a working standard charger, record indicated state and current/power only if normally measured, noticeable changes. Do not connect damaged or modified electrical circuits. |
| USB, OTG, dock and HDMI | In R3 the dock charged but mouse and storage did not enumerate. A separate healthy Android board displayed 1080p60 HDMI, not proof in Linux. | With intact connector and standard equipment only, check mouse, storage, charge and monitor separately; record every enumerated device and normal disconnect/reconnect result. |
| Camera, GPS/GNSS, other sensors | Unconfirmed in our build; front camera and modem excluded on the specific test board. | If an ordinary app is available, test camera launch/capture and location with explicit consent; do not publish photos/coordinates. No app or feature: mark unsupported/not tested. |
| Windows and WinPE | Not available as working OS. EFI/memory diagnostic checks only; kernel not booted. | In diagnostic P or W record choice, last line and whether menu returns. A logo is not a Windows boot. |

</details>

<details>
<summary>Troubleshooting and logs</summary>

In KDE use `uname -r` for the kernel release and `journalctl -b -p warning --no-pager` for current-boot warnings. TWRP's `/tmp/recovery.log` refers to Recovery, not necessarily the previous Linux session. If a missing-module message (for example `autofs4`) or a CMU/clockout/SPI error appears, record the full line and when it occurred; do not guess the error text. A fast automated test is not by itself proof that every stage ran: inspect the fresh report and identify skipped checks.

</details>

<details>
<summary>How to stop or return to stock</summary>

Close the helper; it makes no phone changes, so an Android phone needs no restoration. If a custom system has already been installed, restore only using a verified Samsung factory firmware matching your exact model, region and accepted bootloader version, a tested backup and official support ([Samsung support](https://www.samsung.com/support/)). Return from POCKETNEX has not yet been verified; do not flash random files or change settings blindly. If uncertain, stop and ask for help.

</details>

<details>
<summary>Where and how to report a problem</summary>

Open the [Linux issue form](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/issues/new?template=linux-bug-en.yml) or [Windows/WinPE form](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/issues/new?template=windows-bug-en.yml) for diagnostic entries. For proposals: [feature form](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/issues/new?template=feature-en.yml). [All GitHub Issues](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/issues). Without GitHub: [the project thread on 4PDA](https://4pda.to/forum/index.php?showtopic=1132543) or optional direct support in Telegram [@g2gb2b](https://t.me/g2gb2b).

Supply model (never serial number), build/version or commit, stage number/name and component, reproduction steps, exact error code/text, expected and observed behavior, number of repetitions and what was not tested. State the evidence level (source, compilation, simulation or physical phone). Attach a small sanitized log excerpt or screenshot only if useful. Remove passwords, PINs, tokens, names, network addresses, IMEI, serial numbers, UUIDs and full private paths. Do not upload complete device images or dumps. Use the same format if contacting Telegram; personal data is not needed.

**A successful PC test is not a working hardware feature.** For feature status and actual sources use the [developer guide](DEVELOPER-GUIDE.en.md).

</details>
