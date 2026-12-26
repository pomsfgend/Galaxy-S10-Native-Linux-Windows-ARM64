# Project milestone ledger / Матрица этапов

## Прогресс проекта / Project progress — 26.12.2026

Не общий «процент готовности»: один квадрат — одна строка фиксированной матрицы ниже. Синие квадраты не засчитываются как аппаратный PASS. / Each square is one listed milestone, not an overall percentage. Blue is never counted as hardware PASS. **Hardware evidence includes the earlier verified Linux installation, historic UEFI checks and current setup/readback milestones (partition metadata, image bytes, BOOT bytes). It does not show Windows functionality or successful boot under #120.**

**Linux / KDE:** 🟩🟩🟩🟩🟩🟩🟦🟦🟦🟦🟨🟨🟥🟥

Hardware / аппаратно: **6/14** · Offline verified / офлайн: **4/14** · In progress / в работе: **2/14** · Blocked / не подтверждено: **2/14**

**Windows ARM64 / dual boot:** 🟩🟩🟩🟩🟩🟨🟩🟥🟥

Hardware / аппаратно: **6/9** · Offline verified / офлайн: **0/9** · In progress / в работе: **1/9** · Blocked / не подтверждено: **2/9**


## Linux

| Milestone | State | Evidence / ограничение |
|---|---|---|
| KDE / native Arch boot | 🟩 | Рабочий стол и вход подтверждены / desktop and login observed |
| Touch and display / базовый вывод | 🟩 | Касания, OLED и простой scanout работают; не DECON |
| Panfrost / базовое GPU-ускорение | 🟩 | Ускорение KWin наблюдалось; не доказательство FPS |
| Manual rotation / ручной поворот | 🟩 | Поворот и сохранение ориентации подтверждены |
| Bluetooth discovery | 🟩 | Сканирование устройств; pairing ещё отдельно |
| Basic charging | 🟩 | Обычная зарядка наблюдалась; не AFC/PD |
| v9 integrated Image + initramfs | 🟦 | Офлайн: 24/24 ELF modules, 1400/1400 CRC; физически staged, не активирован |
| Display DECON + modes | 🟦 | DTB и исходники подготовлены; аппаратный DECON и смена разрешения не подтверждены |
| Accelerometer / auto-rotation | 🟦 | Драйвер, clock и DT интегрированы в v9; аппаратного результата нет |
| CPU/GPU measured load | 🟦 | Thermal binding proof; стресс-тест и FPS ещё отсутствуют |
| KWin touch, cutout & keyboard | 🟨 | Исходные дельты; полная компиляция ARM64 и артефакт; KWin установлен, тест жестов не проводился |
| Audio / полноценный звук | 🟨 | DSP route source/tests compiled; громкость, моно и качество не подтверждены |
| Wi-Fi BCM4375 | 🟥 | Модуль собран; физически staged отдельные A/B профили, 6/6 проверены, оба неактивны; сети и подключение не подтверждены |
| Quiet boot/shutdown branding | 🟥 | Ранее строки видны, исправления prepared; графический логотип ещё не подтверждён |

## Windows ARM64 and dual boot

| Milestone | State | Evidence / ограничение |
|---|---|---|
| UEFI/GOP start | 🟩 | Историческая аппаратная проверка, не №116 |
| UFS + ESP reads in UEFI | 🟩 | Аппаратно читаются; не Windows native UFS |
| Signed Microsoft BootMgr EFI preflight | 🟩 | Исторический LoadImage/LoadedImage/Unload; ядро не запущено |
| Windows 23H2 image, ~50 GB | 🟩 | Physical #41 image write 47/47 chunks and full SHA-256 match; data placement only, no Windows start |
| UEFI #120 BOOT | 🟩 | Physical 2,465,792-byte prefix and full partition readback match; no firmware or OS launch in new kit |
| UFS engineering driver and ACPI | 🟨 | WDK/структурные проверки; штатный владелец контроллера и передача не завершены |
| Equal Linux/Windows partitions | 🟩 | Linux 49,999,249,408 B, Windows 50,000,297,984 B; 39 other entries preserved byte-exact, both header/entry CRC PASS. Metadata verified; image written and readback PASS; OS boot pending |
| Common boot selection / handoff | 🟥 | Единый аппаратный маршрут и BCD не подтверждены |
| Windows kernel and desktop | 🟥 | Нет подтверждённого запуска Windows |

## Version-by-version record / История контрольных точек

