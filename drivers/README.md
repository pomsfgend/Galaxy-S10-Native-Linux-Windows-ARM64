# Драйверы: карта исходников / Driver source map

Правьте реальные исходники по ссылке, не копируйте их между версиями. / Change canonical sources, do not duplicate them.

| Драйвер / Device | Canonical sources | Actual state |
| --- | --- | --- |
| Windows UFS | [PnP lifecycle](ufs-pnp-lifecycle-isolated/), [workspace/HCI](../experiments/20261227-handoff-review/windows/), [r4–r7](../experiments/20261227-native-ufs-r4-r7/), [r8 (INQUIRY)](../experiments/20261227-native-ufs-r8/) | 254/254 cumulative host checks, 12 ARM64 COFF library members, no SYS/owner/Windows boot / хостовые тесты, SYS, владелец и запуск не подтверждены |
| Windows ACPI/GIC/timer | [bootloader map](../bootloader/README.md) | offline/prototype |
| Linux DECON/Panfrost/thermal | [v9 kernel](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/linux/native-kde-source/post-login-v9/kernel) | native display active, no ripple/faster, owner confirmed OLED brightness adjustment / активен DECON, яркость меняется; resolution/GPU max unverified |
| Linux Wi-Fi | [v9 Wi-Fi](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/linux/native-kde-source/post-login-v9/wifi), [CID review](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/linux/native-kde-source/bcm4375-cid-review) | Semco discovered networks and connected / сети и подключение; Murata not tested / не проверен |
| Linux audio | [v9 audio](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/linux/native-kde-source/post-login-v9/audio) | quiet output remains |
| Linux sensors | [v9 sensor](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/linux/native-kde-source/post-login-v9/sensor) | accelerometer/auto-rotation not passed |
| Linux touch/KWin | [KWin v7 sources](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/linux/native-kde-source/post-login-v7/kwin), [Dolphin](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/linux/native-kde-source/post-login-v5/dolphin-touch) | basic touch and manual orientation work; global mouse emulation failed, latest gestures pending / касания и ручной поворот работают, глобальные жесты не прошли |
| Linux Bluetooth | [status](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/linux/STATUS.md) | device scan confirmed, pairing pending / поиск устройств подтверждён, pairing не проверен |
| Windows touch/battery | [touch parser](../components/touch-parser/), [gauge decoder](../components/battery-decoder/) | isolated test components, no hardware driver |

For USB, Bluetooth, camera, charge/power and additional drivers see the complete [live matrix / матрица](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/wiki/Driver-Matrix-and-Help-Wanted). No OEM binaries or full Windows driver kit are included.
