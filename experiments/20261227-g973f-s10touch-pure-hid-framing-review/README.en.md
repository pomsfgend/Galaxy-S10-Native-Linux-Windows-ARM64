# S10Touch: pure HID framing for SM-G973F

[Русский](README.md)

**Isolated source review, not a Windows driver.** GPL-2.0-only adaptation from [WU4NK/exynos-woa, commit 55d548042a3078640c380923e1a9d7067f753f4e](https://github.com/wu4nk/exynos-woa/tree/55d548042a3078640c380923e1a9d7067f753f4e/drivers/S10Touch) for the y771 touchscreen. Retains the exact upstream HID descriptor bytes and bounded in-memory parsing of supplied events. No standalone controller reads, hardware access, transport, operating-system binding, input capture or data transmission.

## Sources and license

- [S10Touch.h](https://github.com/wu4nk/exynos-woa/blob/55d548042a3078640c380923e1a9d7067f753f4e/drivers/S10Touch/S10Touch.h) (blob `e5d5498a17b09257cbfc458e58a3c69acdf8645d`), [Hid.c](https://github.com/wu4nk/exynos-woa/blob/55d548042a3078640c380923e1a9d7067f753f4e/drivers/S10Touch/Hid.c) (`fd853041c59af7c19ee40cc44a10a57e2087f854`), and [Driver.c](https://github.com/wu4nk/exynos-woa/blob/55d548042a3078640c380923e1a9d7067f753f4e/drivers/S10Touch/Driver.c) (`922b70d9f4c0a9ca2a2e5811223eeb15a6fab195`).
- Authors and contributors are credited in the [upstream NOTICE](https://github.com/wu4nk/exynos-woa/blob/55d548042a3078640c380923e1a9d7067f753f4e/NOTICE) and repository history. HID format/events follow TheMorc/S6SY761Touch (Richard Gráčik, Gustave Monce, TAOcroatia) and Linux sec_ts/s6sy761 (Andi Shyti, Samsung Electronics). Original licenses and attribution are preserved; only the pure GPL-2.0-only portion is included, not transport code. [Full GPL-2.0 text](COPYING-GPL-2.0.txt).

## Verified scope

- 654-byte descriptor: ten logical finger collections, 504 input bits plus report ID, 64-byte input report, 2-byte maximum-contact feature report.
- Synthetic C host fixture: MSVC 19.44.35229, SDK 10.0.22621.0, `/std:c17 /W4 /WX /O2 /MT /GS /guard:cf /Brepro`; compile/run RC0, zero warnings, 23 assertion sites and 32 actual evaluations PASS.
- Separate ARM64 compile with MSVC 19.44.35229 and WDK 10.0.26100.0 headers: RC0, zero warnings, AA64 COFF 6541 bytes, no DriverEntry or transport symbols; object not linked.
- Exact fixture and pure core source files are included. No HIDClass, HLK or device execution; no INF/SYS/CAT package produced.

A standard SPB/I2C provider, power lifecycle, verified resource ownership and separate KMDF/HID lifecycle validation remain necessary. None of these materials can be installed as a driver. No controller transport code is published here. The test only processes synthetic arrays, without a phone attached. Current Linux and Windows builds are unchanged.

[Source provenance](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/main/UPSTREAM.en.md).
