# Драйверы и необходимая помощь

[English](DRIVERS.en.md)

**Актуальная полная матрица из 110 пунктов с Linux/Windows, исходниками, версиями, тестами и критериями помощи находится в [едином руководстве разработчика](DEVELOPER-GUIDE.md).** Ниже архивная короткая сводка.

| Где искать исходники | Проверенный результат и следующая задача |
|---|---|
| [Linux DECON/Panfrost](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/linux/native-kde-source/post-login-v9/kernel) | Вывод и OpenGL ES 3.1 работают; PanVK установлен, Vulkan и смена режима не проверены. |
| [BCM4375](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/linux/native-kde-source/post-login-v9/wifi) | Wi-Fi Semco подключается; в R3 −65 дБм, скорости соединения 650/130 Мбит/с (не интернет). Murata не сравнивали. Bluetooth: проверен поиск, не сопряжение. |
| [Linux/KDE](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/linux/native-kde-source/post-login-v7/kwin) | Прокрутка System Settings работает с небольшой задержкой; Dolphin выбирает одним касанием, открытие иногда требует тройного. Исправление двойного касания и фона SDDM/экрана блокировки ещё не подтверждено. |
| [IIO](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/linux/native-kde-source/post-login-v9/sensor) | Автоповорот KDE подтверждён и в R3. |
| [ALSA/PipeWire](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/linux/native-kde-source/post-login-v9/audio) | Звук слышен; EasyEffects и эквалайзер установлены в R3, эффект не подтверждён. Нужна проверка профиля, громкости и искажений. |
| [Windows UFS](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/main/experiments/20261227-native-ufs-r8) | Тесты с имитацией не подтверждают передачу памяти и очередей настоящему драйверу Windows. |
| [UEFI/ACPI](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/main/bootloader) | Сверять GIC, таймер, таблицы и передачу управления до запуска ядра. |
| [Windows SPB/HID](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/main/components) | Для тача и батареи есть отдельные тестовые модули, не полноценные аппаратные драйверы. |

[Подробные исторические сведения по периферии и драйверам](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/3150d491c53babf2c3541372d21eadb278015f91/DRIVERS.md) · [задачи разработчикам](START-HERE.md) · [прислать тест](REPORTING.md).
