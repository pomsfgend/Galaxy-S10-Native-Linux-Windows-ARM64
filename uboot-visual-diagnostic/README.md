# U-Boot visual diagnostic (source-only)

Target reference: Samsung Galaxy S10 SM-G973F (beyond1lte), upstream [chiffathefox/u-boot at dec4927b4ad5b789b0854050096fc80250627de7](https://github.com/chiffathefox/u-boot/tree/dec4927b4ad5b789b0854050096fc80250627de7). This is a separate diagnostic presentation patch, **not an UFS repair**.

- Use the existing 16×32 video-console font rather than the smaller default font.
- Count failed OCS completions per controller. Show first occurrence, changed status and powers of two on the graphical console; preserve repeat diagnostics through the existing serial stderr path.
- Report SCSI status only when the original successful OCS and normal response path already obtains it. Never inspect an invalid response/sense after a failed OCS.
- Preserve the original failing return value and transport lifecycle. No initialization, partition, firmware-trust or signing changes.

The patches to `drivers/ufs/ufs.h` and `drivers/ufs/ufs-uclass.c` are GPL-2.0-or-later (original SPDX GPL-2.0+); original U-Boot copyright and file notices remain in the pinned source. See [upstream U-Boot license notice](https://github.com/chiffathefox/u-boot/blob/dec4927b4ad5b789b0854050096fc80250627de7/Licenses/README). The source patch is distributed under the applicable upstream terms. No compiled binaries, raw logs, device dumps, or complete third-party source tree are included here.

The host routing test models only the counter/display rule. The actual ARM64 build and ordinary image-format structural checks also passed; see BUILD-RECEIPT.json. Device testing of this diagnostic variant was pending at publication. The prior U-Boot hardware run reached storage initialization but encountered OCS_FATAL_ERROR before Linux kernel execution; no successful Linux boot is claimed.
