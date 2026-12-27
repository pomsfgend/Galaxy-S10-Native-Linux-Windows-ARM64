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

---

## English — Linux history (separate from the 111 UEFI/Windows builds)

See the shared links to the full UEFI/Windows history and source index above. UEFI/DIAG numbers are not reused for Linux.

- An isolated RAM-only smoke test was compiled separately, without UFS/SCSI or confirmed physical boot.
- Original Arch Linux ARM rootfs acquired and GPG signature verified successfully.
- 35,290 files extracted with important metadata retained; no warnings.
- Ordinary 8.59 GB ext4 created; read-only e2fsck, xattr/ACL and SHA256 verified.
- 594/594 expected KDE archives checked; 594/594 GPG+SHA256 PASS; canonical cache prepared.
- Exact ARM64 QEMU environment and guest keyring verified.
- Preflight stopped due to a systemd-resolvconf dependency; ordinary removal of obsolete netctl/systemd-resolvconf in a separate copy resolved the conflict. Strict pacman -U started. Full installed package versions were not yet verified.
- G973F 7.2.0-rc2 kernel archive and exact DTB verified; BOOT/initramfs route unconfirmed.
- At this historical stage native Linux/KDE was not running on the phone and Linux image transfer had not begun.

This is the separate record of verified offline stages, not evidence that Linux had booted on the device. See [UPSTREAM.md](UPSTREAM.md) for attribution and sources.
