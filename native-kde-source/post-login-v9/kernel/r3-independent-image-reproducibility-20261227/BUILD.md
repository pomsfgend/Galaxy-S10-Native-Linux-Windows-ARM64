# R3: воспроизводимая сборка исходников

[English](BUILD.en.md) · [Независимое сравнение ядра](README.md)

Независимый публичный кандидат Linux R3 для Samsung Galaxy S10 SM-G973F (beyond1lte), только сборка на компьютере. Сборка GitHub Actions действительно завершилась, все 24 модуля и DTB проверены; это не доказательство запуска на телефоне. Кандидат не содержит приватного initramfs, заводской прошивки, ключей подписи или пользовательских данных. Локальный R3 остаётся основным комплектом: полный побайтовый аудит всех деревьев исходников не выполнен.

## Точные исходники

- Успешная сборка: [b6c02373873b77c5603f7e93030c09bd004d7fcf](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/b6c02373873b77c5603f7e93030c09bd004d7fcf/ci/r3-linux-candidate).
- Восстановленный запуск только вручную: [7f8e28376237102bbe6f3d9335412b6a33f096e7](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/7f8e28376237102bbe6f3d9335412b6a33f096e7). Не нужно включать повторяющуюся или автоматическую сборку при push.
- Исходное ядро: [omnipha cf43bd497a4775d2adc996d1a97f0af552e5874c](https://github.com/omnipha/linux-samsung-s10-exynos9820/tree/cf43bd497a4775d2adc996d1a97f0af552e5874c), точный публичный архив SHA-256 `1e7b86d82acce16358a605fdc26e11c7cc158dcf1dda1206491247697be608f0`. Шесть проверенных изменений, итоговая конфигурация, отдельные исходники датчиков и DECON, объединённый DT и уведомления о лицензиях сохранены в каталоге кандидата.
- Полное дерево содержимого исходников кандидата (94 945 записей) SHA-256 `cf2e1b8a61fde172cf3581c28ca1c8e958a56189353a039695aa8f5e3e4c8252`.

## Проверенный рецепт CI

Среда GitHub Ubuntu 24.04 x86_64; [успешный запуск 52122651426](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/actions/runs/52122651426), задание 161170877629. [Точный файл сборки](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/7f8e28376237102bbe6f3d9335412b6a33f096e7/.github/workflows/r3-linux-candidate.yml) в отдельной ветке запускается только вручную. GitHub может требовать, чтобы workflow для ручного запуска находился в ветке по умолчанию. Не меняйте ветку по умолчанию и не включайте автоматическую сборку только ради этого руководства.

Проверялись исходники по `SOURCE-SHA256SUMS`, 17 точных пакетов инструментов из подписанных метаданных LLVM/Debian/Ubuntu, ключи публичной проверки и SHA256; установка обычного целевого компоновщика GNU из подписанного Ubuntu APT. Clang/LLD 21.1.8, pahole 1.32, binutils-aarch64-linux-gnu 2.42-4ubuntu2.12. Изолированный PATH соответствует реальному окружению без Rust, проверка линковки ARM64 в пользовательском пространстве проходит. `olddefconfig` обязан сохранить исходный SHA256, иначе сборка прекращается. Ничего не подменять и не отключать проверки.

## Аналогичный запуск на компьютере

Следующая последовательность соответствует проверенному рецепту CI, адаптированному для чистой Ubuntu 24.04 x86_64. Самостоятельный запуск этой последовательности на отдельном ПК ещё не проверялся. Нужен интернет для получения точных закреплённых публичных материалов; это не полностью автономный установщик. Используйте отдельный каталог сборки, свободное место не менее 7 ГиБ (условие проверки CI), достаточно памяти для четырёх параллельных задач ядра и обычные подписанные репозитории APT. Если точные подписанные метаданные или пакеты изменились либо недоступны, остановитесь и проверьте происхождение; не ослабляйте проверку.

```bash
set -euo pipefail
# Обычные зависимости компьютера, как в проверенном CI.
sudo apt-get update
sudo apt-get install -y --no-install-recommends build-essential bc bison flex libssl-dev libelf-dev libdw-dev libstdc++-13-dev libgcc-13-dev rsync cpio kmod zstd python3 gnupg curl xz-utils git
apt-cache show binutils-aarch64-linux-gnu=2.42-4ubuntu2.12 | grep -Fx 'SHA256: 422e040beeb38c2f1dd6beaa0b22eed85e16aa7b2fe85d81961a04f1c3f0451c'
sudo apt-get install -y --no-install-recommends binutils-aarch64-linux-gnu=2.42-4ubuntu2.12
test "$(dpkg-query -W -f='${Version}' binutils-aarch64-linux-gnu)" = 2.42-4ubuntu2.12
# Только получение исходников; push не требуется.
git clone --single-branch -b ci/r3-linux-candidate-20261227 https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64.git r3-source
cd r3-source
git checkout --detach b6c02373873b77c5603f7e93030c09bd004d7fcf
(cd ci/r3-linux-candidate && sha256sum -c SOURCE-SHA256SUMS)
export GITHUB_WORKSPACE="$PWD"
export RUNNER_TEMP="$(mktemp -d)"
test "$(uname -m)" = x86_64
test "$(df --output=avail -B1 "$RUNNER_TEMP" | tail -1)" -ge 7516192768
python3 -u ci/r3-linux-candidate/build-r3-ci.py
(cd r3-ci-artifact && sha256sum -c SHA256SUMS)
```

Сценарий загружает закреплённые версии исходников и инструментов, проверяет точные SHA-256 файлов до и после применения патча, проверяет 24 ARM64 ELF/BTF/CRC/vermagic и содержимое сжатых модулей, собирает точный DTB и создаёт каталог `r3-ci-artifact/`. Установка на телефон, изменение правил подписи, прошивка и переразметка не входят в этот порядок сборки исходников.

## Проверенный результат

| Файл / результат | Проверенное значение CI |
|---|---|
| Выпуск ядра | `7.2.0-rc2-gcf43bd497a47-fhandle-s10v9-r3` |
| Конфигурация | `0a60e6a5c3510f9003a764d84be61f353bcb4f16aa981676f35f6b8e61a67e63` |
| Image | 39 430 656 Б; `fbd20bbb2cc494962f4917766a9f8acdb61eaf2f3fb681daa67350b194a03c45` |
| DTB | 49 842 Б; `8bc093da4b3cc85420205954e7abd832ddaa69648f5b15023f85e746c0469b79` |
| Module.symvers | `c0ec474a3b5a498884baf20304ecabe48c53910275dc1027c1503718d80d8a56` |
| Модули | 24/24 ELF64 AArch64, BTF, точный vermagic; 1400/1400 импортируемых CRC, 13 292 экспортируемые сигнатуры |
| Официальный артефакт | 48 243 478 Б; ZIP SHA-256 `ad9b78f58f417f9b35442407e77a6812d3e2e332c13580ef20058ad978045814` |

Независимо проверены 6/6 хешей содержимого ZIP, все 24 модуля, CRC и DTB. Сравнение CI Image с отдельно собранным локальным Image показало 88 отличающихся байтов: 60 GNU build-ID, 16 байтов строк времени сборки, 12 ASCII байтов mtime встроенного CPIO; исполняемые секции не отличаются. Это не означает полную идентичность деревьев исходников, модулей или всего архива. Время/ID сборки могут отличаться при повторе.

## Следующий этап

Отдельно воспользуйтесь [руководством по отчётам](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/main/REPORTING.md) и порядком аппаратных испытаний. Проверка на телефоне, объединённый приватный initramfs и прошивка не входят в это руководство по сборке исходников.
