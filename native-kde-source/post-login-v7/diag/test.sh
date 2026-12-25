#!/usr/bin/env bash
# Keyboard-free, bounded, read-only diagnostics. Only local report files are written.
set -u
umask 077
cd "$HOME" || exit 1
D="$HOME/.s10-diagnostics"
R="$D/reports"
[[ -d "$D" && -d "$R" && ! -L "$D" && ! -L "$R" ]] || exit 1
log="$R/test-log.txt"
status="$R/status.txt"
write_status(){ printf '%s\n' "$1" > "$status.tmp" && mv -f -- "$status.tmp" "$status"; }
write_status 'RUNNING'
exec > >(tee "$log") 2>&1
fail=0
finish(){
  rc=$?
  if (( rc == 0 && fail == 0 )); then
    write_status 'COMPLETE: 6/6 diagnostic stages finished'
    echo 'Проверка завершена. Закройте окно.'
    echo 'COMPLETE: 6/6. Close this window.'
  else
    write_status 'COMPLETE WITH ERRORS: see test-log.txt'
    echo 'Проверка завершена с ошибками. Журнал сохранён. Закройте окно.'
    echo 'COMPLETE WITH ERRORS. Close this window.'
  fi
  echo '===== END ====='
}
trap finish EXIT
trap 'exit 130' INT
trap 'exit 143' TERM
echo '=== Проверка Linux ==='
date
if timeout 10s pacman -Q alsa-utils; then echo 'ALSA Utils установлен.'; else echo 'ALSA Utils недоступен. Продолжаем без запроса пароля.'; fi
capture(){
  local name="$1" limit="$2" shell="$3" file="$4" out="$5" tmp rc
  echo "$name (maximum ${limit})"
  if [[ ! -f "$D/$file" ]]; then echo "Missing $file"; fail=1; return; fi
  tmp=$(mktemp "$R/.diagnostic.XXXXXXXX") || { fail=1; return; }
  timeout --kill-after=5s "$limit" "$shell" "$D/$file" > "$tmp" 2>&1; rc=$?
  if (( rc==0 )) && grep -Eq '^={3,5} END ={3,5}$' "$tmp"; then
    mv -f -- "$tmp" "$R/$out"; echo "Report: ~/.s10-diagnostics/reports/$out"
  else
    echo "Incomplete/failed $file (rc=$rc); previous report preserved"
    mv -f -- "$tmp" "$R/$out.incomplete"; fail=1
  fi
}
run_fixed(){
  local name="$1" limit="$2" file="$3" out="$4" rc
  echo "$name (maximum ${limit})"
  if [[ ! -f "$D/$file" ]]; then echo "Missing $file"; fail=1; return; fi
  timeout --kill-after=5s "$limit" bash "$D/$file"; rc=$?
  if (( rc==0 )) && [[ -s "$R/$out" ]] && grep -Eq '^={3,5} END ={3,5}$' "$R/$out"; then
    echo "Report: ~/.s10-diagnostics/reports/$out"
  else
    echo "Incomplete/failed $file (rc=$rc)"; fail=1
  fi
}
capture '1/6. Звук и графика' 60s sh audio-graphics-audit.sh audio-graphics-audit.txt
run_fixed '2/6. Оборудование' 150s g973f-report.sh g973f-report.txt
run_fixed '3/6. Bluetooth, Wi-Fi и сон' 60s radio-sleep-audit.sh radio-sleep-audit.txt
capture '4/6. Драйвер дисплея' 30s bash display-ownership-readonly.sh display-ownership.txt
run_fixed '5/6. Linux boot / shutdown splash' 75s boot-splash-audit.sh boot-splash-audit.txt
run_fixed '6/6. Thermal cooling links (read-only)' 30s thermal-passive-audit.sh thermal-passive.txt
echo 'Log: ~/.s10-diagnostics/reports/test-log.txt'
exit "$fail"
