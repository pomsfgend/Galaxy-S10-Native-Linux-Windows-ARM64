# Project milestone ledger / Матрица этапов

## Прогресс проекта / Project progress — 27.12.2026

Не общий «процент готовности»: один квадрат — одна строка фиксированной матрицы ниже. Синие квадраты не засчитываются как аппаратный PASS. / Each square is one listed milestone, not an overall percentage. Blue is never counted as hardware PASS. **Hardware evidence includes the earlier verified Linux installation, historic UEFI checks and current setup/readback milestones (partition metadata, image bytes, BOOT bytes). It does not show Windows functionality; #120 failed before the common menu and was rolled back.** / **Аппаратные подтверждения включают ранее проверенную установку Linux, исторические проверки UEFI и текущие проверки размещения и обратного чтения (метаданные разделов, байты образа и BOOT). Это не означает работоспособность Windows; №120 остановилась до общего меню и была откачена.**

**Linux / KDE:** 🟩🟩🟩🟩🟩🟩🟩🟩🟩🟦🟨🟨🟩🟨

Hardware / аппаратно: **10/14** · Offline verified / офлайн: **1/14** · In progress / в работе: **3/14** · Not confirmed / не подтверждено: **0/14**

**Windows ARM64 / dual boot:** 🟩🟩🟩🟩🟩🟨🟩🟥🟥

Hardware / аппаратно: **6/9** · Offline verified / офлайн: **0/9** · In progress / в работе: **1/9** · Blocked / не подтверждено: **2/9**


**Уточнение наблюдения владельца / Owner observation update:** регулировка яркости OLED в нашей сборке подтверждена и учтена в существующей строке «касания/вывод»; количество этапов и знаменатель неизменны. / OLED brightness adjustment on our own build is confirmed and recorded under the existing touch/display milestone; denominator unchanged.

**Второй аппаратный прогон / Second physical P/W/L test:** меню и Linux работают, Windows EFI admission и предварительная оценка RAM WinPE подтверждены только как проверки загрузочной подготовки; фактический WIM/Windows kernel/desktop не запущены. ACPI/GIC и реальный владелец UFS остаются нерешёнными. / Menu and Linux work; Windows EFI admission and WinPE memory lower-bound checks establish preflight only. No actual WIM/Windows kernel/desktop boot. ACPI/GIC and native UFS ownership remain unresolved. [ADK26100 source review](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/main/experiments/20261227-adk26100-W-precheck-review).

