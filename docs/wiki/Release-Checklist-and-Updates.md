# Критерии готовности / Release checklist

[Canonical progress ledger](../../PROJECT-PROGRESS.md)

No release claim is made until hardware evidence exists. Research checkpoints are not end-user releases.

## Version checklist
- [ ] Exact version, upstream pins, target model/revision and source manifest.
- [ ] Clean reproducible build, correct architecture, module/DTB/initramfs and relevant package provenance.
- [ ] Offline tests and artifact hashes; verification outcomes and any failing case.
- [ ] Hardware test on exact model, recorded deployment status and actual boot results.
- [ ] Linux: working desktop, display, input, audio, Wi-Fi/BT, orientation, charging, measured performance and stability; record component statuses independently.
- [ ] Windows: conventional firmware/ACPI/UFS handoff, native kernel and desktop, core hardware checks. Boot of each OS through common selection and return path both verified.
- [ ] Known-good recovery route, logs and rollback documented and verified where possible.
- [ ] Clear operator guide for the exact release, licensing and redacted public evidence.

## How to update this Wiki
Append the new version to the canonical milestone ledger; link exact source/receipt. Record offline PASS/FAIL and hardware PASS/FAIL/PENDING separately. Recompute the color bars only from the fixed milestone rows, document denominator changes, and mirror the summary in both README branches and Home. Preserve version history and cite failures explicitly. Update the Wiki pages affected by the version; links should point to immutable evidence where available, with the ledger as the current authoritative status.

[Version history](Version-History.md) · [Release listing](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/releases) · [Contributions](Licensing-and-Contributions.md)


---

## Русский — критерии выпуска

Выпуск не объявляется без аппаратных доказательств. Исследовательские контрольные точки не являются выпусками для конечного пользователя.

### Чек-лист версии

- [ ] Точная версия, upstream-версии, целевые модель/ревизия и манифест исходников.
- [ ] Чистая воспроизводимая сборка, правильная архитектура, модули/DTB/initramfs и происхождение соответствующих пакетов.
- [ ] Офлайн-тесты и хеши артефактов; результаты проверки и любые неудачные случаи.
- [ ] Проверка на точной модели, зафиксированное состояние развёртывания и реальные результаты запуска.
- [ ] Linux: рабочий стол, дисплей, ввод, звук, Wi-Fi/BT, ориентация, зарядка, измеренная производительность и стабильность; каждый компонент оценивается отдельно.
- [ ] Windows: штатная передача управления firmware/ACPI/UFS, нативное ядро и рабочий стол, основные аппаратные проверки. Подтверждены запуск каждой ОС через общее меню выбора и обратный маршрут.
- [ ] Документированы и по возможности проверены маршрут восстановления, журналы и откат.
- [ ] Понятное руководство для точного выпуска, лицензии и обезличенные публичные доказательства.

### Как обновлять Wiki

Добавляйте новую версию в канонический журнал этапов, указывайте точные исходники и отчёт. Отдельно записывайте офлайн PASS/FAIL и аппаратные PASS/FAIL/PENDING. Пересчитывайте цветные полосы только по фиксированным строкам этапов, документируйте изменения знаменателя и отражайте сводку в README обеих веток и Home. Сохраняйте историю версий и явно указывайте неудачные тесты. Обновляйте затронутые Wiki-страницы; ссылки по возможности должны вести на неизменяемые доказательства, а журнал остаётся авторитетным источником текущего статуса.

