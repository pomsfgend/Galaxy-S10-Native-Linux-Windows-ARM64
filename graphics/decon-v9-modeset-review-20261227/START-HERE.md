# Galaxy S10 G973F: DRM/DSIM modeset handoff / Передача разработки

## Русский

Это исходники **уже работающего фиксированного DECON v9** и два компилируемых исправления, а не готовый динамический modeset. На телефоне подтверждены DECON scanout 1440×3040 и OpenGL ES 3.1 Panfrost; 1080×2280 и Vulkan после установки драйвера ещё требуют аппаратного теста. Никаких прошивок/действий с телефоном из этого каталога.

- [Точный исходник v9](baseline/exynos9820-decon.c) и заголовки/Makefile в baseline.
- [0001: DSIM transport + frame wait](0001-decon-transport-frame-review.patch), [0002: atomic fixed-mode validation](0002-decon-fixed-mode-atomic-admission.patch).
- [Модель двух режимов и DSC PPS](s10-mode-review.h), [C-контракт](s10-mode-review.c), [43 fixture tests](test_s10_mode_review.c), [отчёт со всеми pinned references](README.md).
- [Проверка DRM/KScreen](s10-display-capabilities.py), [диагностика OpenGL/Vulkan](graphics-gaming-diagnostics.sh).

Для Claude Code: создать изолированное дерево, применить оба патча последовательно из baseline; не менять default 1440×3040. Нужен **новый настоящий 9820 DSIM/PHY provider**, DPU power-domain / CCF / regulator / panel graph и нормальный DRM atomic lifecycle. Не рекламировать 1080 до подтверждённого полного backend. Точный OEM: [LineageOS ref a412cfaf](https://github.com/LineageOS/android_kernel_samsung_exynos9820/tree/a412cfaf86b980ce35cae96a35f678c8ea551575) (panel s6e3ha9_beyond1, dpu20/win_update.c, cal_9820/dsim_reg.c + decon_reg.c); источник kernel cf43 см. [Omnipha repository](https://github.com/omnipha/linux-samsung-s10-exynos9820-fork-chiffathefox). Сопоставить 2 DSC slices и mode-specific thresholds, сохранить старый framebuffer/owner до первого подтверждённого кадра; при ошибке не считать rollback успешным без фактической проверки. 720 не включать. Данные и тесты не выполняют MMIO.

## English

This is the exact current fixed-mode v9 driver plus two linked review patches, not a fully implemented dynamic modeset. The on-device baseline confirms 1440×3040 DECON scanout and OpenGL ES 3.1 Panfrost; 1080×2280 and Vulkan hardware validation remain open.

Apply patches 0001 then 0002 from baseline. Build against the exact configured v9 ARM64 kernel (release 7.2.0-rc2-gcf43bd497a47-fhandle-s10v9) and keep the original fixed mode. Implement an actual Exynos9820 DSIM/PHY owner using exact public bindings/clock/regulator/panel source, not a substituted SoC compatible. Require genuine DSC geometry, clock/PHY lifecycle, serialized atomic modeset, retained old framebuffer and first-frame acknowledgement or verified rollback. Do not expose a fabricated mode or assume the inherited bootloader pipe is an independent provider. See README for the source-backed dependency chain and actual offline proof.

Host-only fixture test:
```sh
cc -std=c17 -Wall -Wextra -Werror -pedantic s10-mode-review.c test_s10_mode_review.c -o mode-review
./mode-review
python3 test_display_capabilities.py
```

Expected 43 C cases and 13 Python checks. These are not hardware tests. No binary, firmware, private logs, Windows images or device-specific identifiers are distributed. GPL-2.0-only source attribution is preserved; exact OEM PPS source copyright Samsung Electronics (2016). [GPL text](LICENSES/GPL-2.0).

## Exact kernel source / Точный исходный код ядра (verified 27.12.2026)

**Important:** the exact cf43 commit is in the original repository `omnipha/linux-samsung-s10-exynos9820`, NOT the similarly named `-fork-chiffathefox` repository. The original GitHub commit API and raw links were verified. / Точный cf43 находится в исходном репозитории без суффикса `-fork-chiffathefox`. API GitHub и raw-ссылки проверены.

- [Exact full kernel tree / Точное дерево](https://github.com/omnipha/linux-samsung-s10-exynos9820/tree/cf43bd497a4775d2adc996d1a97f0af552e5874c)
- [Exact commit](https://github.com/omnipha/linux-samsung-s10-exynos9820/commit/cf43bd497a4775d2adc996d1a97f0af552e5874c)
- [Source tarball](https://github.com/omnipha/linux-samsung-s10-exynos9820/archive/cf43bd497a4775d2adc996d1a97f0af552e5874c.tar.gz)
- [Exact v9 source/ABI receipt](CF43-REFERENCE.md)

Do not use the unrelated current fork or plain upstream 7.2-rc2 as proof of this module ABI. / Не использовать другой fork или чистый upstream 7.2-rc2 для подтверждения нашего ABI.
