# How to report a problem

[Русский](REPORTING.md)

1. [Search existing reports](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/issues). For the same symptom in the same build, add your observation there. Otherwise open a [Linux report](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/issues/new?template=linux-bug-en.yml) or [Windows/WinPE report](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/issues/new?template=windows-bug-en.yml). You may also [reply on 4PDA](https://4pda.to/forum/index.php?showtopic=1132543).
2. In running Linux use Dolphin to open `~/.s10-diagnostics/reports/`. Check the time of `status.txt` and copy only the relevant excerpt from this test. `journalctl -b -p warning --no-pager` shows current-boot warnings; `uname -r` shows the kernel release. TWRP's `/tmp/recovery.log` reports Recovery operations, not the previous KDE session. If no report exists, say so and record the last line on screen.
3. Read a **copy** of the excerpt before submitting it. Remove passwords, PINs, tokens, user and network names, IP/MAC, serials, IMEI, UUIDs and full home paths. Crop screenshots to the relevant message. Do not upload disk images, full logs or memory dumps.

**Worked example** (illustrative, not a new test result):

> Model: SM-G973F, beyond1lte. Build: Linux v9; exact commit unknown. Stage: KDE → System Settings. Steps: open Settings, tap Display, do not tap Search. Expected: display settings with no keyboard. Observed: the keyboard covered the lower half of the page. Reproduced: 2 of 2. Log: no new report. Evidence: cropped screenshot.

**Forum template:** model; build/commit; stage and component; steps; expected; observed; attempts; not tested; sanitized excerpt or last screen line. Distinguish phone observation, simulation and compilation.
