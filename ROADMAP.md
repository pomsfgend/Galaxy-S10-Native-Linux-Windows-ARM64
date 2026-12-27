# План Linux / Linux roadmap

## Current roadmap / Актуальный план — 27.12.2026

1. **Done / Готово:** authenticated package preparation, matching Linux rootfs/kernel and verified native v9 KDE login; Semco Wi-Fi scan/connect, DECON/Panfrost and OLED brightness control. / Подлинные пакеты, согласованные rootfs и ядро, нативный вход KDE v9; поиск сетей и подключение по Semco, DECON/Panfrost, регулировка яркости OLED.
2. **Pending / Предстоит:** combined hardware tests of the corrected touch/keyboard/225% UI, auto-rotation, audio level, quiet boot/shutdown, Bluetooth pairing, performance and native display modes. Murata is a separate comparison candidate; GPU maximum/overclock not confirmed. / Общая проверка исправленных жестов, клавиатуры и интерфейса при 225%, автоповорота, громкости, тихой загрузки/выключения, Bluetooth-подключения, производительности и нативных режимов. Murata — отдельный кандидат сравнения; максимум и разгон GPU не подтверждены.
3. **Pending / Предстоит:** common Linux/Windows boot selection and Windows kernel/desktop; Windows ~50 GB already written, isolated UFS 229/229 and ARM64 COFF library (11 objects) are offline evidence, not a Windows SYS or hardware owner. / Общий выбор ОС и ядро/рабочий стол Windows; раздел около 50 ГБ уже записан, UFS 229/229 и библиотека ARM64 COFF (11 объектов) — офлайн-доказательство, не готовый Windows SYS и не подтверждённый аппаратный владелец ресурса.
4. **Build / Сборка:** public bootstrap tested for both pinned branches and five host groups; independent full device installer remains pending. / Публичный bootstrap проверен для обеих закреплённых веток и пяти групп хостовых тестов; полноценный установщик остаётся впереди.

[Detailed evidence / Подробные результаты](STATUS.md).

## Historical roadmap / Исторический план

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
