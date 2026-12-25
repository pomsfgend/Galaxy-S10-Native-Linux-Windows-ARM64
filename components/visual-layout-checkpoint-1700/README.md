# Visual layout: recovered checkpoint 1700

Оригинальный вычислительный модуль проекта, архив G973F-DIAG53-offline-checkpoint-1700.zip, содержащий журналы прогонов №77 и №78. Восстановлено три файла из исторической частичной рабочей копии BootManagerLib; это **не точный код №111** и не готовый компонент прошивки.

| Точный восстановленный файл | Байты | SHA256 |
|---|---:|---|
| diag_font.c | 2523 | 4f2ac4de44f463e7524156b34865571c6455c9dff6d2de8f3d861c010ba3b34a |
| diag_font.h | 344 | f623f33d2a6acca91bc1ab3ae3f942f0e67a41c88f17fae7694d3dae1ed7b1c4 |
| menu_layout.h | 2585 | 65ae6cac7e7f9c5639634e63b29457cf3a013dc74b10ef4aa14e036de95aff79 |

Все три действительные контрольные суммы и размеры совпали с внутренним manifest.json. Шрифт — собственные компактные геометрические глифы 5×7, а не копия стороннего шрифта. Код работает исключительно с вызывающим буфером пикселей и текстовыми структурами, без UEFI или аппаратных операций. Лицензия оригинальной части определяется владельцем проекта, см. [LICENSES.md](../../LICENSES.md).

Отдельный тест test_restored_visual.c написан специально для восстановления, в исторический архив не входил. Он проверен на хосте clang-19, C17:

    cc -std=c17 -Wall -Wextra -Werror -O2 diag_font.c test_restored_visual.c -o visual-test
    ./visual-test

Фактический результат: PASS restored visual font/layout: synthetic pixels, bounds checks, menu fit. Это не аппаратный тест телефона. История и другие архивные доказательства: [SOURCE-RECOVERY.md](../../SOURCE-RECOVERY.md).
