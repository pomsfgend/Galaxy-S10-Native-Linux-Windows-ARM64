# Arch Linux ARM / KDE

[Home](Home.md) · [Current Linux source and status](https://github.com/pomsfgend/samsung-s10/tree/linux)

## Подтверждённая конфигурация

Arch Linux ARM rootfs проверен официальными подписями, KDE Plasma 6.8.4 и KWin 6.8.4 установлены. Исходная связка ядра omnipha, DTB для beyond1lte, initramfs и ext4 достигла рабочего стола на SM-G973F. Это исторический эксперимент, не универсальный установщик. v9: Image, 24/24 ELF modules, 1400/1400 CRC и initramfs проверены, файлы и отдельные Wi-Fi A/B профили физически размещены, но не активированы. Linux ext4 находится на проверенном разделе около 50 GB. KWin ARM64 собран и установлен с проверкой пакета, launcher (3 файла) и merged sensor audit (7/7) размещены; opt-in выключены. BOOT №120 записан и проверен; телефон в TWRP, перезагрузки не было. Обычная EFI admission Linux и новый загрузочный профиль ещё не подтверждены на телефоне.

## Preparation / воспроизводимость

- Use only the source version and signed package provenance recorded in the Linux branch. Verify the model, architecture, expected DTB and exact kernel/module compatibility.
- Review the published manifests, source hashes and build receipts. Do not copy boot or partition layouts from another Galaxy model.
- Preserve a known working profile and recoverable backups before any deployment. No public experimental partition/bootloader write recipe is published. Wait for a version-specific tested installation guide.

## Следующий комплексный тест на уже подготовленной системе

1. Войти в KDE; проверить, что загрузка, выключение и перезагрузка показывают графический интерфейс без лишних строк. Сохранить результат.
2. Сравнить обычный профиль вывода и отдельный экспериментальный DECON; наблюдать артефакты, скорость прокрутки, задержку запуска, режимы, FPS только если измерены.
3. Проверить четыре положения устройства, безопасную область камеры и клавиатуру. Одиночный тап выбирает, двойной открывает, свайп прокручивает; двойной тап с удержанием — выделение/перетаскивание. Результат по каждому приложению записать.
4. Проверить доступные сети Wi-Fi, подключение и передачу данных; Bluetooth discovery/pairing отдельно. Не применять неизвестные калибровки или прошивки других вариантов.
5. Проверить разговорный/нижний динамики, моно/стерео и речь через системный воспроизводитель. Не считать увеличение процента программного сигнала повышением аппаратной мощности.
6. Сохранить диагностику частот, температуры и cooling bindings; до корректных датчиков не делать выводы об устойчивости нагрузочных режимов.
7. Отдельно записать пассивные температуры, обычную зарядку, сенсор, пробуждение и блокировку. Публиковать только обезличенный отчёт.

[Linux v9 source and receipts](https://github.com/pomsfgend/samsung-s10/tree/linux/native-kde-source/post-login-v9) · [Linux STATUS](https://github.com/pomsfgend/samsung-s10/blob/linux/STATUS.md) · [Reporting](Logs-and-Reporting.md)
