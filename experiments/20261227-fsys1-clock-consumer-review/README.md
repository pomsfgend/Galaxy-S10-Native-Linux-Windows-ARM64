# FSYS1 clock consumer transaction — SM-G973F / Транзакция запросов тактирования FSYS1

**Source-only · offline review / Только исходники и офлайн-проверка.** This isolated consumer contract accepts references from an already-existing genuine provider. It does not implement a provider, clock/rail register access, power controller, PHY, DMA, reset or device ownership. It acquires three logical clock references in order, releases in reverse, unwinds partial acquisition on failure and retains unreleased references if cleanup fails. The actual provider and its lifetime must be established separately. No hardware ready, rail state or Windows startup is inferred from this contract.

Изолированный контракт потребителя работает со ссылками уже существующего штатного поставщика. Сам поставщик, регистры тактирования, питание, PHY, DMA, сброс и владение устройством не реализованы. Три логических запроса выполняются по порядку, освобождаются в обратном; при ошибке частичного получения выполняется откат, при ошибке освобождения сохраняются ещё удерживаемые ссылки. Это не подтверждает наличие поставщика, питания или загрузки Windows.

The logical identifiers 48/49/50 correspond to `core_clk`, `sclk_unipro_main`, `fmp` in the exact public [Exynos 9820 clock binding](https://github.com/omnipha/linux-samsung-s10-exynos9820/blob/cf43bd497a4775d2adc996d1a97f0af552e5874c/include/dt-bindings/clock/exynos9820.h) and [device tree](https://github.com/omnipha/linux-samsung-s10-exynos9820/blob/cf43bd497a4775d2adc996d1a97f0af552e5874c/arch/arm64/boot/dts/exynos/exynos9820.dtsi). The names identify logical clock references, not register or protected-state operations. Shared parent clocks, critical gates, refcounts and ordinary PnP lifetime remain provider responsibilities.

## Actual offline evidence / Фактические офлайн-результаты

| Material / Материал | Evidence / Результат |
|---|---|
| `fsys1_lease.c` | 1,432 B; SHA-256 `f97f988a3a8e443d225dcc8db7ac7aa51525ad576e8054e8fa5be0a481f34cb5` |
| `fsys1_lease.h` | 1,383 B; SHA-256 `67fe97aa75be60729e18e136e2b526bf258fdd8886f2790bb4af8a79ecc3cfa3` |
| `test.c` | 1,758 B; SHA-256 `4bf19cec1cd281f77e3f7ebe6fd0724bcf3dfcc5de42aec89bef35d36e151674` |
| Local ARM64 COFF object, not published / Локальный объект, не опубликован | 1,222 B; SHA-256 `fe0b268a226ff51a2aef5c6e85d1196ec513cb5aff775e8b768cb3a491b6de42` |
| Local review-only DLL, not published / Локальная DLL анализа, не опубликована | 2,560 B; SHA-256 `97a9b380b7a8466e565d7b30361d936de2b77cfb3dbd98c2aa7dc07e4be9bd6f`; entrypoint zero, no imports, two exports |
| Actual WDK ARM64 compile/link + host C17 callback fixture | RC0; fixture PASS, final wall 1.58 s / Компиляция и линковка ARM64 WDK, хостовый C17 fixture PASS, 1,58 с |
| Earlier UFS r8 host fixtures / Предыдущие проверки UFS r8 | 254/254 inherited; this independent fixture is not included in that count / 254/254 унаследованы; новая отдельная проверка не включена в это число |

The fixture exercises ordinary callback acquisition, overlap, duplicate acquire, reversed cleanup, failure rollback and recovery. No phone/device or Windows boot tests in this checkpoint. The review DLL is not installed and is not a SYS driver.

Fixture проверяет штатную последовательность обратных вызовов, совместные ссылки, повторный запрос, освобождение в обратном порядке, откат при ошибке и восстановление. Это не аппаратный тест и не запуск Windows; DLL анализа не является SYS и не установлена.

## License / Лицензия

This self-contained checkpoint source (`fsys1_lease.c`, `fsys1_lease.h`, accompanying `test.c`) is distributed under **GPL-2.0-only**, as stated in the original review and SPDX headers. The full license is in [COPYING](COPYING), copied verbatim from the [upstream kernel license text](https://github.com/omnipha/linux-samsung-s10-exynos9820/blob/cf43bd497a4775d2adc996d1a97f0af552e5874c/LICENSES/preferred/GPL-2.0). This does not relicense other repository components. No copied register implementation, proprietary binaries, configured build scripts, private paths or raw logs are included.

Исходники этой отдельной контрольной точки распространяются по GPL-2.0-only (см. [COPYING](COPYING)); лицензии прочих компонентов репозитория не меняются. Бинарные файлы, локальные сборочные скрипты, пути и журналы не публикуются.
