#!/usr/bin/env bash
# G973F local hardware inventory. No root required, no active tests, no network sends.
set -u
export LC_ALL=C
umask 077
R="$HOME/.s10-diagnostics/reports"
[[ -d "$R" && ! -L "$R" ]] || exit 1
out="$R/g973f-report.txt"
tmp=$(mktemp "$R/.g973f-report.XXXXXXXX") || exit 1
trap 'rm -f -- "$tmp"' EXIT
redact() {
  sed -E 's#([[:xdigit:]]{2}:){5}[[:xdigit:]]{2}#<MAC>#g; s#([0-9]{1,3}\.){3}[0-9]{1,3}#<IPv4>#g; s#([[:xdigit:]]{0,4}:){2,}[[:xdigit:]:]{0,40}#<IPv6-or-address>#g; s#([Ss][Ee][Rr][Ii][Aa][Ll]([_-]?[Nn][Uu][Mm][Bb][Ee][Rr])?|[Ii][Mm][Ee][Ii]|[Ii][Mm][Ss][Ii]|[Uu][Uu][Ii][Dd]|[Pp][Aa][Ss][Ss][Ww][Oo][Rr][Dd]|[Tt][Oo][Kk][Ee][Nn]|[Ss][Ss][Ii][Dd]|[Kk][Ee][Yy])[[:space:]]*[:=][[:space:]]*[^[:space:]]+#\1=<redacted>#g; s#/home/[^/[:space:]]+#/home/<user>#g'
}
section(){ printf '\n===== %s =====\n' "$*"; }
run() {
  local name=$1
  shift
  printf '\n-- %s --\n' "$name"
  if ! command -v "$1" >/dev/null 2>&1; then printf '[not installed]\n'; return; fi
  timeout -k 1s 5s "$@" 2>&1 | head -n 100 | redact
  local code=${PIPESTATUS[0]}
  if (( code != 0 )); then printf '[exit %s; unavailable/permission/timeout possible]\n' "$code"; fi
}
attr() {
  local f=$1
  if [[ -r "$f" && ! -d "$f" ]]; then
    printf '%s: ' "${f##*/}"
    timeout -k 1s 1s cat -- "$f" 2>/dev/null | head -c 1024 | tr '\000' ' ' | redact
    printf '\n'
  fi
}
listattrs() {
  local x=$1; shift
  [[ -e "$x" ]] || return 0
  printf '\n%s\n' "${x##*/}"
  local f
  for f in "$@"; do attr "$x/$f"; done
  if [[ -L "$x/device/driver" ]]; then printf 'driver: %s\n' "$(basename "$(readlink "$x/device/driver")")"; fi
}
{
section "Report"
printf 'G973F Arch ARM KDE hardware inventory (passive)\n'
run "Kernel" uname -srm
attr /etc/os-release
attr /proc/device-tree/model
attr /proc/device-tree/compatible
printf '\nReport is observational only; no functional tests performed.\n'
section "CPU / RAM / thermal"
run "CPU" lscpu
run "Memory" free -h
for x in /sys/class/thermal/thermal_zone*; do listattrs "$x" type temp mode; done
for x in /sys/devices/system/cpu/cpufreq/policy*; do listattrs "$x" affected_cpus scaling_driver scaling_governor scaling_cur_freq cpuinfo_min_freq cpuinfo_max_freq; done
section "Kernel / driver binding"
run "Loaded modules" lsmod
for bus in platform pci i2c spi usb; do
  printf '\n-- %s bound devices (names and drivers only) --\n' "$bus"
  for x in /sys/bus/"$bus"/devices/*; do
    [[ -e "$x" ]] || continue
    if [[ -L "$x/driver" ]]; then printf '%s %s\n' "${x##*/}" "$(basename "$(readlink "$x/driver")")"; fi
  done | head -n 140 | redact
