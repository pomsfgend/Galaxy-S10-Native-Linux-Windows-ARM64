# R3: проверка штатного поставщика MCLK2

[English](README.en.md)

**Только исходники и отдельная компиляция вне телефона.** Проверен обычный путь SEC MFD / Common Clock Framework для S2MPS19, из которого кодек CS47L93 может получать MCLK2 32 768 Гц. Наблюдение внешних авторов не подтверждает работу нашей платы и не означает увеличение громкости.

## Точные источники

- [Коммит поставщика 91e86ff7](https://github.com/omnipha/linux-samsung-s10-exynos9820/commit/91e86ff7af465b62d91ed2b19289fc0c3ac5e2e6) для beyond2lte; выделены только изменения в clk-s2mps11.c и sec-common.c, без остальной части смешанного патча.
- [Коммит потребителя 096d34b2](https://github.com/omnipha/linux-samsung-s10-exynos9820/commit/096d34b20b7ba42922244c58a655876eeb0e18c8) для beyond1lte, точная модель SM-G973F; ссылка на штатный MCLK2.
- [Коммит системного сна Madera 0860dabd](https://github.com/omnipha/linux-samsung-s10-exynos9820/commit/0860dabd419c9e1bf5b5606ee6750e9ce1478ec5) — отдельная справка, не включён в сборку.

[Патч поставщика для контекста R3](mclk2-provider-r3-context-only.patch) сохраняет позиционную форму записи platform_device_id и прежнюю таблицу S2MPS19 MFD без более позднего элемента RTC. Изменений FSYS0A, DT, привязок или конфигурации в патче нет.

## Результат

| Объект | Проверка |
|---|---|
| clk-s2mps11.o | ARM64, RC0, 221 968 Б |
| sec-common.o | ARM64, RC0, 203 864 Б |
| Базовые файлы R3 | Контрольные суммы до и после совпали |
| CONFIG_COMMON_CLK_S2MPS11 / DT | Не изменены, поставщик не активирован |

Объекты собраны отдельно с заголовками замороженного R3, не слинкованы в новое ядро и не установлены. [Точная сводка проверки](compile-receipt.json) содержит хеши исходников и объектов, а не сами бинарники.

[Патч Madera для справки](madera-sleep-reference-only.patch) прошёл только проверку применимости; не применялся и не компилировался. В старом cf43 путь runtime resume с reset отличается от поздней последовательности AoD/restore/notifier. Текущий рабочий Madera не изменён. До следующего испытания требуется согласованная проверка штатного поставщика и потребителя, обычного жизненного цикла питания, сна/возобновления и маршрута кодека. Громкость, поток и работу оборудования эта проверка не доказывает.

## Лицензия

Исходники [clk-s2mps11.c](https://github.com/omnipha/linux-samsung-s10-exynos9820/blob/cf43bd497a4775d2adc996d1a97f0af552e5874c/drivers/clk/clk-s2mps11.c) и [sec-common.c](https://github.com/omnipha/linux-samsung-s10-exynos9820/blob/cf43bd497a4775d2adc996d1a97f0af552e5874c/drivers/mfd/sec-common.c) — GPL-2.0-or-later; исходные уведомления Samsung Electronics (2013/2014; 2012) и Linaro (2025) сохранены в базовых файлах. [madera-core.c](https://github.com/omnipha/linux-samsung-s10-exynos9820/blob/cf43bd497a4775d2adc996d1a97f0af552e5874c/drivers/mfd/madera-core.c) — GPL-2.0-only, Cirrus Logic (2015–2018). Участники изменений указаны в закреплённых коммитах; [точный текст GPL-2.0 из дерева ядра](LICENSE-GPL-2.0.txt). Здесь только два изолированных патча и результаты проверки, без прошивок, бинарников и приватных журналов.
