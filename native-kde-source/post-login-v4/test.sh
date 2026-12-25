#!/usr/bin/env bash
# Keyboard-free, read-only hardware diagnostics; no package authentication is bypassed.
set -u
umask 077
cd "$HOME" || exit 1
D="$HOME/.s10-diagnostics"
R="$D/reports"
[[ -d "$D" && -d "$R" && ! -L "$D" && ! -L "$R" ]] || exit 1
log="$R/test-log.txt"
exec > >(tee "$log") 2>&1
echo
echo "=== Проверка Linux ==="
date
fail=0
if pacman -Q alsa-utils; then
    echo "ALSA Utils уже установлен."
else
    echo "ALSA Utils не установлен. Для его установки нужен пароль."
    echo "Без клавиатуры не запрашиваю пароль; обе диагностики продолжатся."
    echo "Позднее: sudo pacman -U /var/cache/pacman/pkg/alsa-utils-1.2.16-1-aarch64.pkg.tar.xz"
fi
audio="$R/audio-graphics-audit.txt"
if [[ -f "$D/audio-graphics-audit.sh" ]] ; then
    echo "1/3. Проверка звука и графики..."
    tmp=$(mktemp "$R/.audio-graphics-audit.XXXXXXXX")
    if [[ -n "$tmp" ]]; then
        sh "$D/audio-graphics-audit.sh" > "$tmp" 2>&1
        rc=$?
        if [[ -s "$tmp" ]]; then
            mv -f -- "$tmp" "$audio"
            echo "Отчёт: ~/.s10-diagnostics/reports/audio-graphics-audit.txt"
        else
            rm -f -- "$tmp"
            echo "Пустой результат первого отчёта."
            rc=1
        fi
        if (( rc != 0 )); then echo "Первый отчёт: код ошибки $rc"; fail=1; fi
    else
        echo "Не удалось создать файл первого отчёта."; fail=1
    fi
else
    echo "Нет скрипта звука/графики или не сохранён старый отчёт."; fail=1
fi
echo "2/3. Общая диагностика оборудования..."
if [[ -f "$D/g973f-report.sh" ]] ; then
    bash "$D/g973f-report.sh"
    rc=$?
    if (( rc == 0 )); then echo "Отчёт: ~/.s10-diagnostics/reports/g973f-report.txt"; else echo "Общая диагностика: код ошибки $rc"; fail=1; fi
else
    echo "Нет общего скрипта или не сохранён предыдущий отчёт."; fail=1
fi
echo "3/3. Bluetooth, Wi-Fi и сон..."
if [[ -f "$D/radio-sleep-audit.sh" ]]; then
    bash "$D/radio-sleep-audit.sh"
    rc=$?
    if (( rc == 0 )); then echo "Отчёт: ~/.s10-diagnostics/reports/radio-sleep-audit.txt"; else echo "Радио/сон: код ошибки $rc"; fail=1; fi
else
    echo "Не найден скрипт радио/сна."; fail=1
fi
echo "Журнал: ~/.s10-diagnostics/reports/test-log.txt"
if (( fail == 0 )); then echo "Проверка завершена. Закрой окно."; else echo "Проверка завершилась с ошибками. Журнал сохранён."; fi
exit "$fail"
