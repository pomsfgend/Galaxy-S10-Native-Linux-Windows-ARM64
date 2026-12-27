# Native UFS r8 — StorPort resource lifetime review / Проверка жизненного цикла ресурса StorPort

**Source-only · compile/link-only / Только исходники, компиляция и линковка.** This isolated, non-activating review pairs the previous [PnP observation module](../20261227-native-ufs-r8-pnp-review/README.md) with a standard StorPort resource mapping lifetime in a `HwStorFindAdapter` context. It validates the OS-assigned standard HCI descriptor, maps it with the documented API, releases it immediately in the same context and does not let a mapped pointer escape. No register read/write, PHY/clock/power, DMA, media transfer, driver registration or platform ownership is performed. The ordinary HCI descriptor is documented in the public [Exynos 9820 device tree](https://github.com/omnipha/linux-samsung-s10-exynos9820/blob/cf43bd497a4775d2adc996d1a97f0af552e5874c/arch/arm64/boot/dts/exynos/exynos9820.dtsi); no private device data or protected-range operation is included.

Изолированная инженерная проверка использует предыдущий модуль наблюдения ресурсов PnP и штатное управление ресурсом StorPort в контексте `HwStorFindAdapter`. Проверяется выделенный ОС диапазон обычного HCI, отображение немедленно освобождается в том же контексте; указатель не выходит за пределы функции. Нет чтения/записи регистров, операций с PHY, тактированием, питанием, DMA, носителем или регистрации драйвера. Наличие описания ресурса не означает владение контроллером и успешную инициализацию.

## Engineering evidence / Доказательства

| Item / Материал | Actual evidence / Фактический результат |
|---|---|
| Published `hci_map_review.c` | 2,227 B; SHA-256 `f70cec2715690522acb6ade2daf5afaa661d2296f739df5e57a18082ceabab8b` |
| Local ARM64 COFF object, not published / Локальный объект, не опубликован | 1,021 B; SHA-256 `0c1b04b0b807fba98b88e0a0abae40e915420723f9f66ea4a5bc82dd19de482c` |
| Local analysis-only DLL, not published / Локальная библиотека анализа, не опубликована | 7,680 B; SHA-256 `9d22984071780d771c79489e95bb50405ea2acaa02915c896ac30e75fe8d502d`; ARM64, entrypoint zero, two StorPort imports, one review export |
| Actual WDK compile + link / Реальные компиляция и линковка | WDK 10.0.26100.0 headers and libraries, RC0, wall 1.07 s; previous PnP object linked unchanged / предыдущий объект PnP связан без изменений |
| Host fixtures / Хостовые проверки | **254/254 inherited** from [r8](../20261227-native-ufs-r8/README.md); no new runtime tests for this review / 254/254 унаследованы из r8; новых runtime-тестов не заявляем |

The review DLL is **not a linked miniport SYS or an installable driver**. No platform owner, native driver activation, hardware execution, Windows kernel/desktop or combined boot is verified. / Это **не SYS минипорта и не устанавливаемый драйвер**. Реальный владелец, нативная активация, работа на устройстве, Windows и общее меню не подтверждены. No binary, build script, local paths or logs are published.

References / Документация: [StorPortGetDeviceBase](https://learn.microsoft.com/en-us/windows-hardware/drivers/ddi/storport/nf-storport-storportgetdevicebase), [StorPortFreeDeviceBase](https://learn.microsoft.com/en-us/windows-hardware/drivers/ddi/storport/nf-storport-storportfreedevicebase), [StorPort verification](https://learn.microsoft.com/en-us/windows-hardware/drivers/devtest/dv-storport-verification).
