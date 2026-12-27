# ACPI FSYS1 / PHY data review — SM-G973F / Проверка данных ACPI FSYS1 и PHY

**Source-only · data-only / Только исходники и описательные данные.** The named resource buffers contain two ordinary public Exynos 9820 provider descriptors from the exact [cf43 device tree](https://github.com/omnipha/linux-samsung-s10-exynos9820/blob/cf43bd497a4775d2adc996d1a97f0af552e5874c/arch/arm64/boot/dts/exynos/exynos9820.dtsi). FSYS1 CMU is a shared provider, not a UFS-private resource. The PHY descriptor already appears in the existing disabled UFS review's resource list; the new buffer is alternative data, **not additional resource assignment**. It must not be assigned to two live PnP devices.

В именованных буферах сохранены два общедоступных описания поставщиков ресурсов Exynos 9820 из точного дерева cf43. CMU FSYS1 является общим, а PHY уже входит в список ресурсов существующего отключённого UFS review. Новый буфер — альтернативные данные, **не новая выдача ресурса**. Не допускается выдавать один диапазон двум активным PnP-устройствам.

No `Device`, `_HID`, new `_CRS`, IRQ, enumeration, owner, power methods, shared SYSREG, PMU or executable register operation is added. / Не добавлены устройство, HID, новый CRS, IRQ, перечисление, владелец, методы питания, общие SYSREG/PMU или операции с регистрами. Resource descriptors are data, not hardware execution.

## Actual offline evidence / Фактические офлайн-результаты

| Item / Материал | Evidence / Результат |
|---|---|
| Published `G973fFsys1Review.asl` | 685 B; SHA-256 `0e9fa2623d94d3cfee5f6a981c3b9c29ce62a1482b29a50d826237f960087655` |
| Local generated AML, not published / Локальный AML, не опубликован | 89 B; SHA-256 `f12fcf8ab126d0c4b5f45b52f2b8449d88401e8700e31951ac611d6d7ae33317`; checksum valid |
| Compiler / Компиляция | actual `iasl -we` RC0, 0 errors/warnings/remarks / без ошибок, предупреждений и замечаний |
| ACPICA review / Проверка ACPICA | 4 actual evaluations with existing base DSDT and disabled UFS review: FS1R, PHYR, UFS0._STA=0, UFS0._CRS; PASS / 4 проверки пройдены |
| Resource review / Проверка ресурсов | CMU no overlap with UFS resources; PHY already present in existing UFS _CRS, no second assignment / у CMU нет пересечения, PHY уже в существующем UFS _CRS, повторной выдачи нет |

Not an installable or activated ACPI device, real platform owner, power service, hardware check, firmware upgrade or Windows boot result. / Это не устанавливаемое ACPI-устройство, не владелец или служба питания, не аппаратный тест, не установка прошивки и не запуск Windows. No generated AML, base tables, device-specific payloads or logs are published.

References / Источники: [ACPI 6.5 device configuration](https://uefi.org/specs/ACPI/6.5/06_Device_Configuration.html), [Microsoft device management namespace objects](https://learn.microsoft.com/en-us/windows-hardware/drivers/bringup/device-management-namespace-objects).
