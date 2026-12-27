# Windows ARM64 — 27 Dec 2026 — R3

[Русский](STATUS.md)

| Component | State | Next check |
|---|---|---|
| P/W/L | 🟢 Selector and P/W diagnostic checks return; L starts Linux v9 again in R3. | Test the next integrated kit. |
| Windows 11 Pro ARM64 23H2 | 🟡 ~50 GB image written and read back; EFI accepted Boot Manager in diagnostics. | Kernel handoff and a working desktop. |
| WinPE | 🟡 EFI file and memory preflight only; no WIM or kernel boot. | Validate the environment and boot on the board. |
| UFS / ACPI / GIC / timer | 🔵 Component sources and host tests exist; Windows UFS operation not proven. | Native OS storage ownership, correct ACPI and interrupts. |

## Built, not yet validated on the handset

- [Mu #123](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/main/build/mu123-reproducibility-review-20261227/README.md): full RC0 build, 63 ARM64 PE components; no successful full-image device boot established. The coherent timer candidate Mu R124 (63 PE) completed a full RC0 offline build. Subsequent diagnostic R127: full RC0 compilation and packing (63 ARM64 PE components, 1438 CC calls, 9m 58s), BOOT 2,465,792 B; standard V2 owner and unchanged diagnostic guard verified. Not written to or booted on the phone.
- UFS R9: 49 offline tests reported by the development pass; a working Windows driver with controller ownership is unconfirmed. The [public preceding R8 source](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/main/experiments/20261227-native-ufs-r8) is not presented as R9.

[Chronology](docs/wiki/Version-History.en.md) · [Full preceding report](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/3150d491c53babf2c3541372d21eadb278015f91/STATUS.md).
