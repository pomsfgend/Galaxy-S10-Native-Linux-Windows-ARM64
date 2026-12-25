# История Linux (отдельно от 111 сборок UEFI/Windows)

См. полный [журнал 111 сборок UEFI/Windows](https://github.com/pomsfgend/samsung-s10/blob/main/HISTORY.md) и [индекс исходников](https://github.com/pomsfgend/samsung-s10/blob/main/SOURCE-INDEX.md). Номера UEFI/DIAG не присваиваются Linux повторно.

- Изолированный RAM-only smoke компилировался отдельно. Без UFS/SCSI и без подтверждённого физического запуска.
- Получен оригинальный Arch Linux ARM rootfs и успешно проверена GPG подпись.
- Распаковано 35 290 файлов с сохранением значимых метаданных; предупреждений нет.
- Создан обычный ext4 8,59 ГБ, e2fsck read-only, xattr/ACL и SHA256 подтверждены.
- Проверены 594/594 ожидаемых архивов KDE; 594/594 GPG+SHA256 PASS; подготовлен канонический кэш.
- Проверена точная ARM64 QEMU среда и guest keyring.
- Preflight остановился из-за зависимости systemd-resolvconf; в отдельной копии штатное удаление устаревших netctl/systemd-resolvconf разрешило конфликт. Запущена strict pacman -U. Полные установленные версии пока не подтверждены.
- Архив ядра G973F 7.2.0-rc2 и точный DTB верифицированы; BOOT/initramfs route не подтверждён.
- Нативного Linux/KDE на телефоне пока нет. Перенос образа Linux не начат.

Это отдельная история подтверждённых офлайн этапов; она не означает, что Linux стартовал на устройстве. Авторство и источники — [UPSTREAM.md](UPSTREAM.md).
