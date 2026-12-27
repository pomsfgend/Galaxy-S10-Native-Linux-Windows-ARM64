# Exynos 9820 FSYS1 shared provider core / Логическое ядро общего поставщика FSYS1

**Source-only · offline logical review / Только исходники и логическая офлайн-проверка.** This isolated core exposes the previously reviewed [FSYS1 consumer](../20261227-fsys1-clock-consumer-review/README.md) interface using a simulated backend and shared reference counting. It does not implement a real clock backend, controller owner, power service, register access, PHY, DMA or driver activation. The checked public [cf43 clock graph](https://github.com/omnipha/linux-samsung-s10-exynos9820/blob/cf43bd497a4775d2adc996d1a97f0af552e5874c/drivers/clk/samsung/clk-exynos9820.c), [clock binding](https://github.com/omnipha/linux-samsung-s10-exynos9820/blob/cf43bd497a4775d2adc996d1a97f0af552e5874c/include/dt-bindings/clock/exynos9820.h) and device tree show that ACLK48 and FMP50 share `dout_fsys1_bus`, while UniPro49 uses `mout_fsys1_ufs_embd_user`. Logical parent names do not establish current mux selection or hardware ownership.

Изолированное ядро предоставляет ранее проверенный потребительский интерфейс FSYS1 с имитацией backend и общим учётом ссылок. Реальный backend тактирования, владелец, питание, регистры, PHY, DMA и активация драйвера не реализованы. Публичный граф cf43 подтверждает общую родительскую ветвь ACLK48/FMP50 и отдельную ветвь UniPro49; имена логических родителей не определяют фактическое состояние аппаратного выбора.

First/last references share the parent, unwind partially acquired resources on failure, preserve uncompleted cleanup as debt, and provide explicit drain. The independent simulated fixture exercises two simultaneous leases, shared-parent coalescing, failures/rollback, debt recovery and shutdown refusal while references remain. No register code copied from donors.

Первые и последние ссылки учитываются совместно с родителем; частичный запрос откатывается, незавершённое освобождение сохраняется отдельно для явной очистки. Отдельная проверка с имитацией использует два одновременно удерживаемых запроса, объединение ссылок, ошибки/откат, восстановление и отказ завершения при активных ссылках. Донорский код регистров не копировался.

## Engineering evidence / Доказательства

| Material / Материал | Evidence / Результат |
|---|---|
| `fsys1_shared.c` | 3,483 B; SHA-256 `0e91e3d26cd5cedc647b4d41d1645a559826b512c79d82f43497d572fddede92` |
| `fsys1_shared.h` | 1,156 B; SHA-256 `f4cb3f86f10944c83f8065bcb3c54e74e3de103f270888202dba1a51fefe4a76` |
| `fsys1_lease.c` | 1,432 B; SHA-256 `f97f988a3a8e443d225dcc8db7ac7aa51525ad576e8054e8fa5be0a481f34cb5` |
| `fsys1_lease.h` | 1,445 B; SHA-256 `da0ae62549240e3ff9e9e784b49aeeb69bb9d85453f94c57ba956df718348cd5` |
| `test.c` | 2,453 B; SHA-256 `56d99c6545812dffc3db8ecb39cba7bfeaad58dd53022bfea910822ca142ade0` |
| Local ARM64 COFF object, not published / Локальный объект | 1,887 B; SHA-256 `601516f7554354ac19bca4d88cef158a0049dde0046c72d1cd35b34366bc1c74` |
| Local review DLL, not published / Локальная DLL анализа | 2,560 B; SHA-256 `ecd075b8dd1114532343f420b629d137eb2e7cbdd9852bc28dcf05792ac89c9e`; ARM64, entrypoint zero, no imports, three exports |
| Actual WDK ARM64 compile/link + host integration fixture / Компиляция, линковка и отдельный хостовый тест | RC0; fixture PASS with simulated backend; final wall 1.856 s / PASS с имитированным backend, 1,856 с |
| Earlier UFS r8 checks / Предыдущие проверки UFS r8 | 254/254 inherited; this independent test is not included in that count / 254/254 унаследованы, данный отдельный тест не прибавлен |

The local review DLL is **not a SYS or an installable driver**. A real shared CMU_TOP/FSYS1 backend, PnP owner, rail service, actual hardware operation and Windows kernel/desktop remain unverified. / Локальная DLL **не SYS и не устанавливаемый драйвер**. Реальный общий backend CMU_TOP/FSYS1, владелец PnP, служба питания, аппаратные операции и Windows не подтверждены.

## License and exact integration inputs / Лицензия и входные данные

This independent source checkpoint is **GPL-2.0-only**, including its accompanying fixture under the original review's license. See [COPYING](COPYING), full GPLv2 text; other repository components retain their own licenses. The prior consumer C source is byte-identical; its header adds three definitions for ordinary host fixture compatibility. Both are included to reproduce the actual integrated fixture. [SOURCE-MANIFEST.sha256](SOURCE-MANIFEST.sha256) lists exact published source checksums.

Исходники этой отдельной контрольной точки, в том числе тест, распространяются по GPL-2.0-only (см. [COPYING](COPYING)). Лицензии прочих частей проекта неизменны. C-файл прежнего потребителя побайтно совпадает; в заголовок добавлены три определения для совместимости обычного хостового fixture. Оба файла включены для воспроизведения интеграционного теста. [Манифест](SOURCE-MANIFEST.sha256) фиксирует контрольные суммы. No binary, locally configured build script, private paths or raw logs are published.
