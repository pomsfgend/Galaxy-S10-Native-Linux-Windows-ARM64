# Драйверы и помощь разработчиков

[Canonical milestone ledger](../../PROJECT-PROGRESS.md)

| Area | Linux | Windows |
|---|---|---|
| CPU/boot | KDE v9 reached; CPU6/trip2 cooling binding confirmed; full stress pending | EFI preflight only; #121 failed in UfsDxe before menu; #122 review-only compile/contracts PASS; not deployed, kernel pending |
| Storage | Working Linux filesystem, equal layout verified | Windows image bytes verified, UFS native owner unresolved |
| Display / GPU | Native DECON and Panfrost active; no ripple reported, mode switch pending | Native graphics pending |
| Touch & KDE | Basic touch works; v9 global emulation failed, native scroll/Dolphin corrections prepared; KWin 3.2 retry #7 SUCCESS; exact physical install readback, runtime pending | Native touch pending |
| Wi-Fi/BT | BCM4375 Semco scans and connects on v9; alternate profile untested; BT discovery works | Network drivers not runtime verified |
| Sensors | SSP/DT built; accelerometer not registered, auto-rotate failed; new configuration prepared | Native sensor support pending |
| Audio | v9 quiet output persists; next audio profile prepared, hearing test pending | Native audio pending |
| USB and power | Ordinary charging observed; full Type-C/PD/host pending | Native USB/power pending |
| Cameras/flash | Future goal (rear); no completed test | Future goal |

## Help wanted
- Maintainers familiar with standard Exynos UFS ownership, ACPI resources and common boot route for exact SM-G973F.
- Linux developers for DECON/panel, KWin ARM64 gestures/keyboard/cutout, SSP/IIO rotation and ABOX audio.
- Hardware testers with exact SM-G973F, preferably EUR OPEN 26; clearly distinguish other revisions. Testers should provide exact version and sanitized observations, positive or negative.
- Documentation/reproducibility reviewers and fixes to licensed open source.

[Report an issue](https://github.com/pomsfgend/samsung-s10/issues/new/choose) · [Contributing guide](../../CONTRIBUTING.md) · [Logs guide](Logs-and-Reporting.md)
