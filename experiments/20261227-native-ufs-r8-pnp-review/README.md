# Native UFS r8 — PnP resource observation review / Наблюдение ресурсов PnP

**Source-only · compile-only / Только исходники и компиляция.** This isolated checkpoint adds `pnp_observe.c` (BSD-2-Clause) for observing resources described by the actual StorPort `PORT_CONFIGURATION_INFORMATION` / `ACCESS_RANGE` structure. It records range and interrupt metadata and rejects malformed/overlapping ranges. It does not map resources, access hardware registers, issue storage commands, register a driver, or assign ownership. Observation alone is not proof of an authorized platform owner or successful device initialization.

Изолированная функция наблюдает сведения о ресурсах из штатных структур StorPort, проверяет корректность и отсутствие пересечения диапазонов, фиксирует метаданные диапазонов и прерывания. Не отображает ресурсы в память, не обращается к регистрам, очередям или носителю, не регистрирует драйвер и не устанавливает владение контроллером. Наблюдение за ресурсами не является подтверждением реальной инициализации или владельца контроллера.

## Engineering evidence / Результат инженерной проверки

| Item / Материал | Actual evidence / Фактический результат |
|---|---|
| Published `pnp_observe.c` | 1,951 B; SHA-256 `05beb2fa7caea612d6774442edf5974f5e6f79c674069e93bc7053e932081775` |
| WDK ARM64 observation object (local, not published) / Локальный объект, не опубликован | clang-19 against WDK 10.0.26100.0 headers, RC0, Machine 0xAA64, 1,031 B; SHA-256 `f6387e8ffb554c6652fb026f03695360a8b9910ee76a2049baabd4cb319de498` |
| Separate r8 PnP static archive (local, not published) / Локальная библиотека, не опубликована | 13 COFF objects, 28,196 B; SHA-256 `8a2d1b9a632f23bebb8851fcbfc3a4eff338fcafc5b87c2a20deaefc77916a80` |
| Host fixtures / Хостовые проверки | **254/254 inherited** from [r8](../20261227-native-ufs-r8/README.md); no new runtime tests for this observation unit / 254/254 унаследованы из r8; новых runtime-тестов этого модуля не заявляем |

**Not verified / Не подтверждено:** a real platform owner, native linked SYS/INF/CAT, hardware access, media transfer, Windows kernel/desktop or combined boot. No binary, locally configured build script, machine path, or raw logs are included. / Реальный владелец, связанный SYS/INF/CAT, аппаратный доступ, обмен с носителем, запуск Windows и общее меню не подтверждены. Бинарные файлы, локальный сборочный скрипт, пути ПК и необработанные журналы не опубликованы.
