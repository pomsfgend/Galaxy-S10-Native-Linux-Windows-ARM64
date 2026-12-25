#!/bin/bash
# Read-only sampling during normal desktop use. No clock/thermal/sysfs writes.
set -u
duration="${1:-30}"
case "$duration" in ''|*[!0-9]*) echo "duration must be integer seconds" >&2; exit 2;; esac
if (( duration < 1 || duration > 60 )); then echo "duration must be 1..60 seconds" >&2; exit 2; fi
out="${2:-./g973f-passive-performance-$(date +%Y%m%d-%H%M%S).tsv}"
if [[ -e "$out" ]]; then echo "refusing to overwrite report" >&2; exit 2; fi
sample() {
 local name="$1" file="$2" value
 [[ -r "$file" ]] || return 0
 value=$(tr '\n\t' '  ' < "$file" 2>/dev/null) || return 0
 printf '%s\t%s\t%s\n' "$stamp" "$name" "$value"
}
shopt -s nullglob
{
printf 'timestamp\tmetric\tvalue\n'
for ((i=0;i<duration;i++)); do
 stamp=$(date --iso-8601=ns)
 for z in /sys/class/thermal/thermal_zone*; do
  n="${z##*/}"; sample "$n/type" "$z/type"; sample "$n/temp_mC" "$z/temp"
  for f in "$z"/trip_point_*_type "$z"/trip_point_*_temp; do sample "$n/${f##*/}" "$f"; done
  sample "$n/mode" "$z/mode"
  for f in "$z"/cdev*_trip_point; do
   sample "$n/${f##*/}" "$f"
   for k in type cur_state max_state; do sample "$n/${f##*/}/$k" "${f%_trip_point}/$k"; done
  done
 done
 for c in /sys/class/thermal/cooling_device*; do
  n="${c##*/}"; sample "$n/type" "$c/type"; sample "$n/cur_state" "$c/cur_state"; sample "$n/max_state" "$c/max_state"
 done
 for d in /sys/class/devfreq/*; do
  n="${d##*/}"; for f in name cur_freq min_freq max_freq governor available_frequencies trans_stat; do sample "$n/$f" "$d/$f"; done
 done
 for c in /sys/devices/system/cpu/cpufreq/policy*; do
  n="${c##*/}"; for f in related_cpus scaling_cur_freq scaling_min_freq scaling_max_freq scaling_governor; do sample "$n/$f" "$c/$f"; done
 done
 sample "cpu/online" /sys/devices/system/cpu/online
 sample "proc/stat" /proc/stat
 for p in /sys/class/power_supply/*; do
  n="${p##*/}"; for f in type health status temp capacity current_now voltage_now; do sample "$n/$f" "$p/$f"; done
 done
 sleep 1
done
} > "$out"
printf 'Saved read-only report: %s\n' "$out"
