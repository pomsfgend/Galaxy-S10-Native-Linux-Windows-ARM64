# Отчёты об ошибках / Reporting issues

[Linux bug](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/issues/new?template=linux-bug.yml) · [Windows ARM64 bug](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/issues/new?template=windows-bug.yml) · [Предложение / Feature](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/issues/new?template=feature.yml) · [Все Issues](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/issues).

## Перед отправкой

1. Найдите похожую проблему в Issues. Дополните существующую, если она совпадает.
2. Выберите форму, впишите точную модель (например SM-G973F/beyond1lte), сборку, этап, затронутые компоненты, известные особенности железа, фактическое поведение, желаемое исправление и шаги повторения.
3. Приложите отредактированный отрывок журнала (TXT/LOG/JSON) или снимок/видео. Не нужно повторно прошивать или перезагружать телефон только ради получения журнала.

### Linux

- На работающем Linux: версия ядра из `uname -r`, версия системы из `cat /etc/os-release`. Для KDE — версия Plasma, вид ошибки, компонент.
- Если установлен диагностический набор проекта, запустите обычную «Проверка Linux». Появятся локальные журналы `~/.s10-diagnostics/reports/test-log.txt`, `~/.s10-diagnostics/reports/g973f-report.txt`, `~/.s10-diagnostics/reports/audio-graphics-audit.txt`, `~/.s10-diagnostics/reports/radio-sleep-audit.txt` и начиная с v5 также `~/.s10-diagnostics/reports/display-ownership.txt`, `~/.s10-diagnostics/reports/status.txt`. В диагностике v6 добавлен `~/.s10-diagnostics/reports/boot-splash-audit.txt`; v7 расширяет его предыдущим shutdown и добавляет `~/.s10-diagnostics/reports/thermal-passive.txt`. После отдельного согласованного замера задержки: `~/.s10-diagnostics/reports/latency-audit.json`. Для старых версий проверяйте домашний каталог. [v5](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/linux/native-kde-source/post-login-v5) · [v6](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/linux/native-kde-source/post-login-v6) · [v7](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/linux/native-kde-source/post-login-v7) · [v8](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/linux/native-kde-source/post-login-v8) (расширены boot/audio отчёты, те же пути). Отчёт не отправляется автоматически. Открывайте и проверяйте его перед загрузкой.
- При ядровой ошибке можно посмотреть последние сообщения через `journalctl -b -k --no-pager -n 100`, затем выделить только нужный отрывок. Не запускайте диагностику с лишними привилегиями ради отчёта. Если ОС не стартует, приложите фото или видео стадии ошибки.

### Windows ARM64 / UEFI

- При работающей Windows: `winver`, точная версия архива/образа и UEFI/DIAG, сообщение или код Device Manager (свойства устройства → General), соответствующая запись Event Viewer (сведения об ошибке, не весь журнал).
- При зависании до Windows: номер UEFI/DIAG/Recovery, последнее сообщение, код Stop/UEFI, фото или короткое видео. Если обычный диагностический отчёт уже сохранён на WOA_LOG и виден штатным файловым менеджером TWRP, приложите только очищенный текстовый файл. Отсутствие отчёта тоже важно; его не следует пытаться создавать сырым чтением разделов. Не прикладывайте BOOT/диск/дамп памяти.
- Указывайте отдельно ОС и прошивку: номер успешно собранной UEFI не является доказательством запуска Windows.

### Приватность

Удалите пароли/PIN, токены, сертификаты/ключи, IMEI, серийные номера, MAC, адреса сети, UUID/GUID, личные пути, имена/контакты и данные других людей. Не публикуйте дампы памяти, разделов, данные EFS, проприетарные прошивки. Просмотрите даже автоматически очищенные журналы и скриншоты. Репозиторий публичный: GitHub Issues, обсуждения и вложения доступны всем в Интернете, даже без аккаунта. Публикуйте только вручную обезличенные данные.

### Обработка отчёта и ветка исправления

