# WinPE separate check-only review / Отдельная предварительная проверка WinPE

**Offline preflight, not a WinPE boot / Офлайн-проверка, не запуск WinPE.** An isolated new selector option checks that separately selected stage metadata and expected media lengths match, then uses ordinary firmware image admission and checks the loaded-image association before unloading. It deliberately does not start the image, load a WIM into RAM, alter configuration tables, change boot variables or bypass existing policy. A contiguous conventional-memory lower-bound check is not sufficient proof that WinPE runs. ACPI/GIC handoff and a genuine platform owner remain unverified. Existing Linux and full Windows choices remain independent.

**RU:** Отдельный новый пункт селектора проверяет метаданные выбранной области и ожидаемые размеры файлов, затем использует штатный допуск EFI-образа, проверяет привязку загруженного образа и выгружает его. Образ не запускается, WIM в RAM не загружается, таблицы конфигурации и переменные загрузки не меняются, существующая политика сохраняется. Проверка нижней границы непрерывной обычной памяти не доказывает запуск WinPE. Передача ACPI/GIC и реальный владелец не подтверждены. Прежние варианты Linux и полной Windows независимы.

## Actual offline evidence / Фактические офлайн-результаты

| Material / Материал | Evidence / Результат |
|---|---|
| Local isolated EFI app, not published / Локальное EFI-приложение | ARM64 PE32+, 18,944 B; SHA-256 `264ad9cacb34e8131f41856311b0927d078b133baffafe98a342b320a22a5c13` |
| Build / Сборка | RC0, wall 5.34 s; relocation directory, no imports, no W+X; review build, not deployed / RC0, 5,34 с; образ анализа, не записан |
| Host selector fixtures / Хостовые проверки | 36 default-policy + 42 host-only provider-double cases PASS; 78 total in this build vs previous 34+40 (74); separate from 254 inherited UFS r8 checks / 36+42 PASS (78 в этой сборке против 74 ранее), отдельно от 254 унаследованных проверок UFS r8 |
| New observed fixture cases / Новые проверки | correct stage: normal LoadImage and UnloadImage, no StartImage; wrong stage extent: rejected before image load / точная область: обычная загрузка EFI в память и выгрузка без старта; неверные границы: отказ до загрузки EFI |

No hardware execution, WinPE startup, WIM loading, ordinary admission on the actual device, Windows kernel/desktop or shared-boot success is claimed. / Не подтверждены аппаратное выполнение, запуск WinPE, загрузка WIM, допуск конкретной прошивки, ядро/рабочий стол Windows или общее меню.

## Sanitized review material / Обезличенные исходные материалы

The exact compiled selector uses device-bound data and private media geometry. These public excerpts deliberately remove the private header, partition identity and extent values, and replace media-specific lengths with undefined `REVIEW_*` symbols. The diagnostic stage name is generalized. [Source excerpt](winpe_review.inc.txt) and [integration/test excerpt](integration-and-host-test-review.diff.txt) document review logic only; **neither is the exact compiled source or an apply-ready/buildable patch**, and the local test results above belong to the unmodified private candidate, not these sanitized excerpts.

**RU:** Реальная сборка содержит привязанные к устройству данные и частные границы разделов. В публичных выдержках убраны закрытый заголовок, идентификатор и границы раздела, размеры конкретных файлов заменены неопределёнными `REVIEW_*`. Название области обобщено. [Выдержка исходника](winpe_review.inc.txt) и [изменения интеграции/тестов](integration-and-host-test-review.diff.txt) предназначены для анализа; **это не точный собранный исходник и не готовый к применению патч**. Результаты относятся к неизменённому локальному кандидату, не к обезличенным выдержкам.

- `winpe_review.inc.txt`: 3,873 B, SHA-256 `e54a76e9596bac5b0a94d4c28ee2ef4017a41dd68944f4009d2a410b70cb8b34` (published sanitized bytes / байты опубликованной обезличенной версии).
- `integration-and-host-test-review.diff.txt`: 3,741 B, SHA-256 `8dcaf9de06cde4175a70d413bee3c598861319cf20e9922216dff2005b242e3f` (published sanitized bytes / байты опубликованной обезличенной версии).

MIT source license notice retained in [LICENSE.txt](LICENSE.txt), [source manifest](SOURCE-MANIFEST.sha256). No Windows WIM/EFI media, proprietary binary, private profile, partition ID or raw log is published. Microsoft describes WinPE as deployment/recovery media and notes a contiguous RAM requirement for RAM disk boot; it is not a hardware validation OS. [Official Microsoft WinPE documentation](https://learn.microsoft.com/en-us/windows-hardware/manufacture/desktop/winpe-intro?view=windows-11).

RU: Лицензия MIT сохранена; образы WIM/EFI Windows, закрытые бинарные файлы, профили, идентификаторы разделов и журналы не публикуются. WinPE — среда установки/восстановления, не средство подтверждения аппаратной готовности.
