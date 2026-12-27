#!/bin/bash
# SPDX-License-Identifier: GPL-2.0-only
set -euo pipefail
p=$(dirname "$(realpath "$0")")
k="$1"
d=$(mktemp -d)
cpp -nostdinc -I "$k/include" -undef -x assembler-with-cpp "$p/s2dos05-panel-provider-disabled.dtso" > "$d/overlay.dts"
dtc -@ -I dts -O dtb -o "$d/overlay.dtbo" "$d/overlay.dts"
dtc -@ -I dts -O dtb -o "$d/base.dtb" "$2" 2>"$d/base-warnings.log"
fdtoverlay -i "$d/base.dtb" -o "$d/merged.dtb" "$d/overlay.dtbo"
n=/soc@0/i2c@15d50000
test "$(fdtget "$d/merged.dtb" "$n" status)" = disabled
test "$(fdtget "$d/merged.dtb" "$n/pmic@60" status)" = disabled
test "$(fdtget -t x "$d/merged.dtb" "$n" reg)" = '15d50000 1000'
test "$(fdtget -t x "$d/merged.dtb" "$n" interrupts)" = '0 51 0'
test "$(fdtget -t x "$d/merged.dtb" "$n/pmic@60" reg)" = '60'
test "$(fdtget "$d/base.dtb" /soc@0/display-controller@19030000 status)" = "$(fdtget "$d/merged.dtb" /soc@0/display-controller@19030000 status)"
test "$(fdtget "$d/base.dtb" /soc@0/power-domain@15861e00 status)" = "$(fdtget "$d/merged.dtb" /soc@0/power-domain@15861e00 status)"
echo '7 exact v9 DT composition assertions PASS, overlay and PMIC remain disabled'
sha256sum "$d/overlay.dtbo" "$d/merged.dtb"
