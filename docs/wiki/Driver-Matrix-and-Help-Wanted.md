# Драйверы и помощь разработчиков

[Canonical milestone ledger](../../PROJECT-PROGRESS.md)

| Area | Linux | Windows |
|---|---|---|
| CPU/boot | KDE v9 reached; CPU6/trip2 cooling binding confirmed; full stress pending | EFI preflight only; #121 failed in UfsDxe before menu; #122 review-only compile/contracts PASS; not deployed, kernel pending |
| Storage | Working Linux filesystem, equal layout verified | Windows ~50 GB image bytes verified; latest UFS 229/229 offline, 11 ARM64 COFF library objects; no new SYS or native owner confirmed |
| Display / GPU | Native DECON and Panfrost active; no ripple, faster UI and OLED brightness adjustment confirmed by user; mode switch, GPU maximum/overclock unverified | Native graphics pending |
| Touch & KDE | Basic touch and manual orientation work; UI defects at 225% scale; v9 global emulation failed, native scroll/Dolphin corrections prepared; KWin 3.2 retry #7 SUCCESS; exact physical install readback, runtime pending | Native touch pending |
| Wi-Fi/BT | BCM4375 Semco scans and connects on v9; Murata profile untested; BT discovery works, actual pairing unconfirmed | Network drivers not runtime verified |
| Sensors | SSP/DT built; accelerometer not registered, auto-rotate failed; new configuration prepared | Native sensor support pending |
| Audio | v9 quiet output persists; next audio profile prepared, hearing test pending | Native audio pending |
| USB and power | Ordinary charging observed; full Type-C/PD/host pending | Native USB/power pending |
| Cameras/flash | Future goal (rear); no completed test | Future goal |

## Help wanted
- Maintainers familiar with standard Exynos UFS ownership, ACPI resources and common boot route for exact SM-G973F.
- Linux developers for DECON/panel, KWin ARM64 gestures/keyboard/cutout, SSP/IIO rotation and ABOX audio.
- Hardware testers with exact SM-G973F, preferably EUR OPEN 26; clearly distinguish other revisions. Testers should provide exact version and sanitized observations, positive or negative.
- Documentation/reproducibility reviewers and fixes to licensed open source.

[Report an issue](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/issues/new/choose) · [Contributing guide](../../CONTRIBUTING.md) · [Logs guide](Logs-and-Reporting.md)


---

## Матрица драйверов — русский

| Область | Linux | Windows |
|---|---|---|
| CPU/загрузка | KDE v9 достигнут; подтверждена привязка охлаждения CPU6/trip2; полная нагрузочная проверка ожидается | Только EFI preflight; №121 остановился в UfsDxe до меню; офлайн-сборка и тесты контрактов №122 пройдены, не развёрнута, запуск ядра ожидается |
| Накопитель | Рабочая файловая система Linux, равная разметка проверена | Байты Windows ~50 ГБ проверены; последние UFS-тесты 229/229 офлайн, 11 ARM64 COFF библиотечных объектов; нового SYS и нативного владельца не подтверждено |
| Дисплей/GPU | Native DECON и Panfrost активны; пользователь подтвердил отсутствие ряби, ускорение и регулировку яркости OLED; переключение режима, максимум/разгон GPU не подтверждены | Нативная графика ожидается |
| Сенсорный ввод/KDE | Базовое касание и ручная ориентация работают; при масштабе 225% остаются ошибки интерфейса; глобальная эмуляция v9 не удалась, подготовлены исправления нативной прокрутки/Dolphin; повторный CI KWin 3.2 №7 успешен; точное считывание после установки, поведение ожидает проверки | Нативный тач ожидается |
| Wi-Fi/BT | BCM4375 Semco видит сети и подключается в v9; Murata ещё не испытана; обнаружение BT работает, фактическое сопряжение не подтверждено | Сетевые драйверы не подтверждены в работе |
| Датчики | SSP/DT собраны; акселерометр не зарегистрирован, автоповорот не прошёл; подготовлена новая конфигурация | Нативные датчики ожидаются |
| Звук | В v9 звук всё ещё тихий; подготовлен следующий профиль, прослушивание ожидается | Нативный звук ожидается |
| USB и питание | Обычная зарядка наблюдалась; полная поддержка Type-C/PD/host ожидается | Нативные USB и питание ожидаются |
| Камеры/вспышка | Будущая задача (задние камеры); завершённых тестов нет | Будущая задача |

### Какая помощь нужна

- Разработчики, знакомые со штатным владением Exynos UFS, ресурсами ACPI и общим маршрутом загрузки именно SM-G973F.
- Специалисты Linux по DECON/панели, жестам, клавиатуре и вырезу KWin ARM64, SSP/IIO-ориентации и звуку ABOX.
- Тестировщики на SM-G973F (желательно EUR OPEN 26), с указанием других ревизий отдельно. Нужны точные версии и обезличенные наблюдения, в том числе отрицательные.
- Рецензенты документации, воспроизводимости и исправлений лицензированного открытого ПО.

