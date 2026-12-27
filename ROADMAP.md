# План

> **Актуальная сборка / Current build:** [Матрица / Milestone ledger](PROJECT-PROGRESS.md) · [Проверенный вход / Verified bootstrap](START-HERE.md) · [4PDA](https://4pda.to/forum/index.php?showtopic=1132543). Linux v9/KDE, OLED brightness and Semco Wi-Fi work; Windows kernel/desktop not confirmed. / Linux v9/KDE, регулировка яркости и Wi-Fi Semco подтверждены; ядро и рабочий стол Windows не запущены. Исторические результаты ниже сохранены с исходными датами. / Historical records below retain their original dates.

1. **UEFI / накопитель** — пройдено в объёме чтения UFS, ESP, проверок образа BootMgr; не означает завершения драйверов ОС.
2. **Загрузка Windows** — зафиксировать полную точную ревизию исходников, сопоставить ACPI, проверить стандартный переход к ядру и реальные журналы.
3. **Сравнение версий** — отдельно проверить подлинный Windows ARM64 23H2, сохранить исходный образ 26300 и точные границы наблюдений.
4. **Нативный storage** — стандартный работающий StorPort/драйвер хранения с подтверждённым владением ресурсами, реальная PnP привязка, официальный подписанный пакет, тесты чтения и записи.
5. **Базовые Windows драйверы** — ACPI, CPU, питание, GPIO, USB, дисплей и ввод; подтверждение на точном SM-G973F.
6. **Дополнительные драйверы** — Wi-Fi, Bluetooth, звук, камеры/вспышка, датчики и GPS; каждый проверяется отдельно.
7. **Режим док-станции** — внешнее видео, USB, питание и штатное переключение ролей. В итоге — проверка реального рабочего стола и длительной стабильности.

Порядок не является процентом готовности Windows. Реальные тесты и офлайн сборки учитываются отдельно.

---

## English — Roadmap

1. **UEFI / storage** — completed to the extent of UFS reads, ESP and BootMgr image checks; this does not mean OS drivers are complete.
2. **Windows boot** — establish the precise complete source revision, reconcile ACPI, verify the standard transition to the kernel and obtain real logs.
3. **Version comparison** — test genuine Windows ARM64 23H2 separately, retain the original 26300 image and exact limits of observations.
4. **Native storage** — working standard StorPort/storage driver with verified resource ownership, real PnP binding, officially signed package and read/write tests.
5. **Core Windows drivers** — ACPI, CPU, power, GPIO, USB, display and input; confirm on the exact SM-G973F.
6. **Additional drivers** — Wi-Fi, Bluetooth, audio, cameras/flash, sensors and GPS; each tested separately.
7. **Dock mode** — external video, USB, power and standard role switching; ultimately verify a real desktop and long-term stability.

The order does not represent a percentage of Windows readiness. Hardware testing and offline builds are counted separately.
