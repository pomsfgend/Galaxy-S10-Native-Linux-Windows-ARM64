# Arch Linux ARM — Galaxy S10

[English](README.en.md)

**SM-G973F · beyond1lte · Exynos 9820**. Обновлено 27.12.2026 14:26 МСК.

| Компонент | На телефоне сейчас | Следующая проверка |
|---|---|---|
| Arch Linux ARM / KDE v9 | 🟢 Рабочий стол загружается через L. | Повтор общего теста после объединения исправлений. |
| OLED | 🟢 DECON, яркость, исправленный автоповорот; рябь не наблюдалась. | Выбор физического разрешения, заставка без строк. |
| GPU | 🟢 Panfrost, OpenGL ES 3.1. | Vulkan, частота и измерение производительности. |
| Wi-Fi Semco / Bluetooth | 🟢 5 ГГц: 240,8 Мбит/с приём, 169,61 отдача в одном тесте. Bluetooth обнаруживает устройства. | Сравнить модуль Murata; подтвердить сопряжение Bluetooth. |
| Видео | 🟢 2K; 🟡 4K с небольшими задержками, по наблюдению владельца. | Подтвердить аппаратное декодирование и HDR. |
| Касания / клавиатура | 🟡 Базовые касания работают; прокрутка и лишнее появление клавиатуры не исправлены полностью. | Жесты в Dolphin, браузере и редакторе; вызов клавиатуры только при вводе. |
| Звук | 🟡 Стал громче; уровень и тембр ещё не устраивают владельца. | Проверить микшер, эквалайзер и динамики. |
| USB / HDMI | ⚪ На Linux основной платы не доказаны; отдельная исправная плата Android показала док и HDMI 1080p60. | Штатное распознавание дока на целевой плате. |

## Собрано, но ещё не подтверждено на телефоне

- [Mu №123](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/main/build/mu123-reproducibility-review-20261227/README.md): полная сборка RC0, 63 ARM64 PE; полный образ не подтверждён запуском. Следующий согласованный кандидат таймера сейчас собирается.
- UFS R9: 49 офлайн-проверок по отчёту разработки; полноценного драйвера с реальным владельцем UFS под Windows не подтверждено. Публичный [предшествующий исходник R8](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/main/experiments/20261227-native-ufs-r8) не выдаётся за R9.
- [Linux MFCv13](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/linux/media/mfc-v9-closure-review-20261227): модуль слинкован, 122/122 CRC ABI и отдельная проверка замыкания 5 модулей; реальное аппаратное декодирование ещё не проверено.

[Код ядра и v9](native-kde-source/post-login-v9/) · [Графика](graphics/) · [Видео](media/) · [USB](usb/) · [Приложения](userspace/) · [Сборщик](linux-autobuilder/)

[Проверить на ПК](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/main/build/README.md) · [Инструкция для уже установленного v9](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/main/docs/installation/README.md) · [Сообщить результат](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/main/REPORTING.md) · [Windows и весь проект](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/main/README.md)

Автор проекта: [pomsfgend / g2gb2b](https://github.com/pomsfgend). [Авторы и источники](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/main/AUTHORS.md).
