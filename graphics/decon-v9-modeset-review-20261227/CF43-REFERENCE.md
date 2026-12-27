# Exact cf43 reference / Точный cf43 reference

Original public commit [cf43bd497a4775d2adc996d1a97f0af552e5874c](https://github.com/omnipha/linux-samsung-s10-exynos9820/commit/cf43bd497a4775d2adc996d1a97f0af552e5874c) resolved through GitHub API. The similarly named fork does not resolve this commit. This receipt is source/ABI evidence, not proof of device operation; the configuration below is a **subset**, not sufficient to reproduce the entire v9 build.

Оригинальный публичный коммит разрешается через GitHub API; одноимённый fork его не содержит. Сверка точных исходников выполнена независимо от офлайн-сборки. Конфигурация ниже — только выдержка, а не полный рецепт воспроизведения v9.

| Source relative path | SHA256 public cf43 = local v9 |
|---|---|
| drivers/gpu/drm/exynos/exynos_drm_dsi.c | 9a849d3bcc711a2734119e7f4101217bd7ec904b9b8fd1337a33ae2b74a747e0 |
| drivers/gpu/drm/bridge/samsung-dsim.c | 722f9ea0d8d230840859184e01a226ce1576bbc2f14f1d3bce7691bb050387ca |
| drivers/phy/samsung/phy-exynos-mipi-video.c | 9c89bf710dc8b2cabc376e7395a7a9f8ab88d9d6790866f852862517e5d33b10 |
| include/video/mipi_display.h | 36fc5778eda7503f25df5d75dcd8dd70e9bf7df20b387b3adcd05185391f23ab |
| include/drm/drm_modes.h | d2502e077f292cffda4ca98d8c83df610397cb62637bb932d3b4256c9ce73759 |
| drivers/gpu/drm/drm_simple_kms_helper.c | 225c8046e45d6b6a46f3c146ed2eec86f1e13d984e9cc7da54400d872828aeb7 |
| arch/arm64/boot/dts/exynos/exynos9820.dtsi | 5ec453f289785efd72d32e66d1e4c4f30c6e16a13d6867d527231f7052f0d675 |

Clock driver `drivers/clk/samsung/clk-exynos9820.c`: public SHA 7c90c289fc9e0a26c67bda8965c771531683400ee93f5a02c943c9d8b574bee8; v9 local SHA e5db0924c6e3d9ddf34da1c0147070d2f4dd453c669bc2ea68f1affebeee104f. Full diff shows only PERIC1 USI16 clock additions for sensor work; DPU section unchanged. / Изменения только USI16 PERIC1, DPU без изменений.

Exact current v9 kernel release: `7.2.0-rc2-gcf43bd497a47-fhandle-s10v9`. Config SHA256 ffee8b8e2295e275812f4e01a939967d8b7c3f4792fa24430ad0a3fed6adc296. Relevant subset:

```text
CONFIG_LOCALVERSION=""
CONFIG_ARM64=y
CONFIG_SMP=y
CONFIG_PREEMPT=y
CONFIG_MODULES=y
CONFIG_MODVERSIONS=y
CONFIG_PM=y
CONFIG_PM_GENERIC_DOMAINS=y
CONFIG_REGULATOR=y
CONFIG_DRM=y
CONFIG_DRM_KMS_HELPER=y
CONFIG_DRM_GEM_DMA_HELPER=y
CONFIG_DRM_BRIDGE=y
# CONFIG_DRM_SAMSUNG_DSIM is not set
# CONFIG_DRM_EXYNOS is not set
CONFIG_COMMON_CLK=y
CONFIG_COMMON_CLK_SAMSUNG=y
CONFIG_IOMMU_SUPPORT=y
CONFIG_EXYNOS_IOMMU=y
# CONFIG_PHY_EXYNOS_MIPI_VIDEO is not set
```

Patch2 actual ARM64 module was linked with exact v9 toolchain and BTF, vermagic `7.2.0-rc2-gcf43bd497a47-fhandle-s10v9 SMP preempt mod_unload modversions aarch64`. 110 baseline import CRC rows unchanged plus `drm_mode_equal` CRC 0x0d9b4753 verified against exact Module.symvers. This does not prove a new independent DSIM/PHY provider; these existing generic drivers are disabled and their source lacks 9820 match.

Licensing: upstream file-specific GPL terms apply; no upstream kernel source is copied into this note. See [GPL-2.0](LICENSES/GPL-2.0). No private local paths, logs, images or proprietary binaries.
