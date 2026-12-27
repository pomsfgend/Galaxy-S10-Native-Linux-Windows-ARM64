# Первый тест на компьютере

[English](README.en.md)

Телефон не нужен. Вы получите две закреплённые версии исходников и результат сборки и запуска пяти групп проверок. Скрипт не устанавливает ОС и не прошивает устройство.

1. Используйте Ubuntu 24.04 x86-64. На Windows 10/11 подойдёт [Ubuntu 24.04 в WSL2](https://learn.microsoft.com/ru-ru/windows/wsl/install): из PowerShell `wsl --install -d Ubuntu-24.04`, дальнейшие команды выполняются **в терминале Ubuntu**.
2. Запустите блок ниже. Он скачает один небольшой файл из конкретного коммита, проверит его контрольную сумму **до запуска** и создаст рабочий каталог. Понадобится сеть. Не запускайте Python от root.

```bash
sudo apt update && sudo apt install git curl python3 clang-19 gnupg gpgv util-linux e2fsprogs
mkdir -p ~/s10-check && cd ~/s10-check
curl -fL https://raw.githubusercontent.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/3150d491c53babf2c3541372d21eadb278015f91/build/s10-bootstrap.py -o s10-bootstrap.py &&
printf '%s  %s\n' fd96c3fec600c3ae1f84ed1fff13e9046ea917f9886bf7e36c09c11cd5a64d84 s10-bootstrap.py | sha256sum -c - &&
python3 s10-bootstrap.py
```

3. Успех: последняя строка начинается с `PASS: published offline host tests`. Это тест на компьютере. Если видите `STOP:`, сохраните команду, версию ОС и первую содержательную ошибку, а не только последнюю строку; [сообщите результат](../REPORTING.md). Повтор допускается в чистом каталоге с теми же версиями, без удаления собственных изменений.
4. **Для разработчика:** перейти к плану сборки, не записывая разделы:

```bash
cd s10-build-workspace/linux/linux-autobuilder
python3 builder.py plan
python3 builder.py --help
python3 adapters.py --help
```

[Полный рецепт и параметры](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/linux/linux-autobuilder/BUILD-RECIPE.md) · [проверка исторической сборки ядра и U-Boot](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/linux/builder/reviews/clean-baseline-20261226) · [входные файлы Mu №123](mu123-reproducibility-review-20261227/README.md) · [запись проверки bootstrap](verified-checkpoint.md).

Для отдельной загрузки больших закреплённых файлов есть `python3 s10-bootstrap.py --fetch-inputs` (не менее ~1,45 ГБ плюс исходники и выходные файлы). Свежая доступность всех исторических файлов не гарантируется. Ядро исторического профиля требует Clang/LLD 21.1.8 и pahole 1.32, U-Boot — AArch64 GCC 13.3; не путайте эти инструменты с Clang 19 для тестов выше. Для сборки rootfs нужен отдельный ARM64-исполнитель. Для разработки Windows-драйвера: [WDK от Microsoft](https://learn.microsoft.com/windows-hardware/drivers/download-the-wdk). [Прежний полный рецепт](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/3150d491c53babf2c3541372d21eadb278015f91/build/README.md).
