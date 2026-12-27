# Compact ADK26100 P and W admission status / Компактный ADK26100 P и проверка допуска W

**Offline engineering review / Офлайн-инженерная проверка.** P now references a matched five-file, locally prepared official serviced ADK 26100 ARM64 WinPE set. The WIM is 327,837,719 bytes; compared with the earlier observed ~498 MiB largest conventional memory descriptor, the estimate has approximately **191.5 MB theoretical headroom** including SDI. This is only a conservative lower-bound arithmetic check. It is not allocation proof, an actual WIM load, WinPE startup, hardware validation, or Windows kernel startup.

**RU:** P теперь использует согласованный набор из пяти локально подготовленных файлов официального обслуженного WinPE ADK 26100 ARM64. WIM 327 837 719 Б; относительно ранее наблюдавшегося крупнейшего дескриптора обычной памяти около 498 МиБ теоретический запас с учётом SDI составляет примерно **191,5 МБ**. Это только арифметическая оценка нижней границы, не выделение памяти, не загрузка WIM, не запуск WinPE и не проверка аппаратуры.

W now reports ordinary existing firmware admission, loaded-image association (device, parent and system) and unload/cleanup status. Reviews of the original OS handoff policy remain unchanged; this change adds no StartImage path. Actual platform owner and ACPI/GIC handoff remain required. Earlier physical FS1 observations reported 333125000 Hz from CCF for the three leaves, not measured frequency or known actual gate mode.

**RU:** W теперь сообщает результат штатного допуска EFI-образа, проверки его привязки (устройство, родитель и системная таблица) и выгрузки/очистки. Исходная политика передачи управления ОС не меняется, новый путь StartImage не добавлен. Реальный владелец и передача ACPI/GIC по-прежнему необходимы. В прежнем физическом отчёте CCF сообщал 333125000 Гц для трёх сигналов FS1; это не измеренная частота и не известный фактический режим.

## Actual offline evidence / Фактические офлайн-результаты

| Material / Материал | Evidence / Результат |
|---|---|
| Local ARM64 EFI, not published / Локальный EFI | 19,456 B; SHA-256 `2405aa8400de372ae4361a630f89c1d821d315e6c2d32b893873fb9debb5e509` |
| Build / Сборка | RC0; ARM64 PE32+, relocation directory, no imports, no W+X |
| Host selector fixtures / Хостовые проверки | 46 default-policy + 50 host-only provider-double PASS = 96 in this build; prior 78 selector cases and earlier 254 UFS r8 checks are separate / 46+50 PASS = 96 в этой сборке; прежние 78 и 254 проверок UFS r8 учитываются отдельно |
| New fixture coverage / Новые проверки | P fit/below bound/size mismatch; W device/parent/system, admission rejection/cleanup, unload failure and absent sibling / проверка P на вместимость, недостаток памяти и размер; W — привязка, отказ допуска/очистка, ошибка выгрузки и отсутствие соседнего раздела |
| Local proof receipt, not published / Локальная квитанция, не опубликована | SHA-256 `05b70adc3b71f57501993b51acc14e6ae09763ba1dc384abfb0ae8545fb2bef0` |
| Physical staging / Физическое размещение | 5/5 matched media files and menu staged; orientation udev rule installed. User is testing P/W/L; runtime effect of orientation and new selector not yet established / размещены 5/5 файлов и меню, правило ориентации udev установлено; владелец проверяет P/W/L, эффект новой версии пока не подтверждён |

No Windows/WinPE OS start, full dual boot or corrected auto-rotation result is claimed. / Запуск Windows/WinPE, полноценный dual boot и исправленный автоповорот пока не подтверждены.

## Sanitized review material / Обезличенные исходные материалы

The public source excerpts contain only relevant relative-review changes and selected generic test assertions. P's media-specific literal lengths and test memory size are replaced with undefined `REVIEW_*` symbols; profile-dependent setup and tests are omitted. W's ordinary admission diff excludes the complete source and private profile. These are **not a full standalone compiled selector or an apply-ready full patch**. Test/build results above refer to the unchanged local candidate. / Публичные выдержки содержат только относящиеся к изменениям diff и общие тестовые утверждения. Точные значения в коде P заменены неопределёнными `REVIEW_*`, исключён контекст профиля. Diff W не содержит полной базы. Это не готовый исходник и не полный применяемый патч; результаты относятся к точному локальному кандидату.

- `winpe-compact-P-review.diff.txt`: 994 B, SHA-256 `53f2f0a279bf64a23244a253cd4f07bf1a0165d5ee8836178fd5783d7f67e2b6` (exact published excerpt bytes / контрольная сумма опубликованной выдержки).
- `windows-W-admission-review.diff.txt`: 2,047 B, SHA-256 `7985caa22879c8c720b05855bc08b1818aff35bebeeda4dda575216a1974a045` (exact published excerpt bytes / контрольная сумма опубликованной выдержки).
- `selected-host-assertions-review.txt`: 2,989 B, SHA-256 `7e6a081a60ba3bee76af5cdb76ca10e0c0c552a21b0bf7eb3c4729eabebe6fdb` (exact published excerpt bytes / контрольная сумма опубликованной выдержки).

MIT attribution [LICENSE.txt](LICENSE.txt), [SOURCE-MANIFEST.sha256](SOURCE-MANIFEST.sha256). No device-bound partition geometry or identifiers, private paths, raw logs, Windows media/BCD, binary, or photos published. / Не опубликованы привязанные к устройству границы/идентификаторы разделов, частные пути, журналы, медиа Windows/BCD, бинарники и фото. [Microsoft WinPE documentation](https://learn.microsoft.com/en-us/windows-hardware/manufacture/desktop/winpe-intro?view=windows-11).
