# R3: ordinary MCLK2 provider review

[Русский](README.md)

**Source and separate offline compilation only.** Reviewed the ordinary SEC MFD / Common Clock Framework path for S2MPS19, from which the CS47L93 codec can receive a 32,768 Hz MCLK2. External author observations do not verify our board or establish increased loudness.

## Pinned sources

- [Provider commit 91e86ff7](https://github.com/omnipha/linux-samsung-s10-exynos9820/commit/91e86ff7af465b62d91ed2b19289fc0c3ac5e2e6) for beyond2lte; only clk-s2mps11.c and sec-common.c changes selected, not the whole mixed patch.
- [Consumer commit 096d34b2](https://github.com/omnipha/linux-samsung-s10-exynos9820/commit/096d34b20b7ba42922244c58a655876eeb0e18c8) for beyond1lte, exact SM-G973F model; ordinary MCLK2 reference.
- [Madera system-sleep commit 0860dabd](https://github.com/omnipha/linux-samsung-s10-exynos9820/commit/0860dabd419c9e1bf5b5606ee6750e9ce1478ec5) — separate reference, not included in the build.

The [R3-context provider patch](mclk2-provider-r3-context-only.patch) retains the positional platform_device_id initializer and the older S2MPS19 MFD table without the later RTC cell. It contains no FSYS0A, DT, binding or configuration changes.

## Result

| Object | Check |
|---|---|
| clk-s2mps11.o | ARM64, RC0, 221,968 bytes |
| sec-common.o | ARM64, RC0, 203,864 bytes |
| R3 baseline files | Before/after checksums match |
| CONFIG_COMMON_CLK_S2MPS11 / DT | Unchanged, provider not activated |

The objects were built separately with frozen R3 headers, not linked into a new kernel or installed. The [exact review receipt](compile-receipt.json) records source and object hashes, not the binaries.

The [Madera reference patch](madera-sleep-reference-only.patch) passed applicability checking only; not applied or compiled. The older cf43 runtime-resume reset path differs from the later AoD/restore/notifier sequence. Current working Madera remains unchanged. Coherent review of the normal provider and consumer, power lifecycle, suspend/resume and codec path is still required before testing. Loudness, streaming and hardware operation are not established by this check.

## License

[clk-s2mps11.c](https://github.com/omnipha/linux-samsung-s10-exynos9820/blob/cf43bd497a4775d2adc996d1a97f0af552e5874c/drivers/clk/clk-s2mps11.c) and [sec-common.c](https://github.com/omnipha/linux-samsung-s10-exynos9820/blob/cf43bd497a4775d2adc996d1a97f0af552e5874c/drivers/mfd/sec-common.c) are GPL-2.0-or-later; original Samsung Electronics (2013/2014; 2012) and Linaro (2025) notices are retained in the base files. [madera-core.c](https://github.com/omnipha/linux-samsung-s10-exynos9820/blob/cf43bd497a4775d2adc996d1a97f0af552e5874c/drivers/mfd/madera-core.c) is GPL-2.0-only, Cirrus Logic (2015–2018). Change contributors are credited in the pinned commits; [exact GPL-2.0 text from the kernel tree](LICENSE-GPL-2.0.txt). Two isolated patches and review results only, without firmware, binaries or private logs.
