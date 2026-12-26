# Состояние Windows ARM64


## Clean historical baseline builder audit — 26.12.2026

The locked cf43 Linux / dec4927b U-Boot baseline is separate from the current v9/#120 kit. Signed Arch base and 594/594 packages verified, source 32/32 exact Git blobs. Clean kernel compile with 22/22 modules PASS; reference Image differs in 95 bytes, fully accounted for by build IDs, timestamp and initramfs epoch metadata (not bit-identical). Local offline U-Boot clean compile PASS; reference Android BOOT differs in 29 bytes: build date, FIT timestamp and derived header hash (not bit-identical). Optional fixed-metadata source-only proposal and focused fixture tests PASS; independent second full build and compat-vDSO target not run. Full isolated rootfs transaction deferred due to disk capacity; no hardware acceptance claim and no changes to original builder. [Public source/proof review](https://github.com/pomsfgend/samsung-s10/tree/linux/builder/reviews/clean-baseline-20261226).

**Комплект большого прогона физически записан, тесты загрузки впереди.** Windows #41: 50,000,297,984 байт, 47/47 участков и полный SHA-256 совпали. Разметка 50/50 сохранена, Linux ext4 расширен до 49,999,249,408 байт. Канонический BCD проверен, остальные 215 файлов ESP неизменны. BOOT №120 (2,465,792 байт) и полный раздел совпали с ожидаемыми данными; Recovery полностью неизменён. KWin launcher (3 файла) и merged sensor audit (7/7) staged, экспериментальные opt-in выключены. Телефон остаётся в TWRP, перезагрузки не было. Оба запуска ОС по новой схеме ещё предстоит проверить; штатное владение UFS в Windows и стандартный EFI admission Linux не подтверждены.

## Прогресс проекта / Project progress — 26.12.2026

Не общий «процент готовности»: один квадрат — одна строка фиксированной матрицы ниже. Синие квадраты не засчитываются как аппаратный PASS. / Each square is one listed milestone, not an overall percentage. Blue is never counted as hardware PASS. **Hardware evidence includes the earlier verified Linux installation, historic UEFI checks and current setup/readback milestones (partition metadata, image bytes, BOOT bytes). It does not show Windows functionality or successful boot under #120.**

**Linux / KDE:** 🟩🟩🟩🟩🟩🟩🟦🟦🟦🟦🟨🟨🟥🟥

Hardware / аппаратно: **6/14** · Offline verified / офлайн: **4/14** · In progress / в работе: **2/14** · Blocked / не подтверждено: **2/14**

**Windows ARM64 / dual boot:** 🟩🟩🟩🟩🟩🟨🟩🟥🟥

Hardware / аппаратно: **6/9** · Offline verified / офлайн: **0/9** · In progress / в работе: **1/9** · Blocked / не подтверждено: **2/9**

