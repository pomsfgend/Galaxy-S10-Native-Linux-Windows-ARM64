# Драйверы и помощь разработчиков

[Canonical milestone ledger](../../PROJECT-PROGRESS.md)

| Area | Linux | Windows |
|---|---|---|
| CPU/boot | KDE reached; full stress and v9 pending | EFI preflight only; kernel pending |
| Storage | Working Linux filesystem, equal layout verified | Windows image bytes verified, UFS native owner unresolved |
| Display / GPU | simpledrm + Panfrost observed; DECON/mode switch pending | Native graphics pending |
| Touch & KDE | Basic taps work; KWin compiled and installed; gestures/keyboard/cutout tests pending | Native touch pending |
| Wi-Fi/BT | BCM4375 A/B profiles staged inactive; BT discovery works | Network drivers not runtime verified |
| Sensors | SSP/DT source & module offline; auto-rotate pending | Native sensor support pending |
| Audio | Prior quiet output/hiss; DSP name source compiled | Native audio pending |
| USB and power | Ordinary charging observed; full Type-C/PD/host pending | Native USB/power pending |
| Cameras/flash | Future goal (rear); no completed test | Future goal |

## Help wanted
- Maintainers familiar with standard Exynos UFS ownership, ACPI resources and common boot route for exact SM-G973F.
- Linux developers for DECON/panel, KWin ARM64 gestures/keyboard/cutout, SSP/IIO rotation and ABOX audio.
- Hardware testers with exact SM-G973F, preferably EUR OPEN 26; clearly distinguish other revisions. Testers should provide exact version and sanitized observations, positive or negative.
- Documentation/reproducibility reviewers and fixes to licensed open source.

[Report an issue](https://github.com/pomsfgend/samsung-s10/issues/new/choose) · [Contributing guide](../../CONTRIBUTING.md) · [Logs guide](Logs-and-Reporting.md)
