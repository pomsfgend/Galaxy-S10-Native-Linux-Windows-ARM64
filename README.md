# Samsung-S10 — Arch Linux ARM / KDE Plasma на Samsung Galaxy S10 SM-G973F

> **ВАЖНО: особенности тестового телефона.** Проект Samsung-S10 разрабатывается на личной экспериментальной плате SM-G973F (beyond1lte), у которой повреждены линии USB-C CC1/CC2, а модем неисправен и намеренно исключён из реализации. Ограничения USB-C/OTG/зарядки/модема и другие неподтверждённые функции этой платы не следует переносить на исправные Galaxy S10: это не доказательство аппаратных ограничений всей модели.

Ветка `linux`: отдельное направление проекта beyond1lte / Exynos 9820. Цель — нативный Arch Linux ARM с KDE Plasma, доступ к UFS, экрану и периферии. Это не контейнер внутри Android.

## Результаты 25.12.2026

- Официальный Arch ARM rootfs получен и проверен GPG; распаковка 35 290 файлов с сохранением метаданных прошла.
- Базовый обычный файл ext4 8,59 ГБ создан; e2fsck read-only, xattr/ACL и SHA256 подтверждены.
- 594/594 пакета KDE: GPG/SHA256 PASS, кэш подготовлен.
- Изолированная ARM64 QEMU среда работает, keyring подтверждён. Конфликт зависимостей systemd устранён штатным удалением двух устаревших пакетов в изолированной копии. Обычная подписанная транзакция pacman завершила установку: 594/594 точных версий (455 новых, 75 обновлённых, 64 уже актуальных); Plasma 6.8.4. NetworkManager, systemd-resolved и SDDM включены, ModemManager отключён. Завершается подготовка отдельного образа; запуск на телефоне не проверен.
- Архив ядра для beyond1lte и DTB проверены; нативная загрузочная цепочка и аппаратный запуск не подтверждены.

[STATUS](STATUS.md) · [ROADMAP](ROADMAP.md) · [BUILD](BUILD.md) · [Авторы/источники](UPSTREAM.md) · [Лицензии](LICENSES.md).

Ветка содержит документы, только собственные небольшие тесты метаданных и ссылки. Не содержит rootfs, пакетов, ядра, BOOT или образа раздела.




## История и ветки

- [История Linux](HISTORY.md) — независимые этапы Linux.
- [111 сборок UEFI / Windows](https://github.com/pomsfgend/samsung-s10/blob/main/HISTORY.md) и [индекс исходников](https://github.com/pomsfgend/samsung-s10/blob/main/SOURCE-INDEX.md).
- [Windows branch](https://github.com/pomsfgend/samsung-s10/tree/main) · [Linux branch](https://github.com/pomsfgend/samsung-s10/tree/linux).
- [Авторы и upstream](UPSTREAM.md) · [лицензии](LICENSES.md) · [темы репозитория](REPOSITORY-TOPICS.md).

**English:** Native Arch Linux ARM and KDE Plasma development for the Samsung Galaxy S10 SM-G973F (beyond1lte, Exynos 9820). The separate Windows on ARM64 / UEFI branch preserves its own build history. Verified rootfs preparation is not proof of native boot.

[Загрузочная цепочка и источники для точной модели](BOOT-ROUTE.md).
