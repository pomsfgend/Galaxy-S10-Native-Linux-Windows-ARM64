# Все каталоги проекта

[English](../en/README.md)

**Впервые здесь?** [Запустить проверку на ПК](../../build/README.md), [проверить подготовленный телефон](../installation/README.md) или [отправить отчёт](../../REPORTING.md). Публичного полного установщика для стокового телефона пока нет.

## Основная ветка

| Каталог | Для чего открывать |
|---|---|
| [`build/`](../../build/README.md) | Проверяемая сборка на компьютере |
| [`bootloader/`](../../bootloader/README.md) | Меню, UEFI, ACPI, прерывания и таймер |
| [`drivers/`](../../drivers/README.md) | Поиск реального исходника по узлу |
| [`linux/`](../../linux/README.md) | Рабочая ветка Arch/KDE |
| [`windows/`](../../windows/README.md) | Сборка компонентов Windows ARM64 |
| [`tests/`](../../tests/README.md) | Разница между проверкой на ПК и телефоне |
| [`components/`](../../components/) | Изолированные модули UFS, ACPI, батареи, тача, заставки |
| [`experiments/`](../../experiments/) | Поэтапные исследовательские изменения и отчёты |
| [`versions/`](../../versions/) | Исторические исходники по номерам сборок |
| [`ci/`](../../ci/) | Поддержка автоматических сборок |
| [`reports/`](../../reports/) | Опубликованные отчёты исследований |
| [`.github/`](../../.github/) | Формы сообщений и конфигурация GitHub |
| [`docs/wiki/`](../../docs/wiki/README.md) | Справочник проекта |
| [`docs/installation/`](../../docs/installation/README.md) | Порядок тестирования и восстановления |
| [`docs/assets/`](../../docs/assets/) | Иллюстрации и логотип проекта |

## Ветка Linux

| Каталог | Для чего открывать |
|---|---|
| [`builder/`](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/linux/builder) | Аудиты воспроизводимости |
| [`linux-autobuilder/`](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/linux/linux-autobuilder) | Сборщик с закреплёнными входами и адаптерами |
| [`native-kde-source/`](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/linux/native-kde-source) | Исходники и изменения по версиям Linux/KDE |
| [`graphics/`](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/linux/graphics) | Драйвер экрана и режимы вывода |
| [`media/`](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/linux/media) | Декодирование видео |
| [`usb/`](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/linux/usb) | Детектирование дока и роль USB |
| [`userspace/`](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/linux/userspace) | Пакеты, ввод и приложения |
| [`tools/`](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/linux/tools) | Проверки опубликованных данных |
| [`uboot-real-gpt-diagnostic/`](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/linux/uboot-real-gpt-diagnostic) | Диагностика разметки |
| [`uboot-visual-diagnostic/`](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/linux/uboot-visual-diagnostic) | Диагностика изображения загрузчика |
| [`.github/`](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/linux/.github) | Проверки и сборки ветки Linux |

## Сохранённые результаты исследований

[История сборок](../../HISTORY.md), [опись исходников](../../SOURCE-INDEX.md), [таблица восстановления](../../source-recovery-manifest.csv) и [машиночитаемая история](../../history.json) сохраняются на исходном языке и в исходном формате. Не меняйте контрольные суммы, команды или записи о неудачах задним числом. Сопоставляйте старые утверждения с [текущей матрицей](../../PROJECT-PROGRESS.md). При выпуске новой версии обновляйте обе языковые страницы вместе, отдельно указывая результаты на компьютере и на телефоне.
