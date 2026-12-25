# Samsung-S10 Linux | Native Arch Linux ARM & KDE Plasma

**Сообщить об ошибке / Report:** [Linux](https://github.com/pomsfgend/samsung-s10/issues/new?template=linux-bug.yml) · [Windows ARM64](https://github.com/pomsfgend/samsung-s10/issues/new?template=windows-bug.yml) · [Предложение](https://github.com/pomsfgend/samsung-s10/issues/new?template=feature.yml) · [Все Issues](https://github.com/pomsfgend/samsung-s10/issues) · [Инструкция и журналы](REPORTING.md).

![Device](https://img.shields.io/badge/Device-SM--G973F-16a34a)
![Architecture](https://img.shields.io/badge/Architecture-AArch64-2463eb)
![Arch Linux ARM](https://img.shields.io/badge/Arch%20Linux-ARM-1793D1)
![Desktop](https://img.shields.io/badge/Desktop-KDE%20Plasma-1d99f3)
![Status](https://img.shields.io/badge/Status-Native%20KDE%20boot-16a34a)

**Samsung Galaxy S10 SM-G973F — beyond1lte — Exynos 9820**

Отдельная Linux-ветка [Samsung-S10](https://github.com/pomsfgend/samsung-s10/tree/main) исследует запуск настоящей нативной настольной системы **Arch Linux ARM + KDE Plasma** на процессоре телефона. Не Android-контейнер, не VNC рабочего стола другого ПК, не удалённая система. Цель — запуск собственного ядра Linux, системной файловой структуры, графической среды и периферии на точном Samsung S10.

> [!IMPORTANT]
> Проект экспериментальный. **Нативный Arch Linux ARM и рабочий стол KDE Plasma реально запущены на нашем SM-G973F; владелец вошёл в систему.** Это аппаратный результат одной платы, не готовый универсальный порт или установщик. У тестовой платы повреждены CC1/CC2 USB-C и неисправен модем, который исключён из реализации; это не является ограничением исправных S10.

**Быстрые ссылки:** [Основная ветка Windows/UEFI](https://github.com/pomsfgend/samsung-s10/tree/main) · [Статус](STATUS.md) · [Загрузочная цепочка](BOOT-ROUTE.md) · [История Linux](HISTORY.md) · [План](ROADMAP.md) · [Сборка](BUILD.md) · [Авторы](UPSTREAM.md).

## 1. Цель и аппаратные ограничения

| Параметр | Данные проекта |
|---|---|
| Модель | SM-G973F, Galaxy S10 Exynos |
| Кодовое имя | beyond1lte |
| SoC | Exynos 9820 (ARM64) |
| ОЗУ / UFS | 8 ГБ / 128 ГБ на тестовой плате |
| Экран | OLED 1440 × 3040, сенсор Y771 |
| GPU | Mali-G76, целевой открытый драйвер Panfrost/Mesa |
| Сеть | BCM4375 Wi-Fi и Bluetooth |
| Аудио | Exynos ABOX / Cirrus, динамики и микрофоны |
| Питание | Samsung ACPM/MFD S2MPS19, MAX77705 |
| USB-C | CC1/CC2 повреждены; автоматическое согласование ролей/DP имеет физическое ограничение |
| Модем | Неисправен, намеренно исключён |
| Камеры | Три задние — цель исследования; фронтальная отсутствует |

Проект не предназначен для beyond0lte (S10e), beyond2lte (S10+) и Snapdragon. Исходники общего SoC используются только после отдельного сопоставления платы. Состояние питания, экранной панели и USB на конкретном экземпляре нельзя переносить на все устройства.

## 2. Загрузочная архитектура

```mermaid
flowchart TD
    A["U-Boot · Linux-first"] --> B["EFI entry"]
    B --> C["Image · DTB"]
    C --> D["Initramfs"]
    D --> E["UFS · ext4"]
    E --> F["Arch · systemd"]
    F --> G["SDDM"]
    G --> H["KDE Plasma"]
    H --> I["Периферия"]
```

Эта цепочка реально пройдена до KDE на тестовом телефоне через Linux-first U-Boot. Используется обычный EFI-путь, точное ядро/DTB/initramfs и Linux ext4 на UFS. Прежняя Mu-Silicium ветка №111 отдельно доказала чтение своего накопителя и FAT, но не полный запуск Linux. Общая Windows/Linux загрузочная архитектура ещё исследуется.

## 3. Реальные результаты 25.12.2026

| Веха | Артефакт / результат | Состояние |
|---|---|---|
| Подлинность rootfs | Оригинальный Arch ARM архив проверен GPG | PASS |
| Распаковка | 35 290 файлов с сохранением метаданных исходной системы | PASS |
| Базовый ext4 | 8 589 934 592 Б; e2fsck, ACL/xattr и SHA256 | PASS |
| Пакеты KDE | 594/594 официальных архивов, подписи и контрольные суммы | PASS |
| ARM64 сборочная среда | Изолированная QEMU userspace, штатный pacman | PASS |
| Установка KDE | 455 новых, 75 обновлённых, 64 уже актуальных; 594/594 точных версий, всего 618 пакетов | PASS |
| Окончательный ext4 | 12 884 901 888 Б логически, 4 670 926 848 Б выделено | PASS |
| Точное ядро и DTB | Linux 7.2.0-rc2-gcf43bd497a47, 22 из 22 совпадающих модулей | Офлайн PASS |
| Минимальный initramfs | Диагностический RAM-only вариант; не монтирует диск | Офлайн PASS |
| Системный initramfs | 15 784 144 Б; штатный mkinitcpio, компоненты systemd/udev/ext4/fsck | Офлайн PASS |
| Точная конфигурация | Обязательный для systemd CONFIG_FHANDLE и штатный EXPORTFS включены; точный исходник, LLVM 21.1.8/pahole 1.32 | Сборка PASS |
| Исправленное ядро | Скомпилирован Linux 7.2.0-rc2-gcf43bd497a47-fhandle, 22/22 модулей совпали | Офлайн PASS |
| DTB | Точный DTB совпал с опубликованным релизом; отдельно сохранён DTB с отключённым неисправным модемом | Офлайн PASS |
| Совпадающий системный initramfs | Новый 15 425 558 Б, содержимое и версия модулей проверены | Офлайн PASS |
| Запись Linux rootfs и EFI | 12 ГиБ и 6 EFI-файлов записаны, хеши и GPT проверены | Аппаратная подготовка PASS |
| Первый U-Boot | Историческая попытка: ранний UFS OCS 7 до чтения EFI | Исторический FAIL |
| Linux-first U-Boot | BOOT SHA-256 `9b7904b4cb8075f9c6c1c04126dce778e41fd3ebb307418a0f3f72c573eced46`, чтение ESP #37 и запуск Linux на ext4 #39 | Аппаратный PASS |
| Нативный запуск и KDE | Ядро, systemd, SDDM, вход пользователя в KDE Plasma на самой плате | Аппаратный PASS |
| Периферия | 8 CPU, около 7,2 ГиБ RAM, экран 60 Гц, Panfrost render, тач; остальное по таблице ниже | Частичная аппаратная проверка |

### Готовая файловая система

- KDE Plasma 6.8.4, KWin 6.8.4, SDDM 0.21.0, Mesa 26.3.3.
- NetworkManager, systemd-resolved и SDDM включены; ModemManager отключён.
- Пакетный кэш сохранён отдельно, подписи и контроль свободного места не отключались.
- Первоначальный rootfs сохранён. Основные файлы подготовлены в новом образе, а не поверх базового.
- Проверены 594 точных версии, 618 директорий базы pacman, 10 ACL/xattr записей; e2fsck завершён без ошибок.
- SHA-256 финального ext4: `2210ece35ed8f6ebad260b38ccda596837f4104c4536674603dc151cac4341e0`.

### Ядро, DTB и initramfs

Исходный релиз [omnipha / beyond1lte-kernel-cf43bd497a47](https://github.com/omnipha/linux-samsung-s10-exynos9820/releases/tag/beyond1lte-kernel-cf43bd497a47) предназначен именно для SM-G973F. Его точная ревизия `cf43bd497a4775d2adc996d1a97f0af552e5874c`; оригинальный Image длиной 39 363 072 Б и DTB 46 444 Б проверены. Модули относятся к одному релизу.

Отдельно сформирован системный initramfs на Arch ARM с обычным mkinitcpio 41-4 и systemd 262.3-1. Его SHA-256 `ab206e020427eeff1cdb2f8ce0622788c4ddfcf8d6e1fad076ced207bf8024d6`. В архиве подтверждены штатный PID1, udev, fsck.ext4 и переход к корню; генератор монтирования по UUID проверен на синтетических данных. Это описание раннего офлайн-результата; позднее совпадающий системный initramfs реально запустил Linux с UFS.

В ходе проверки обнаружено, что исходный конфиг ядра не содержит CONFIG_FHANDLE, требуемый [systemd v262.3](https://github.com/systemd/systemd/blob/v262.3/README). Поэтому нужна новая воспроизводимая сборка обычного ядра. Сохранена точная исходная ревизия, проверенный архив и исходный конфиг. Повторный Kconfig с точным LLVM 21.1.8 и pahole 1.32 сохранил оригинальные параметры, добавив FHANDLE и его штатную зависимость EXPORTFS. Компиляция нового варианта завершилась RC0; [точные артефакты и результат initramfs](KERNEL-FHANDLE-RESULT.md). Оригинальные артефакты сохранены.

### Что выяснили о DTB

В прежнем UEFI №111 присутствует другое аппаратное дерево, чем в точном Linux-ядре Omnipha: различается описание UFS, совместимые идентификаторы и часть связей устройств. Наличие DTB в контейнере прошивки не доказывает его передачу в Linux. Обычная передача точного DTB реализована в отдельном проверенном Linux-first U-Boot пути; общая Mu-Silicium цепочка остаётся самостоятельным направлением. В оригинальном Linux DTB включён модем; для нашей неисправной платы подготовлен отдельный вариант с выключенным узлом, без подмены оригинала и без изменения зарезервированной памяти.

Подробные источники, метаданные и точные ограничения: [BOOT-ROUTE.md](BOOT-ROUTE.md).

## 4. Периферия: цели и проверяемые реализации

| Компонент | Состояние нашей сборки | Внешний источник / следующий этап |
|---|---|---|
| UFS | Linux реально загрузил ext4 root на #39 через U-Boot/EFI | Проверка стабильности и скорости отдельно |
| Экран | KDE реально отображается, 60 Гц | Яркость, поворот, сон и дополнительные режимы отдельно |
| GPU | Panfrost render и DRM наблюдались на реальном Linux | Производительность/стабильность и предупреждение питания отдельно |
| Тач Y771 | Пользователь подтвердил касания; экранная клавиатура SDDM Breeze + Qt позволила войти | Дальнейшие жесты и стабильность отдельно |
| Wi-Fi BCM4375 | Первоначально firmware отсутствовал; штатные OEM bin/CLM добавлены, байты прочитаны обратно точно | NVRAM-вариант неизвестен, аппаратное подключение ещё не проверено |
| Bluetooth | Штатный OEM HCD добавлен и проверен чтением; отдельный initramfs подготовлен | HCI, сопряжение и работа ещё не проверены аппаратно |
| Звук | Оба динамика воспроизводят звук, но тихо; микрофон перечислен | Настройка штатного маршрута/громкости и отдельная проверка записи |
| Батарея | Интерфейс/показания зарядки требуют исправления | Сверка фактического питания, текущих показателей и температуры |
| USB | Требуется отдельный аппаратный тест | Учитывать физическое состояние CC и ограничения дока |
| HDMI / DP | Нативный вывод не доказан | Отдельное направление после основной ОС |
| Камеры | Точные модели и референсы исследованы | Внешние авторы показали отдельные кадры; полное видео не квалифицировано |
| GNSS / датчики | Будут проверяться отдельно | Зависимости от легально доступных компонентов и аппаратных тестов |
| Модем | Исключён у текущего телефона | Отдельная донорская плата при необходимости |

Внешнее подтверждение работы устройства не переносится автоматически на проект. Состояние сравнивается с [DRIVERS.md основной ветки](https://github.com/pomsfgend/samsung-s10/blob/main/DRIVERS.md).

## 5. Структура ветки и история

| Файл | Содержание |
|---|---|
| [STATUS.md](STATUS.md) | Текущий результат и десять основных вех |
| [BOOT-ROUTE.md](BOOT-ROUTE.md) | Первичные источники, конкретная загрузочная цепочка, точный DTB и аудит совместимости |
| [HISTORY.md](HISTORY.md) | История Linux: rootfs, KDE, пакетная подготовка и тесты |
| [ROADMAP.md](ROADMAP.md) | Последующие этапы и автоматическая сборка после первого запуска |
| [BUILD.md](BUILD.md) | Документированные офлайн-операции и проверки |
| [UPSTREAM.md](UPSTREAM.md) | Авторские проекты и точные ревизии |
| [LICENSES.md](LICENSES.md) | Условия распространения |
| [REPOSITORY-TOPICS.md](REPOSITORY-TOPICS.md) | Тематические теги |

История 111 диагностических прошивок UEFI хранится отдельно: [HISTORY.md в main](https://github.com/pomsfgend/samsung-s10/blob/main/HISTORY.md), [источник каждой версии](https://github.com/pomsfgend/samsung-s10/blob/main/SOURCE-INDEX.md), [восстановленные контрольные точки](https://github.com/pomsfgend/samsung-s10/blob/main/SOURCE-RECOVERY.md). Офлайн-образ Linux не является очередной подтверждённой аппаратной прошивкой UEFI.

## 6. План работ

- Ядро, DTB, согласованные модули и initramfs реально загрузились; [результаты сборки](KERNEL-FHANDLE-RESULT.md) и [точные исходные дельты](native-kde-source/).
- Зафиксировать подтверждённую Linux-first цепочку и сохранить рабочую конфигурацию.
- Продолжить реальные проверки периферии: новые штатные Wi-Fi/BT firmware добавлены, требуется проверка NVRAM и аппаратный тест; затем звук, зарядка и остальные драйверы.
- Подготовить отдельный план двух файловых систем и штатной общей EFI-загрузки Windows/Linux, не переписывая рабочий Linux.
- Проверить стабильность, дополнительные режимы сна, зарядки и док-станции на соответствующей аппаратуре.
- После подтверждённого нативного запуска начата разработка воспроизводимой автоматической сборки; отдельно проверить установщик, зависимости, точную модель и выбор поддерживаемого раздела.
- Для каждой версии сохранить точные исходники, конфигурацию, артефакты, хеши и журнал проверки.

**Установщик ещё не готов.** Linux-first U-Boot запустил ядро, ext4, systemd и рабочий стол KDE на тестовом телефоне. [Историческая визуальная диагностика](uboot-visual-diagnostic/README.md) сохранена. Автоматический сборщик и dual boot — последующие самостоятельные задачи. Пока проект не публикует готовых образов для прошивки. Исходники и документированные тесты не обещают универсальную поддержку. Изолированные тесты не подменяют результаты на реальном SM-G973F.

## 7. Авторы, источники и лицензии

Благодарность разработчикам открытых проектов:

- [Omnipha — Linux Samsung S10 Exynos 9820](https://github.com/omnipha/linux-samsung-s10-exynos9820/tree/cf43bd497a4775d2adc996d1a97f0af552e5874c): точная ревизия исходного ядра и DTB.
- [butztill / s10-linux](https://github.com/butztill/s10-linux/tree/d8135b2465b3a9f1c0e7f1f6be71451ad185b303): документированные результаты на G973F, включая Plasma Mobile.
- [chiffathefox / U-Boot](https://github.com/chiffathefox/u-boot/tree/dec4927b4ad5b789b0854050096fc80250627de7): исследовательская загрузочная цепочка Exynos.
- [pmaports](https://gitlab.postmarketos.org/postmarketOS/pmaports): развитие поддержки Galaxy S10.
- [x13alx / ztOS beyond1lte](https://github.com/x13alx/ztOS-beyond1lte/tree/f7c94c863513b10ae1e17716c87fafe03ca2fcd8): отдельный экспериментальный порт.
- [AurexDev / UEFI beyond1lte](https://github.com/AurexDev/uefi-beyond1lte/tree/8a2741bae5ed30af89421e1426cfef162e1e0411): независимый опыт Mu/Linux на точном G973F.
- [Arch Linux ARM](https://archlinuxarm.org/) / [KDE](https://kde.org/), [TianoCore](https://github.com/tianocore/edk2) и [Project-Silicium](https://github.com/Project-Silicium/Mu-Silicium).

Никакой чужой референс не объявляется нашим собственным исходником. Точные ссылки и лицензии — [UPSTREAM.md](UPSTREAM.md) и [LICENSES.md](LICENSES.md); сторонние закрытые ресурсы в репозитории не распространяются. Собственная история Windows/UEFI и Linux сохраняется отдельно.

## English summary

Native Arch Linux ARM + KDE Plasma for Samsung Galaxy S10 SM-G973F (beyond1lte, Exynos 9820), as part of the Samsung-S10 research project. The verified 12 GiB ext4 rootfs contains 594 exact KDE package versions. A model-specific Omni­pha 7.2.0-rc2 kernel, device tree, matching modules and two separate initramfs candidates have been prepared. The corrected kernel and matching system initramfs have now been built and checked offline. Native U-Boot/EFI boot, storage handoff, systemd/SDDM and the KDE desktop are now **confirmed on the physical test device**. The owner logged in; display/touch/Panfrost and selected hardware observations are recorded separately. Three stock Wi-Fi/Bluetooth firmware files have been added to the device and read back exactly, but the variant and actual radio operation remain unverified. Audio level, charging UI, remaining drivers and Windows dual boot are still work in progress. The device's damaged USB-C CC lines and failed modem are specific to this unit.

---

**Keywords:** Samsung Galaxy S10 Linux, SM-G973F, beyond1lte, Exynos 9820, Arch Linux ARM, KDE Plasma, UEFI, device tree, native Linux, UFS, Panfrost.

## Воспроизводимая сборка Linux

[Исходный сборщик и зафиксированные зависимости](linux-autobuilder/README.md) и [рецепт сборки](linux-autobuilder/BUILD-RECIPE.md) опубликованы: 32 файла, 594 архива пакетов, 618 ожидаемых установленных пакетов. Точные исходники upstream, подписи и контрольные суммы сохранены в lock-файлах. Проверены 17 пакетов toolchain, конфигурация ядра, регулярный ext4-тестовый образ и подготовка EFI/BLS из проверенных эталонных артефактов. Полный чистый запуск нового сборщика (компиляция ядра и транзакция rootfs) ещё не выполнен. Установщика телефона пока нет: сборщик создаёт только локальные файлы. Нативный запуск KDE на тестовом телефоне подтверждён отдельно ранее.

## Штатные пакеты и диагностика после первого KDE-входа

На физической Linux-системе установлены подписанные штатные пакеты `alsa-utils` 1.2.16-1 (121/121 файлов) и `plasma-keyboard` 6.8.4-1 (559/559 файлов). KWin настроен штатными параметрами InputMethod и VirtualKeyboardMode=1, прежняя конфигурация сохранена. Доработан локальный диагностический запуск версии 2: окно Konsole остаётся открытым, журнал сохраняется и при ошибке; добавлен [пассивный аудит аудио/графики](native-kde-source/audio-graphics-review/audio-graphics-audit.sh). Этот аудит не записывает звук, не меняет микшер и не форсирует графику. Перед передачей результатов их нужно проверить на персональные данные. Перезагрузка из recovery выполнена штатно; функциональная проверка экранной клавиатуры в KDE, аудио и графики пока ожидается. Установка пакета не равна аппаратному PASS.

## Следующий аппаратный этап Linux (26.12)

- В предыдущем живом отчёте: Bluetooth HCD build 0173 и `hci0` появились; BlueZ в тот момент отсутствовал. Wi-Fi видит firmware/CLM, но `dongle init failed`, точный NVRAM ещё неизвестен. KWin реально использует Panfrost. Аналоговые регуляторы усиления были 0, входы микрофона None; громкость и запись ещё не подтверждены.
- Затем штатно установлены шесть подписанных пакетов: wireless-regdb 2026.09.03-1, iw 6.17-1, bluez и bluez-utils 5.88-1, bluez-qt 6.33.0-1, bluedevil 1:6.8.4-1. Проверка 736/736 файлов и нормальных ссылок службы прошла. KDE PowerDevil получил действие переключения экрана 128 во всех трёх профилях, резервная копия сохранена. Это не аппаратный PASS сна.
- [Диагностика v3 и точные обратимые настройки KDE/ALSA](native-kde-source/post-login-v3/): локальные журналы, пассивная проверка радио/сна, отдельные действия проверки/восстановления звука. Моки обычной конфигурации ALSA и PowerDevil повторно PASS. Применение звуковой конфигурации не автоматическое.
- Новый отдельный initramfs BT+regdb 15 571 011 Б, SHA-256 `8bbd7e69a80f44ca1eb13ca5fc813319f9ea6b6a86e289e868a9cad2c077c2fa`; целостность проверена, подпись regulatory.db проверена по встроенным сертификатам, подготовлена BLS-запись по умолчанию. OEM-файлы не распространяются. Штатная перезагрузка из recovery выполнена (exit 0); функциональный тест после неё ожидается.
