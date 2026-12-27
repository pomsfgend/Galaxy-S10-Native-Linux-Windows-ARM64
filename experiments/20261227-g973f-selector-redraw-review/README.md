# EFI selector redraw correction / Исправление перерисовки выбора EFI

**Offline UI-only review / Офлайн-изменение интерфейса.** The previous physically tested selector's P/W/L menu responded, but menu navigation appended duplicate menus. The isolated correction uses the standard `EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL.ClearScreen` on initial drawing and cursor navigation. After a diagnostic returns, the current menu is drawn without clearing the report; the next navigation clears it. Missing or unsuccessful screen-clear callback does not change boot selection or reporting policy.

Предыдущее физически проверенное меню P/W/L реагировало на команды, но при перемещении выбора добавляло копии меню. В изолированной версии используется штатный ClearScreen для первого вывода и навигации. После диагностики меню выводится без очистки результата перед следующей навигацией. Отсутствие или ошибка ClearScreen не меняют выбор загрузки, сохранение отчёта или политику допуска.

## Separate physical evidence from the prior selector / Фактический результат прежнего селектора

- **P / WinPE preflight:** firmware accepted BootMgr through ordinary LoadImage, no StartImage. Largest available conventional RAM descriptor after loading was approximately **498 MiB**; the current local WIM+SDI exceeds that conservative contiguous lower-bound check. ACPI was absent.
- **W / Windows:** expected Linux and Windows partitions were recognized, but the genuine GIC/platform owner handoff remained unverified. No Windows kernel/desktop launch.
- **L / Linux:** Linux v9 reached login. The latest orientation observation had a 180° error; sensor/automatic-rotation acceptance is not established.
- The previous selector navigation is confirmed, **not the new redraw fix** and not completed dual boot.

**RU:** P прошёл штатный LoadImage без StartImage; крупнейший доступный непрерывный дескриптор обычной RAM около 498 МиБ, текущие WIM+SDI не помещаются по этой консервативной проверке, ACPI отсутствовала. W распознаёт ожидаемые разделы Linux/Windows, но GIC/владелец и запуск Windows не подтверждены. L дошёл до входа в Linux v9, ориентация датчика наблюдалась с ошибкой 180°. Прежняя навигация подтверждена; новая перерисовка и полноценный dual boot пока не подтверждены.

## New isolated candidate / Новый изолированный кандидат

| Material / Материал | Evidence / Результат |
|---|---|
| Local ARM64 EFI, not published / Локальный EFI | 19,456 B; SHA-256 `afc9b20812efa49a85965067990d234b5d046b402d1c1fdfc4d528f4e311a382` |
| Build / Сборка | RC0; PE32+ ARM64, relocation directory, no imports, no W+X; 50.785 s / RC0; 50,785 с |
| Host selector fixtures / Хостовые проверки | 36 default-policy + 42 host-only provider-double cases PASS (78 in this build, not added to prior 78); isolated new assertions exercise clear count and preserving report / 36+42 PASS (78 в этой сборке, не прибавлены к прежним 78); проверки очистки и сохранения отчёта |
| Device / Телефон | Not written or verified by this isolated review / Новая версия не записана и не проверена на телефоне в рамках данной проверки |

## Source review scope / Состав публикации

- [UI integration review diff](redraw-integration-review.diff.txt) and [selected host assertions](host-assertions-review.txt) are limited review excerpts; later private device-profile test context and full baseline were omitted. These are **not a full standalone compiled selector or an apply-ready full patch**. The above test results belong to the unchanged local candidate.
- RU: Выдержки включают только общие изменения ClearScreen, навигации и выбранные проверки. Частный контекст тестов и полная база не публикуются. Это не готовый исходник для полной сборки и не полный патч; результаты относятся к точному локальному кандидату.
- `redraw-integration-review.diff.txt`: 2,638 B, SHA-256 `1561b63efe58a6c508de8ee34d5a067769900a11b1119874c909b5b098335da8` (exact published excerpt bytes / контрольная сумма опубликованной выдержки).
- `host-assertions-review.txt`: 694 B, SHA-256 `9d58a1405336b44dcba325b963aa46719b86ac02a6ea5a18f46692d7c00a76c7` (exact published excerpt bytes / контрольная сумма опубликованной выдержки).

MIT license attribution preserved in [LICENSE.txt](LICENSE.txt), [SOURCE-MANIFEST.sha256](SOURCE-MANIFEST.sha256). No private device identifiers, partition geometry, actual logs, images, proprietary binaries or source-machine paths published. / Не опубликованы частные идентификаторы, геометрия разделов, фактические журналы, изображения, закрытые бинарники и локальные пути.