[Единая матрица и история статусов / Milestone ledger](https://github.com/pomsfgend/samsung-s10/blob/main/PROJECT-PROGRESS.md) · [Нужна помощь / Contributors wanted](https://github.com/pomsfgend/samsung-s10/blob/main/CONTRIBUTING.md)

> Исторические результаты ниже сохранены с исходными датами. / The historical results below retain their original dates.

Дата: 25.12.2026, вечер. Термины: **аппаратно** — наблюдалось на реальном G973F; **офлайн** — проверено сборкой/тестом без телефона; **не готово** — нет нужной реализации или проверки.

| Компонент | Состояние | Доказательство / ограничение |
|---|---|---|
| UEFI и GOP | Аппаратно | Устройство запускает UEFI, встроенный экран показывает интерфейс |
| UFS / ESP | Аппаратно в UEFI | Чтение накопителя и файлов; скорость измерялась порядка 56 МБ/с; это не Windows storage driver |
| Полный образ Windows 26300.9457 | Записан, метаданные проверены | Раздел NTFS распознан, BPB совпал с исходным образом; полной сквозной хеш-проверки всех байтов не заявляем |
| №111 BootMgr | Аппаратно, приём EFI | Подписанный BootMgr LoadImage/LoadedImage/Unload; BCD и NTFS BPB подтверждены. StartImage в этом тесте не выполнялся |
| №114 | Офлайн PASS | [Контрольная сборка](versions/recovery-114-offline/README.md), RC0, 63 образа; структурный BOOT v1 PASS, ещё не прошит |
| №113 | Офлайн FAIL | [Сравнительная компиляция](versions/recovery-113-offline/README.md): все объекты криптобиблиотеки собраны, несовместимость интерфейсов при линковке, новый BOOT отсутствует |
| №112 | Офлайн PASS; аппаратный FAIL | [Полная компиляция](versions/recovery-112-offline/README.md) RC0; 63 образа проверены. Пользователь установил BOOT; Видео подтверждает исключение SecurityStubDxe (data abort) до меню. Причина исследуется, Windows не стартовала |
| Запуск Windows | Не готово | Переход за ExitBootServices в предыдущих версиях не привёл к подтверждённому ядру/рабочему столу |
| Windows 23H2 | Ранее записан, сейчас локальная копия сохранена | ISO 8 724 207 616 Б (UUP-конверсия), Windows 11 Pro ARM64 22631.2861 ru-RU, два EFI файла Microsoft Authenticode Valid; отдельный NTFS 99 999 547 392 Б, 13 668 110 336 Б занято, 4Kn, WIM index 2, apply RC0. 94 подтверждённых непрерывных участка, 99 999 547 392 Б записано; 107 штатных EFI-файлов размещены и сверены; GPT и Recovery сохранены. Windows не запускалась; затем владелец выбрал заменить системный раздел на Linux. |
| Ранний логотип | Аппаратно | Пользователь увидел новый логотип до UEFI после перезапуска; архив изменён только в согласованной части, readback совпал |
| Анимация UEFI v2 | Офлайн подготовка | Предпросмотр согласован только для теста. Первый кадр скомпилирован в №112; дельта полной анимации для следующей версии прошла изолированные тесты ([отчёт](versions/recovery-113-animation-delta/README.md)); новый образ не собран и не прошит |
| ACPI и драйверы | Частично офлайн | Таблицы/компоненты проверены отдельно; реальные владельцы ресурсов, IRQ и подписанные пакеты остаются необходимыми |

Нативный драйвер накопителя изучается отдельно. Штатный `storufs.sys` присутствует в 23H2, но требуемая аппаратная привязка G973F не доказана. Автор [wu4nk](https://github.com/wu4nk/exynos-woa/blob/55d548042a3078640c380923e1a9d7067f753f4e/driver_status_s10.md) сообщает о реальной Windows на SM-G973F с собственным miniport и ограничениями; чужая конфигурация не доказывает запуск этого образа. Проверка WDK ApiValidator подтверждает допустимость импортируемых интерфейсов, а не аппаратную работу. Подписанный стандартный BootMgr не доказывает доступ Windows к UFS после завершения UEFI.

По умолчанию сохраняется штатная проверка подписей, изоляция оборудования и самостоятельная диагностика обычными системными механизмами.

## Следующий Linux checkpoint v5: реальные результаты, не только установка

- Подтверждены ручная ориентация и горизонтальная блокировка/пробуждение KDE; начальный SDDM остался вертикальным, видны артефакты. Масштаб 225%. EN/RU и увеличенные визуальные кнопки/клавиатура физически подготовлены; ARM qmllint восьми точных исходников/кандидатов exit 0, но это не полноценная работа greeter. Dolphin touch double-tap исходный patch имеет 12 чистых тестов PASS, полноценная сборка приложения и аппаратное исправление не выполнены.
- В 22,7-секундном видео виден переход меню около 0,2–0,3 с **после видимого начала**, рывки прокрутки, пользователь не заметил существенного улучшения. Это не FPS или точная задержка касания. 20-секундный интерактивный замер подготовлен, ждём новый отчёт.
- v5 ранее выдал COMPLETE 4/4; отчёты и новый `display-ownership.txt`/`status.txt` в `~/.s10-diagnostics/reports`. Ранее подтверждены BT scan 3 устройства и переключение дисплея Power. Wi-Fi: ошибка regdb исчезла, точный CID модуля не виден в 15 исторических логах, два документированных stock варианта, инициализация остаётся неуспешной; не подбирать NVRAM наугад. Зарядка наблюдалась 5 V/~0,4 A, быстрая не подтверждена.
- 86 новых подписанных приложений/зависимостей установлены штатно, все Qk PASS и прежние версии неизменны. Пользовательское использование всех приложений отдельно не проверено. Точный публичный lock сохранён, бинарные пакеты не распространяются.
- **Панель: фактическая неудача.** После staged one-time изменения док слишком уменьшился, появились элементы редактирования/виджеты сверху, камера продолжает перекрывать содержимое. Планируется точный откат, ещё не подтверждён; исходник архивный, не применять. **Аудио v2: фактическая неудача:** режим mono даёт шипение, stereo/physical остаются очень тихими; ранее mono/physical RUNNING 100%/0dB не обеспечивали громкость. Стандартная опция 150% не является доказательством улучшения аппаратного звука. Не вводить новых произвольных усилений.
- Plymouth: signed package 512/512 Qk, новый initramfs 19 620 604 Б SHA-256 `11178895e464ab623d0c4034fd38e3f3f145ea29fd84db7aeeaf8db2c57ea853`, проверка CPIO 1108 записей, BLS default 10 с с сохранёнными тремя debug-профилями. После перезагрузки пользователь всё ещё видит стартовые строки; графическая заставка не подтверждена. Исходная статическая тема архивирована без приватной картинки.
- Дополнительный guarded DECON модуль/DTB/BLS физически staged, не выбран и не активирован; точный guard source сохранён. Нет нового режима/частоты/ускорения на аппаратном уровне. Не запускать спекулятивные изменения до измерений.

[Исходники v5, включая отчёты об unsuccessful candidates](https://github.com/pomsfgend/samsung-s10/tree/linux/native-kde-source/post-login-v5) — архив, не рекомендуемый универсальный установщик. Приватные отчёты, artwork, OEM и бинарники не публикуются.
