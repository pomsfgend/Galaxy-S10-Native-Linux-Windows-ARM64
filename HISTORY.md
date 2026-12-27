# История Linux / Linux history (отдельно от 111 сборок UEFI/Windows)

## Later verified milestones / Последующие подтверждённые этапы

- 25–27.12.2026: native Linux/KDE and then v9 boot verified on SM-G973F via U-Boot; user logged in; Semco scan/connect and OLED brightness confirmed. DECON/Panfrost active, owner observed increased responsiveness with no ripple. / 25–27.12.2026: нативный Linux/KDE, затем v9, запущены через U-Boot на SM-G973F; вход, поиск сетей и подключение Semco, регулировка яркости OLED подтверждены. DECON/Panfrost активны; владелец заметил ускорение без ряби.
- Bluetooth scan and basic touch/manual orientation passed; actual pairing, auto-rotation, resolution switching, maximum GPU clock/load test, full volume, system-wide gestures, scaling fixes and quiet boot/shutdown remain open. Murata comparison pending. / Поиск Bluetooth, базовый тач и ручная ориентация подтверждены; соединение Bluetooth, автоповорот, смена разрешения, максимальная частота/нагрузочный тест GPU, громкость, системные жесты, масштабирование и тихая загрузка/выключение ещё открыты. Сравнение Murata впереди.
- Windows image on a ~50 GB partition read back successfully, no Windows kernel or desktop boot. 229/229 isolated UFS tests and 11-object ARM64 COFF library are offline only, no complete SYS/owner. / Образ Windows на разделе около 50 ГБ считан и проверен, ядро или рабочий стол Windows не запускались. 229/229 изолированных проверок UFS и библиотека ARM64 COFF из 11 объектов — только офлайн, без полноценного SYS/владельца.
- Public bootstrap verified both branch checkout references and five host test groups; no automatic device installer. / Публичный bootstrap проверил закреплённые ссылки обеих веток и пять групп хостовых тестов; автоматического установщика телефона нет.

[Full evidence / Полная история](STATUS.md)

## Original offline preparation / Первоначальная офлайн-подготовка

См. полный [журнал 111 сборок UEFI/Windows](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/main/HISTORY.md) и [индекс исходников](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/main/SOURCE-INDEX.md). Номера UEFI/DIAG не присваиваются Linux повторно.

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