| Version | Offline result | Hardware result / next gate |
|---|---|---|
| UEFI №111 | EFI preflight packaged | BootMgr load/unload, not Windows kernel |
| UEFI №112 | Build and 63 PE pass | Hardware exception before menu |
| UEFI №113 | Full comparison failed link | Separate diagnostic delta archived; not new boot |
| UEFI №114 | 63 PE and BOOT structure pass | No successful hardware boot recorded |
| UEFI №115 | Offline PASS | No hardware result recorded |
| UEFI №116 | RC0, 63 PE, BOOT structure PASS | Not deployed; standard UFS owner/common route and BCD gate unresolved |
| Linux v5 | 86 signed packages, diagnostics; prepared candidates | Audio mono hiss, panel and quiet splash failure reported |
| Linux v6 | rollback/config candidates, diagnostics | New candidate test results inherited only where explicitly recorded |
| Linux v7 | diagnostics/thermal and touch source candidates | Logs confirm text splash and missing thermal link; not fixed |
| Linux v8 | source-only deltas and 50 GB Windows image | No consolidated hardware pass |
| UEFI №117 | Full BOOT built offline | No device launch claim |
| UEFI №118 | Full BOOT built offline | No device launch claim |
| UEFI №119 | Full build RC0; 63 PE, structural BOOT pass; offline BCD binding 5/5 | Invalid bounded trace tags discovered before deployment; not written |
| UEFI №120 | Full build 63 PE; structural BOOT PASS; corrected tag/persistence and decoder fixture PASS | Physical BOOT readback PASS; Windows never booted; native UFS/runtime unverified |
| Linux v9 | integrated Image, initramfs and 24 modules; 1400/1400 CRC | Staged inactive profiles; combined device test pending; protected ESP 214 files unchanged |
| KWin CI run 4 | Historical build attempt | No compositor runtime deployment claim |
| KWin CI run 5 | Full compile and artifact; signed clone install and rollback PASS; physical install integrity PASS, opt-in defaults off | No compositor runtime deployment claim |

Further evidence: [UEFI history](HISTORY.md), [#116](versions/recovery-116-equal-prehandoff-offline/README.md), [Linux history and source](https://github.com/pomsfgend/samsung-s10/tree/linux), [Linux v9](https://github.com/pomsfgend/samsung-s10/tree/linux/native-kde-source/post-login-v9).

## Maintenance rule / Как обновлять

This ledger is the single manually maintained canonical source. For each new version, append a row with the exact source artifact link, date, build result, and corresponding observed hardware result (or pending). Edit the relevant milestone row only if evidence changes; recalculate each square by counting the table rows in its section, and mirror the same summary in both branch READMEs. If the denominator changes, document what milestone was added/removed. Never convert a compile PASS into a hardware PASS; record failures explicitly and link sanitized evidence. Keep historical versions and earlier failed results.

Для каждой версии дописываем строку и ссылку на исходники/проверку, меняем только подтверждённые в матрице статусы, пересчитываем квадраты и числитель/знаменатель по строкам. История не переписывается. Не публикуются личные логи, OEM blobs, ключи, реальные идентификаторы устройств или заводские разделы.

## 26.12.2026 — staged checkpoint

Linux v9: matching 24 modules and boot files are physically staged; separate Wi-Fi A/B profiles have 6/6 staged checks, both inactive. Protected ESP content (214 files) remained unchanged. This is placement/readback evidence, not successful driver initialization or a new boot. #117–119 full BOOT built offline; #119 qualified BCD 5/5 independent offline checks. KWin ARM64 full compile and artifact succeeded; signed clone install/rollback and physical package integrity passed, gesture runtime not tested. GPT geometry, Windows image bytes and #120 BOOT bytes are physically verified; Windows boot remains unconfirmed. Green rows identify these specific storage/metadata checks only, not OS runtime.

## Source checkpoints
[117](versions/recovery-117-common-offline) · [118](versions/recovery-118-semco-offline) · [119](versions/recovery-119-qualified-bcd-offline). Device-bound profiles and generated payload headers omitted. Windows startup remains unconfirmed.

## №120 — trace gate correction

Source-only [checkpoint](versions/recovery-120-trace-gate-offline): #119's invalid bounded trace event tags found before installation; corrected namespace 200–205, R120 report prefix, offline source and persistence/decoder tests PASS. Full BOOT 2,465,792 bytes / 63 PE verified. BCD/GPT/WBM/v9 Semco unchanged. Physical write/readback PASS; no hardware boot proof.

## Final physical kit — recorded and verified

**Комплект большого прогона физически записан, тесты загрузки впереди.** Windows #41: 50,000,297,984 байт, 47/47 участков и полный SHA-256 совпали. Разметка 50/50 сохранена, Linux ext4 расширен до 49,999,249,408 байт. Канонический BCD проверен, остальные 215 файлов ESP неизменны. BOOT №120 (2,465,792 байт) и полный раздел совпали с ожидаемыми данными; Recovery полностью неизменён. KWin launcher (3 файла) и merged sensor audit (7/7) staged, экспериментальные opt-in выключены. Телефон остаётся в TWRP, перезагрузки не было. Оба запуска ОС по новой схеме ещё предстоит проверить; штатное владение UFS в Windows и стандартный EFI admission Linux не подтверждены.

[Sanitized physical readback ledger](versions/recovery-120-trace-gate-offline/final-physical-kit-receipt.json). Green = exact named hardware/storage milestone, not a boot or functional Windows PASS.

## Clean historical baseline builder audit — 26.12.2026

The locked cf43 Linux / dec4927b U-Boot baseline is separate from the current v9/#120 kit. Signed Arch base and 594/594 packages verified, source 32/32 exact Git blobs. Clean kernel compile with 22/22 modules PASS; reference Image differs in 95 bytes, fully accounted for by build IDs, timestamp and initramfs epoch metadata (not bit-identical). Local offline U-Boot clean compile PASS; reference Android BOOT differs in 29 bytes: build date, FIT timestamp and derived header hash (not bit-identical). Optional fixed-metadata source-only proposal and focused fixture tests PASS; independent second full build and compat-vDSO target not run. Full isolated rootfs transaction deferred due to disk capacity; no hardware acceptance claim and no changes to original builder. [Public source/proof review](https://github.com/pomsfgend/samsung-s10/tree/linux/builder/reviews/clean-baseline-20261226).
