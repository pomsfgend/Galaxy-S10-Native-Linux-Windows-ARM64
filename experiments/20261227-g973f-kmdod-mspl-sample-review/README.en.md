# KMDOD: standard Microsoft sample review

[Русский](README.md)

**Independent offline WDDM interface build, not an SM-G973F driver.** Pinned [official Kernel Mode Display Only Driver sample](https://github.com/microsoft/Windows-driver-samples/tree/bc620750290b6bd463a8168ade5e54255ab9cac7/video/KMDOD), commit `bc620750290b6bd463a8168ade5e54255ab9cac7`. [Microsoft Public License (MS-PL)](https://github.com/microsoft/Windows-driver-samples/blob/bc620750290b6bd463a8168ade5e54255ab9cac7/LICENSE), Copyright (c) 2015 Microsoft; individual source notices remain applicable. Only a summary is published here; source is available at the primary link, no binaries are copied, and no GPL code is mixed into the sample.

| Check | Result |
|---|---|
| Exact source files | 16 verified |
| Toolchain | MSVC 19.44.35229, WDK 10.0.26100.4204 (headers and libraries 10.0.26100.0) |
| ARM64 compile | 7/7 translation units RC0: bdd, bdd_ddi, bdd_dmm, bdd_util, bltfuncs, blthw, memory |
| Linking | First attempt RC1120, second RC0 |
| Analysis artifact | AA64 Native SYS, 31,232 bytes, SHA-256 `8812a3052e50a56a9a88fd332b417b27d39b8f28e98e3d0c879a65d5f0a53bdb` |
| ApiValidator | RC0, static imported Universal DDI check only |
| Signature, resources, INF, installation | Not performed |
| Device operation | Not tested |

This Microsoft interface sample does not implement Exynos 9820 display hardware, GPU, display mode switching or brightness. A separate normal resource binding and target-board validation are needed; the broad sample INF must not be presented as a ready-to-install phone driver. The linked analysis SYS is not distributed. No active builds or handset were changed.
