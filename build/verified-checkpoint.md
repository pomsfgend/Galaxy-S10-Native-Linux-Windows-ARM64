# Проверка bootstrap / Bootstrap verification — 27.12.2026

Script SHA-256: `3f9ce4b34fba4f0db2abf3211a3b3a072447fdc26faa23bcacb7333f6864d7f4`. Fresh public git fetch, detached exact main b2a2840799ff2d6c3de6551b804b4174b57da334 and linux fb46bfb17a0563be0e4e51394cfd191371feb625. Ubuntu 24.04 WSL2, Python 3.12.3, Clang 19.1.1.

- PASS: touch parser, battery decoder, splash player, restored visual layout.
- PASS: integrated UFS coordinator 22 checks (rerun) + NOP 27 checks.
- PASS: Linux plan (594 packages), test-builder, test-adapters with regular sparse ext4 fixture, published status check.
- PASS: second bootstrap run reusing exact clean pinned checkouts.
- GCC with -Werror exposed an existing warning; default intentionally uses tested Clang 19.
- NOT TESTED: optional large fresh locked input download in this bootstrap, complete rootfs package transaction, phone installation/Windows desktop.

RU: Проверка проведена на чистом скачивании двух публичных веток и повторном запуске. Это не аппаратный прогон и не инструкция записи экспериментального образа.


## Повторная проверка после переименования / Verification after repository rename — 27.12.2026

- New canonical remote: `https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64.git`.
- New script SHA-256: `fd96c3fec600c3ae1f84ed1fff13e9046ea917f9886bf7e36c09c11cd5a64d84`; previous checksum above is the historical original script, not the current download.
- Fresh Ubuntu 24.04 WSL2 run fetched both exact original pinned commits (main `b2a2840799ff2d6c3de6551b804b4174b57da334`, linux `fb46bfb17a0563be0e4e51394cfd191371feb625`) from the new URL. RC0, all five host groups PASS, coordinator 22 + NOP 27 checks, Linux plan (594 packages), test-builder, test-adapters and historical status check PASS. No device action.
- RU: Повторная свежая загрузка обоих закреплённых коммитов уже по новому URL и пять групп хостовых тестов прошли; план Linux, два теста сборщика и проверка исторических счётчиков PASS. Предыдущий SHA сохраняется как исторический; новый SHA относится к текущему файлу. Не проверялись полная сборка rootfs, загрузка Windows и телефон.

- PASS: second run reusing the clean exact-pinned checkouts, all five groups and Linux checks RC0. / Повторный запуск в тех же чистых закреплённых checkout: пять групп и проверки Linux RC0.
