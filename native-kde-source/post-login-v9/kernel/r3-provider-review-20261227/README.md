# R3: поставщик тактирования FSYS0A и autofs

[English](README.en.md)

**Это проверка исходников, а не готовая прошивка.** В точном v9 имя clock-names для уже существующего CLK_DOUT_CMU_FSYS0A_BUS не совпадало с именем bus в драйвере. Патч меняет исключительно строку usb31drd на bus; значения, частоты и phandle сохранены. Фрагмент конфигурации включает CONFIG_AUTOFS_FS=y вместо отсутствующего autofs; нового задания регистрам нет. В изолированной копии olddefconfig и компиляция базового/комбинированного DTB завершились RC0, с одним изменением свойства и точным воспроизведением старого комбинированного DTB. Данные в [source-proof.json](source-proof.json). Полная интегрированная сборка и результат на устройстве этим отчётом не доказаны.

Применять только к сверенной копии точной v9, сохранять прежние рабочие Image, DTB и initramfs. Сверить итоговую конфигурацию, ABI всех модулей, новый initramfs и полный состав перед тестом. Опциональный clkout, USB, MFC, GPU/MIF и неподтверждённая привязка MCLK2 не включены.

Источники: [Exynos9820 dtsi](https://github.com/omnipha/linux-samsung-s10-exynos9820/blob/cf43bd497a4775d2adc996d1a97f0af552e5874c/arch/arm64/boot/dts/exynos/exynos9820.dtsi), [драйвер CMU](https://github.com/omnipha/linux-samsung-s10-exynos9820/blob/cf43bd497a4775d2adc996d1a97f0af552e5874c/drivers/clk/samsung/clk-exynos9820.c), [autofs](https://github.com/omnipha/linux-samsung-s10-exynos9820/tree/cf43bd497a4775d2adc996d1a97f0af552e5874c/fs/autofs). Файл DTS: Copyright © 2025 chiffathefox, SPDX GPL-2.0 OR BSD-3-Clause; исходное уведомление сохраняется в базовом файле. Тексты лицензий в LICENSES. Остальная собственная документация — согласно правилам проекта.