done
section "Display / DRM / GPU"
for x in /sys/class/drm/card* /sys/class/drm/renderD*; do listattrs "$x" status enabled modes dpms; done
for x in /sys/class/graphics/fb*; do listattrs "$x" name virtual_size stride bits_per_pixel; done
for x in /sys/class/backlight/*; do listattrs "$x" type actual_brightness brightness max_brightness; done
run "KDE outputs" kscreen-doctor -o
run "DRM nodes" ls -l /dev/dri
run "SDDM status" systemctl is-active sddm
run "Session" printenv XDG_SESSION_TYPE XDG_CURRENT_DESKTOP
section "Wi-Fi / Bluetooth"
run "NetworkManager device state without connection name" nmcli -t -f DEVICE,TYPE,STATE device status
run "Radio switches" rfkill list
for x in /sys/class/net/*; do listattrs "$x" operstate carrier type; done
for x in /sys/class/bluetooth/hci*; do
 [[ -e "$x" ]] && printf '%s present\n' "${x##*/}"
done
printf 'Relevant firmware file names only:\n'
for x in /usr/lib/firmware/brcm/*4375* /usr/lib/firmware/brcm/*434*; do [[ -f "$x" ]] && printf '%s\n' "${x##*/}"; done
section "Audio (no sound playback or recording)"
run "ALSA cards" cat /proc/asound/cards
run "Playback devices" aplay -l
run "Capture devices" arecord -l
run "PipeWire sinks" pactl list short sinks
run "PipeWire sources" pactl list short sources
run "WirePlumber status" wpctl status
section "Input (no key events captured)"
for x in /sys/class/input/input*; do listattrs "$x" name capabilities/ev capabilities/abs capabilities/rel; done
section "Battery / USB (passive)"
for x in /sys/class/power_supply/*; do listattrs "$x" type status online present capacity voltage_now current_now voltage_max current_max temp usb_type health; done
for x in /sys/class/typec/port*; do listattrs "$x" data_role power_role port_type power_operation_mode orientation; done
for x in /sys/class/usb_role/*; do listattrs "$x" role; done
run "USB topology" lsusb -t
section "Storage (no writes or scans)"
run "Block layout" lsblk -o NAME,TYPE,SIZE,FSTYPE,RO,MOUNTPOINTS
run "Mounted root" findmnt -rn -o SOURCE,FSTYPE,OPTIONS /
run "Root usage" df -h /
for x in /sys/class/scsi_host/host*; do listattrs "$x" proc_name state; done
section "Camera / sensors (node names only)"
for x in /sys/class/video4linux/* /sys/bus/iio/devices/iio:device* /sys/class/leds/*; do listattrs "$x" name; done
section "Filtered kernel / service diagnostic logs"
# Only hardware messages, bounded output; omit wireless network IDs, private data
# and unrelated journal entries. Never elevate privileges for inaccessible logs.
pattern='drm|panfrost|simpledrm|framebuffer|decon|dsim|dpu|backlight|brcmfmac|bluetooth|firmware|snd|alsa|asoc|pipewire|codec|abox|touchscreen|i2c|power_supply|typec|dwc3|xhci|thermal|ufs|scsi|iio|camera|v4l2'
if command -v journalctl >/dev/null 2>&1; then
 timeout -k 1s 6s journalctl -b -k -o cat --no-pager -n 1200 2>/dev/null |
   grep -Ei "$pattern" | grep -Eiv 'ssid|password|passphrase|secret|token|key[=:]|serial|imei|imsi|uuid|https?://' |
   tail -n 130 | redact
 timeout -k 1s 5s journalctl -b -p warning -u sddm -u NetworkManager -o cat --no-pager -n 50 2>/dev/null |
   grep -Ei 'error|fail|warning|unavailable|timeout' |
   grep -Eiv 'ssid|password|passphrase|secret|token|key[=:]|serial|imei|imsi|uuid|https?://|auth|connection' | redact
else printf '[journal unavailable]\n'; fi
printf '\n===== END =====\n'
} 2>&1 | redact > "$tmp"
if [[ -s "$tmp" ]]; then mv -f -- "$tmp" "$out" || exit 1; printf 'Report ready: %s\n' "$out"; else printf 'No report generated\n' >&2; exit 1; fi
