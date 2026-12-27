# Windows ARM64 и dual boot

[Home](README.md) · [Current Windows source](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/main)

## What is actually verified
- UEFI/GOP started on SM-G973F; UFS/ESP metadata and files could be read by UEFI.
- №111 accepted a signed Microsoft EFI Boot Manager for a preflight load/unload. Windows kernel execution was not confirmed.
- Windows 11 Pro ARM64 23H2 physically written to separate #41 (50,000,297,984 bytes), 47/47 chunks and full SHA-256 match. Canonical BCD verified, 215 other ESP files unchanged. No Windows boot evidence.
- №120 full build 63 PE, BOOT prefix (2,465,792 bytes) and full partition readback exact; Recovery unchanged. Later actual launch failed before the common menu in SecurityStubDxe; no R120 TXT/BIN pair, verified U-Boot restored. Windows #41 preserved; no Windows kernel result. [Source and receipt](../../versions/recovery-120-trace-gate-offline).


- №121: 63 PE and BOOT package verified offline with standard provider and verifier dependency, physically written, BOOT prefix and entire partition readback exact. GPT/Recovery/BCD/WBM unchanged; subsequent attempt progressed beyond SecurityStubDxe but failed with a translation fault in UfsDxe before menu; no R121 pair or either OS boot. No signature policy changes claimed.

## Preconditions for a real combined test
1. Standard, model-matched UFS ownership transition, correct ACPI resource descriptions, compatible documented driver and conventional Boot Manager handoff.
2. A verified common selection route that preserves the known working Linux boot and logs. A complete image alone does not establish a working route.
3. Independent OS filesystems: equal 50/50 GPT physically verified, Linux ext4 and Windows #41 image bytes checked. Linux v9 booted through restored U-Boot; Windows startup remains pending; no public repartition procedure is published.
4. Capture EFI stage, kernel and operating-system results separately. A Windows desktop and reboot back to Linux are distinct acceptance criteria.

## №122 — review-only checkpoint

Fresh TWRP recheck verified GPT, Recovery, ESP 218 files (3 expected differences), Linux ext4 e2fsck RC0, and a full ~50 GB Windows #41 SHA-256 match. Secure-enabled EDK2 full compile RC0, 63 PE, FD 2 MiB and 11 source files verified. UFS mapping and bounded error/BlockIO contract tests (36), memory preflight (13), explicit selection (13 + fixture) passed offline. The image is not flashed and not hardware-ready; same-boot DT/RAM, DMA/UFS Windows ownership and ordinary EFI trust admission remain unresolved.

## Next engineering checkpoint

Review the complete boot chain by milestone: firmware entry and memory mappings, DXE dependency/driver initialization, UFS protocol and storage visibility, selection menu, signed image handoff, Windows native UFS/ACPI and kernel; verify Linux and Windows separately. Preserve the existing partition data and working Linux profile. No unsupported startup result is claimed.

## Open blocks
Native UFS, complete ACPI/common handoff, Windows kernel and graphics, touch, networking, sensors and power integration. No promise of signed driver compatibility or disabled protection is made; contributions based on standard documented mechanisms are welcome.

[Windows status](../../STATUS.md) · [Progress ledger](../../PROJECT-PROGRESS.md) · [Help wanted](Driver-Matrix-and-Help-Wanted.md)


---

## Русский — что действительно проверено

- На SM-G973F запускались UEFI/GOP; UEFI считывал метаданные и файлы UFS/ESP.
- №111 принял подписанный Microsoft EFI Boot Manager для предварительного теста загрузки/выгрузки. Выполнение ядра Windows не подтверждено.
- Windows 11 Pro ARM64 23H2 физически записана на отдельный #41 (50 000 297 984 байта), 47/47 фрагментов и полный SHA-256 совпали. Канонический BCD проверен, остальные 215 файлов ESP не изменились. Доказательств загрузки Windows нет.
- №120: полная сборка 63 PE, точное считывание префикса BOOT (2 465 792 байта) и всего раздела; Recovery неизменна. Фактический последующий запуск остановился до общего меню в SecurityStubDxe; пары R120 TXT/BIN нет, проверенный U-Boot восстановлен. Windows #41 сохранён; результата ядра Windows нет. [Исходники и отчёт](../../versions/recovery-120-trace-gate-offline).
- №121: 63 PE и пакет BOOT проверены офлайн со штатным провайдером и зависимостью проверки, физически записаны, префикс BOOT и полный раздел считаны точно. GPT/Recovery/BCD/WBM неизменны; последующая попытка прошла SecurityStubDxe, но остановилась с ошибкой трансляции UfsDxe до меню; пары R121 и загрузки любой ОС нет. Изменения политики подписи не заявлены.

### Условия реального общего теста

1. Штатный переход владения UFS для точной модели, корректное описание ресурсов ACPI, совместимый документированный драйвер и обычная передача управления Boot Manager.
2. Проверенный общий маршрут выбора, сохраняющий рабочий запуск Linux и журналы. Полный образ сам по себе не подтверждает рабочий маршрут.
3. Независимые файловые системы: равная GPT 50/50 физически проверена, Linux ext4 и байты образа Windows #41 сверены. Linux v9 загрузился через восстановленный U-Boot; запуск Windows ожидается; публичная процедура переразметки не опубликована.
4. Записывайте результаты стадий EFI, ядра и ОС по отдельности. Рабочий стол Windows и перезагрузка обратно в Linux — разные критерии приёмки.

### №122 — контрольная точка только для проверки

Свежая перепроверка TWRP подтвердила GPT, Recovery, ESP — 218 файлов (3 ожидаемых различия), Linux ext4 e2fsck RC0 и совпадение полного SHA-256 Windows #41 (~50 ГБ). Полная EDK2-сборка со штатной проверкой RC0, 63 PE, FD 2 МиБ и сверка 11 файлов исходников. Тесты UFS mapping и контрактов bounded error/BlockIO (36), memory preflight (13), explicit selection (13 + fixture) пройдены офлайн. Образ не записан и не готов к аппаратной проверке; DT/RAM в одной загрузке, DMA/UFS ownership Windows и штатный EFI admission не решены.

### Следующий инженерный этап

Проверка полной цепочки по этапам: вход прошивки и отображения памяти, зависимости DXE и инициализация драйверов, протокол UFS и видимость накопителя, меню выбора, штатная передача образа, нативные UFS/ACPI и ядро Windows; Linux и Windows проверяются отдельно. Сохраняются существующие данные разделов и рабочий профиль Linux. Неподтверждённый результат запуска не заявляется.

### Открытые вопросы

Нативный UFS, полный ACPI/общий переход, ядро и графика Windows, сенсорный ввод, сети, датчики и питание. Совместимость подписанного драйвера или отключение защит не обещаются; приветствуются вклады на основе стандартных документированных механизмов.

## Последний офлайн-результат / Latest offline checkpoint

RU: 254/254 тестов UFS пройдены офлайн; 12 ARM64 COFF библиотечных объектов. Нового устанавливаемого SYS и подтверждённого нативного владельца нет. Windows #41 (~50 ГБ) записана и проверена; запуск ядра и рабочего стола пока не подтверждён.

EN: 254/254 UFS tests passed offline; 12 ARM64 COFF library objects. No new installable SYS or confirmed native owner. Windows #41 (~50 GB) was written and verified; kernel and desktop boot remain unconfirmed.
