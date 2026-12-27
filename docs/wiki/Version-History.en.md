# Builds and verified results — 27 Dec 2026

[Русский](Version-History.md)

**Latest confirmed full Mu compilation: #123.** The next coherent timer candidate is being built. A compiled build number does not establish a successful OS boot.

| Build or checkpoint | Outcome |
|---|---|
| #120 | BOOT write and readback matched; first boot stopped in SecurityStubDxe before the selector. |
| #121 | Standard crypto provider build passed the previous stage but stopped in UfsDxe before the selector. |
| #122 | Offline Mu compilation, 63 PE components. Not deployed. |
| Linux v9 and two P/W/L runs | Selector responds; Linux reached KDE. Corrected sensor orientation confirmed in the second run. P/W diagnostics do not establish WinPE/Windows boot. |
| #123 | [Full RC0 compilation, 63 ARM64 PE components](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/main/build/mu123-reproducibility-review-20261227/README.md). Successful device boot not confirmed. |
| Next candidate | Full coherent timer build in progress; no final result yet. |

[Current hardware matrix](../../PROJECT-PROGRESS.en.md) · [Windows handoff status](../../STATUS.en.md) · [Historical milestone ledger](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/3150d491c53babf2c3541372d21eadb278015f91/PROJECT-PROGRESS.md).

## Early archive

The [original numbered builds #1–111](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/3150d491c53babf2c3541372d21eadb278015f91/HISTORY.md) and [machine-readable history](../../history.json) from 25 December preserve earlier outcomes and errors. This is a historical snapshot, not the current development build.
