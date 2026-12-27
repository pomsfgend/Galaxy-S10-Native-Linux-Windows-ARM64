# План Linux

1. Проверить подлинный rootfs — готово.
2. Распаковать rootfs с метаданными — готово.
3. Подготовить обычный ext4 и проверить целостность/ACL/xattr — готово.
4. Получить все пакеты KDE по размерам — готово.
5. Проверить все подписи и контрольные суммы — готово.
6. Штатное устранение конфликта зависимостей выполнено; обычная установка KDE в изолированной ARM64-среде запущена, итоговые версии пакетов ещё не подтверждены — в работе.
7. Проверить точный kernel archive, DTB и модули beyond1lte — архив проверен.
8. Восстановить и проверить обычную совместимую цепочку BOOT/initramfs с нативным UFS; не считать RAM-only smoke аппаратной загрузкой.
9. После подтверждения подготовить перенос только на согласованный раздел телефона.
10. Проверить загрузку, накопитель, базовые устройства, рабочий стол KDE и стабильность на SM-G973F.

Проверки, исходники и физические результаты отделены друг от друга. Результаты для другой модели Galaxy S10 не подменяют проверку beyond1lte.

---

## English — Historical Linux roadmap

1. Verify authentic rootfs — done.
2. Extract rootfs with metadata — done.
3. Prepare ordinary ext4 and verify integrity/ACL/xattr — done.
4. Obtain all KDE packages matching expected sizes — done.
5. Verify all signatures and hashes — done.
6. Resolve dependency conflict by standard means; normal installation in an isolated ARM64 environment started, final package versions not yet verified — in progress at this historical stage.
7. Verify exact kernel archive, DTB and beyond1lte modules — archive verified.
8. Restore and validate an ordinary compatible BOOT/initramfs route with native UFS; RAM-only smoke is not hardware boot.
9. After confirmation prepare transfer to the agreed phone partition only.
10. Test boot, storage, basic devices, KDE desktop and stability on SM-G973F.

Checks, sources and physical results are kept separate. Results for another Galaxy S10 model do not substitute for beyond1lte validation. Consult [STATUS.md](STATUS.md) for subsequent device results.
