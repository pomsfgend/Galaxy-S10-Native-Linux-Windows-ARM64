# U-Boot physical-GPT routing diagnostic

This incremental source-only patch targets the existing normal GPT/ESP layout used for the SM-G973F Linux experiment. It applies after the previous [visual diagnostic patch](../uboot-visual-diagnostic/diagnostic-visual-only.patch) on [chiffathefox/u-boot at dec4927b4ad5b789b0854050096fc80250627de7](https://github.com/chiffathefox/u-boot/tree/dec4927b4ad5b789b0854050096fc80250627de7).

The author's nested-partition map expects a disk image containing its own partition table inside physical GPT partition 31. That is not this experiment's layout: the EFI System Partition is already a physical GPT entry (37). The original preboot path could therefore report a missing *nested* partition table even after obtaining a physical partition's geometry. This is a separate issue from UFS command completion errors.

The delta removes the nested mapping, uses ordinary read-only physical partition lookup and ESP file listing for the configured layout, and retains the standard UEFI Boot Manager and existing menu. The numeric partition argument to the partition command is decimal (base-auto parse in `cmd/part.c`); the filesystem device/partition selector is hexadecimal (see `disk/part.c`). This layout is **not universal**; do not assume the same ESP number on other installations.

The only UFS driver change is diagnostic reporting of already available SCSI command metadata (opcode/name, target/LUN, data length) together with the existing completion status. Failed OCS still returns the original error; no unvalidated response or sense is read, and no transport, retry, power, firmware trust, or partition-writing behavior is introduced. Existing Boot Manager selection and firmware policy remain unchanged.

Modified UFS sources retain their original GPL-2.0-or-later (SPDX GPL-2.0+) terms and notices. U-Boot's overall license and file-level terms are documented in the [pinned upstream license notice](https://github.com/chiffathefox/u-boot/blob/dec4927b4ad5b789b0854050096fc80250627de7/Licenses/README).

The source patch and host-only routing/radix test are included. Actual ARM64 compilation and ordinary Android v0 image structural validation passed; see BUILD-RECEIPT.json. No complete source tree, binaries, private identifiers, raw logs or device dumps are included. Hardware testing of this variant is pending; successful Linux boot or a UFS-controller repair has not been demonstrated.
