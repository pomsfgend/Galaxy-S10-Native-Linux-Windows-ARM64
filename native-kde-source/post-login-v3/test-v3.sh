#!/usr/bin/env bash
# Keyboard-free, read-only hardware diagnostics; no package authentication is bypassed.
set -u
umask 077
cd "$HOME" || exit 1
log="$HOME/test-log.txt"
exec > >(tee -a "$log") 2>&1
echo
echo "=== Проверка Linux ==="
date
fail=0
backup() {
    local f="$1" b
    [[ -e "$f" ]] || return 0
    [[ -f "$f" && ! -L "$f" ]] || return 1
    b=$(mktemp "$f.backup.XXXXXXXX") || return 1
    cp -- "$f" "$b"
}
if pacman -Q alsa-utils; then
    echo "ALSA Utils уже установлен."
else
    echo "ALSA Utils не установлен. Для его установки нужен пароль."
    echo "Без клавиатуры не запрашиваю пароль; обе диагностики продолжатся."
    echo "Позднее: sudo pacman -U /var/cache/pacman/pkg/alsa-utils-1.2.16-1-aarch64.pkg.tar.xz"
fi
audio="$HOME/audio-graphics-audit.txt"
if [[ -f "$HOME/audio-graphics-audit.sh" ]] && backup "$audio"; then
    echo "1/3. Проверка звука и графики..."
    tmp=$(mktemp "$HOME/.audio-graphics-audit.XXXXXXXX")
    if [[ -n "$tmp" ]]; then
        sh "$HOME/audio-graphics-audit.sh" > "$tmp" 2>&1
        rc=$?
        if [[ -s "$tmp" ]]; then
            mv -f -- "$tmp" "$audio"
            echo "Отчёт: ~/audio-graphics-audit.txt"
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
if [[ -f "$HOME/g973f-report.sh" ]] && backup "$HOME/g973f-report.txt"; then
    bash "$HOME/g973f-report.sh"
    rc=$?
    if (( rc == 0 )); then echo "Отчёт: ~/g973f-report.txt"; else echo "Общая диагностика: код ошибки $rc"; fail=1; fi
else
    echo "Нет общего скрипта или не сохранён предыдущий отчёт."; fail=1
fi
echo "3/3. Bluetooth, Wi-Fi и сон..."
if [[ -f "$HOME/radio-sleep-audit.sh" ]]; then
    bash "$HOME/radio-sleep-audit.sh"
    rc=$?
    if (( rc == 0 )); then echo "Отчёт: ~/radio-sleep-audit.txt"; else echo "Радио/сон: код ошибки $rc"; fail=1; fi
else
    echo "Не найден скрипт радио/сна."; fail=1
fi
echo "Журнал: ~/test-log.txt"
if (( fail == 0 )); then echo "Проверка завершена. Закрой окно."; else echo "Проверка завершилась с ошибками. Журнал сохранён."; fi
exit "$fail"
