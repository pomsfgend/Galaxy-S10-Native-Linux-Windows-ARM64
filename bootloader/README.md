# Загрузчик / Bootloader & firmware

> **Текущая проверка / Current review:** UFS r4–r7: 229/229 host checks, 11 ARM64 COFF library members; native SYS, real controller owner and Windows boot not verified. / UFS r4–r7: 229/229 хостовых проверок, 11 ARM64 COFF-объектов; SYS, владелец контроллера и запуск Windows не подтверждены.

| Направление / Area | Исходники / Source | Evidence |
| --- | --- | --- |
| U-Boot handoff | [review firmware](../experiments/20261227-handoff-review/firmware/) | full ARM64 compile; offline only |
| GIC/timer observation | [gic-timer](../experiments/20261227-handoff-review/firmware/gic-timer/) | host fixture only, no registered real provider |
| ACPI | [standard publisher](../components/acpi-standard-publisher/), [integration](../components/acpi-up-publisher-integration/), [selector](../components/acpi-up-selector/) | reviewed contracts |
| ACPI historical #111 | [recovered tables](../versions/recovered-111-acpi/) | recovered sources, not a fully bootable image |
| U-Boot Linux baseline | [Linux builder](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/linux/linux-autobuilder), [build audit](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/linux/builder/reviews/clean-baseline-20261226) | clean compilation; not a new hardware test |
| Version history | [versions](../versions/) | individual source and evidence |

Сборку запускают из [build](../build/README.md). Передача управления Windows, реальный UFS owner и общая загрузка пока открыты. / Windows handoff, platform ownership and combined boot remain unresolved. Working Linux route is separate; do not overwrite it based on offline tests.
