# Начните с / Start with

> **Start here / Начать здесь:** [общая карта проекта](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/main/START-HERE.md) · [единый проверенный bootstrap и подготовка Ubuntu/WSL](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/main/build/README.md) · [Linux autobuilder](linux-autobuilder/README.md) · [проверенный аудит сборки](builder/reviews/clean-baseline-20261226).

## Current build evidence / Актуальные результаты сборки

27.12.2026: the [public bootstrap](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/main/build/README.md) was verified for both pinned branch checkouts and all five host test groups. It does not write to the phone. The clean historical kernel/U-Boot builds and previous signed package cache are independently verified; full isolated rootfs rebuild is still pending. Native Linux v9/KDE did subsequently boot on the device, but this is separate evidence, not proof of a universal installation path. Windows kernel/desktop remain unconfirmed.

27.12.2026: [публичный bootstrap](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/main/build/README.md) проверен для закреплённых checkout обеих веток и всех пяти групп хостовых тестов. Телефон не записывается. Историческая чистая сборка ядра/U-Boot и прежний подписанный кэш пакетов проверены отдельно; полный изолированный пересбор rootfs остаётся впереди. Позднее Linux v9/KDE нативно загрузились на устройстве, но это отдельное подтверждение, не доказательство универсальной установки. Ядро/рабочий стол Windows не подтверждены.

The `tools/check_status.py` test intentionally validates the original six-of-ten historical offline snapshot in `status-data.json`. These counters are preserved for reproducibility, not current live progress; see [STATUS.md](STATUS.md). / Тест намеренно проверяет исходный исторический офлайн-снимок в шесть из десяти вех в `status-data.json`. Счётчики сохранены для воспроизводимости, это не текущий прогресс; см. [STATUS.md](STATUS.md).

# Воспроизведение опубликованного теста

Из корня ветки Linux:

```sh
python3 tools/check_status.py
```

Тест проверяет только внутреннюю согласованность опубликованных счётчиков, не подпись архива и не устройство. Источник kernel и rootfs должен получаться легально из указанных upstream проектов с их проверками подписи/лицензий; бинарные файлы здесь отсутствуют.

Полноценная сборка нативного BOOT ещё не готова. Для rootfs используется отдельный обычный файл ext4, метаданные и xattr/ACL проверяются до возможного переноса; на этапе публикации никакой инструкции прошивки/разметки нет.

---

## English — Reproducing the published test

Run the shared command above from the Linux branch root. The test only checks the internal consistency of published counters, not archive signatures or the device. Kernel and rootfs should be obtained legitimately from the listed upstream projects, subject to their license and signature verification requirements. Binary files are absent here.

A complete native BOOT build was not ready at this historical publication stage. The rootfs used a separate ordinary ext4 file; metadata and xattr/ACL were checked before possible transfer. No flashing or partitioning instructions were published at that stage.
