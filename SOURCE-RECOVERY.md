# Восстановление исходников DIAG53 — инвентаризация

Точный полный исходный снимок аппаратно проверенной сборки №111 **не восстановлен**. Два сохранённых архива №111 содержат бинарный BOOT размером 57 671 680 байт и два JSON подтверждения, а не дерево исходников. Это не готовая прошивка и не инструктаж по её установке.

## Ранние контрольные точки

Все перечисленные семь ZIP проверены по CRC. Суммарно 1391 запись архива, включая 822 записи исходников и патчей по расширению; повторы между архивами не исключены. Для четырёх архивов с внутренним manifest.json проверены 1044 файла по исходному SHA256 и размеру, несовпадений нет. В отдельном архиве изолированных компонент дополнительно проверены все 140 записей SOURCE-MANIFEST.csv. Сводные размеры, SHA256 и счётчики — [source-recovery-manifest.csv](source-recovery-manifest.csv). Архивы сами в репозиторий не добавлены, поскольку содержат смешанные материалы, отдельные компоненты и исторические бинарные доказательства.

| Архив | Номера прогонов, подтверждённые именами вложенных журналов | Вид сохранённых материалов |
|---|---|---|
| G973F-DIAG53-integration-check-private.zip | Номер конкретного прогона не установлен | 258 записей, 176 исходников/патчей; отдельный кандидат помечен NOT-FINAL, не считать точным релизом |
| G973F-DIAG53-offline-checkpoint-1700.zip | [77](HISTORY.md#build-77), [78](HISTORY.md#build-78) — журналы offline FV-профиля и ёмкости трассы | 847 записей, 536 исходников/патчей; 131 запись частичного build-worktree; это не полный снимок |
| G973F-DIAG53-late-reserve-delta.zip | [79](HISTORY.md#build-79) — журнал области позднего журнала | 29 записей, 8 исходников/патчей; 4 записи частичного build-worktree |
| G973F-DIAG53-offline-checkpoint-1727.zip | [80](HISTORY.md#build-80), [81](HISTORY.md#build-81), [82](HISTORY.md#build-82) — журналы CPU, runtime/input, звукового интерфейса | 79 записей, 24 исходника/патча; экспериментальные материалы, не полный worktree |
| G973F-DIAG53-proof-update-1740.zip | Есть документ DIAG53-readiness-1740; отдельного нумерованного журнала в архиве нет | 93 записи, 26 исходников/патчей; отдельный офлайн checkpoint после 1727, точный номер не установлен |
| DIAG53-checkpoint-0016.zip | [89](HISTORY.md#build-89) — журнал проверки сессии pstore | 31 запись, 21 исходник/патч; экспериментальные материалы, не полный worktree |
| DIAG53-checkpoint-0034.zip | [90](HISTORY.md#build-90), [91](HISTORY.md#build-91) — журналы меню и линковки ACPM | 54 записи, 31 исходник/патч; экспериментальные материалы, не полный worktree |

Связь с прогонами следует из сохранённых номеров журналов и совпадающих тем в истории. Она **не** доказывает, что в архиве есть полный точный исходный снимок каждого прогона. Для №83–88 отдельные журналы/снимки таким способом не сопоставлены, а полный непрерывный ряд изменений №92–111 не найден. Ранний DIAG31 и дельты DIAG33/34 существуют отдельно и проверены по сохранённым SHA256 ([SOURCE-INDEX.md](SOURCE-INDEX.md)); исходное дерево №111 ими не заменяется.

## Опубликованные проверенные файлы

[components/visual-layout-checkpoint-1700](components/visual-layout-checkpoint-1700/README.md) содержит три оригинальных изолированных файла визуального интерфейса (геометрический шрифт и раскладка текстового меню), точно восстановленные побайтно из checkpoint-1700. SHA256 и размеры совпадают с внутренним манифестом. Добавлен отдельный собственный хост-тест, проверяющий синтетические пиксели, границы буфера и выбор раскладки. Этот код не записывает устройство, не обращается к аппаратуре или настройкам загрузки. Условия оригинального проекта — [LICENSES.md](LICENSES.md); внешние источники и авторы — [UPSTREAM.md](UPSTREAM.md).

Остальной старый код требует доказанной ревизии, проверки авторства, лицензий, зависимостей и содержимого. Отдельные контроллеры и сырые образы не приравниваются к проверенной работе на телефоне. Никаких внешних бинарей, журналов или приватных артефактов в этот набор не включено.

---

## English — DIAG53 source recovery inventory

The precise full source snapshot for hardware-tested build #111 **has not been recovered**. Two retained #111 archives contain a 57,671,680-byte BOOT binary and two JSON receipts, not a source tree. This is not a completed firmware image or installation guide.

### Earlier checkpoints

All seven listed ZIP archives were CRC-checked. Together they contain 1,391 entries, including 822 source/patch entries by extension; duplicates between archives are possible. For the four archives with internal manifest.json files, 1,044 files were checked against their original SHA256 and size with no mismatches. In the separate isolated-components archive all 140 SOURCE-MANIFEST.csv entries were also checked. See [source-recovery-manifest.csv](source-recovery-manifest.csv) for sizes, hashes and counts. The archives themselves are not included since they contain mixed materials, isolated components and historical binary evidence.

The shared table above lists exact archive names and run references. English descriptions, in the same order:

| Archive | Evidence and preserved material |
|---|---|
| DIAG53 integration-check | No specific run established; 258 entries, 176 sources/patches; separate NOT-FINAL candidate is not the exact release |
| checkpoint-1700 | Runs 77/78 (offline FV profile and trace capacity); 847 entries, 536 sources/patches, 131 partial build-worktree entries; not a full snapshot |
| late-reserve-delta | Run 79 (late log area); 29 entries, eight sources/patches, four partial build-worktree entries |
| checkpoint-1727 | Runs 80/81/82 (CPU, runtime/input, audio interface); 79 entries, 24 sources/patches, experimental materials, not full worktree |
| proof-update-1740 | DIAG53-readiness-1740 exists; no numbered log; 93 entries, 26 sources/patches, separate offline checkpoint after 1727, exact number undetermined |
| checkpoint-0016 | Run 89 (pstore session check); 31 entries, 21 sources/patches; experimental, not full worktree |
| checkpoint-0034 | Runs 90/91 (menu and ACPM linkage); 54 entries, 31 sources/patches; experimental, not full worktree |

The relation to runs comes from retained log numbers and matching historical topics. It **does not** prove the archive contains a full exact snapshot for each run. Runs #83–88 have no independently matched logs/snapshots by this method and a complete uninterrupted series of changes #92–111 was not found. Earlier DIAG31 and DIAG33/34 deltas exist separately and were verified against retained SHA256 ([SOURCE-INDEX.md](SOURCE-INDEX.md)); they do not replace the #111 source tree.

### Published verified files

[components/visual-layout-checkpoint-1700](components/visual-layout-checkpoint-1700/README.md) contains three original isolated visual-interface files (geometric font and text-menu layout), recovered byte-for-byte from checkpoint 1700. SHA256 and sizes match the internal manifest. A separate original host test covers synthetic pixels, buffer boundaries and layout selection. It does not write to the device or access hardware/boot settings. Original project terms: [LICENSES.md](LICENSES.md); external sources and authors: [UPSTREAM.md](UPSTREAM.md).

Other historical code requires proven revision, attribution, licensing, dependencies and content review. Individual controllers and raw images are not equivalent to verified operation on the phone. No external binaries, logs or private artifacts are included in this set.
