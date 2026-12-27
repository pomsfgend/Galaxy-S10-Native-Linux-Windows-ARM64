# R3: FSYS0A clock provider and autofs

[Русский](README.md)

**Source review, not a finished firmware image.** In exact v9, clock-names for existing CLK_DOUT_CMU_FSYS0A_BUS did not match the driver's bus name. The patch changes only usb31drd to bus, leaving values, clock rates and phandles unchanged. The config fragment enables CONFIG_AUTOFS_FS=y rather than absent autofs; no new register operations. In an isolated copy, olddefconfig and base/combined DTB compiles completed RC0, with one property delta and exact reproduction of the previous combined DTB. See [source-proof.json](source-proof.json). Full integrated build and device operation are not established by this receipt.

Apply only to a checked copy of exact v9; retain prior working Image, DTB and initramfs. Verify final config, module ABI, rebuilt initramfs and complete file inventory before testing. Optional clkout, USB, MFC, GPU/MIF and speculative MCLK2 are not included.

Sources: [Exynos9820 dtsi](https://github.com/omnipha/linux-samsung-s10-exynos9820/blob/cf43bd497a4775d2adc996d1a97f0af552e5874c/arch/arm64/boot/dts/exynos/exynos9820.dtsi), [CMU driver](https://github.com/omnipha/linux-samsung-s10-exynos9820/blob/cf43bd497a4775d2adc996d1a97f0af552e5874c/drivers/clk/samsung/clk-exynos9820.c), [autofs](https://github.com/omnipha/linux-samsung-s10-exynos9820/tree/cf43bd497a4775d2adc996d1a97f0af552e5874c/fs/autofs). DTS copyright © 2025 chiffathefox, SPDX GPL-2.0 OR BSD-3-Clause; preserve original notice in the base file. License texts in LICENSES. Project-authored documentation follows project terms.
