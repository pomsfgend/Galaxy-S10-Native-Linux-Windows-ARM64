# Отчёты об ошибках / Reporting issues

[Linux bug](https://github.com/pomsfgend/samsung-s10/issues/new?template=linux-bug.yml) · [Windows ARM64 bug](https://github.com/pomsfgend/samsung-s10/issues/new?template=windows-bug.yml) · [Предложение / Feature](https://github.com/pomsfgend/samsung-s10/issues/new?template=feature.yml) · [Все Issues](https://github.com/pomsfgend/samsung-s10/issues).

## Перед отправкой

1. Найдите похожую проблему в Issues. Дополните существующую, если она совпадает.
2. Выберите форму, впишите точную модель (например SM-G973F/beyond1lte), сборку, этап, затронутые компоненты, известные особенности железа, фактическое поведение, желаемое исправление и шаги повторения.
3. Приложите отредактированный отрывок журнала (TXT/LOG/JSON) или снимок/видео. Не нужно повторно прошивать или перезагружать телефон только ради получения журнала.

### Linux

- На работающем Linux: версия ядра из `uname -r`, версия системы из `cat /etc/os-release`. Для KDE — версия Plasma, вид ошибки, компонент.
- Если установлен диагностический набор проекта, запустите обычную «Проверка Linux». Появятся локальные журналы `~/.s10-diagnostics/reports/test-log.txt`, `~/.s10-diagnostics/reports/g973f-report.txt`, `~/.s10-diagnostics/reports/audio-graphics-audit.txt`, `~/.s10-diagnostics/reports/radio-sleep-audit.txt` и начиная с v5 также `~/.s10-diagnostics/reports/display-ownership.txt`, `~/.s10-diagnostics/reports/status.txt`. В диагностике v6 добавлен `~/.s10-diagnostics/reports/boot-splash-audit.txt`; v7 расширяет его предыдущим shutdown и добавляет `~/.s10-diagnostics/reports/thermal-passive.txt`. После отдельного согласованного замера задержки: `~/.s10-diagnostics/reports/latency-audit.json`. Для старых версий проверяйте домашний каталог. [v5](https://github.com/pomsfgend/samsung-s10/tree/linux/native-kde-source/post-login-v5) · [v6](https://github.com/pomsfgend/samsung-s10/tree/linux/native-kde-source/post-login-v6) · [v7](https://github.com/pomsfgend/samsung-s10/tree/linux/native-kde-source/post-login-v7) · [v8](https://github.com/pomsfgend/samsung-s10/tree/linux/native-kde-source/post-login-v8) (расширены boot/audio отчёты, те же пути). Отчёт не отправляется автоматически. Открывайте и проверяйте его перед загрузкой.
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
