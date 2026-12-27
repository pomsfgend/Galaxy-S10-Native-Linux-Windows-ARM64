# Отчёты и диагностика / Logs and reporting

[Reporting guide](../../REPORTING.md)

## Что приложить
- Exact model, board revision if known, branch/commit/version and tested profile. Do not post serial numbers or device-specific identifiers.
- Expected and observed result, reproducible steps, test duration and whether it is real hardware, offline build or mock.
- Linux: diagnostic summaries for kernel/module/DTB mismatch, journal errors, display owner, KWin, observed Wi-Fi/BT status, audio, thermal/cooling links, temperatures and measured frequency. FPS only if measured.
- Windows: EFI stage and sanitized result, ACPI table validation summary, standard Boot Manager status, OS startup/driver error if available. Do not equate UEFI reading with Windows driver operation.
- Supply short relevant excerpts or a sanitized report, not a full raw private device dump. If no logs exist, state exactly what was visible.

## Redaction checklist
Remove account names and emails, local user paths, serial/IMEI/MAC, unique partition/device identifiers, Wi-Fi credentials, access tokens, security certificates/keys and unrelated private file names. Do not upload OEM firmware blobs, system images or personal data. Keep time relative, model and software version exact. Review screenshots for notifications and account details.

## Where to report
[Linux issue](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/issues/new?template=linux-bug.yml) · [Windows issue](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/issues/new?template=windows-bug.yml) · [Feature proposal](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/issues/new?template=feature.yml) · [All issues](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/issues).

Suggested result fields: Model / Revision / Exact commit / Evidence class / Step / Expected / Actual / PASS-FAIL-PENDING / Sanitized log / Reproduction. A negative result is useful, not a failure of the report.


---

## Русский — что приложить

- Точную модель, ревизию платы (если известна), ветку/коммит/версию и испытанный профиль. Не публикуйте серийные номера и уникальные идентификаторы устройства.
- Ожидаемый и фактический результат, воспроизводимые шаги, длительность и вид теста: реальное устройство, офлайн-сборка или имитация.
- Linux: краткую диагностику несовместимости ядра/модулей/DTB, ошибок журнала, владельца дисплея, KWin, наблюдаемого состояния Wi-Fi/BT, звука, привязок охлаждения, температуры и измеренной частоты. FPS — только если измерены.
- Windows: стадию EFI и обезличенный результат, сводку проверки таблиц ACPI, состояние стандартного Boot Manager, ошибку запуска ОС/драйвера (если есть). Чтение из UEFI не равнозначно работе драйвера Windows.
- Только краткие относящиеся к делу фрагменты или обезличенный отчёт; не полный приватный дамп устройства. При отсутствии логов точно опишите показанное на экране.

### Что удалить из отчёта

Имена учётных записей, электронную почту, локальные пользовательские пути, serial/IMEI/MAC, уникальные идентификаторы разделов/устройства, учётные данные Wi-Fi, токены, сертификаты/ключи и посторонние частные имена файлов. Не загружайте OEM-прошивки, системные образы или личные данные. Оставляйте относительное время, точную модель и версию ПО. На скриншотах проверяйте уведомления и сведения об аккаунте.

### Куда отправлять

Ссылки на Issues для Linux, Windows и предложений приведены в разделе *Where to report* выше.

Рекомендуемые поля: модель / ревизия / точный коммит / класс доказательства / шаг / ожидание / факт / PASS-FAIL-PENDING / обезличенный журнал / воспроизведение. Отрицательный результат полезен и не означает, что отчёт неудачный.

