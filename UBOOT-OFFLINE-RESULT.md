# U-Boot offline reference build for SM-G973F

2026-12-25. This is a separate **offline comparison only**, not a released installer or a verified device boot. It uses exact public author source rather than a foreign prebuilt binary.

- Repository [chiffathefox/u-boot](https://github.com/chiffathefox/u-boot/tree/dec4927b4ad5b789b0854050096fc80250627de7), commit `dec4927b4ad5b789b0854050096fc80250627de7`, tree `55cb1dc653e6bf860f8e9215b08a2ac8b68a37b1`. The commit is unsigned; identity matched the repository record, not a claimed signature.
- Exact source archive 45,420,074 bytes, SHA-256 `874a7d43c0279564932e5a4823c0fe03517046182aee7a4801c0c8486b1c6437`. Official source config and beyond1lte DTS verified; no source patch.
- Standard AARCH64 GNU GCC 13.3 WSL build, unchanged exact configuration. First build reported missing official GnuTLS development header. Normal package dependency installed (11 new packages, no upgrades/removals), resumed same build. Final RC0, target link, DTB/FIT and OFCHK PASS.
- FIT default configuration is exact beyond1lte / Samsung Galaxy S10 SM-G973F; secondary beyond2lte configuration is not the selected G973F default. Presence of model DTB is not hardware proof.

| Artifact | Size bytes | SHA-256 |
|---|---:|---|
| u-boot.bin | 950472 | `cc149ea4b4025593f2c803c0ae09172754030394d363724eb357cae5bdab4266` |
| u-boot ELF64 AArch64 | 7927528 | `58359ec97bd72402ffa601a615c0842c5c3f9f3d450e59978410c37c7c5f6475` |
| Author-default structural Android BOOT v0 | 954368 | `9fa00237ffdf4d20fc538a68c74871c45f115ba70ebbd8725460ea1eb624c118` |

Standard [AOSP mkbootimg](https://android.googlesource.com/platform/system/tools/mkbootimg/+/refs/tags/android-14.0.0_r66/mkbootimg.py), upstream commit `7f8539f198317801620466035e04268541296758` (Ubuntu package 1:34.0.4-1build3 matched source). Author documents default image wrapping, no explicit header version; upstream default v0 was used for this isolated comparison instead of arbitrarily translating the Mu-Silicium v1 format. Standard unpacking passed; extracted kernel exactly matches the generated U-Boot binary, no ramdisk/second. No signing or trust changes; compatibility with our actual phone's previously observed v1 chain remains unverified. No deployable binary offered here.

Full source/archive/config/toolchain/initial and resumed logs/21 build artifact checks plus separate packaging proof are local in the project's `Arch ARM Linux/native-boot-offline-validation/U-Boot-dec4927b-offline-reference` directory. No raw device action, no installation of Linux rootfs, no OS boot. Current Windows partition remains intact. For source reference and author-reported boot architecture see [BOOT-ROUTE.md](BOOT-ROUTE.md). The matching [kernel/initramfs/rootfs overlay](KERNEL-FHANDLE-RESULT.md) is verified offline, but system placement and ordinary EFI startup are separate steps.

## First device test

After the owner installed the ordinary reference BOOT on their experimental unlocked S10, U-Boot executed but reported repeated UFS completion OCS 7 before partition/EFI data was available. Linux did not boot. Recovery subsequently read both unchanged GPT headers and the new ext4 UUID/boundary fingerprints. The [visual diagnostic variant](uboot-visual-diagnostic/README.md) is now prepared; a fix of the underlying storage failure has not been demonstrated.
