# Recovery and rollback principles

This is experimental software, not a universal firmware or recovery solution. No unverified partition layout, bootloader write, credential/security bypass, or other-model flashing recipe is published.

## Before testing
- Keep an independently recoverable current profile and verified backups of relevant data. Preserve existing recovery and working Linux entry.
- Verify exact model/revision, version-specific manifests and source provenance. Separate an offline candidate from a proven hardware result.
- Keep a clear recovery route using supported tools or documented vendor procedures. Do not make irreversible changes without an established recovery plan.

## If a test fails
1. Stop repetitive reboot cycles or competing changes. Note the last visible stage/error and selected profile.
2. If available, return through the existing known-good boot/recovery profile; avoid speculative modifications or other-device images.
3. Save relevant diagnostic summaries before retrying. Report the exact version, symptoms, and reproducible observation in an Issue after redaction.
4. Restore the last verified configuration only via an established version-specific documented method. If none exists, ask for assistance rather than improvising writes.

A successful backup checksum proves backup integrity, not a complete hardware recovery test. A source build or an image checksum also does not prove deployment safety. This page is guidance, not a step-by-step installation or bypass tutorial.

[Reporting guide](Logs-and-Reporting.md) · [Known version evidence](Version-History.md)


---

## Русский — восстановление и откат

Это экспериментальное ПО, а не универсальная прошивка или средство восстановления. Непроверенные схемы разделов, запись загрузчика, обход учётных данных/защит либо инструкции прошивки других моделей не публикуются.

### Перед тестированием

- Сохраните независимо восстанавливаемый текущий профиль и проверенные резервные копии нужных данных. Сохраните существующее recovery и рабочую запись Linux.
- Проверьте точную модель/ревизию, соответствующие версии манифесты и происхождение исходников. Отличайте офлайн-кандидат от аппаратно подтверждённого результата.
- Сохраните понятный маршрут восстановления через поддерживаемые инструменты или документированные процедуры производителя. Не выполняйте необратимые изменения без установленного плана восстановления.

### Если тест не прошёл

1. Прекратите повторяющиеся перезагрузки и конкурирующие изменения. Запишите последнюю видимую стадию/ошибку и выбранный профиль.
2. Если возможно, вернитесь через существующий проверенный профиль загрузки/recovery; избегайте предположительных изменений и образов других устройств.
3. Сохраните относящиеся к делу диагностические сводки перед повтором. Укажите точную версию, симптомы и воспроизводимое наблюдение в Issue после обезличивания.
4. Восстанавливайте последнюю проверенную конфигурацию только установленным документированным способом для соответствующей версии. Если его нет, обратитесь за помощью, а не импровизируйте запись.

Успешная контрольная сумма резервной копии подтверждает целостность копии, но не полный тест аппаратного восстановления. Сборка исходников или контрольная сумма образа также не подтверждают надёжность развёртывания. Это общие рекомендации, не пошаговый установщик или инструкция обхода.

