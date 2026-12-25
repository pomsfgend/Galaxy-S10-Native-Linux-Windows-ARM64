# Воспроизведение безопасных офлайн-тестов

Публикуемые компоненты — вычислительные модули без прямого обращения к контроллеру и без установки драйвера. Они работают с синтетическими входными данными и проверяют только алгоритмы.

В обычной среде C17 (Clang или GCC), из корня ветки:

```sh
cc -std=c17 -Wall -Wextra -O2 components/touch-parser/touch_core.c components/touch-parser/test_touch_core.c -o /tmp/g973f-touch-test
/tmp/g973f-touch-test
cc -std=c17 -Wall -Wextra -O2 components/battery-decoder/gauge.c components/battery-decoder/test_gauge.c -o /tmp/g973f-gauge-test
/tmp/g973f-gauge-test
```

Ожидаются строки тестов PASS. Это не аппаратная проверка или готовый Windows драйвер.

Для полноценного будущего Windows драйвера нужны официальный WDK ARM64, настоящий ресурсный контракт, поддерживаемый инструментарий KMDF/StorPort/SPB и проверка Microsoft ApiValidator/Inf2Cat/HLK с законно подписанным пакетом. Изоляция тестовых компонентов не заменяет эти требования.

Полный исходный снимок №111 в этом репозитории отсутствует; инструкции сборки BOOT будут добавлены после восстановления и проверки лицензий точной ревизии. Бинарные образы не включены.

## Дополнительный тест визуального компонента

```sh
cc -std=c17 -Wall -Wextra -O2 components/splash-player/splash_player.c components/splash-player/test_splash_player.c -o /tmp/g973f-splash-test
/tmp/g973f-splash-test
```

Проверяются синтетические кадры, остановка при ошибке/меню, длительность, отказ на повреждённом формате; нет аппаратной интеграции.

## Восстановленный визуальный компонент checkpoint 1700

Оригинальный шрифт и раскладка меню, точное восстановление SHA256, не сборка №111. Тест в каталоге компонента:

    cc -std=c17 -Wall -Wextra -Werror -O2 components/visual-layout-checkpoint-1700/diag_font.c components/visual-layout-checkpoint-1700/test_restored_visual.c -o /tmp/g973f-visual-test
    /tmp/g973f-visual-test

Фактически PASS в хостовом clang-19; это не подтверждает работу UEFI на устройстве.
