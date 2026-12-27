# Начните здесь / Start here

> **Текущий результат нашей сборки / Our current build:** Linux v9/KDE, OLED brightness adjustment, Semco scan/connect and native DECON/Panfrost confirmed; no Windows desktop or combined boot. / Linux v9/KDE, регулировка яркости, поиск и подключение Wi-Fi Semco и DECON/Panfrost подтверждены; рабочего стола Windows и общего загрузочного меню пока нет. [Матрица / Ledger](PROJECT-PROGRESS.md).

**SM-G973F (beyond1lte), Exynos 9820, only.** Linux v9 boots to KDE on the test handset; Windows desktop and the combined boot menu are not confirmed.

## Быстрый старт / Quick start

1. [Подготовить ПК и запустить один файл / Set up the PC and run one file](build/README.md).
2. [Тесты и проверенные результаты / Tests and evidence](tests/README.md).
3. [Подготовка телефона и установка / Device preparation and installation](docs/installation/README.md).
4. [Ошибки и предложения / Report a bug](REPORTING.md) · [4PDA](https://4pda.to/forum/index.php?showtopic=1132543) · [Issues](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/issues).
5. [Как внести изменения / Contribute](CONTRIBUTING.md).

## Карта проекта / Project map

| Каталог / Directory | Назначение / Purpose |
| --- | --- |
| [build/](build/) | Единственная точка запуска проверок / one entry point for checks |
| [bootloader/](bootloader/) | U-Boot, EDK2, UEFI, ACPI, GIC, timer; direct source links |
| [linux/](linux/) | Ссылки на реальные исходники ветки linux / source navigation |
| [windows/](windows/) | ARM64 Windows driver development and setup |
| [drivers/](drivers/) | Карта источников по устройствам / per-driver source map |
| [tests/](tests/) | Hosts, mocks, build and hardware acceptance |
| [docs/installation/](docs/installation/) | Stock → recovery → release-specific install → test |
| [components/](components/) | Small independently testable source modules |
| [experiments/](experiments/) | Isolated development checkpoints |
| [versions/](versions/) | Historical version-specific source/proof; preserved |
| [docs/wiki/](docs/wiki/) | Bilingual technical documentation |

История и рабочие пути сохранены: каталоги-навигация ведут в настоящие исходники, а не дублируют их. / Historical and working paths are preserved; navigation directories point at real sources instead of duplicating them.
