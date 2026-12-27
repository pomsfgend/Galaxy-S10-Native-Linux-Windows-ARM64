# Драйверы и необходимая помощь

[English](DRIVERS.en.md)

| Где искать исходники | Проверенный результат и следующая задача |
|---|---|
| [Linux DECON/Panfrost](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/linux/native-kde-source/post-login-v9/kernel) | Вывод и OpenGL ES 3.1 работают; смена режима не проверена. |
| [BCM4375](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/linux/native-kde-source/post-login-v9/wifi) | Wi-Fi Semco подключается; Murata не сравнивали. Bluetooth: проверен поиск, не сопряжение. |
| [Linux/KDE](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/linux/native-kde-source/post-login-v7/kwin) | Нужно проверить прокрутку и выбор файлов, не потеряв штатные жесты. |
| [IIO](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/linux/native-kde-source/post-login-v9/sensor) | Исправленный автоповорот подтверждён во втором прогоне. |
| [ALSA/PipeWire](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/linux/native-kde-source/post-login-v9/audio) | Звук слышен; нужна проверка профиля, громкости и искажений. |
| [Windows UFS](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/main/experiments/20261227-native-ufs-r8) | Тесты с имитацией не подтверждают передачу памяти и очередей настоящему драйверу Windows. |
| [UEFI/ACPI](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/main/bootloader) | Сверять GIC, таймер, таблицы и передачу управления до запуска ядра. |
| [Windows SPB/HID](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/main/components) | Для тача и батареи есть отдельные тестовые модули, не полноценные аппаратные драйверы. |

[Подробные исторические сведения по периферии и драйверам](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/3150d491c53babf2c3541372d21eadb278015f91/DRIVERS.md) · [задачи разработчикам](START-HERE.md) · [прислать тест](REPORTING.md).
