# Exact beyond1lte kernel and system-initramfs result

25.12.2026. **Offline compilation and component validation PASS**. This is not a native boot/desktop or a deployable complete install image.

- Model SM-G973F (beyond1lte), Exynos 9820, ARM64.
- Original pinned source: [Omnipha cf43bd497a4775d2adc996d1a97f0af552e5874c](https://github.com/omnipha/linux-samsung-s10-exynos9820/tree/cf43bd497a4775d2adc996d1a97f0af552e5874c).
- Original exact kernel config lacked FHANDLE, required by systemd 262.3; resolved standard configuration enables FHANDLE and its normal EXPORTFS dependency. LLVM21.1.8/pahole1.32, exact source and original config preserved.
- Kernel actual terminal code 0 at 21:55:02 MSK, 4,161 final log rows, DEPMOD complete. Release `7.2.0-rc2-gcf43bd497a47-fhandle`, 22/22 staged module vermagic checks passed.
- Separate ARM64 EFI PE/COFF Image; certificate table empty, no firmware acceptance/signing claim. Exact original DTB preserved; separate modem-disabled DTB differs only in the intended modem status, appropriate to the defective development unit.
- Kernel artifact bundle: 59 component files, 40,954,551 bytes; includes original and separately modified model DTBs, source/config/terminal reports and pause/resume evidence. Complete configured source is preserved locally; published references and checksums identify actual provenance.

| Component | Bytes | SHA-256 |
|---|---:|---|
| New Linux Image | 39363072 | `8a55e7bc5324c74d945b8491f35fdf1b98f02d09331f471e4d6e2635088ef8c1` |
| System initramfs for new release | 15425558 | `c4b0230d2706a1f74ae75955063e0f177543e03fb43b4a0a0b397f6976f7a37c` |
| Original DTB | 46444 | matches original pinned author artifact |
| Modem-disabled separate DTB | 46448 | `ada54f794c5d18c492f5d53be852ccf5e6c7995e36f6bd30fbb478a803dda567` |

New system initramfs generated with standard Arch mkinitcpio in a private overlay, terminal `FHANDLE_SYSTEM_INITRAMFS_CONTENT_PASS` RC0. lsinitcpio confirmed matching release early efivarfs and pcie-exynos9820, systemd/udev, ext4 fsck, blkid and switch_root; no old module release path observed. Original 12 GiB KDE ext4 remains unchanged. A candidate rootfs with matching newly compiled modules and the actual boot configuration is a separate step, not an already deployed installation.

Next: [documented model-specific boot path](BOOT-ROUTE.md). The reference author's running device used U-Boot UEFI → systemd-boot, not proof our current firmware can boot the payload. Offline U-Boot source evaluation is independent; no modification to the phone, Windows partition, stock trust settings or verified original images is implied. The automated Linux installer remains contingent on a confirmed physical native boot.

## Final offline bundle and rootfs matching, 22:01 MSK

88 regular artifact/proof files, 56,985,403 B, final manifest SHA-256 `a3ac2254a1abc12219f9e5fa0d43f65a94714fa98c63f8e462b5a62da1ec2d72`. The reversible matching-module rootfs overlay is 548,896 B, SHA-256 `f786d7a16472f20c93d9d24a2bebb3b3b5f1d42578cd12fe10539b944c658bd2`, 35 regular files including 22 matching modules and metadata. Applied only to private offline copy; all file hashes/modes/ownership and module version checks passed. Dry dependency resolution confirmed Panfrost, brcmfmac, PCIe Exynos, efivarfs and exact camera module. Original regular ext4 rootfs unchanged, no actual device partition selected or written. Matching kernel, initramfs, both DTBs and module delta are saved locally with manifest and terminal proofs. This is completion of the separate offline payload, not a native boot/desktop.

## Device installation status

Owner selected replacing the previously prepared Windows system region only; original Windows image remains backed up on the laptop. Independent regular ext4 installation image 12,884,901,888 B SHA-256 `0bfa8c98066ab3dc539f3740da323d29d7407c5fed9deb0ea3a05969cab02c3b` with matching modules and fstab. Transfer completed 12/12 chunks, 100%, 308.875s, compressed wire 1,780,710,996 B, endpoint fingerprints and root filesystem identity match, GPT unchanged. Existing ESP extended with 6 reviewed ordinary Linux EFI files 55,012,642 B, readback matched; 369 existing Windows and fallback entries unchanged. First U-Boot hardware start halted at UFS OCS 7 before kernel; Recovery verified storage and partition identities unchanged. This is a successful data installation, not native Linux boot success.

---

## Русский — Результат сборки точного ядра beyond1lte и системного initramfs

25.12.2026. **Офлайн-компиляция и проверка компонентов PASS.** Это не подтверждённая нативная загрузка или рабочий стол, не полноценный образ для установки.

- SM-G973F (beyond1lte), Exynos 9820, ARM64. Точный закреплённый источник Omnipha указан выше.
- В изначальной конфигурации ядра отсутствовал требуемый systemd 262.3 FHANDLE; исправленная штатная конфигурация включает FHANDLE и его обычную зависимость EXPORTFS. LLVM21.1.8/pahole1.32, точные исходники и исходный конфиг сохранены.
- Терминальный RC0 компиляции ядра в 21:55:02 МСК, 4161 строка итогового лога, DEPMOD завершён. Версия 7.2.0-rc2-gcf43bd497a47-fhandle, 22/22 проверки vermagic подготовленных модулей PASS.
- Отдельный ARM64 EFI PE/COFF Image; таблица сертификата пуста, допустимость или подпись прошивки не заявляется. Исходный DTB сохранён; отдельный вариант для неисправного модема отличается только статусом этого узла.
- Комплект ядра — 59 файлов, 40 954 551 Б, включая оба DTB, отчёты и подтверждения паузы/возобновления. Полные исходники с конфигурацией сохранены локально. Точные размеры и контрольные суммы — в общей таблице выше.
- Штатный Arch mkinitcpio сформировал initramfs (RC0, FHANDLE_SYSTEM_INITRAMFS_CONTENT_PASS); lsinitcpio подтвердил согласованные efivarfs и pcie-exynos9820, systemd/udev, ext4 fsck, blkid и switch_root. Старые пути версии модулей не обнаружены. Исходный ext4 KDE 12 ГиБ не изменён. Согласованный rootfs и конфигурация загрузки — отдельный этап, не развёрнутая установка.
- [Документированный путь конкретной модели](BOOT-ROUTE.md): автор использовал U-Boot UEFI → systemd-boot; это не подтверждает совместимость нашей прошивки. Офлайн-изучение U-Boot независимо. Не подразумевается изменение телефона, Windows, заводских настроек доверия или проверенных исходных образов.

### Итоговый офлайн-комплект и согласование rootfs, 22:01 МСК

88 файлов артефактов и доказательств, 56 985 403 Б. Обратимый overlay — 548 896 Б, 35 файлов, включая 22 модуля и метаданные. Применён только к отдельной офлайн-копии, проверены хеши, режимы, владелец, версия модулей; проверка зависимостей подтвердила Panfrost, brcmfmac, PCIe Exynos, efivarfs и точный модуль камеры. Исходный ext4 неизменен, раздел устройства не выбирался и не записывался. Все точные SHA-256 в оригинальном разделе выше. Это готовность офлайн-полезной нагрузки, а не запуск.

### Статус установки на устройство на данном историческом этапе

Владелец выбрал замену ранее подготовленного участка Windows; исходный образ Windows сохранён на ноутбуке. Независимый ext4 образ 12 884 901 888 Б с matching modules и fstab передан 12/12 частей, 100%, 308,875 с, сжатый трафик 1 780 710 996 Б; границы и идентификатор файловой системы совпали, GPT неизменна. На ESP добавлены шесть проверенных Linux EFI-файлов (55 012 642 Б); readback совпал, 369 прежних Windows/fallback записей неизменны. Первый запуск U-Boot остановился на UFS OCS 7 до ядра; Recovery подтвердил сохранность накопителя и разделов. Это успешная запись данных, не успешная загрузка Linux.
