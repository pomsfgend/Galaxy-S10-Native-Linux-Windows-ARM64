# Integrated preboot FSYS1 observation review / Интегрированная проверка наблюдения FSYS1 до загрузки

**Source-only · offline review / Только исходники и офлайн-проверка.** The new source additions integrate an optional bounded observation of the three known FSYS1 clock leaves into the existing isolated handoff-r2 U-Boot review and G973REV reporting application. The diagnostic protocol is available only if a unique genuine exact CMU owner is already active; it does not probe, create an owner, change clock mode or perform storage operations. The snapshot reports driver-configured gate state, reference counts and driver-reported frequencies, not measured frequencies or hardware readiness. Actual manual/automatic mode remains unknown. The EFI interface GUID is a protocol identifier, not a device identifier.

**RU:** Новые исходники добавляют ограниченное наблюдение трёх известных тактовых сигналов FSYS1 в отдельный U-Boot handoff-r2 и приложение отчётности G973REV. Протокол доступен только при уже активном единственном точном CMU-владельце; не запускает probe, не создаёт владельца, не меняет режим тактирования и не обращается к накопителю. Снимок отражает конфигурацию драйвера, счётчики ссылок и сообщённые драйвером частоты, а не физически измеренную частоту или готовность. Фактический ручной/автоматический режим остаётся неизвестным. EFI GUID идентифицирует интерфейс, не устройство.

G973REV appends a compact silent FS1 observation during the existing user-selected report if the entire line fits in the existing bounded record; absent/invalid protocol yields a bounded diagnostic, and a full record is not overwritten. No new log file, storage access path, boot grant or output on the screen is introduced. Existing Windows-disabled behavior, verified boot policy and normal Linux route are unchanged. No execution on the phone occurred.

**RU:** G973REV добавляет компактную тихую строку FS1 в существующий выбранный пользователем отчёт, только когда она помещается целиком; при отсутствующем/некорректном протоколе записывает ограниченную диагностику, при заполнении не перезаписывает предыдущие строки. Новый файл журнала, путь доступа к накопителю, разрешение загрузки и вывод на экран не добавлены. Обычный маршрут Linux, состояние отключённой Windows и политика проверки загрузки сохранены. На телефоне ничего не запускалось.

## Actual offline evidence / Фактические офлайн-результаты

| Material / Материал | Evidence / Результат |
|---|---|
| Full isolated U-Boot ARM64 final link / Полная линковка U-Boot ARM64 | RC0, wall 4.294 s |
| Local `u-boot.bin`, not published / Локальный бинарный файл | 963,472 B; SHA-256 `20427a970a47a3a187090ee1688ad56394b647d8fcc98f94d6385a33f3dfb068` |
| Local Android BOOT v0, not published / Локальный BOOT v0 | 966,656 B; SHA-256 `891d4348f927a2d6a7ff07847bcb5ad624843724475588d7777bbad23f1fd146`; ordinary structural reproduction, exact DTB/config and EBS source unchanged |
| Local G973REV ARM64 EFI, not published / Локальный EFI | Actual build RC0 4.378 s; 16,384 B; SHA-256 `b6b91f8fcf4c6d4e27be1252b1f42b86fdf7260d3882b4e1253ff3cde6b58258`; PE32+, relocation directory, no imports, no W+X |
| Host selector fixtures / Хостовые проверки | 34 default policy + 40 host-only provider-double cases PASS; separate from 254 inherited Windows UFS r8 checks / 34 + 40 PASS, отдельно от 254 унаследованных проверок UFS r8 |
| Hardware / Аппаратная проверка | **NOT TESTED**; no Windows native owner, common launch or deployment claim / Не проверено; нативный владелец, общий запуск и установка не подтверждены |

## Source scope and licensing / Исходники и лицензии

- [uboot/](uboot/) contains four exact new GPL-2.0-only source additions and a generated integration-only diff for the two changed existing files, preserving their upstream license; [COPYING](uboot/COPYING). Baseline: [U-Boot dec4927b](https://github.com/chiffathefox/u-boot/tree/dec4927b4ad5b789b0854050096fc80250627de7), [prior handoff r2 source review](../20261227-handoff-review/README.md).
- [efi/](efi/) contains the exact new MIT-licensed report fragment plus a generated minimal integration and test-fixture diff with no profile data; [MIT license](efi/LICENSE.txt).
- [SOURCE-MANIFEST.sha256](SOURCE-MANIFEST.sha256) records exact published source/diff checksums. The source additions are exact copies from the compiled review; the two diffs were generated with public relative path labels and contain only changed hunks. The complete device-bound selector baseline, generated profiles, GPT identifiers, binaries and private logs are deliberately not published; these excerpts alone are not a complete reproducible firmware/EFI build.
- RU: Добавлены только четыре исходных файла U-Boot GPL-2.0-only, ограниченный diff интеграции с сохранением лицензий, один исходный фрагмент EFI MIT и diff интеграции/тестовых изменений. Манифест фиксирует точные файлы публикации. Полная исходная база с частным профилем, идентификаторы разделов, бинарные артефакты и журналы не опубликованы. Это не готовый устанавливаемый образ.

