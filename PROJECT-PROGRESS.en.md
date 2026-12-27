# What works on our board

[Русский](PROJECT-PROGRESS.md)

Latest device report: 27 December 2026, SM-G973F. **Observed on the phone**, **tested on a PC** and **not tested** describe different evidence.

| Area | Observed | Still unverified |
|---|---|---|
| Selector and storage | P/W/L responds. Windows 11 Pro ARM64 23H2 was written to partition #41 (~50 GB) and read back; Linux has its own #39 partition. | This is the test board's layout, not a stock-phone recipe. |
| Linux v9 | KDE runs; DECON drives the display and Panfrost provides OpenGL ES 3.1. OLED brightness works. Corrected auto-rotation passed the second run. | Physical mode switching, higher GPU clocks, Vulkan and HDR are unverified. |
| Radios | Semco Wi-Fi connected; one test measured 240.8 Mb/s down and 169.61 up. Bluetooth discovers devices. | Throughput depends on the network; pairing and the Murata configuration need separate proof. |
| Input and audio | Basic touch works and the speakers produce sound. | Cross-app scrolling, unsolicited keyboard openings, volume and speaker quality need further testing. |
| WinPE and Windows | EFI accepted the boot manager. WinPE preflight evaluates memory; the Windows check sees the partitions. | Neither kernel, the Windows desktop, device enumeration nor OS storage ownership is confirmed. |
| Dock | A separate healthy board running stock Android showed a mouse, power and HDMI 1080p60. | This does not establish native Linux/Windows USB or HDMI, or operation without CC. |

**What Windows still needs:** verified ACPI tables, interrupt controller and timer handoff, and a native Windows driver that takes ownership of UFS. Compiled firmware and mock-register tests are not evidence of this handoff.

[Full milestone ledger, counts and per-version history](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/3150d491c53babf2c3541372d21eadb278015f91/PROJECT-PROGRESS.md) · [Driver sources](DRIVERS.en.md) · [How to reproduce a result](docs/installation/README.en.md)
