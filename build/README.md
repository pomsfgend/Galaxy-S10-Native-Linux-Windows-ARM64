# Сборка и быстрый старт / Build and quick start

## 1. Компьютер / Host

Recommended tested host: Ubuntu 24.04 x86-64 or Windows 10/11 with Ubuntu 24.04 on WSL2. For Windows driver development separately install Visual Studio and a matching Windows SDK/ARM64 WDK from [Microsoft](https://learn.microsoft.com/en-us/windows-hardware/drivers/download-the-wdk). Our native WDK reference was 10.0.26100.4204; this is not a request to change a working installation.

RU: На Windows установите WSL2 (если ещё не установлен) по [официальной инструкции Microsoft](https://learn.microsoft.com/en-us/windows/wsl/install). В PowerShell администратор:

```powershell
wsl --install -d Ubuntu-24.04
wsl -l -v
```

Перезапустите ПК, если это запросит установщик, завершите обычную начальную настройку Ubuntu. Для обычного Linux начните со следующего блока. / Restart if prompted and complete normal Ubuntu account setup. For native Linux start below.

В терминале Ubuntu / In Ubuntu terminal:

```bash
sudo apt update
sudo apt install git curl python3 clang-19 gnupg gpgv util-linux e2fsprogs
```

Подтверждённый компилятор — Clang 19. GCC не используется по умолчанию: проверка с -Werror выявила предупреждение в прежнем touch module. / The verified host compiler is Clang 19; GCC is not the default.

## 2. Один файл / Single-file bootstrap

Download [s10-bootstrap.py](s10-bootstrap.py) from this repository or use:

```bash
curl -fL https://raw.githubusercontent.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/main/build/s10-bootstrap.py -o s10-bootstrap.py
sha256sum s10-bootstrap.py
python3 s10-bootstrap.py
```

SHA-256 of the tested script / SHA-256 проверенного файла: `fd96c3fec600c3ae1f84ed1fff13e9046ea917f9886bf7e36c09c11cd5a64d84`.

Скрипт скачивает точные коммиты main и linux в новую рабочую папку `s10-build-workspace`, компилирует 5 групп хостовых тестов и проверяет Linux-сборщик. Повторный запуск поддерживает только чистые checkout этих же коммитов. Никаких действий с телефоном. / It fetches exact commits, compiles five host-test groups, and verifies the Linux builder. It only reuses clean pinned checkouts; no device operations.

Чтобы дополнительно скачать закреплённые входные файлы Linux / optional download of locked Linux inputs:

```bash
python3 s10-bootstrap.py --fetch-inputs
```

At least ~1.45 GB of package/base archive downloads, plus source/toolchain data and build outputs. Old pinned bytes may disappear upstream; the downloader checks hashes and signatures, and reports missing artifacts rather than choosing an unverified substitute. The optional bulk-download path was not part of this bootstrap verification; the existing builder's retained historical cache was previously verified.

## 3. Полная компиляция Linux / Full Linux build stages

```bash
cd s10-build-workspace/linux/linux-autobuilder
python3 builder.py plan
python3 builder.py check-inputs --cache ../../input-cache
python3 builder.py --help
python3 adapters.py --help
```

Use a dedicated Linux worker. U-Boot reference: AArch64 GCC 13.3 and normal C toolchain, make, bison, flex, libssl-dev, device-tree-compiler. Kernel reference: Clang/LLD 21.1.8, pahole 1.32 and matching AArch64 sysroot; exact package locks in `toolchain-locks/`. Additional rootfs stage needs a disposable ARM64 Linux VM / worker with systemd-nspawn, bsdtar (libarchive-tools), working ARM64 execution and normal metadata tooling. Keep substantial free disk space for sources, build outputs, cache and image. Read the verified [autobuilder](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/linux/linux-autobuilder) and [full build recipe and adapters](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/linux/linux-autobuilder/BUILD-RECIPE.md). Follow their exact input/output flags; never provide a device node. Kernel and U-Boot clean compile were independently confirmed in [baseline audit](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/linux/builder/reviews/clean-baseline-20261226). Full isolated rootfs and combined installation still pending.

RU: Не путайте рабочий исторический Linux с полным новым установщиком. Инструменты создают обычные локальные файлы; разделы телефона и подтверждённый маршрут загрузки отдельно проверяются перед выпуском.

## 4. Windows and firmware / Windows и UEFI

See [Windows source and toolchain](../windows/README.md) and [bootloader map](../bootloader/README.md). C/EFI/WDK component checkpoints are available; no supported automatic full Windows driver and OS installer is ready. Hardware use requires a version-specific guide: [installation](../docs/installation/README.md).
