#!/bin/bash
# SPDX-License-Identifier: GPL-2.0-only
set -euo pipefail
p=$(dirname "$(realpath "$0")")
k="$1"
d=$(mktemp -d)
# The artifact is an isolated overlay. No device or installed tree is touched.
cpp -nostdinc -I "$k/include" -undef -x assembler-with-cpp "$p/s2dos05-panel-provider-disabled.dtso" > "$d/overlay.dts"
dtc -@ -I dts -O dtb -o "$d/overlay.dtbo" "$d/overlay.dts"
n=/fragment@0/__overlay__/i2c@15d50000
test "$(fdtget "$d/overlay.dtbo" "$n" status)" = disabled
test "$(fdtget "$d/overlay.dtbo" "$n/pmic@60" status)" = disabled
test "$(fdtget -t x "$d/overlay.dtbo" "$n/pmic@60" reg)" = 60
test "$(fdtget -t u "$d/overlay.dtbo" "$n/pmic@60/regulators/buck" regulator-min-microvolt)" = 1500000
test "$(fdtget -t u "$d/overlay.dtbo" "$n/pmic@60/regulators/buck" regulator-max-microvolt)" = 1600000
test "$(fdtget -t u "$d/overlay.dtbo" "$n/pmic@60/regulators/ldo1" regulator-min-microvolt)" = 1800000
test "$(fdtget -t u "$d/overlay.dtbo" "$n/pmic@60/regulators/ldo4" regulator-min-microvolt)" = 3000000
fdtget -t s "$d/overlay.dtbo" /__fixups__ soc >/dev/null
fdtget -t s "$d/overlay.dtbo" /__fixups__ cmu_cmgp >/dev/null
fdtget -t s "$d/overlay.dtbo" /__fixups__ pinctrl_cmgp >/dev/null
sha256sum "$d/overlay.dtbo"
printf '%s\n' '10 structural disabled-overlay assertions PASS (no hardware)'
