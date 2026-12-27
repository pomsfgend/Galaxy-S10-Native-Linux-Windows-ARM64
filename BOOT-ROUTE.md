# Нативная загрузочная цепочка Linux на SM-G973F

**Состояние на 25.12.2026:** ядро и базовая файловая система подготовлены отдельно. Рабочий запуск на нашей плате ещё не подтверждён.

## Первичные источники для точной модели

| Источник | Что установлено | Ограничение |
|---|---|---|
| [omnipha/Linux, release beyond1lte](https://github.com/omnipha/linux-samsung-s10-exynos9820/releases/tag/beyond1lte-kernel-cf43bd497a47) | Архив ядра 7.2.0-rc2, Device Tree и модули для beyond1lte; исходная ревизия `cf43bd497a4775d2adc996d1a97f0af552e5874c`. Контрольные суммы архива проверены. | Не готовая установочная система Arch ARM. Комплект требует подходящего initramfs, rootfs и проверенной загрузочной цепочки. |
| [butztill/s10-linux](https://github.com/butztill/s10-linux/tree/d8135b2465b3a9f1c0e7f1f6be71451ad185b303) | Автор сообщает о загрузке Linux на точном SM-G973F. | Его собственная документация не квалифицирует общий установщик для произвольных устройств и разметок. |
| [chiffathefox/u-boot](https://github.com/chiffathefox/u-boot/tree/dec4927b4ad5b789b0854050096fc80250627de7) | Зафиксированная исходная ревизия U-Boot в документации butztill. | Не подтверждена безопасная совместимость неизменённого загрузчика с нашей текущей конфигурацией. |
| [postmarketOS pmaports MR3477](https://gitlab.com/postmarketOS/pmaports/-/merge_requests/3477) | Историческая работа с beyond1lte. | Не является доказательством запуска нашего нового ядра и Arch Linux. |

Все авторы сохраняют авторские права и условия соответствующей лицензии. Связанные ядра и бинарные загрузчики не распространяются этим репозиторием.

## Проверенные локальные этапы

- Базовый Arch ARM: подлинность исходного архива подтверждена; ext4 8 ГиБ прошёл проверку без ошибок, метаданные сохранены.
- KDE: 594/594 пакета точных версий установлены в отдельной ARM64-среде (455 новых, 75 обновлённых, 64 уже актуальных); Plasma 6.8.4, KWin 6.8.4, SDDM 0.21.0. Проверка зависимостей pacman завершена без ошибок. Отдельный итоговый ext4 Arch KDE: 12 884 901 888 Б (12 ГиБ), выделено 4 670 926 848 Б. SHA-256 `2210ece35ed8f6ebad260b38ccda596837f4104c4536674603dc151cac4341e0`; e2fsck без ошибок, 10 xattr/ACL подтверждены, база 594/594 точных версий и 618 пакетов. Ошибка штатного generic initramfs устранена; это не загрузочное ядро G973F. Нативный запуск и прошивка ещё не выполнялись.
- Проверены сведения о ядре: SCSI, UFS и ext4, initramfs, точная DTB. Само наличие драйвера в конфигурации не доказывает аппаратную работу.
- Текущий экспериментальный UEFI проверял подписанный Windows Boot Manager, а не запуск Linux. Эти тесты нельзя считать доказательством Linux.

## Дополнительное подтверждение postmarketOS (25.12.2026)

[Пакет device-samsung-exynos9820-3-r0](https://mirror.math.princeton.edu/pub/postmarketos/main/aarch64/device-samsung-exynos9820-3-r0.apk) содержит метаданные aarch64 для `beyond1lte` и `beyond2lte`, зависит от ядра, firmware и systemd-boot. Указаны FAT32 для загрузки, сектора корневого образа 4096 байт и `deviceinfo_flash_method="none"`. Автор пакета — chiffa, лицензия метаданных MIT. При чтении архива (2 229 байт, SHA-256 `CE7AFF1B20F566057FBE5DF8F3512BD2F6BD7CFE5CDABCE09DBF5BE4ECBB4B07`) установщик, BOOT или U-Boot не обнаружены; независимую проверку подписи пакета не проводили. Это подтверждает поддержку модели на уровне упаковки дистрибутива, но не способ первого запуска. Содержимое MR8999 непосредственно не удалось проверить; не утверждаем дату слияния или точные изменения.

В №111 обнаружены стандартные компоненты UEFI Boot Manager, однако конкретная Linux-запись, корректная передача DTB и принятие подписанного ядра ещё не установлены. Не изменяем механизм доверия для проверки этой гипотезы.

## Подготовленный комплект ядра (17:29 МСК)

Отдельно сохранён комплект `Image`, DTB, 22 модулей с точным `vermagic 7.2.0-rc2-gcf43bd497a47` и минимальный RAM-only initramfs. 44 файла, 47 530 560 Б; манифест SHA-256 `F05359405470948DF00F72E2365627F0141884F961C93B1886A0B75D3682F8FC`. Исходный `Image` (39 363 072 Б) соответствует ARM64 EFI PE/COFF, но не содержит встроенной подписи. DTB 46 444 Б соответствует beyond1lte. RAM-only initramfs проверен офлайн и не монтирует диск; не заменяет финальную системную загрузку KDE. Подтверждение штатного допуска ядра текущей UEFI и корректной передачи DT остаётся открытым. [Документация Linux EFI stub](https://docs.kernel.org/next/admin-guide/efi-stub.html).

## Системный initramfs (17:41 МСК)

Стандартный Arch `mkinitcpio` сформировал отдельный системный initramfs для `7.2.0-rc2-gcf43bd497a47` (15 784 144 Б, SHA-256 `ab206e020427eeff1cdb2f8ce0622788c4ddfcf8d6e1fad076ced207bf8024d6`). Подтверждены gzip, два ранних модуля точной версии, systemd PID1/fstab-generator/switch-root, правила udev и fsck.ext4. Изолированная проверка штатного генератора с синтетическим UUID создала корректный sysroot.mount; это не доказывает аппаратное обнаружение/монтирование UFS. Манифест локального комплекта SHA-256 `FE282E23243C4B855B5BDE1DA74E8E899D5D6CFDA79C11AD767B4E7AD500730D`.

Существенная несовместимость: в точном конфиге опубликованного ядра `CONFIG_FHANDLE` не включён, а [systemd v262.3](https://github.com/systemd/systemd/blob/v262.3/README) требует эту опцию. Нужна исправленная обычная конфигурация ядра и подтверждённая штатная EFI-загрузка; успешное создание initramfs не означает готовность реального устройства. Полного локального исходного дерева cf43 сейчас нет, исходная ревизия доступна в upstream и зафиксирована. Образ KDE не изменялся.

## Дополнительная проверка DTB и исходников (17:47 МСК)

В фактическом сохранённом #111 встроено дерево Samsung `samsung,armv8` (363 697 Б); UFS описан как `samsung,exynos-ufs`. В исходном точном DTB Omnipha (46 444 Б) корень `samsung,beyond1lte`, UFS `samsung,exynos9820-ufs` и отдельный PHY. Эти устройства не являются взаимозаменяемыми описаниями; фактическое DTB, переданное ядру, пока не установлено. Исходный Omnipha DTB также включает модем, который в нашем экземпляре неисправен; подготавливается отдельный кандидат только с обычным отключением этого узла, остальные узлы и резервы не меняются.

[AurexDev/uefi-beyond1lte](https://github.com/AurexDev/uefi-beyond1lte/tree/8a2741bae5ed30af89421e1426cfef162e1e0411) сообщает о загрузке Linux 7.2-rc2, работе экрана, кнопок и UFS на G973F в своём экспериментальном варианте Mu. Это не подтверждает совместимость нашей текущей UEFI и ядра; изучается стандартная передача DTB через таблицу EFI. Точный исходный архив Omnipha закреплён и сохранён локально (266 123 825 Б, SHA-256 `1e7b86d82acce16358a605fdc26e11c7cc158dcf1dda1206491247697be608f0`), проверены gzip, 101 162 архивных записи и соответствие `init/Kconfig` исходному блобу. Готов отдельный конфигурационный кандидат с FHANDLE; стандартная компиляция новой копии не выдаётся за результат запуска.

## Следующий этап

Подобрать и отдельно собрать воспроизводимый, документированный загрузочный путь для точной модели с обычной инициализацией контроллера накопителя, не изменяя защитные механизмы. После него подготовить matching initramfs и модули, проверить загрузку ядра, файловую систему и затем KDE на телефоне. Универсальный установщик будет отдельным этапом только после подтверждения аппаратного запуска.

[Назад к README](README.md) · [История](HISTORY.md) · [Авторы](UPSTREAM.md)

## Обновление 25.12.2026, 21:58 МСК

Ядро с необходимой штатной конфигурацией полностью собрано, 22/22 совпадающих модулей, новый системный initramfs согласован и проверен. [Точные артефакты и результат](KERNEL-FHANDLE-RESULT.md). Исходный rootfs сохранён. Источник [omnipha: build-and-release](https://github.com/omnipha/linux-samsung-s10-exynos9820/blob/f8041259983f16101087ac39fad4cf1fed0bd948/Documentation/beyond1lte/build-and-release.md) описывает реальный путь автора: Das U-Boot UEFI и systemd-boot, уже существующий FAT `/boot`, отдельные Image, DTB и initrd. [Исходники G973F U-Boot](https://github.com/chiffathefox/u-boot/tree/dec4927b4ad5b789b0854050096fc80250627de7) закреплены; [документация установки butztill](https://github.com/butztill/s10-linux/blob/d8135b2465b3a9f1c0e7f1f6be71451ad185b303/docs/public/INSTALLATION.md) не подтверждает универсальный публичный установщик с текущего состояния. Исследуется воспроизводимая отдельная офлайн-сборка этого пути. Никаких записей Linux на телефон и переформатирования Windows не выполнено. Нативный запуск на нашей плате не доказан.

[Independent exact U-Boot offline build and structural packaging result](UBOOT-OFFLINE-RESULT.md) is now saved; the author default format is v0, unlike the earlier Mu-Silicium v1 package. No boot on our device has been verified.

## Аппаратный тест, 25.12.2026 22:31 МСК

Владелец выбрал заменить выделенный Windows-раздел Linux. Rootfs 12 ГиБ записан и проверен, шесть согласованных EFI-файлов размещены на существующем ESP без изменения Windows fallback и GPT. U-Boot v0 реально стартовал, но повторяет UFS OCS 7 (ошибка выполнения команды) до чтения GPT/EFI; Linux kernel и KDE не достигнуты. После возвращения в Recovery UFS, обе GPT и ext4 UUID/отпечатки границ совпали с предшествующими данными. Это не доказанная ошибка разметки. [Диагностический U-Boot с крупным шрифтом и ограничением повтора вывода](uboot-visual-diagnostic/README.md) собран и упакован офлайн, подготовлен к следующему тесту; собственно отказ UFS не устранён.

---

## English — Historical native boot-chain investigation (25 December 2026)

This dated record starts before the first successful native Linux boot; later actual results appear in [STATUS.md](STATUS.md). The sources in the shared table above concern the exact SM-G973F model. The release from Omnipha contains kernel 7.2.0-rc2, Device Tree and modules at the pinned revision, with archive hashes verified; it is not an assembled Arch ARM installer. Butztill reports Linux boot on SM-G973F, not a universal installer. The pinned Chiffathefox U-Boot source is the referenced implementation, without established compatibility with the then-current board configuration. The postmarketOS merge request is historical work, not proof of our new kernel/Arch Linux boot. Upstream licenses and attribution remain with their authors.

- Original Arch ARM rootfs verified and 8 GiB ext4 checked without errors. A separate ARM64 environment installed 594/594 exact KDE package versions (455 new, 75 upgraded, 64 already current), Plasma/KWin 6.8.4 and SDDM 0.21.0. The separate 12 GiB KDE ext4 passed e2fsck, 10 xattr/ACL checks and the exact-version package checks (618 total packages). Sizes and hashes are preserved in the original shared record. The system image was not itself a model-specific boot kernel.
- SCSI/UFS/ext4 configuration, initramfs and exact DTB were checked. Configuration is not proof of hardware function; the earlier experimental UEFI tested signed Windows Boot Manager rather than Linux.
- Stated postmarketOS package evidence: AArch64 metadata for beyond1lte/beyond2lte, FAT32 boot and 4096-byte root image sectors; no installer, BOOT or U-Boot found in the 2,229-byte package. Package signature was not independently checked. This establishes distribution packaging evidence only, not the initial boot method. MR8999 was not reviewed directly.
- Separate Image, exact DTB, 22 matching modules and RAM-only initramfs: 44 files, 47,530,560 bytes. A RAM-only check does not mount the disk and cannot demonstrate final KDE boot. A normal system initramfs built with mkinitcpio subsequently verified matching modules and ordinary systemd/udev/ext4 components. The original source kernel configuration omitted FHANDLE, a documented systemd requirement; corrected normal configuration was needed.
- Device Tree review found distinct Samsung and Omnipha descriptions of the storage controller; they are not interchangeable. The original model DTB was retained, including a separate modem-disabled candidate for the defective test unit. AurexDev reports Linux 7.2-rc2, display, buttons and UFS on its own variant; that is not proof of our current firmware's compatibility. The pinned exact source archive was verified against its gzip, 101,162 archive entries and source blob correspondence. A reproducible documented route was the next target; universal installation would follow only after device confirmation.
- **21:58 MSK:** corrected kernel built, 22/22 modules matched and system initramfs checked; original rootfs retained. The author's documented boot architecture uses U-Boot UEFI and systemd-boot, with separate Image, DTB and initrd on FAT boot storage. Independent U-Boot offline build and structural packaging passed; default format v0 differs from the earlier v1 package. No device boot established at that stage.
- **22:31 MSK:** 12 GiB rootfs written and verified, six matched EFI files placed on existing ESP; GPT and Windows fallback unchanged. U-Boot executed but repeated UFS OCS 7 before access to GPT/EFI; kernel and KDE were not reached. Subsequent Recovery verification matched both GPTs, ext4 identity and boundaries. This did not establish a partition-layout fault. A large-font visual diagnostic candidate was built offline; the UFS fault remained open in that test.

[Kernel and initramfs evidence](KERNEL-FHANDLE-RESULT.md) · [U-Boot offline evidence](UBOOT-OFFLINE-RESULT.md) · [Historical results and current status](STATUS.md).