**Новые офлайн-результаты / Latest offline milestones:** Mu №123 собран полностью (63 PE), тихий U-Boot слинкован; это не подтверждение нового запуска. MFCv13 слинкован как внешний ARM64 `.ko` (3 920 296 Б, точный vermagic v9, BTF, 122/122 CRC, SHA-256 `33e5cd05b3e8cf8328c12c3e83329f47d87a9083b57a2622ae2dec7ea8c252c8`); точная штатная прошивка HWC2 извлечена и проверена локально, выключенный DT-кандидат скомпилирован. Декодирование на нашей плате не проверено; прошивка и бинарник не распространяются. [Первичный источник MFCv13](https://github.com/omnipha/linux-samsung-s10-exynos9820/tree/f8041259983f16101087ac39fad4cf1fed0bd948). [DECON review patch2](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/06341a509ac35f09d9b5574f98f78329a464b4ec/graphics/decon-v9-modeset-review-20261227) слинкован с точной v9 ABI (111 CRC), 1080×2280 ещё не переключалось; два подписанных пакета PanVK подготовлены, Vulkan на телефоне не проверен. EQ15 пакеты подготовлены; Dolphin/Writer исходники ожидают полной сборки. / Mu #123 full image built (63 PE), quiet U-Boot linked; no new boot claim. MFCv13 linked as an external ARM64 `.ko` (3,920,296 bytes, exact v9 vermagic, BTF, 122/122 CRC, SHA-256 as above); exact stock HWC2 firmware extracted and verified locally, disabled DT candidate compiled. Decode on our board is untested; firmware and binary are not distributed. [Primary MFCv13 source](https://github.com/omnipha/linux-samsung-s10-exynos9820/tree/f8041259983f16101087ac39fad4cf1fed0bd948). DECON patch2 linked with exact v9 ABI (111 CRC), no physical 1080×2280 switch; two signed PanVK packages acquired, Vulkan not tested on the phone. EQ15 packages prepared; Dolphin/Writer source awaits full build.

**Отдельная исправная донорская плата / Separate healthy donor board:** штатный Android 13: 50/50 образцов регистрации состояния, два цикла отключения/повторного подключения дока, подтверждены DFP host + sink, USB-питание, мышь и восстановление HDMI 1080p60. Это не доказательство работы без CC, нативного Linux/Windows USB/HDMI или повреждённой основной платы. / Stock Android 13: 50/50 state observation samples, two dock unplug/replug cycles, DFP host + sink, USB power, mouse and recovered 1080p60 HDMI confirmed. This is not evidence of operation without CC, native Linux/Windows USB/HDMI, or the damaged main board. [USB2 extcon candidate and passive report / кандидат и пассивная диагностика](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/7441d2559e9b2e1ef8fd73bc814beaf059c71701/usb/normal-dock-role-review-20261227): офлайн 6 fixture-тестов, не активирован / 6 offline fixture tests, not activated.

## Linux / Линукс

| Milestone / Этап | State / Статус | Evidence / подтверждение и ограничения |
|---|---|---|
| KDE / native Arch boot | 🟩 | Рабочий стол и вход подтверждены / desktop and login observed |
| Touch, display and brightness / касания, базовый вывод и яркость | 🟩 | Базовые касания и OLED работают; владелец отдельно подтвердил регулировку яркости в нашей сборке. DECON отмечен ниже; полный диапазон яркости не измерен / Basic touch and OLED work; owner confirmed brightness adjustment on our build. DECON noted below; full brightness range not measured. |
| Panfrost / базовое GPU-ускорение | 🟩 | Device report shows Panfrost/OpenGL ES 3.1; Vulkan and complete load scores unverified / Отчёт устройства показывает Panfrost/OpenGL ES 3.1; Vulkan и полный нагрузочный тест ещё не подтверждены. |
| Manual rotation / ручной поворот | 🟩 | Поворот и сохранение ориентации подтверждены / Rotation and persistence of orientation confirmed. |
| Bluetooth discovery / поиск Bluetooth | 🟩 | Сканирование устройств; pairing ещё отдельно / Device discovery; pairing remains separate. |
| Basic charging / обычная зарядка | 🟩 | Обычная зарядка наблюдалась; не AFC/PD / Ordinary charging observed; not AFC/PD. |
| v9 integrated Image + initramfs / объединённый образ | 🟩 | Linux v9 successfully reached KDE via restored U-Boot; 24 ELF modules / 1400 CRC are build evidence / Linux v9 успешно дошёл до KDE через восстановленный U-Boot; 24 ELF-модуля / 1400 CRC — подтверждение сборки. |
| Display DECON + modes / дисплей и режимы | 🟩 | Native DECON active according to device report; user observed no ripple and quicker rendering; mode switching remains unverified / Нативный DECON активен по отчёту устройства; пользователь отметил отсутствие ряби и ускорение отрисовки; переключение режимов ещё не подтверждено. |
| Accelerometer / акселерометр и автоповорот | 🟩 | Corrected auto-rotation confirmed in second physical P/W/L; earlier 180° defect superseded / Во втором P/W/L подтверждён корректный автоповорот; прежняя ошибка 180° исправлена. |
| CPU/GPU measured load / измерение нагрузки | 🟦 | CPU6/trip2 cooling binding confirmed in device report; full stress and measured FPS not completed, GPU maximum/702/754/806 MHz unverified / Привязка охлаждения CPU6/trip2 подтверждена отчётом устройства; полный стресс-тест и измерение FPS не завершены, максимальная частота GPU и 702/754/806 МГц не подтверждены. |
| KWin touch, cutout & keyboard / сенсор, камера и клавиатура | 🟨 | At 225% scale UI issues remain; v9 global mouse emulation broke existing native touch scroll; user confirmed failure. Emulation disabled, native Dolphin actions retained; KWin 3.2 retry #7 SUCCESS, exact install readback 2309/2309 (0 altered); fixed opt-in enabled, gesture runtime pending / При масштабе 225% остаются UI-проблемы; глобальная эмуляция мыши v9 нарушила нативную прокрутку; пользователь подтвердил отказ. Эмуляция отключена, штатные действия Dolphin сохранены; KWin 3.2 повтор №7 SUCCESS, установка и readback 2309/2309 (0 изменений); исправленный opt-in включён, поведение жестов ожидает проверки. |
| Audio / полноценный звук | 🟨 | v9 output still very quiet. Next conditional profile and initial 50% prepared; no new loudness or stereo PASS / Звук v9 всё ещё тихий. Подготовлены условный профиль и начальные 50%; новый PASS по громкости и стерео отсутствует. |
| Wi-Fi BCM4375 / беспроводная сеть | 🟩 | Semco physical scan/connection, measured 240.8/169.61 Mb/s download/upload, link 260 Mb/s. Murata pending / Semco: поиск и подключение, измерено 240,8/169,61 Мбит/с, соединение 260 Мбит/с. Murata ещё не проверена. |
| Quiet boot/shutdown branding / тихая загрузка и выключение | 🟨 | Logo appeared between textual console output; quiet boot and shutdown not achieved; Plymouth debug removed in next configuration / Логотип между строками консоли; тихая загрузка/выключение не достигнуты; debug Plymouth удалён в следующей конфигурации. |

## Windows ARM64 and dual boot / двойная загрузка

| Milestone / Этап | State / Статус | Evidence / подтверждение и ограничения |
|---|---|---|
| UEFI/GOP start / запуск | 🟩 | Историческая аппаратная проверка, не №116 / Historical hardware check, not #116. |
| UFS + ESP reads in UEFI / чтение | 🟩 | Аппаратно читаются; не Windows native UFS / Hardware reads confirmed; not native UFS in Windows. |
| Signed Microsoft BootMgr EFI preflight / предварительная проверка | 🟩 | Earlier LoadImage/LoadedImage/Unload and second physical EFI admission; not Windows kernel / Ранее LoadImage/LoadedImage/Unload и допуск EFI во втором аппаратном тесте; ядро не запущено. |
| Windows 23H2 image / образ, ~50 GB | 🟩 | Physical #41 image write 47/47 chunks and full SHA-256 match; data placement only, no Windows start / Запись образа #41: 47/47 участков и полный SHA-256 совпали; лишь размещение данных, не запуск Windows. |
| UEFI #120 BOOT readback / обратное чтение | 🟩 | Exact historical BOOT readback PASS only. Actual device failed before menu in SecurityStubDxe; verified U-Boot restored / Только историческое точное совпадение BOOT. Устройство остановилось в SecurityStubDxe до меню; восстановлен проверенный U-Boot. |
| UFS engineering driver and ACPI / драйвер и ACPI | 🟨 | WDK and standard handoff source checked offline; earlier 97 Windows-side fixture tests and 46 GIC/timer tests; r8 254/254 cumulative host checks inherited; new PnP observation actual WDK ARM64 compile-only RC0, separate 13-member COFF archive; StorPort lifetime review actual WDK ARM64 compile+link RC0 (analysis DLL only); FSYS1/PHY ACPI data-only review iasl RC0 + 4 ACPICA evaluations PASS; FSYS1 consumer WDK compile+link + separate host callback fixture PASS; shared provider logical core WDK compile+link + separate integrated simulated two-lease fixture PASS; ordinary gate observation WDK compile+link + separate simulated read fixture PASS; integrated preboot U-Boot/G973REV offline builds RC0 and 34+40 selector fixtures PASS; later separate WinPE check-only EFI app RC0 and 36+42 host cases PASS (78, not cumulative); current compact P/W admission review RC0 and 46+50 host cases PASS (96, not cumulative), staged for testing; no hardware runtime tests or native SYS integration, real platform owner or startup verified / WDK и штатный исходный код передачи владения проверены офлайн; ранее 97 Windows-тестов и 46 GIC/таймера; r8 — 254/254 суммарных унаследованных хостовых проверок; новый PnP-модуль скомпилирован WDK ARM64 RC0, отдельная библиотека 13 COFF-объектов; проверка жизненного цикла StorPort — WDK ARM64 компиляция+линковка RC0 (DLL анализа); ACPI FSYS1/PHY только данные, iasl RC0 + 4 проверки ACPICA PASS; потребитель FSYS1 WDK компиляция+линковка и отдельный хостовый fixture PASS; логическое ядро общего поставщика — WDK компиляция+линковка и отдельный интеграционный тест двух запросов с имитацией PASS; наблюдение тактирования — WDK компиляция+линковка и отдельный тест имитации чтения PASS; предзагрузочная интеграция U-Boot/G973REV — офлайн-сборки RC0 и 34+40 хостовых проверок PASS; следующая отдельная предварительная проверка WinPE — EFI RC0, 36+42 хостовых проверок PASS (78, не суммарно); текущий compact P/W — RC0 и 46+50 PASS (96, не суммарно), размещён для проверки; новых аппаратных runtime-тестов нет; SYS, реальный владелец контроллера и нативный запуск не подтверждены. |
| Equal Linux/Windows partitions / равные разделы | 🟩 | Linux 49,999,249,408 B, Windows 50,000,297,984 B; 39 other entries preserved byte-exact, both header/entry CRC PASS. Metadata verified; image written and readback PASS; OS boot pending / Linux 49 999 249 408 Б, Windows 50 000 297 984 Б; остальные 39 записей сохранены побайтно, CRC обоих заголовков и записей PASS. Метаданные проверены; образ записан и считан обратно, запуск ОС ожидается. |
| Common boot selection / общее меню и передача управления | 🟥 | #120 fatal before menu; no R120 pair. BCD bytes verified, but common runtime route failed. #121 readback exact; device progressed beyond SecurityStubDxe but faulted in UfsDxe before menu; no R121 pair and no OS launch / №120 — фатальная ошибка до меню, пары R120 нет. BCD побайтно проверен, но общий маршрут не прошёл. №121 считан точно; устройство прошло SecurityStubDxe, но остановилось в UfsDxe до меню; пары R121 и запуска ОС нет. Later prior P/W/L selector responded; L reached v9 login, P checked LoadImage without boot, W owner/GIC unresolved. Redraw bug observed; corrected candidate offline only. / Позднее меню P/W/L реагировало: L дошёл до входа v9, P проверил LoadImage без запуска, W не подтвердил владельца/GIC. Известен дефект перерисовки, исправление только офлайн. Second physical P/W/L responded; L booted KDE, EFI admission and WinPE RAM lower-bound check only. No Windows native handoff. / Второй P/W/L реагирует, L загрузил KDE, допуск EFI и нижняя оценка RAM WinPE; нет нативной передачи управления Windows. |
| Windows kernel and desktop / ядро и рабочий стол | 🟥 | Нет подтверждённого запуска Windows / No confirmed Windows startup. |

## Version-by-version record / История контрольных точек

| Version / Версия | Offline result / Офлайн-результат | Hardware result / аппаратный результат и следующий этап |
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
| UEFI №120 | Full build 63 PE; structural BOOT PASS; corrected tag/persistence and decoder fixture PASS | Physical readback PASS, pre-menu SecurityStubDxe fatal; no R120 pair; restored verified U-Boot, Windows never booted |
| Linux v9 | integrated Image, initramfs and 24 modules; 1400/1400 CRC | KDE launch, Semco association, native DECON/Panfrost and improved rendering confirmed; gestures, audio and rotation failed |
| KWin CI run 4 | Historical build attempt | No compositor runtime deployment claim |
| UEFI №121 | Standard OneCrypto provider and verifier dependency, 63 PE, BOOT offline packaging PASS; R121 fixture PASS | BOOT physical prefix and partition readback exact; GPT/Recovery/BCD/WBM unchanged. Subsequent device attempt passed earlier SecurityStubDxe stage but failed in UfsDxe (translation fault) before menu; no R121 pair or OS launch |
| UEFI №122 | Full secure-enabled EDK2 compile RC0, 63 PE, 2 MiB FD, 11-source manifest exact; 36 UFS contract tests, 13 memory preflight, 13 selection and fixture PASS | Review only, not deployed or hardware-ready; same-boot DT/RAM, DMA/UFS Windows owner and normal EFI trust admission unresolved |
| Handoff review 27 Dec | 196/196 host tests, 64/64 archive hashes, full U-Boot RC0 (371 CC); GIC/timer 46 tests; StorPort 97 tests + 4096 alignment offsets | Review only, not deployed; real platform owner, native Windows cold init and common hardware launch remain unverified. [Source checkpoint](experiments/20261227-handoff-review/README.md) |
| KWin 3.2 | Initial HTTP 404 before compile; free retry #7 SUCCESS, source dc19fc1e, 62 ELF/2309 files, ABI match plus intended export | Package physically installed and read back 2309/2309, 0 changed, 63 dependencies; fixed opt-in enabled; no gesture runtime result |
| KWin CI run 5 | Full compile and artifact; signed clone install and rollback PASS; physical install integrity PASS, opt-in defaults off | No compositor runtime deployment claim |

Further evidence: [UEFI history](HISTORY.md), [#116](versions/recovery-116-equal-prehandoff-offline/README.md), [Linux history and source](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/linux), [Linux v9](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/linux/native-kde-source/post-login-v9).

## Maintenance rule / Как обновлять

This ledger is the single manually maintained canonical source. For each new version, append a row with the exact source artifact link, date, build result, and corresponding observed hardware result (or pending). Edit the relevant milestone row only if evidence changes; recalculate each square by counting the table rows in its section, and mirror the same summary in both branch READMEs. If the denominator changes, document what milestone was added/removed. Never convert a compile PASS into a hardware PASS; record failures explicitly and link sanitized evidence. Keep historical versions and earlier failed results.

Для каждой версии дописываем строку и ссылку на исходники/проверку, меняем только подтверждённые в матрице статусы, пересчитываем квадраты и числитель/знаменатель по строкам. История не переписывается. Не публикуются личные логи, OEM blobs, ключи, реальные идентификаторы устройств или заводские разделы.

## 26.12.2026 — staged checkpoint / Подготовленный комплект

Linux v9: matching 24 modules and boot files are physically staged; separate Wi-Fi A/B profiles have 6/6 staged checks, both inactive. Protected ESP content (214 files) remained unchanged. This is placement/readback evidence, not successful driver initialization or a new boot. #117–119 full BOOT built offline; #119 qualified BCD 5/5 independent offline checks. KWin ARM64 full compile and artifact succeeded; signed clone install/rollback and physical package integrity passed, gesture runtime not tested. GPT geometry, Windows image bytes and #120 BOOT bytes are physically verified; Windows boot remains unconfirmed. Green rows identify these specific storage/metadata checks only, not OS runtime.

## Source checkpoints / Исходные контрольные точки
[117](versions/recovery-117-common-offline) · [118](versions/recovery-118-semco-offline) · [119](versions/recovery-119-qualified-bcd-offline). Device-bound profiles and generated payload headers omitted. Windows startup remains unconfirmed.

## №120 — trace gate correction / Исправление журнала

Source-only [checkpoint](versions/recovery-120-trace-gate-offline): #119's invalid bounded trace event tags found before installation; corrected namespace 200–205, R120 report prefix, offline source and persistence/decoder tests PASS. Full BOOT 2,465,792 bytes / 63 PE verified. BCD/GPT/WBM/v9 Semco unchanged. Physical write/readback PASS; no hardware boot proof.

## Final physical kit — recorded and verified / Записанный комплект

**Комплект большого прогона физически записан, тесты загрузки впереди.** Windows #41: 50,000,297,984 байт, 47/47 участков и полный SHA-256 совпали. Разметка 50/50 сохранена, Linux ext4 расширен до 49,999,249,408 байт. Канонический BCD проверен, остальные 215 файлов ESP неизменны. BOOT №120 (2,465,792 байт) и полный раздел совпали с ожидаемыми данными; Recovery полностью неизменён. KWin launcher (3 файла) и merged sensor audit (7/7) staged, экспериментальные opt-in выключены. Телефон остаётся в TWRP, перезагрузки не было. Оба запуска ОС по новой схеме ещё предстоит проверить; штатное владение UFS в Windows и стандартный EFI admission Linux не подтверждены.

[Sanitized physical readback ledger](versions/recovery-120-trace-gate-offline/final-physical-kit-receipt.json). Green = exact named hardware/storage milestone, not a boot or functional Windows PASS.

## Clean historical baseline builder audit / Аудит исторического сборщика — 26.12.2026

The locked cf43 Linux / dec4927b U-Boot baseline is separate from the historical 26 Dec v9/#120 physical kit. Signed Arch base and 594/594 packages verified, source 32/32 exact Git blobs. Clean kernel compile with 22/22 modules PASS; reference Image differs in 95 bytes, fully accounted for by build IDs, timestamp and initramfs epoch metadata (not bit-identical). Local offline U-Boot clean compile PASS; reference Android BOOT differs in 29 bytes: build date, FIT timestamp and derived header hash (not bit-identical). Optional fixed-metadata source-only proposal and focused fixture tests PASS; independent second full build and compat-vDSO target not run. Full isolated rootfs transaction deferred due to disk capacity; no hardware acceptance claim and no changes to original builder. [Public source/proof review](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/linux/builder/reviews/clean-baseline-20261226).


## 27.12.2026 — post-test checkpoint / Результаты испытаний

**27.12.2026 — фактический результат испытания:** №120 был записан и прошёл побайтовую проверку, но на телефоне произошла фатальная ошибка SecurityStubDxe до общего меню. Пара R120 TXT/BIN не появилась. Восстановлен проверенный U-Boot; Linux v9 загрузился, Semco Wi-Fi обнаружил сети и подключился (подтверждено пользователем), DECON и Panfrost активны по отчёту, рябь отсутствует и скорость выше по наблюдению пользователя. Привязка CPU6/trip2 подтверждена; полноценный нагрузочный тест и смена разрешения ещё не подтверждены. Автоповорот, полноценная громкость и глобальные жесты не прошли; логотип отображается между видимыми техническими строками. Раздел Windows #41 (~50 GB) сохранён, Windows ни разу не запущена. №121 со штатным криптопровайдером собран (63 PE), физически записан с точным readback префикса BOOT и всего раздела. Recovery, GPT, Windows BCD/WBM неизменны. Последующий запуск №121 прошёл ранее падавший этап SecurityStubDxe, но остановился до общего меню с фатальной ошибкой трансляции адреса в UfsDxe; R121 не появились. Ни Linux, ни Windows через №121 не запустились. Сохраняем обе файловые системы и ранее работающий Linux; следующий шаг — полный чек цепочки загрузки по этапам, а не повторная запись вслепую.

**Следующие исправления (не аппаратный PASS):** физически проверены конфигурации отключения глобальной эмуляции мыши при сохранении двойного открытия Dolphin и защитного отступа, штатные действия Dolphin, переустановка подписанного пакета датчиков и ограниченный по версии запуск модуля, начальная громкость 50% и условный аудиопрофиль BLS, отключение экранного debug Plymouth. KWin 3.2: первый бесплатный CI остановился на HTTP 404 до компиляции; это не ошибка исходного кода. Повторный бесплатный [CI №7, запуск 52013862223](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/actions/runs/52013862223) завершён SUCCESS (исходники dc19fc1e; артефакт 5ba4e713…), 62 ELF / 2309 файлов, ABI совместим с предыдущим и включает запланированный экспорт. Пакет установлен на телефон и считан заново: 2309/2309, 0 изменённых, 63 зависимости проверены; политика и отпечатки строгой проверки подписей восстановлены. Исправленный opt-in включён. Поведение жестов, клавиатуры и прокрутки ещё предстоит проверить в общей сессии.


**27.12.2026 — №122, только офлайн-проверка:** полный контроль TWRP: GPT и Recovery без изменений; ESP — 218 файлов, 3 ожидаемых различия; Linux ext4 e2fsck RC0; повторная полная проверка SHA-256 Windows #41 (~50 GB) совпала. Отдельная EDK2-сборка со штатной проверкой образов завершена RC0 (63 PE, FD 2 MiB), 11 исходных файлов сверены после сборки. Тесты UFS/board selector/bounded errors/BlockIO — 36; memory preflight — 13; explicit selection — 13 и fixture PASS. Это офлайн-проверки контрактов, не аппаратный результат. №122 не записан и не готов к аппаратному тесту: остаются подтверждение DT/RAM в одной загрузке, DMA/UFS ownership Windows и штатное EFI admission.


### English: 27 December device and engineering checkpoints

- #120 was written and read back byte-for-byte, but the phone encountered a fatal SecurityStubDxe error before the common menu; the R120 TXT/BIN pair did not appear. Verified U-Boot was restored. Linux v9 reached KDE, the user confirmed Semco Wi-Fi discovery and connection, and the device report confirmed active DECON and Panfrost. The user observed no ripple and faster rendering. CPU6/trip2 binding is confirmed; full stress testing and resolution switching are not. Auto-rotation, adequate volume and global gestures failed. The logo appeared between visible diagnostic lines. Windows #41 (~50 GB) remains intact, and Windows has never started.
- #121 with the standard crypto provider was built (63 PE), written and exactly read back. Recovery, GPT, BCD/WBM remained unchanged. It passed the earlier failing SecurityStubDxe stage but stopped with a fatal UfsDxe address-translation fault before the common menu; no R121 pair or OS launch. Both file systems and the earlier working Linux are retained. The next step is a complete stage-by-stage boot-chain audit, not another blind write.
- Follow-up fixes are not hardware acceptance: physical configuration readback verified disabling global mouse emulation while preserving Dolphin double-click and camera safe-area settings, native Dolphin actions, signed sensor package reinstallation and version-limited module loading, initial audio volume 50% and conditional BLS profile, and disabling on-screen Plymouth debug. KWin 3.2 first free CI attempt stopped at HTTP 404 before compile, not a source error. Retry #7 succeeded (source dc19fc1e; artifact 5ba4e713…), 62 ELF / 2309 files, compatible ABI and intended export. Installation/readback 2309/2309, 0 altered, 63 dependencies checked; strict signature policy and fingerprints restored. Fixed opt-in enabled; gestures, keyboard and scroll require runtime validation.
- #122 is offline review only: complete TWRP audit found GPT and Recovery unchanged; ESP 218 files, 3 expected differences, Linux ext4 e2fsck RC0, full Windows #41 SHA-256 matched again. Separate EDK2 build with standard image verification returned RC0 (63 PE, FD 2 MiB); 11 source files verified after build. UFS/board selector/bounded errors/BlockIO tests: 36; memory preflight: 13; explicit selection: 13 plus fixture PASS. These are offline contract tests; #122 was not deployed or hardware-ready. Same-boot DT/RAM confirmation, Windows DMA/UFS ownership and normal EFI admission remain unresolved.

### Русский: контрольные точки 26 декабря

Историческая контрольная точка v9: согласованные 24 модуля и загрузочные файлы размещены, Wi-Fi A/B — 6/6 проверок размещения, оба профиля были неактивны; 214 защищённых файлов ESP неизменны. Это только размещение и чтение, а не инициализация драйверов. №117–119 — полные офлайн-сборки BOOT; №119 — 5/5 независимых офлайн-проверок BCD. KWin ARM64 собран, проверены установка и откат подписанного клона и целостность физической установки; жесты на устройстве ещё не проверялись. Разметка GPT, образ Windows и BOOT №120 считаны обратно. Зелёный цвет здесь означает только конкретные проверки хранилища и метаданных.

№120 исправила обнаруженные до установки некорректные идентификаторы событий журнала №119; офлайн-проверки исходников, сохранения и декодирования пройдены. BOOT 2 465 792 Б / 63 PE проверен; BCD/GPT/WBM/v9 Semco неизменны. Физическая запись и чтение PASS; запуск не доказан.

Исторический сборщик cf43 Linux / dec4927b U-Boot отличается от комплекта v9/№120. Подписанная база Arch и 594/594 пакета проверены, 32/32 исходных Git-объекта точны. Чистая сборка ядра и 22/22 модуля PASS; 95 байт отличия Image объяснены build-ID, временем и метаданными initramfs (побайтного совпадения нет). Чистая локальная сборка U-Boot PASS; 29 байт отличия Android BOOT объяснены датой, временем FIT и хешем заголовка. Предложение фиксации метаданных и тесты на моделях PASS; второй полный прогон и compat-vDSO не выполнены. Полная изолированная транзакция rootfs отложена из-за вместимости диска. Исходный сборщик не изменён; аппаратного PASS нет.


## 27.12.2026 — Native UFS r4–r7 / Нативный UFS r4–r7 (offline review)

- 229/229 cumulative host fixture checks (27 new NOP transport checks; coordinator 22 rerun), 11 ARM64 COFF archive members. Windows storage initialization remains a source-only review: platform owner, native SYS integration and hardware startup are not confirmed.
- 229/229 суммарных проверок на имитации (27 новых NOP, повторно 22 проверки координатора), 11 ARM64 COFF-объектов. Штатный владелец контроллера, интеграция SYS и аппаратный запуск не подтверждены.
- [Source / Исходники](experiments/20261227-native-ufs-r4-r7/README.md).


## Проверенный вход для разработчиков / Verified developer entry

[START-HERE](START-HERE.md) · [Bootstrap test checkpoint](build/verified-checkpoint.md) · [4PDA project thread / тема проекта](https://4pda.to/forum/index.php?showtopic=1132543). Проверены 5 групп хостовых тестов и обе закреплённые ветки; это проверка исходников и инструментов, не установка или запуск Windows. / Five host-test groups and both pinned branches checked; source/toolchain evidence only, not Windows installation or boot.


## 27.12.2026 — Native UFS r8 / Нативный UFS r8

25 new standard INQUIRY host fixture checks (22 coordinator and 27 NOP rerun), 254 cumulative, actual WDK ARM64 compile, 12 COFF library members. No sector/media transfer, no installable SYS, no verified actual platform owner or Windows boot. / 25 новых проверок стандартного INQUIRY, суммарно 254; WDK ARM64 компиляция, 12 COFF-объектов. Запуска Windows, нативного владельца и установочного SYS нет.
[Source / Исходники](experiments/20261227-native-ufs-r8/README.md).


## 27.12.2026 — Native UFS r8 PnP observation / Наблюдение ресурсов PnP

[Source-only review / Исходники](experiments/20261227-native-ufs-r8-pnp-review/README.md). Actual WDK ARM64 compile-only RC0 (0xAA64, 1,031-byte object), separate 13-object COFF archive; 254/254 host fixtures inherited from r8 only. No new runtime tests, platform owner, linked SYS or Windows start. / Компиляция с WDK ARM64 RC0 (0xAA64, объект 1 031 Б), отдельная библиотека 13 COFF-объектов; 254/254 хостовых проверок унаследованы из r8. Новых runtime-тестов, владельца контроллера, связанного SYS и запуска Windows нет.


## 27.12.2026 — Native UFS r8 resource lifetime / Жизненный цикл ресурса StorPort

[Source-only review / Исходники](experiments/20261227-native-ufs-r8-resource-lifetime-review/README.md). Actual WDK ARM64 compile+link RC0, 1.07s, 7,680-byte analysis DLL with entrypoint zero; not SYS or activation. 254/254 host fixtures inherited from r8 only; no new runtime or device tests, real owner or Windows start. / Компиляция и линковка WDK ARM64 RC0 за 1,07 с, DLL анализа 7 680 Б без точки входа; не SYS и не активация. 254/254 хостовых проверок унаследованы из r8; новых runtime/аппаратных тестов, реального владельца и запуска Windows нет.


## 27.12.2026 — FSYS1 / PHY ACPI data-only review / Проверка данных ACPI FSYS1 и PHY

[Source-only review / Исходники](experiments/20261227-acpi-fsys1-phy-data-review/README.md). iasl -we RC0, zero warnings, 89-byte local AML; 4 actual ACPICA evaluations PASS, UFS review _STA=0, FSYS1 CMU does not overlap UFS, PHY already present in existing UFS _CRS; no second assignment. No device enumeration, owner, power service or hardware execution. / iasl -we RC0, без предупреждений, локальный AML 89 Б; 4 проверки ACPICA PASS, UFS review _STA=0, CMU не пересекается с UFS, PHY уже в существующем UFS _CRS, повторной выдачи нет. Нет перечисления устройств, владельца, службы питания или аппаратного запуска.


## 27.12.2026 — FSYS1 clock consumer review / Проверка потребителя тактирования FSYS1

[Source-only GPL-2.0-only review / Исходники](experiments/20261227-fsys1-clock-consumer-review/README.md). Actual WDK ARM64 compile+link RC0 and separate host callback fixture PASS (1.58s); review-only DLL 2,560 B. The 254/254 earlier r8 host fixtures retain their own count. No actual FSYS1/CMU_TOP provider, rail service, linked SYS, real hardware execution or Windows boot. / Реальные компиляция+линковка WDK ARM64 RC0 и отдельный хостовый fixture PASS (1,58 с); DLL анализа 2 560 Б. Предыдущие 254/254 проверок r8 учитываются отдельно. Реальный поставщик FSYS1/CMU_TOP, служба питания, связанный SYS, аппаратный запуск и Windows не подтверждены.


## 27.12.2026 — FSYS1 shared provider core / Логическое ядро общего поставщика FSYS1

[Source-only GPL-2.0-only review / Исходники](experiments/20261227-fsys1-shared-provider-review/README.md). Actual WDK ARM64 compile+link and separate integrated host fixture with two simultaneous consumer leases and simulated backend RC0 (1.856s); review DLL 2,560 B, no entrypoint. Earlier 254/254 r8 checks retain their own count. No real shared clock backend, owner, rail service, SYS or Windows boot. / Реальные компиляция+линковка WDK ARM64 и отдельный интеграционный хостовый тест двух запросов с имитацией RC0 (1,856 с); DLL анализа 2 560 Б без точки входа. Прежние 254/254 проверок r8 учитываются отдельно. Реальный backend, владелец, питание, SYS и Windows не подтверждены.


## 27.12.2026 — FSYS1 ordinary gate observation / Наблюдение состояния тактирования FSYS1

[Source-only GPL-2.0-only review / Исходники](experiments/20261227-fsys1-gate-observation-review/README.md). Actual WDK ARM64 compile+link and independent simulated read host fixture RC0 (3.083s); read-only three known observations, no mode writes, not a gate-acquisition backend, no actual owner/SYS/Windows start. Earlier 254/254 r8 checks retain their own count. / Реальные компиляция+линковка WDK ARM64 и отдельный тест имитации чтения RC0 (3,083 с); только три известных наблюдения, без записи режима, не backend получения тактирования, нет владельца/SYS/запуска Windows. Предыдущие 254/254 проверок r8 учитываются отдельно.


## 27.12.2026 — Integrated preboot FSYS1 observation / Интеграция предзагрузочного наблюдения FSYS1

[Source additions and minimal diffs / Исходники и изменения](experiments/20261227-fsys1-preboot-integrated-review/README.md). Full U-Boot ARM64 link RC0 4.294s, ordinary BOOT v0 structural check, unchanged config/DTB/EBS source; G973REV ARM64 PE build RC0 4.378s, 34+40 separate host selector cases PASS. Bounded silent observation only, actual manual/auto mode unknown, no hardware action, native Windows owner, SYS or launch. / Полная линковка U-Boot ARM64 RC0 (4,294 с), структурная проверка BOOT v0, прежние config/DTB/EBS; сборка G973REV ARM64 PE RC0 (4,378 с), 34+40 отдельных хостовых проверок селектора PASS. Только ограниченное тихое наблюдение, фактический ручной/автоматический режим неизвестен; нет аппаратных действий, нативного владельца Windows, SYS или запуска.


## 27.12.2026 — WinPE separate check-only review / Отдельная предварительная проверка WinPE

[Sanitized source review / Обезличенные исходники](experiments/20261227-winpe-separate-preflight-review/README.md). Local ARM64 EFI 18,944 B, RC0 5.34s; 36+42 host cases PASS (78 in this build vs prior 74), ordinary admission LoadImage/LoadedImage/UnloadImage only; new correct-stage and wrong-extent cases passed. No StartImage, WinPE boot or WIM loading, no native owner, ACPI/GIC handoff still unverified; 254 inherited UFS r8 checks unchanged. / Локальный EFI ARM64 18 944 Б, RC0 5,34 с; 36+42 хостовых проверок PASS (78 против прежних 74), только штатные LoadImage/LoadedImage/UnloadImage. Проверки точной области и неверных границ пройдены. Без StartImage, запуска WinPE и загрузки WIM; владелец и передача ACPI/GIC не подтверждены; 254 прежних проверок UFS r8 без изменений. Public excerpts replace private values; not exact compiled source. / Публичные выдержки заменяют частные значения, не являются точным собранным исходником.


## 27.12.2026 — Physical P/W/L selector and redraw review / Аппаратное меню P/W/L и исправление перерисовки


**Prior physical selector / Предыдущий аппаратный тест меню:** P/W/L responded in the earlier selector, duplicate redraw observed. P accepted BootMgr via normal LoadImage only (largest conventional RAM ~498 MiB; then-current WIM+SDI above the lower-bound capacity, ACPI absent); W recognized expected partitions but lacks verified GIC/platform owner; L reached Linux v9 login, sensor orientation wrong by 180°. New isolated [redraw correction](experiments/20261227-g973f-selector-redraw-review/README.md) compiled RC0, 78 host cases PASS; not yet physically verified. No Windows or WinPE boot. / P/W/L работают в прежнем меню, наблюдалась дублирующаяся перерисовка. P — LoadImage без запуска, крупнейший непрерывный диапазон обычной RAM около 498 МиБ, тогдашние WIM+SDI превышали нижнюю оценку вместимости, ACPI отсутствовала; W распознаёт разделы, но не подтверждены GIC/владелец; L дошёл до входа v9, ошибка ориентации датчика 180°. Новое [исправление перерисовки](experiments/20261227-g973f-selector-redraw-review/README.md) скомпилировано RC0, 78 хостовых проверок PASS; аппаратная проверка впереди. Windows и WinPE не запущены.

[Source review excerpts / Выдержки исходников](experiments/20261227-g973f-selector-redraw-review/README.md). Local ARM64 PE 19,456 B, RC0, 36+42 host cases (78 in corrected build, not cumulative); no new physical validation of ClearScreen correction. / Локальный ARM64 PE 19 456 Б, RC0, 36+42 хостовых проверок (78 в исправленной сборке, не суммарно); исправление ClearScreen ещё не проверено аппаратно.


## 27.12.2026 — ADK26100 compact P + W admission-status / Компактный P и допуск W


**Current test candidate / Текущий кандидат:** [ADK26100 compact P + W admission-status](experiments/20261227-adk26100-W-precheck-review/README.md) compiled RC0, 46+50=96 host cases PASS. Official serviced WIM 327,837,719 B gives ~191.5 MB theoretical headroom against earlier observed conventional descriptor; no actual WIM load/OS boot. Five matched files and menu physically staged, orientation udev rule installed; owner testing P/W/L, runtime result pending. / ADK26100 compact P + W собран RC0, 96 хостовых проверок PASS; официальный обслуженный WIM 327 837 719 Б даёт около 191,5 МБ теоретического запаса по прежнему дескриптору памяти, фактической загрузки WIM/ОС нет. Пять согласованных файлов и меню записаны, правило ориентации udev установлено; владелец тестирует P/W/L, аппаратные результаты ожидаются.

Normal W LoadImage/LoadedImage/UnloadImage status only, no new StartImage path or OS gate change. FS1 CCF reported prior 333125000 Hz, not measured and mode unknown. / W сообщает штатный LoadImage/LoadedImage/UnloadImage, нового пути StartImage и изменения допуска ОС нет. FS1 ранее сообщал CCF 333125000 Гц, не измерено и режим неизвестен. Tests 46+50=96 for this isolated build vs prior 78; 254 UFS r8 unchanged. / 46+50=96 тестов этой сборки против предыдущих 78; 254 UFS r8 без изменений.
