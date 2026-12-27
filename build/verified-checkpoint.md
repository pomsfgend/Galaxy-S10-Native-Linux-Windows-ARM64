# Проверка bootstrap / Bootstrap verification — 27.12.2026

Script SHA-256: `3f9ce4b34fba4f0db2abf3211a3b3a072447fdc26faa23bcacb7333f6864d7f4`. Fresh public git fetch, detached exact main b2a2840799ff2d6c3de6551b804b4174b57da334 and linux fb46bfb17a0563be0e4e51394cfd191371feb625. Ubuntu 24.04 WSL2, Python 3.12.3, Clang 19.1.1.

- PASS: touch parser, battery decoder, splash player, restored visual layout.
- PASS: integrated UFS coordinator 22 checks (rerun) + NOP 27 checks.
- PASS: Linux plan (594 packages), test-builder, test-adapters with regular sparse ext4 fixture, published status check.
- PASS: second bootstrap run reusing exact clean pinned checkouts.
- GCC with -Werror exposed an existing warning; default intentionally uses tested Clang 19.
- NOT TESTED: optional large fresh locked input download in this bootstrap, complete rootfs package transaction, phone installation/Windows desktop.

RU: Проверка проведена на чистом скачивании двух публичных веток и повторном запуске. Это не аппаратный прогон и не инструкция записи экспериментального образа.
