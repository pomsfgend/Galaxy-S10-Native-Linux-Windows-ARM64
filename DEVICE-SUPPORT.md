# Поддержка линейки Galaxy S10 / Galaxy S10 family support

## Русский

**Основная ветка разработчика — Galaxy S10 SM-G973F, beyond1lte, Exynos 9820, 128/8 ГБ.** Именно на этой плате проверяется нативный Linux. Остальные модели планируются как отдельные экспериментальные порты сообщества. Это список целей портирования, не список готовых прошивок.

| Устройство | Модели из проверенного источника | Платформа / код | Статус POCKETNEX |
|---|---|---|---|
| S10 | SM-G973F 128/8, EUR OPEN 26 | Exynos 9820 / beyond1lte | Основная плата; Linux v9 загружается, новый INSTALL без физической проверки |
| S10, другие ревизии / объёмы | SM-G973F/DS, SM-G973N; объёмы сверять отдельно | Exynos 9820 / [beyond1lte](https://github.com/LineageOS/lineage_wiki/blob/main/_data/devices/beyond1lte.yml) | Экспериментальная поддержка сообщества, не переносить GPT автоматически |
| S10e | SM-G970F, SM-G970F/DS, SM-G970N | Exynos 9820 / [beyond0lte](https://github.com/LineageOS/lineage_wiki/blob/main/_data/devices/beyond0lte.yml) | План порта, не тестировалось |
| S10+ | SM-G975F, SM-G975F/DS, SM-G975N | Exynos 9820 / [beyond2lte](https://github.com/LineageOS/lineage_wiki/blob/main/_data/devices/beyond2lte.yml) | План порта, 128/512/1024 ГБ — отдельная геометрия |
| S10 5G | SM-G977B, SM-G977N | Exynos 9820 / [beyondx](https://github.com/LineageOS/lineage_wiki/blob/main/_data/devices/beyondx.yml) | План порта, отдельные 5G, дисплей и GPT |
| S10e Snapdragon | SM-G9700 | Snapdragon / [beyond0qlte](https://github.com/TeamWin/android_device_samsung_beyond0qlte) | Отдельный порт, не совместим с Exynos образом |
| S10 Snapdragon | SM-G9730 | Snapdragon / [beyond1qlte](https://github.com/TeamWin/android_device_samsung_beyond1qlte) | Отдельный порт, не совместим с Exynos образом |
| S10+ Snapdragon | SM-G9750 | Snapdragon / [beyond2qlte](https://github.com/TeamWin/android_device_samsung_beyond2qlte) | Отдельный порт, не совместим с Exynos образом |
| S10 5G Snapdragon, остальные региональные Snapdragon-варианты | Не включены в проверенный профиль | Требуется идентификация аппаратной ревизии и доступности разблокировки | Исследование, нет готового порта |
| S10 Lite | [SM-G770F/DS](https://www.samsung.com/ee/support/model/SM-G770FZWDSEB/) | Отдельная аппаратная платформа | Исследование, нет готового порта |

### Как подключать новый профиль

Участник сообщества предоставляет точную модель, код устройства, SoC, объём и размер логического сектора, безопасный обезличенный отчёт о геометрии, версию загрузчика и список аппаратных различий. Для каждой модели нужны свои проверенные BOOT/Recovery, DTB, ядро и модули, initramfs, ESP/UEFI, конфигурация rootfs и карта разделов, тесты записи/отката и аппаратный отчёт. Не переносить уникальные GPT/GUID и дампы другого телефона. Если профиль не готов или несовместим, установщик показывает понятный статус вместо запуска неподходящего образа.

После сборки помечаем **экспериментальная / не проверена на устройстве**; только фактический результат испытания конкретной модели позволяет уточнить статус. Основная ветка проверяется разработчиком, остальные порты проверяются владельцами соответствующих моделей и сопровождаются сообществом. Участие: [CONTRIBUTING.md](CONTRIBUTING.md).

## English

The developer-tested baseline is **SM-G973F (beyond1lte), Exynos 9820, 128/8 GB, EUR OPEN 26**. Other S10e/S10/S10+/S10 5G/S10 Lite and regional variants are independent community port targets, not working releases. The table above lists verified model identities and upstream references. Every port needs its own validated boot/recovery, kernel, DTB, modules, initramfs, UEFI/ESP, storage geometry and rootfs, with isolation of device identifiers, virtual write/readback/rollback and a model-specific hardware report. Exynos and Snapdragon bundles are not interchangeable. Community ports may be experimental or non-working; their status must reflect actual tests. The installer will only offer matching, adequately identified profiles, not silently apply the G973F images. [Contribute](CONTRIBUTING.en.md).
