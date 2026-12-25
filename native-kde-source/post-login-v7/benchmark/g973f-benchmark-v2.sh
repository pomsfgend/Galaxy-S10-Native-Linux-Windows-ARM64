#!/bin/bash
# Explicit user-run standard benchmark; no clock, power or thermal control writes.
set -u
shopt -s nullglob
export LC_ALL=C
die() { printf '%s\n' "$*" >&2; return 1; }
integer() { [[ "$1" =~ ^-?[0-9]+$ ]]; }
read_value() { local f="$1"; [[ -r "$f" ]] && cat "$f" 2>/dev/null; }
guard() {
 local root="$1" z n t key trip kind v lim found little=0 mid=0 big=0 gpu=0 battery=0 b health bt
 for z in "$root"/class/thermal/thermal_zone*; do
  n=$(read_value "$z/type") || continue
  case "$n" in
   cpucl0-thermal) little=1;; cpucl1-thermal) mid=1;; cpucl2-thermal) big=1;; g3d-thermal) gpu=1;; *) continue;;
  esac
  t=$(read_value "$z/temp") || { die "$n temperature unavailable"; return 1; }
  integer "$t" && ((t > 0 && t < 150000)) || { die "$n temperature invalid"; return 1; }
  found=0; lim=150001
  for trip in "$z"/trip_point_*_type; do
   kind=$(read_value "$trip") || continue
   case "$kind" in passive|hot|critical) ;; *) continue;; esac
   v=$(read_value "${trip%_type}_temp") || continue
   integer "$v" && ((v>0 && v<150000)) || continue
   found=1; ((v<lim)) && lim=$v
  done
  ((found)) || { die "$n no readable passive/hot/critical trip"; return 1; }
  # Conservative 5 C margin to the earliest kernel-exposed trip.
  ((t < lim-5000)) || { die "$n approaching kernel trip"; return 1; }
  # Native DT cooling links; CPUCL2 trip 2 was reported failing -22.
  local want expected mapped f idx ctype actual_state max_state
  case "$n" in
   cpucl0-thermal) want='1'; expected='cpufreq-cpu0';;
   cpucl1-thermal) want='1'; expected='cpufreq-cpu4';;
   cpucl2-thermal) want='1 2'; expected='cpufreq-cpu6';;
   g3d-thermal) want='0'; expected='gpu';;
  esac
  for idx in $want; do
   mapped=0
   for f in "$z"/cdev*_trip_point; do
    [[ "$(read_value "$f")" == "$idx" ]] || continue
    ctype=$(read_value "${f%_trip_point}/type") || continue
    actual_state=$(read_value "${f%_trip_point}/cur_state") || continue
    max_state=$(read_value "${f%_trip_point}/max_state") || continue
    integer "$actual_state" && integer "$max_state" && ((actual_state>=0 && max_state>0 && actual_state<=max_state)) || continue
    if [[ "$expected" == gpu ]]; then
     case "$ctype" in *gpu*|*GPU*|*devfreq*|*18500000*) mapped=1;; esac
    elif [[ "$ctype" == "$expected" ]]; then mapped=1; fi
   done
   ((mapped)) || { die "$n cooling link for trip $idx not verified"; return 1; }
  done
 done
 ((little && mid && big && gpu)) || { die 'Required CPU/G3D thermal zone(s) unavailable'; return 1; }
 for b in "$root"/class/power_supply/*; do
  key=$(read_value "$b/type") || continue
  [[ "$key" == Battery ]] || continue
  health=$(read_value "$b/health") || { die 'Battery health unavailable'; return 1; }
  [[ "$health" == Good ]] || { die "Battery health: $health"; return 1; }
  bt=$(read_value "$b/temp") || { die 'Battery temp unavailable'; return 1; }
  integer "$bt" && ((bt>0 && bt<450)) || { die 'Battery temperature at/above conservative 45 C guard or invalid'; return 1; }
  battery=1
 done
 ((battery)) || { die 'Battery telemetry absent'; return 1; }
 local cooling=0 c ct cs mx
 for c in "$root"/class/thermal/cooling_device*; do
  ct=$(read_value "$c/type") || continue
  case "$ct" in *gpu*|*GPU*|*devfreq*|*18500000*) ;; *) continue;; esac
  cs=$(read_value "$c/cur_state") || continue; mx=$(read_value "$c/max_state") || continue
  if integer "$cs" && integer "$mx" && ((cs>=0 && mx>0 && cs<=mx)); then cooling=1; fi
 done
 ((cooling)) || { die 'GPU/devfreq cooling state unavailable'; return 1; }
}
selftest() {
 local d z i kind ok=0 failed=0
 d=$(mktemp -d) || return 1
 mkdir -p "$d/class/thermal" "$d/class/power_supply/bat" "$d/class/thermal/cooling_device0"
 for i in 0 1 2 3; do
  z="$d/class/thermal/thermal_zone$i"; mkdir -p "$z"
  case $i in 0) kind=cpucl0-thermal;;1) kind=cpucl1-thermal;;2) kind=cpucl2-thermal;;3) kind=g3d-thermal;;esac
  printf '%s\n' "$kind" > "$z/type"; printf '40000\n' > "$z/temp"; printf 'passive\n' > "$z/trip_point_0_type"; printf '75000\n' > "$z/trip_point_0_temp"
 done
 printf 'Battery\n' > "$d/class/power_supply/bat/type"; printf 'Good\n' > "$d/class/power_supply/bat/health"; printf '350\n' > "$d/class/power_supply/bat/temp"
 for i in 0 1 2 3; do
  z="$d/class/thermal/thermal_zone$i"
  mkdir -p "$z/cdev0"
  case $i in 0) kind=cpufreq-cpu0;;1) kind=cpufreq-cpu4;;2) kind=cpufreq-cpu6;;3) kind=devfreq-gpu;;esac
  printf '%s\n' "$kind" > "$z/cdev0/type"; printf '0\n' > "$z/cdev0/cur_state"; printf '8\n' > "$z/cdev0/max_state"
  if [[ "$i" == 3 ]]; then printf '0\n' > "$z/cdev0_trip_point"; else printf '1\n' > "$z/cdev0_trip_point"; fi
 done
 z="$d/class/thermal/thermal_zone2"; mkdir -p "$z/cdev1"
 printf 'cpufreq-cpu6\n' > "$z/cdev1/type"; printf '0\n' > "$z/cdev1/cur_state"; printf '8\n' > "$z/cdev1/max_state"; printf '2\n' > "$z/cdev1_trip_point"
 printf 'devfreq-gpu\n' > "$d/class/thermal/cooling_device0/type"; printf '0\n' > "$d/class/thermal/cooling_device0/cur_state"; printf '5\n' > "$d/class/thermal/cooling_device0/max_state"
 expect() { if "$@"; then ((ok+=1)); else ((failed+=1)); fi; }
 reject() { if "$@"; then ((failed+=1)); else ((ok+=1)); fi; }
 expect guard "$d"
 mv "$d/class/thermal/thermal_zone2/cdev1_trip_point" "$d/missing"; reject guard "$d"; mv "$d/missing" "$d/class/thermal/thermal_zone2/cdev1_trip_point"
 printf '72000\n' > "$d/class/thermal/thermal_zone3/temp"; reject guard "$d"; printf '40000\n' > "$d/class/thermal/thermal_zone3/temp"
 mv "$d/class/thermal/thermal_zone2/trip_point_0_temp" "$d/missing"; reject guard "$d"; mv "$d/missing" "$d/class/thermal/thermal_zone2/trip_point_0_temp"
 printf 'Overheat\n' > "$d/class/power_supply/bat/health"; reject guard "$d"; printf 'Good\n' > "$d/class/power_supply/bat/health"
 printf '450\n' > "$d/class/power_supply/bat/temp"; reject guard "$d"; printf '350\n' > "$d/class/power_supply/bat/temp"
 mv "$d/class/thermal/cooling_device0/type" "$d/missing"; reject guard "$d"; mv "$d/missing" "$d/class/thermal/cooling_device0/type"
 expect guard "$d"
 mv "$d/class/thermal/thermal_zone2/cdev1_trip_point" "$d/missing"; reject guard "$d"; mv "$d/missing" "$d/class/thermal/thermal_zone2/cdev1_trip_point"
 rm -f -- "$d/class/thermal/thermal_zone3/type"; reject guard "$d"
 printf 'Mock guard tests: %s pass, %s fail\n' "$ok" "$failed"
 # Temporary fixture only; no real sysfs touched.
 find "$d" -depth -delete
 ((failed==0))
}
[[ "${1:-}" == '--self-test' ]] && { selftest; exit $?; }
if (( $# != 0 )); then die 'No arguments supported except --self-test'; exit 2; fi
if (( EUID == 0 )); then die 'Run as ordinary desktop user, not root'; exit 2; fi
if [[ ! -t 0 || ! -t 1 ]]; then die 'Open this in the terminal launcher'; exit 2; fi
for x in stress glmark2-es2-wayland setsid timeout ps; do command -v "$x" >/dev/null || { die "Missing program $x"; exit 2; }; done
[[ -n "${WAYLAND_DISPLAY:-}" ]] || { die 'No active Wayland session'; exit 2; }
[[ "$(read_value /sys/devices/system/cpu/online)" == 0-7 ]] || { die 'Eight CPU cores not online'; exit 2; }
guard /sys || exit 3
printf 'Run two short separate tests? CPU 8 workers 10s; GPU window 5s scene. No frequency changes. Type YES to begin, Ctrl+C stops. '
read -r answer; [[ "$answer" == YES ]] || exit 0
out="$HOME/g973f-benchmark-$(date +%Y%m%d-%H%M%S)"
mkdir -m 700 -- "$out" || exit 2
pid=''; sampler=''
stop_group() {
 local p="$1" g
 [[ -n "$p" ]] || return 0
 g=$(ps -o pgid= -p "$p" 2>/dev/null | tr -d ' ') || true
 if [[ "$g" == "$p" ]]; then kill -TERM -- "-$p" 2>/dev/null || true
 else kill -TERM "$p" 2>/dev/null || true; fi
}
cleanup() { stop_group "$pid"; [[ -z "$sampler" ]] || kill -TERM "$sampler" 2>/dev/null || true; }
trap 'cleanup; exit 130' INT TERM HUP
trap cleanup EXIT
audit="$(dirname -- "$0")/passive-performance-audit.sh"
[[ -r "$audit" ]] || { die 'Missing audit script'; exit 2; }
run_phase() {
 local label="$1" cap="$2"; shift 2
 guard /sys >> "$out/$label-guard.log" 2>&1 || { cat "$out/$label-guard.log"; return 3; }
 bash "$audit" "$((cap+2))" "$out/$label-telemetry.tsv" >"$out/$label-sampler.log" 2>&1 & sampler=$!
 setsid timeout --signal=TERM --kill-after=2s "${cap}s" "$@" >"$out/$label.log" 2>&1 & pid=$!
 local stopped=0 rc=0
 while kill -0 "$pid" 2>/dev/null; do
  if ! guard /sys >> "$out/$label-guard.log" 2>&1; then
   printf 'Stopping %s: thermal/power telemetry guard\n' "$label"
   stop_group "$pid"; stopped=1; break
  fi
  sleep 1
 done
 wait "$pid" || rc=$?; pid=''
 wait "$sampler" || true; sampler=''
 printf 'exit=%s\nstopped_by_guard=%s\n' "$rc" "$stopped" > "$out/$label-status.txt"
 cat "$out/$label.log"
 ((stopped==0 && rc==0))
}
# Normal benchmark utilities only, no concurrent workloads or frequency overrides.
if ! run_phase cpu 15 stress --cpu 8 --timeout 10s; then
 printf 'CPU phase incomplete; GPU not started. Logs: %s\n' "$out"; exit 4
fi
printf 'CPU phase ended. Waiting 10s before optional GPU phase...\n'; sleep 10
if ! run_phase gpu 25 glmark2-es2-wayland --size 640x480 --benchmark build:duration=5.0; then
 printf 'GPU phase incomplete; no score claimed. Logs: %s\n' "$out"; exit 4
fi
printf 'Done. Workload logs and telemetry: %s\n' "$out"
printf 'Renderer/score are actual program output only, not a guarantee of higher frequencies.\n'
read -r -p 'Press Enter to close. '