GitHub присваивает номер каждому созданному Issue и сохраняет автора и обсуждение. Участник с правом записи после проверки может в Issue открыть **Development → Create a branch**, выбрать `main` для Windows или `linux` для Linux (если доступно управление исходной веткой), назвать её, например `fix/123-linux-audio`. Ветка связывается с Issue; Pull Request наследует эту связь. Если интерфейс не позволяет выбрать нужную базу, создайте обычную ветку из соответствующей базы и свяжите PR вручную. Не создаём ветки и не исполняем вложения автоматически по непроверенному отчёту. Исправление проверяется отдельно, затем PR с `Fixes #123` описывает результат. [Официальная инструкция GitHub](https://docs.github.com/en/issues/tracking-your-work-with-issues/using-issues/creating-a-branch-for-an-issue).

English reports are welcome. Use the same forms, include exact model, relevant versions, observed and expected behavior and reproduction steps, and redact attachments. Issues and their attachments are public on this repository. A report is an issue with a numbered discussion, not permission to run arbitrary commands.

---

## English — Before submitting

1. Search Issues for a similar problem. Add to an existing report if it matches.
2. Select the appropriate form and provide the exact model (e.g. SM-G973F/beyond1lte), build, stage, affected components, known hardware particulars, actual behavior, desired fix and reproduction steps.
3. Attach a redacted log excerpt (TXT/LOG/JSON) or a screenshot/video. Do not reflash or reboot the phone solely to obtain a log.

### Linux

- On a running Linux system, provide the kernel version from `uname -r` and system version from `cat /etc/os-release`. For KDE, report the Plasma version, nature of the error and component.
- If the project's diagnostic bundle is installed, run the ordinary «Проверка Linux» (Linux check). Refer to the exact shared file paths and versions listed in the Russian section above; v5 adds display-ownership/status reports, v6 adds boot-splash-audit; v7/v8 expand boot/audio reports while retaining the same paths; and a separately agreed latency measurement produces latency-audit.json. Check the home directory for older versions. Reports are not sent automatically; open and inspect them before uploading.
- For a kernel error, the ordinary journal command shown above displays the latest messages. Select only the relevant excerpt. Do not use unnecessary privileges to produce a report. If the OS does not start, attach a photo or video of the failure stage.

### Windows ARM64 / UEFI

- On running Windows, provide `winver`, the exact archive/image and UEFI/DIAG version, the Device Manager message or error code (device properties → General) and relevant Event Viewer error details, not the whole log.
- If boot hangs before Windows, give the UEFI/DIAG/Recovery number, last message, Stop/UEFI code and a photo or short video. If a normal report is already saved on WOA_LOG and visible in the standard TWRP file manager, submit only the sanitized text file. The absence of a report is also useful; do not try to generate it by raw partition reads. Do not attach BOOT, disk or memory dumps.
- Record OS and firmware separately: a successfully built UEFI version is not evidence that Windows booted.

### Privacy

Remove passwords/PINs, tokens, certificates/keys, IMEIs, serial numbers, MAC and network addresses, UUIDs/GUIDs, personal paths, names/contacts and other people's information. Do not publish memory or partition dumps, EFS data or proprietary firmware. Inspect even automatically sanitized logs and screenshots. This is a public repository: GitHub Issues, discussions and attachments are visible to anyone on the Internet, even without an account. Publish only manually anonymized data.

### Report handling and fix branches

GitHub numbers each Issue and records its author and discussion. After review, a contributor with write access can choose **Development → Create a branch** in the Issue, select `main` for Windows or `linux` for Linux if base selection is available, and name it e.g. `fix/123-linux-audio`. The branch is linked to the Issue and the Pull Request inherits that link. If the UI does not allow choosing the base, create an ordinary branch from the correct base and manually link the PR. Unverified reports do not automatically trigger branch creation or attachment execution. Verify the fix separately and describe the result in a PR using `Fixes #123`. [Official GitHub guidance](https://docs.github.com/en/issues/tracking-your-work-with-issues/using-issues/creating-a-branch-for-an-issue).
