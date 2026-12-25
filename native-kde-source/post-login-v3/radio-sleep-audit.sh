#!/bin/bash
set -u
export LC_ALL=C
umask 077
out="$HOME/radio-sleep-audit.txt"
tmp=$(mktemp "$HOME/.radio-sleep-audit.XXXXXXXX") || exit 1
trap 'rm -f -- "$tmp"' EXIT
redact(){ sed -E 's#([[:xdigit:]]{2}:){5}[[:xdigit:]]{2}#<MAC>#g;s#([0-9]{1,3}\.){3}[0-9]{1,3}#<IPv4>#g;s#([[:xdigit:]]{0,4}:){2,}[[:xdigit:]:]{0,40}#<IPv6-or-address>#g;s#/home/[^/[:space:]]+#/home/<user>#g'; }
{
echo "=== Bluetooth service and adapter (no scan) ==="
systemctl is-enabled bluetooth.service || true
systemctl is-active bluetooth.service || true
rfkill list || true
if command -v bluetoothctl >/dev/null; then timeout 5s bluetoothctl show 2>&1 | grep -Ei 'Powered:|Pairable:|Discovering:|No default controller|Failed|NotReady' || true; fi
echo "=== Wi-Fi interface and PCI device identifiers (not MAC, no scan) ==="
nmcli -t -f DEVICE,TYPE,STATE device status || true
for d in /sys/bus/pci/devices/*; do
 [[ -r "$d/vendor" ]] || continue
 [[ "$(cat "$d/vendor")" = 0x14e4 ]] || continue
 for f in vendor device subsystem_vendor subsystem_device revision; do
  [[ -r "$d/$f" ]] && printf '%s: %s\n' "$f" "$(cat "$d/$f")"
 done
done
printf 'regulatory.db: '; [[ -f /usr/lib/firmware/regulatory.db ]] && echo present || echo absent
echo "=== Kernel sleep capability and suspend/wake events ==="
if [[ -f "$HOME/sleep-display-audit.sh" ]]; then timeout 40s sh "$HOME/sleep-display-audit.sh"; fi
for f in /sys/power/state /sys/power/mem_sleep /sys/power/wakeup_count; do [[ -r "$f" ]] && printf '%s: %s\n' "$f" "$(cat "$f" 2>/dev/null)"; done
for d in /sys/class/wakeup/*; do
 [[ -r "$d/name" ]] || continue
 printf 'wakeup source: %s ' "$(cat "$d/name" 2>/dev/null)"
 for f in event_count active_count wakeup_count; do [[ -r "$d/$f" ]] && printf '%s=%s ' "$f" "$(cat "$d/$f" 2>/dev/null)"; done
 printf '\n'
done
if command -v journalctl >/dev/null; then
 timeout 8s journalctl -b -k -o cat --no-pager -n 1800 2>/dev/null |
 grep -Ei 'suspend|s2idle|resume|wakeup|sleep|brcmfmac|Bluetooth: hci0|regulatory.db' |
 grep -Eiv 'ssid|password|passphrase|secret|token|key[=:]|serial|imei|imsi|uuid|https?://|auth|connection' | tail -n 100
 timeout 8s journalctl --user -b -u plasma-powerdevil.service -o cat --no-pager -n 100 2>/dev/null |
 grep -Ei 'suspend|sleep|resume|wake|display|dpms|error|failed' |
 grep -Eiv 'ssid|password|passphrase|secret|token|key[=:]|serial|imei|imsi|uuid|https?://|auth|connection' | tail -n 50
fi
echo "=== END ==="
} 2>&1 | redact > "$tmp"
if [[ -f "$out" && ! -L "$out" ]]; then cp -- "$out" "$(mktemp "$out.backup.XXXXXXXX")" || exit 1; fi
mv -f -- "$tmp" "$out" || exit 1
echo "Report: ~/radio-sleep-audit.txt"
