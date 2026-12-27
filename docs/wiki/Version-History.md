# История версий / Version history

Исторические результаты сохраняются как есть. Не все старые исходники восстановлены; отсутствие точного архива не заменяется реконструкцией под прежним номером.

| Checkpoint | Evidence / result |
|---|---|
| DIAG / ранние версии | Сохранённые архивы и тесты; см. полный HISTORY |
| #111 | EFI preflight observed; Windows kernel not reached |
| #112 | Offline compilation and package PASS; hardware exception before menu |
| #113 | Comparison link FAIL; diagnostic delta separately archived |
| #114 | 63 PE / structural BOOT pass offline |
| #115 | Offline PASS; no confirmed new hardware boot |
| #116 | RC0, 63 PE, BOOT pass offline; common route unresolved |
| #117 | Full BOOT built offline |
| #118 | Full BOOT built offline; Semco first-test candidate |
| #119 | Full BOOT plus offline qualified BCD; bounded trace tag defect discovered before physical write |
| #120 | Corrected trace tags 200–205, full BOOT 63 PE; physical BOOT exact readback, pre-menu SecurityStubDxe fatal; no trace pair; verified U-Boot restored |
| Linux v5 | Signed packages and diagnostics; audio/panel/splash issues observed |
| Linux v6 | Rollback candidates, quiet U-Boot write and readback; test results separate |
| Linux v7 | Diagnostics measured text splash and missing thermal link |
| Linux v8 | Source-only KWin delta and equal-size Windows image offline |
| Linux v9 | Image, initramfs, 24 modules / 1400 CRC verified; KDE booted via restored U-Boot, Semco and DECON/Panfrost passed; gestures, automatic rotation and audio failed |
| #121 | Standard provider plus preserved verifier dependency; 63 PE and BOOT package verified offline and physically read back exactly; subsequent UfsDxe translation fault before menu, earlier SecurityStubDxe stage reached/passed; no R121 pair, no OS boot |
| #122 | Full secure-enabled EDK2 compile RC0, 63 PE, 2 MiB FD; 11 source files verified, UFS 36 / memory 13 / selection 13 + fixture tests PASS offline. Fresh TWRP recheck preserved partitions; no physical write or readiness claim; same-boot memory and native UFS/EFI ownership unresolved |
| KWin 3.2 | First CI HTTP 404 before compilation; retry #7 SUCCESS, 62 ELF / 2309 files; exact physical package readback 2309/2309, 0 changed. Corrected opt-in enabled; gesture runtime pending |
| Final physical kit (historical before boot) | 50/50 GPT, Windows image 47/47 and full SHA, BCD and #120 BOOT readback PASS. TWRP, no reboot. |

## Full evidence
- [HISTORY.md](../../HISTORY.md) — archival numbered UEFI chronology.
- [SOURCE-INDEX.md](../../SOURCE-INDEX.md) — exact retained source and known gaps.
- [Versions](../../versions) — version-specific receipts.
- [Linux history and source](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/linux/native-kde-source).
- [PROJECT-PROGRESS.md](../../PROJECT-PROGRESS.md) — canonical live milestone and version ledger.

Every new checkpoint must contain the date, exact source/ref, compile/test result, actual hardware result or pending state, changes and next step. Do not silently revise old failures into successes.


---

## Русский — архив контрольных точек

