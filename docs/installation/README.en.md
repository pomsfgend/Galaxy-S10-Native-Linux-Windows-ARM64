# Test a build on a Galaxy S10

[Русский](README.md)

**If the phone still runs stock Android, start with the [PC-only test](../../build/README.en.md). No public from-stock installation kit is available yet.** Do not repartition or flash historical images just because a build number matches.

## Before installation

1. Verify **SM-G973F**, **beyond1lte**, **Exynos 9820**. The S10 name alone is not enough. Record firmware and bootloader revisions, not serial numbers.
2. Back up your data away from the phone. Before any write, obtain the stock firmware for the exact model and bootloader revision, verify hashes and check access to Download Mode and Recovery. A copy on the same storage is not an independent backup.
3. The [4PDA bootloader unlock guide](https://4pda.to/forum/index.php?showtopic=963457&view=findpost&p=139612353) and [G973 ExtremeROM OdinPack reference](https://4pda.to/forum/index.php?showtopic=963457&view=findpost&p=133465198) describe different operations: unlock on the phone using the ordinary OEM procedure; use Odin to write a package. Unlocking erases data and may permanently change Knox status. It is not needed for the PC test.
4. The [Extreme TWRP v2 directory](https://disk.yandex.ru/d/JQtcGzZu8231SA) offers `ExtremeROM_Nexus_G973_TWRP_OdinPack_v2.tar`; byte identity with the test board's Recovery has not been established. [Odin](https://4pda.to/forum/index.php?showtopic=648344) · [Samsung USB drivers](https://developer.samsung.com/android-usb-driver) · [ADB platform tools](https://developer.android.com/tools/releases/platform-tools) · [project forum](https://4pda.to/forum/index.php?showtopic=1132543&view=findpost&p=146690581).
5. Proceed to device writes only with a release-specific procedure matching the model, file hashes, recovery route and complete component set. Without that procedure, stop at the PC test.

## If the research build is already installed

1. Note the build and phone orientation. Photograph the initial P/W/L menu. On a diagnostic kit select only the documented checks. Record the entry, final line and whether it returns. For P and W distinguish file admission, kernel entry and “not observed”; a logo is not a Windows boot.
2. Select L and wait for login and KDE. If the Linux diagnostics launcher is present, run it once. If it is absent or closes immediately, report that instead of installing anything. In Dolphin open `~/.s10-diagnostics/reports/`; check the newest timestamps and look for `status.txt`. An old report is not evidence for the current run.
3. Check what logs cannot see: all four orientations, brightness, selecting three files and opening one by double tap in Dolphin, scrolling a list and a document with one finger, and whether the keyboard waits for a text-field tap. Record physical display mode separately from KDE scaling.
4. Test Wi-Fi association, Bluetooth discovery separately from pairing, and speech at normal volume. For video include browser, resolution, frame rate and skipped frames where shown. Smooth playback alone does not establish hardware decoding. Mark skipped checks “not tested.”
5. If it hangs, note the last visible line; do not flash again just for a log. A short video without passwords or network names helps. [Where and how to send results](../../REPORTING.en.md).
