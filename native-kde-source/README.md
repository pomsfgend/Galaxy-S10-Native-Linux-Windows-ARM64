# Native KDE milestone — preserved source deltas

These are exact small source/configuration files from the tested G973F build, not a complete installer or a universal phone image. Full local source archives and raw device reports remain private. All listed files have the original bytes; checksums below identify the source version.

## Provenance

- Kernel: [Omnipha Linux source cf43bd497a4775d2adc996d1a97f0af552e5874c](https://github.com/omnipha/linux-samsung-s10-exynos9820/tree/cf43bd497a4775d2adc996d1a97f0af552e5874c). `systemd-fhandle-only.diff` is the project configuration change enabling standard CONFIG_FHANDLE; normal Kconfig selected EXPORTFS. `original-to-resolved21b.diff` records the resulting config delta. `modem-disabled-only.diff` is the board-specific choice to disable the defective modem, not a general requirement. Upstream kernel license and notices remain applicable.
- U-Boot: [chiffathefox dec4927b4ad5b789b0854050096fc80250627de7](https://github.com/chiffathefox/u-boot/tree/dec4927b4ad5b789b0854050096fc80250627de7). The Linux-first selection patch is an incremental project delta over the earlier visual/GPT diagnostics. It chooses the ordinary exact EFI loader file in the specific tested configuration and falls back to the normal manual menu on return/failure. The hardcoded path and size are not a universal discovery or authenticity guarantee. It is not a replacement for the complete upstream source or earlier patches. U-Boot upstream GPL-2.0+ notices remain applicable.
- `90-g973f-virtualkeyboard.conf`: ordinary project SDDM Breeze + Qt virtual keyboard configuration, applied to the live Linux rootfs and followed by user-confirmed desktop login.
- `g973f-report.sh`: project-authored local passive hardware inventory script, no root required or network transmission; it attempts redaction, but output must still be reviewed before sharing. Only the script is published, not the physical device report. Original project licensing remains as described in ../LICENSES.md.

| File | SHA-256 |
|---|---|
| `systemd-fhandle-only.diff` | `de6ff6c64db1cf8576aed77a9c5239807b51d7dddef94160a1902b623af8d810` |
| `original-to-resolved21b.diff` | `ace8d7887e55607c7b06d53edf5f78ab26b11129996e57ad08cbc5f7d94fd0fc` |
| `modem-disabled-only.diff` | `5f081ce35553898af4fa9aa00e25fa287719ea45e21dfb05bc968e8ba9715ab4` |
| `provenance.json` | `6043f8e550bbf8a6d98e08a4e5b361407f16e656755d105434ad7b4da496e471` |
| `linux-first-selection.delta.patch` | `0569e1c8b8f65f3b03f5a1e4c045f1e3d84c01c23e75617033f693956e267535` |
| `90-g973f-virtualkeyboard.conf` | `b08d80885f8590a6c4250164fb955956a2af5b26a32ad74ee5782e153fc84704` |
| `g973f-report.sh` | `9d4ce8ad40bd8a3ff44a5bf4bfda7fac42a4312d01f8f453e1f65edc5c1f4022` |

The actual Linux-first BOOT artifact was 950,272 bytes SHA-256 `9b7904b4cb8075f9c6c1c04126dce778e41fd3ebb307418a0f3f72c573eced46`; private source archive SHA-256 `858266a9f94fe4cd46c8dcaec83c81e3c2069e79a4ee87dac904d3b8415b6f30`. Neither binary nor full private archive is distributed here. Native KDE desktop was physically reached on the development phone; peripheral and dual-boot readiness remain separate work.
