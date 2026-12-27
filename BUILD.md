# Начните с / Start with

> **Start here / Начать здесь:** [общая карта проекта](https://github.com/pomsfgend/samsung-s10/blob/main/START-HERE.md) · [единый проверенный bootstrap и подготовка Ubuntu/WSL](https://github.com/pomsfgend/samsung-s10/blob/main/build/README.md) · [Linux autobuilder](linux-autobuilder/README.md) · [проверенный аудит сборки](builder/reviews/clean-baseline-20261226).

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
