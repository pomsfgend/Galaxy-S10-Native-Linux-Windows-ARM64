# История установщика POCKETNEX / Installer history

[Русский](#ru) · [English](#en) · [Releases](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/releases)

<a id="ru"></a>
## Русский

Полноценные публичные INSTALL-релизы будут отдельно от архивной истории разработки. TEST — запуск мастера и проверка на виртуальном накопителе, а не установка на реальный смартфон.

| Версия | Что изменилось | Проверка | Статус |
|---|---|---|---|
| 1.0.0 | Первый нативный мастер и диагностический интерфейс | Запуск Windows/Debian, тесты движка; записи на телефон нет | Архив разработки |
| 1.1.0 A13–A15 | Подготовка полного Linux rootfs, виртуальная запись и откат, новый интерфейс | v9 виртуальный прогон и проверка образа, не телефон | Архив разработки |
| 1.1.0 A16 | Две ветки, стабильная v9 и экспериментальная HW2Plus; обновлённый мастер | v9 виртуальная запись 12 GiB, чтение и откат; нативный Windows | Архив разработки |
| 1.1.0 A17 | Подготовка BOOT/Recovery, проверка совместимости, единый движок двух веток | Обе ветки: виртуальная запись 12 GiB, чтение и откат; Windows UI | Кандидат, не публичный INSTALL |
| 1.1.0 A18 | Адаптивный масштаб и улучшенная анимация интерфейса | Windows UI и небольшой виртуальный сценарий; прежние полные тесты A17 | Кандидат, не публичный INSTALL |

**31.12.2026:** публикуемые INSTALL A17 и A18 должны поддерживать самостоятельное получение компонентов и совместимость не только с одной тестовой платой. Готовых публичных бинарников пока нет. Старые версии сохраняются как история и будут архивироваться после исключения приватных данных и проверки прав на компоненты. Windows на телефоне пока не подтверждена.

<a id="en"></a>
## English

Complete public INSTALL releases will be separate from development history. TEST runs the wizard and virtual storage checks; it does not install onto a real smartphone.

| Version | Changes | Validation | Status |
|---|---|---|---|
| 1.0.0 | First native wizard and diagnostics UI | Windows/Debian launch and engine tests; no device writes | Development archive |
| 1.1.0 A13–A15 | Full Linux rootfs preparation, virtual writes and rollback, updated UI | v9 virtual run and image checks; no device test | Development archive |
| 1.1.0 A16 | Stable v9 and experimental HW2Plus branches, revised wizard | v9 virtual 12 GiB write/readback and rollback; native Windows | Development archive |
| 1.1.0 A17 | BOOT/Recovery preparation, compatibility checks, common engine | Both branches: virtual 12 GiB write/readback/rollback; Windows UI | Candidate, not public INSTALL |
| 1.1.0 A18 | Responsive scaling and improved interface animation | Windows UI and small virtual scenario; full A17 tests are prior evidence | Candidate, not public INSTALL |

**31 December 2026:** public INSTALL A17 and A18 must obtain components automatically and support compatible devices independently of the test board. No complete public executables yet. Historical versions will be archived following removal of private material and verification of redistribution rights. Windows on the phone is not confirmed.
