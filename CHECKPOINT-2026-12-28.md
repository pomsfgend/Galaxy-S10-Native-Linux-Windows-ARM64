# POCKETNEX — DriverLab HW2 checkpoint / контрольная точка

28 December 2026, 14:42 MSK. Experimental development only. No installation or hardware test was performed for this checkpoint. The stable Linux v9 branch and existing device data remain unchanged.

## Reproducible source and CI

- Target: SM-G973F (beyond1lte), Exynos 9820, 128 GB / 8 GB test board.
- Exact source snapshot: [bb4cbd114e16d633c7aaa134c919748bd5ef1160](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/commit/bb4cbd114e16d633c7aaa134c919748bd5ef1160).
- Kernel baseline: 7.3.8-g973f-combined-g0860dabd419c-dirty; [initial combined build](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/actions/runs/52236281354), 46 ARM64 modules and 2450 checked imported CRCs. Do not mix kernel modules with v9.
- [HW2 extension CI](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/actions/runs/52284643926): SUCCESS; source 17f2f28151e744485b0ef74c1f5d1091fddbfa0e. Artifact 18044438723, g973f-hw2-extension-for-combined, 419058 bytes, SHA-256 `ea6d85720d197a42ca24ec2a2cdbc23107b36304acd32fcedddd2b2029207bbb`.
- [Native Arch Linux ARM KCM and clean mkinitcpio CI](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/actions/runs/52286571356): SUCCESS; artifact 18046111845, g973f-native-alarm-hw2, 15800405 bytes, SHA-256 `1956f5e4cae5d092ce030c04097c461bc23e45100e3989b3caca0ab2fc59d4be`. The job verified the signed ARM rootfs and public kernel, built the native package and initramfs, and successfully uploaded the artifact.
- CI artifacts have finite retention (90 days); this branch preserves the source and build recipe independently. No private device images, firmware dumps, personal files or third-party Windows binaries are included in this checkpoint.

## Статус разработки

| Направление | Подтверждённый этап |
|---|---|
| Датчики | BCM4773: отдельная ARM64-сборка для точного ядра; реальный автоповорот требует теста. |
| Камеры | Четыре таблицы S5K прошли проверку формата, тесты отвергли 16 394 усечённых варианта. Основная и фронтальная описаны в DTB; остальные не подтверждены. |
| KDE | Нативная сборка Arch Linux ARM прошла; 95 проверок помощника OTG и частот в тестовой файловой системе. |
| Initramfs | Новая сборка mkinitcpio завершена; полноценная загрузка телефона ещё не проверена. |
| Патчи | Два из шести кандидатов применяются чисто (SysMMU и MFC); четыре пересекаются с изменённым кодом, нужен отдельный обзор. |
| Windows/UEFI | Полная загрузка Windows/WinPE и полноценная линковка Mu не подтверждены. Диагностическое EFI и проверки ACPI — отдельные кандидаты, не релиз. |
| Модем | Отключён по умолчанию в экспериментальных профилях. |

Next: reconcile the remaining patches against the exact kernel, verify complete boot artifacts and runtime hardware tests, then evaluate Windows boot diagnostics. Keep experimental and stable builds separate.

## Additional verified completion — 14:41 MSK

- [Full HW2 kernel CI](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/actions/runs/52284350940): SUCCESS at 14:41:07 MSK, source eff0268ff7b4146d1c2a1f1a64f98a602192b424 (ancestor of the checkpoint snapshot). Full Image, modules, four independent board DTB profiles, ABI check and upload passed. Artifact 18047710271, `g973f-hw2-full-cp-off`, 32490925 bytes, SHA-256 `8c1ed719411f42eee33d53a6573b8f0e8c1f66f476539e4e3de4555f1ac5371e`.
- The full HW2 workflow exports `LOCALVERSION=-g973f-hw2`. The extension and native Arch/mkinitcpio workflows explicitly target `7.3.8-g973f-combined-g0860dabd419c-dirty`, and the latter outputs `initramfs-738-clean-no-private.img`. The two release lines are different; do not combine their modules/initramfs. A matched full HW2 initramfs and module tree must be prepared and verified separately. No device installation or actual hardware boot is established.

Independent archive verification: 17 ZIP members CRC PASS, 16/16 SHA256SUMS, exact kernel release `7.3.8-g973f-hw2-g0860dabd419c-dirty`; 58/58 ARM64 ELF modules with BTF and matching vermagic, 3086/3086 imported symbol CRCs. Image SHA256 `c5e158d610ee5ce9711b3b76e5ab0090cac631d39d081c6b5dfa2db10cde56b5`, modules archive SHA256 `785fdeb1c023ca66e8a66929f699fd1c2850797ec6602b2bb1edb9eca961d090`. New built modules include bcm4773_sensorhub, udl, uvcvideo and uvc. No matching full-HW2 initramfs yet.

Independent extension and ALARM archive verification: extension 11/11 SHA256, exact combined vermagic and 56/56 CRCs against combined Module.symvers (external module has no BTF); sensor/media-sensor DTBs byte-identical to full HW2. ALARM 9/9 SHA256; native package `g973f-settings-1.1-1-aarch64.pkg.tar.xz` 29200 B SHA256 `88ca82615ac8a7ca98fca1938d86403442fdbc47a52267931ebba2966e7a442c`; clean combined-only initramfs 15839555 B SHA256 `42843e49922ea1a4862970c57fb7d415860b2fed2bf7d52a145c8a5fea9e8446`. Early modules match the combined kernel. No private theme/firmware, no actual device runtime test.