| Контрольная точка | Доказательства / результат |
|---|---|
| DIAG / ранние версии | Сохранённые архивы и тесты; см. полный HISTORY |
| #111 | EFI preflight наблюдался; ядро Windows не достигнуто |
| #112 | Офлайн-компиляция и пакет PASS; аппаратное исключение до меню |
| #113 | Сравнительная линковка FAIL; диагностические изменения архивированы отдельно |
| #114 | 63 PE / структурная проверка BOOT пройдена офлайн |
| #115 | Офлайн PASS; нового подтверждённого аппаратного запуска нет |
| #116 | RC0, 63 PE, BOOT пройден офлайн; общий маршрут не решён |
| #117 | Полный BOOT собран офлайн |
| #118 | Полный BOOT собран офлайн; Semco — кандидат первого теста |
| #119 | Полный BOOT и BCD проверены офлайн; дефект диапазона тегов трассировки обнаружен до физической записи |
| #120 | Исправлены теги 200–205, полный BOOT 63 PE; точное физическое считывание BOOT, фатальная ошибка SecurityStubDxe до меню, пара логов отсутствует; проверенный U-Boot восстановлен |
| Linux v5 | Подписанные пакеты и диагностика; наблюдались проблемы звука/панели/заставки |
| Linux v6 | Кандидаты отката, запись и считывание тихого U-Boot; результаты тестов отдельно |
| Linux v7 | Диагностика зафиксировала текстовую заставку и отсутствующую связь охлаждения |
| Linux v8 | Изменения KWin только в исходниках и равный образ Windows офлайн |
| Linux v9 | Image, initramfs, 24 модуля / 1400 CRC проверены; KDE загрузился через восстановленный U-Boot, Semco и DECON/Panfrost прошли; жесты, автоповорот и звук не прошли |
| #121 | Штатный провайдер и сохранённая зависимость проверки; 63 PE и пакет BOOT проверены офлайн и точным физическим считыванием; затем ошибка трансляции UfsDxe до меню, предыдущая стадия SecurityStubDxe достигнута/пройдена; нет пары R121, ОС не загружены |
| #122 | Полная EDK2-сборка со штатной проверкой RC0, 63 PE, FD 2 МиБ; 11 файлов исходников сверены, тесты UFS 36 / memory 13 / selection 13 + fixture пройдены офлайн. Свежая перепроверка TWRP сохранила разделы; физической записи и утверждения о готовности нет; память в той же загрузке, нативное владение UFS/EFI не решены |
| KWin 3.2 | Первый CI остановился на HTTP 404 до компиляции; повтор №7 SUCCESS, 62 ELF / 2309 файлов; точное физическое считывание пакета 2309/2309, 0 изменённых. Исправленный opt-in включён; выполнение жестов ожидает проверки |
| Итоговый физический комплект (исторически до запуска) | GPT 50/50, образ Windows 47/47 и полный SHA, BCD и считывание BOOT №120 PASS. TWRP, без перезагрузки. |

Каждая новая контрольная точка должна содержать дату, точные исходники/ref, результат компиляции/тестирования, фактический аппаратный результат или состояние ожидания, изменения и следующий шаг. Не исправляйте старые неудачи задним числом на успехи. Полные доказательства доступны по ссылкам выше.

## English

Historical results are kept as recorded. Not all old sources have been recovered; a reconstruction must not replace a missing exact archive under the old number.

## Дополнительная контрольная точка / Additional checkpoint — 27.12.2026

| Событие / Event | Результат / Result |
|---|---|
| UFS library review r7 | 229/229 offline PASS; 11 ARM64 COFF library objects. No new SYS/native owner / нового SYS и подтверждённого нативного владельца нет. |
| UFS library review r8 | 254/254 offline PASS; 12 ARM64 COFF objects. Standard INQUIRY only; no SYS/native owner/hardware / только INQUIRY, аппаратный запуск и SYS не подтверждены. |
| Public bootstrap | 5 host groups, both branches tested / 5 групп хостов и обе ветки проверены. |
| Linux v9 user observation | OLED brightness adjustment confirmed / регулировка яркости OLED подтверждена; existing report of DECON/Panfrost, Semco scan/connect and no ripple remains valid / прежние результаты DECON/Panfrost, Semco и отсутствие ряби сохраняются. |

These are additional evidence records, not changes to prior historical checkpoints or proof of a combined OS boot. / Это дополнительные доказательства, а не исправление прежних исторических результатов или подтверждение общего запуска ОС.
