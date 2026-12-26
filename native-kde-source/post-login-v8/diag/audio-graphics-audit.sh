#!/bin/sh
# Read-only audio/graphics status, run by logged-in KDE user. No recording or playback.
export LC_ALL=C
section(){ printf '\n== %s ==\n' "$1"; }
probe(){ if command -v "$1" >/dev/null 2>&1; then timeout 5s "$@" 2>&1; else printf 'unavailable: %s\n' "$1"; fi; }
section "ALSA devices"
probe aplay -l
probe arecord -l
section "ALSA playback controls (read only)"
for c in 'Bottom Analog PCM Volume' 'Receiver Analog PCM Volume' 'Bottom Digital PCM Volume' 'Receiver Digital PCM Volume'; do
  printf '\n-- %s --\n' "$c"
  probe amixer -D hw:S10 cget "name=$c"
done
section "ALSA microphone route (read only)"
for c in 'AIF1TX1 Input 1' 'AIF1TX2 Input 1'; do
  probe amixer -D hw:S10Mic cget "name=$c"
done
section "UCM card inventory"
probe alsaucm -n listcards
section "Backlight providers (read only)"
found=0
for d in /sys/class/backlight/*; do
  [ -d "$d" ] || continue
  found=1
  printf '%s\n' "${d##*/}"
  for n in type brightness actual_brightness max_brightness bl_power; do
    [ -r "$d/$n" ] && printf '%s=%s\n' "$n" "$(cat "$d/$n" 2>/dev/null)"
  done
done
[ "$found" -eq 1 ] || printf 'No backlight class device visible\n'
section "KWin actual rendering"
if [ "$(id -u)" -eq 0 ]; then
 printf 'Run this script as active non-root KDE user; no session guessing.\n'
elif command -v qdbus6 >/dev/null 2>&1; then
  INFO=$(timeout 8s qdbus6 org.kde.KWin /KWin supportInformation 2>/dev/null)
  RC=$?
  if [ "$RC" -eq 0 ]; then
    printf '%s\n' "$INFO" | grep -Ei '^[[:space:]]*(Compositing Type|OpenGL vendor string|OpenGL renderer string|OpenGL version string|OpenGL platform interface|OpenGL shading language version string|Graphics driver|Direct rendering|Driver version|GPU class|EGL version|Platform):' || printf 'No matching renderer lines; do not infer acceleration.\n'
  else
    printf 'KWin query failed/timeout (rc=%s); run in active user session.\n' "$RC"
  fi
else
  printf 'qdbus6 unavailable\n'
fi
section "DRM device bindings"
for d in /sys/class/drm/card[0-9]* /sys/class/drm/renderD[0-9]*; do
  [ -e "$d/device/driver" ] || continue
  printf '%s: %s\n' "${d##*/}" "$(basename "$(readlink -f "$d/device/driver")")"
done


section "PipeWire default and sink levels (read only)"
if command -v pactl >/dev/null 2>&1; then
  probe pactl get-default-sink
  timeout 8s pactl list sinks 2>/dev/null | grep -E '^Sink #|^[[:space:]]+(State|Name|Description|Sample Specification|Channel Map|Mute|Volume|Balance|Base Volume|Flags):' || true
else
  printf 'pactl unavailable\n'
fi
section "Firmware-free ABOX software attenuation (read-only exact module parameter)"
param=/sys/module/snd_soc_s10_abox/parameters/vol_factor
if [ -r "$param" ]; then
  value=$(cat "$param" 2>/dev/null)
  case "$value" in ''|*[!0-9]*) echo 'vol_factor unreadable or unexpected';; *) printf 'vol_factor=%s (source default 1048576; unity 8388608)\n' "$value";; esac
else echo 'vol_factor not exported/readable'; fi
if [ -r /proc/cmdline ]; then tr ' ' '\n' < /proc/cmdline | grep -E '^snd_soc_s10_abox\.vol_factor=[0-9]+$' || true; fi
section "Active playback routing (no application names or stream metadata)"
if command -v pactl >/dev/null 2>&1; then
 timeout 8s pactl list sink-inputs 2>/dev/null | grep -E '^Sink Input #|^[[:space:]]+(Sink|Sample Specification|Channel Map|Corked|Mute|Volume):' || true
fi
printf '\n===== END =====\n'

