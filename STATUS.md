# Windows ARM64 — 27.12.2026 14:26 МСК

[English](STATUS.en.md)

| Компонент | Состояние | Что проверяем дальше |
|---|---|---|
| P/W/L | 🟢 Меню и проверки P/W возвращаются; L запускает Linux v9. | Объединённый комплект и повтор. |
| Windows 11 Pro ARM64 23H2 | 🟡 Образ ~50 ГБ записан и считан обратно; EFI принял Boot Manager в диагностике. | Корректная передача управления ядру и рабочий стол. |
| WinPE | 🟡 Проверка EFI и оценка памяти, без запуска WIM или ядра. | Проверить готовность среды и загрузку на плате. |
| UFS / ACPI / GIC / таймер | 🔵 Исходники и тесты компонентов существуют; UFS не доказан под Windows. | Штатное принятие накопителя ОС, корректные ACPI и прерывания. |

## Собрано, но ещё не подтверждено на телефоне

- [Mu №123](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/main/build/mu123-reproducibility-review-20261227/README.md): полная сборка RC0, 63 ARM64 PE; полный образ не подтверждён запуском. Следующий согласованный кандидат таймера сейчас собирается.
- UFS R9: 49 офлайн-проверок по отчёту разработки; полноценного драйвера с реальным владельцем UFS под Windows не подтверждено. Публичный [предшествующий исходник R8](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/main/experiments/20261227-native-ufs-r8) не выдаётся за R9.

[Хронология](docs/wiki/Version-History.md) · [Полный предшествующий отчёт](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/3150d491c53babf2c3541372d21eadb278015f91/STATUS.md).
