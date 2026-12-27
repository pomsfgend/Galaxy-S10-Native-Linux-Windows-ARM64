#!/usr/bin/env bash
# SPDX-License-Identifier: MIT
# Read-only G973F USB/Type-C status; no sysfs writes, scans, or role requests.
set -u
sys=${1:-/sys}
shopt -s nullglob
readprop() { local f=$1; [[ -r $f ]] && timeout 2 tr -d '\000\r\n' < "$f" 2>/dev/null || true; }
report=unknown
node="$sys/firmware/devicetree/base/soc@0/usb@10c00000/usb@0"
mode=$(readprop "$node/dr_mode"); speed=$(readprop "$node/maximum-speed")
case $mode in peripheral|host|otg) ;; *) mode=unknown;; esac
case $speed in low-speed|full-speed|high-speed|super-speed|super-speed-plus) ;; *) speed=unknown;; esac
printf 'DWC3 dr_mode=%s maximum-speed=%s\n' "$mode" "$speed"
roles=0; rolehost=0
for p in "$sys"/class/usb_role/*; do
 [[ -r $p/role ]] || continue
 r=$(readprop "$p/role"); case $r in none|host|device) ;; *) r=unknown;; esac
 roles=$((roles+1)); [[ $r == host ]] && rolehost=$((rolehost+1)) || true
 printf 'USB data-role class #%d: %s\n' "$roles" "$r"
done
printf 'USB role class count=%d\n' "$roles"
ports=0; partners=0; sinkhost=0
for p in "$sys"/class/typec/port*; do
 [[ ${p##*/} =~ ^port[0-9]+$ ]] || continue
 ports=$((ports+1)); dr=$(readprop "$p/data_role"); pr=$(readprop "$p/power_role"); pd=$(readprop "$p/power_operation_mode"); partner=absent
 [[ -e $p-partner ]] && { partner=present; partners=$((partners+1)); }
 case $dr in 'host'|'[host] device'|'device [host]') dr=host;; 'device'|'[device] host'|'host [device]') dr=device;; *) dr=unknown;; esac
 case $pr in 'sink'|'[sink] source'|'source [sink]') pr=sink;; 'source'|'[source] sink'|'sink [source]') pr=source;; *) pr=unknown;; esac
 case $pd in 'default'|'1.5A'|'3.0A'|'usb_power_delivery'|'power_delivery'|'USB Power Delivery') ;; *) pd=unknown;; esac
 [[ $partner == present && $dr == host && $pr == sink ]] && sinkhost=$((sinkhost+1)) || true
 printf 'Type-C port #%d: partner=%s data=%s power=%s mode=%s\n' "$ports" "$partner" "$dr" "$pr" "$pd"
done
printf 'Type-C port count=%d attached_partner_count=%d\n' "$ports" "$partners"
muic_count=0; host_attach=unknown; usb_attach=unknown
for e in "$sys"/class/extcon/*; do
 n=$(readprop "$e/name"); driver=$(readlink "$e/device/driver" 2>/dev/null || true); compat=$(readprop "$e/device/of_node/compatible"); if [[ $n == 1-0025 && -z $driver ]]; then driver=$(readlink "$sys/bus/i2c/devices/1-0025/driver" 2>/dev/null || true); fi; [[ ${n,,} == *max77705* || ${driver##*/} == max77705-muic || $compat == maxim,max77705-muic ]] || continue
 muic_count=$((muic_count+1)); state=$(timeout 2 cat "$e/state" 2>/dev/null || true)
 while IFS= read -r line; do case $line in USB-HOST=0|USB-HOST=1) host_attach=${line#*=};; USB=0|USB=1) usb_attach=${line#*=};; esac; done <<< "$state"
done
printf 'MAX77705 extcon providers=%d routed_host_signal=%s routed_device_signal=%s\n' "$muic_count" "$host_attach" "$usb_attach"
charger="$sys/class/power_supply/max77705-charger"; health=$(readprop "$charger/health")
case $health in Good|Unknown|'Unspecified failure'|Overheat|Dead|Overvoltage|Cold|'Watchdog timer expire'|'Safety timer expire'|'Over current'|Calibration) ;; *) health=unknown;; esac
printf 'MAX77705 charger health=%s\n' "$health"
count=0; high=0; super=0
for u in "$sys"/bus/usb/devices/*; do
 n=${u##*/}; [[ $n =~ ^[0-9]+-[0-9]+(\.[0-9]+)*$ ]] || continue
 us=$(readprop "$u/speed"); [[ $us =~ ^[0-9]+(\.[0-9]+)?$ ]] || continue
 count=$((count+1)); [[ $us == 480 ]] && high=$((high+1)) || true
 [[ $us =~ ^(5000|10000|20000|40000)$ ]] && super=$((super+1)) || true
done
printf 'USB non-root devices=%d high-speed=%d superspeed=%d\n' "$count" "$high" "$super"
if [[ $mode == peripheral ]]; then report=PERIPHERAL_ONLY
elif [[ $mode != otg ]]; then report=UNVERIFIED_CONTROLLER_MODE
elif [[ $muic_count != 1 || $host_attach == unknown ]]; then report=NO_VERIFIED_MUIC_HOST_SIGNAL
elif [[ $host_attach != 1 ]]; then report=NO_NEGOTIATED_ROUTED_HOST
elif [[ $ports == 0 || $sinkhost == 0 ]]; then report=HOST_SIGNAL_ONLY_TYPEC_OWNERSHIP_UNVERIFIED
elif [[ $health != Good ]]; then report=CHARGER_HEALTH_UNVERIFIED
else report=NEGOTIATED_SINK_HOST_OBSERVED
fi
printf 'RESULT=%s\n' "$report"
printf 'MANUAL_OTG_TIMER=UNAVAILABLE (no proved Type-C swap owner; no writes performed)\n'
