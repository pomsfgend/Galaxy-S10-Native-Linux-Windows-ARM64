# POCKETNEX v9 — предварительный проход мастера / Guided dry-run

**Экспериментальная программа подготовки, не установщик.** Windows пока не работает. Ни один этап записи на телефон не реализован; это модель будущей последовательности и интерфейса. `NEXT` не выдаёт разрешения на установку. Все аппаратные этапы, включая разметку и перезапуск, явно остаются невыполненными.

Запуск без подключённого телефона:

Windows:

```text
py -3 guided-plan-v9.py --interactive --audible --mock-geometry --report
py -3 test-guided-plan-v9.py
```

Linux:

```text
python3 guided-plan-v9.py --interactive --audible --mock-geometry --report
python3 test-guided-plan-v9.py
```

Параметры необязательны. `--interactive` останавливает симуляцию на инструкции, любое значение кроме точного `NEXT` прекращает просмотр. `--audible` включает только обычный системный звуковой сигнал/terminal BEL, если среда поддерживает, не меняет звук или mute. Текст остаётся видимым даже без звука. `--report` пишет JSON симуляции в новую обычную папку домашнего каталога ПК. `--mock-geometry` показывает синтетические проверки, не читает устройство.

11 этапов: PC/dependencies → source → pinned inputs → clean build → backup/owner → recovery identity → target/layout → separate consent → install → first boot → report. Готовые PC-only операции находятся в `beginner-v9.py`; чистый рецепт exact v9, реальный аппаратный допуск, запись и первый запуск ещё не проверены. Целевой план существующей сборки фиксирован: Linux около 50 ГБ и резерв Windows около 50 ГБ без автоматического растягивания. Проверочный образец 128 ГБ относится только к исторической конфигурации SM-G973F / beyond1lte / Exynos9820 / EUR OPEN 26; он не является разметкой для нового устройства. 512 ГБ того же G973F требует отдельного аппаратного подтверждения, варианты S10+/1 ТБ/12 ГБ не являются SM-G973F. Существующая геометрия, число/размер секторов, весь GPT, защищённые разделы, свободная ёмкость, разрешённая штатная загрузка и откат должны быть фактически подтверждены отдельно, до любых потенциально необратимых операций. Никаких LBA/команд разметки нет.

**English:** This is a dry-run only. Eleven stages show the proposed workflow, host operations and blocked physical gates; no device access or real installation is performed. A terminal beep is optional and does not change volume/mute. `NEXT` only views the next instruction, and `--report` stores simulation-only JSON. The mock checks the historical prepared exact-model 128 GB reference and fixed nominal 50 GB + 50 GB reservation; it never resizes partitions or grants install authorization. Larger capacity and different models require separate physical evidence; data-loss actions require prior verified backup/rollback and separate informed owner choice. No device write/repartition/reboot commands are defined.

Поддержка / support: [GitHub Issues](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/issues) · [@g2gb2b](https://t.me/g2gb2b). JSON хранит только этап/код и состояние симуляции, никуда автоматически не отправляется.
