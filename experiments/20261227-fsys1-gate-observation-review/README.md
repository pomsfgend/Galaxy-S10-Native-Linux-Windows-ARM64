# Exynos 9820 FSYS1 ordinary clock-state observation / Наблюдение состояния тактирования FSYS1

**Source-only · read-only offline review / Только исходники, офлайн-проверка чтения.** The exact public Linux [cf43 Exynos clock implementation](https://github.com/omnipha/linux-samsung-s10-exynos9820/blob/cf43bd497a4775d2adc996d1a97f0af552e5874c/drivers/clk/samsung/clk-exynos9820.c), [common Samsung clock driver](https://github.com/omnipha/linux-samsung-s10-exynos9820/blob/cf43bd497a4775d2adc996d1a97f0af552e5874c/drivers/clk/samsung/clk.c) and [device tree](https://github.com/omnipha/linux-samsung-s10-exynos9820/blob/cf43bd497a4775d2adc996d1a97f0af552e5874c/arch/arm64/boot/dts/exynos/exynos9820.dtsi) specify the ordinary three UFS clock leaf observations and a 64 KiB FSYS1 resource. The [U-Boot reference](https://github.com/chiffathefox/u-boot/blob/dec4927b4ad5b789b0854050096fc80250627de7/drivers/clk/exynos/clk-exynos9820.c) uses its manual gate model. Linux selects the automatic-capable model and decodes instantaneous activity differently; that does not prove a running Windows platform's current mode. No mode setting, clock write, shared SYSREG/PMU, crypto/protection state, rail or PHY operation is implemented.

**RU:** Публичные исходники cf43 подтверждают три обычных наблюдаемых тактовых сигнала UFS и диапазон ресурсов FSYS1 64 КиБ. U-Boot использует ручную модель, Linux — автоматическую с отдельной трактовкой текущей активности. Выбранная Linux модель не доказывает текущий режим Windows. Переключение режима, запись регистров, общие SYSREG/PMU, состояния криптографии/защиты, питание и PHY не реализованы.

The WDK hook uses the OS owner's already mapped resource, exact paired raw/translated resource scope and known mode; the bounded observation accepts only the three known leaves and returns no partial result after a read failure. It does not create mappings or expose arbitrary register access, public IOCTL or pointer outside the review. The genuine platform owner must independently establish D0, rail state, mapping and lifetime. Observed configured/activity state is not a clock reference, rail readiness or authority; there is no integration with `HoldGate` or successful clock acquisition.

**RU:** Штатный WDK-интерфейс работает с уже отображённым диапазоном реального владельца ОС, точной парой raw/translated ресурсов и известным режимом; наблюдаются только три известных сигнала, при ошибке частичный результат не выдаётся. Функция не создаёт отображение и не предоставляет произвольный доступ или публичный IOCTL. Состояние питания, D0, отображение и срок владения определяет реальный поставщик. Наблюдение конфигурации/активности не равно удерживаемой ссылке, готовности или полномочиям; интеграции с `HoldGate` нет.

## Actual offline evidence / Фактические офлайн-результаты

| Material / Материал | Evidence / Результат |
|---|---|
| `fsys1_gate_observe.c` | 2,082 B; SHA-256 `5a66ed2bbd493fa0e6391fff2d76f2c8d93d418cdb81aa87a97a3cea65f422d4` |
| `fsys1_gate_observe.h` | 1,304 B; SHA-256 `b5594e69ce40ae5a454e8abd713b71ecf48612f23fc0eb05bfdcbdfde73840ef` |
| `test.c` | 1,101 B; SHA-256 `5a5c8edf4620a17dc601bec1ab926cfe08b89901d29acb7edeff6de1243d9df7` |
| Local ARM64 COFF object, not published / Локальный объект | 1,390 B; SHA-256 `35b39a8a4991ad818cc4e82f71d5137ea57a2e1e770ecfbc72a9ec54918b8867` |
| Local review-only DLL, not published / Локальная DLL анализа | 2,560 B; SHA-256 `fcaaffb1e7b04f6623538ab08b57d478d1596f207550dba92658c4b8156571fc`; no driver entrypoint |
| Actual WDK ARM64 compile/link + host fixture / Компиляция, линковка и отдельный хостовый тест | RC0; simulated read fixture PASS, final wall 3.083 s / PASS с имитированным чтением, 3,083 с |
| Earlier UFS r8 checks / Предыдущие проверки UFS r8 | 254/254 inherited; this independent test is not added to that count / 254/254 унаследованы, данный отдельный тест не прибавлен |

The host fixture covers manual and automatic observations, invalid mode/size and failed read without physical memory access. Actual backend, platform owner, native SYS, real controller/clock readiness and Windows startup are not confirmed. / Хостовая проверка охватывает ручной и автоматический режимы, неверные режим/размер и ошибку чтения без доступа к физической памяти. Реальный backend, владелец, SYS, готовность контроллера и запуск Windows не подтверждены.

## License / Лицензия

This self-contained source review (`fsys1_gate_observe.c`, `fsys1_gate_observe.h`, accompanying `test.c`) is **GPL-2.0-only**, retaining source SPDX notices, the [full GPLv2 license](COPYING) and [exact source checksums](SOURCE-MANIFEST.sha256). Other repository components retain their own licenses. No binary, local paths, private logs, device-specific data or proprietary code is published. / Исходники отдельной контрольной точки распространяются по GPL-2.0-only, лицензии других компонентов не меняются. Бинарные файлы, локальные пути, журналы и приватные данные не публикуются.

Reference / Документация: [Microsoft READ_REGISTER_ULONG](https://learn.microsoft.com/en-us/windows-hardware/drivers/ddi/wdm/nf-wdm-read_register_ulong) · [Hardware resource mapping](https://learn.microsoft.com/en-us/windows-hardware/drivers/wdf/finding-and-mapping-hardware-resources).
