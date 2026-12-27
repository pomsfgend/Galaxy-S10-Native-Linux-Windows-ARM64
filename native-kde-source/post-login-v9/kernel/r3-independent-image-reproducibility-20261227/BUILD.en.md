# R3: reproducible source build

[Русский](BUILD.md) · [Independent image comparison](README.en.md)

Independent public Linux R3 candidate for Samsung Galaxy S10 SM-G973F (beyond1lte), host-side build only. GitHub Actions actually completed, including all 24 module and DTB checks; this is not a hardware boot claim. No private initramfs, OEM firmware, signing keys or user data are included. The local R3 remains the authoritative kit; full source-tree byte equality was not established.

## Exact source

- Successful build commit: [b6c02373873b77c5603f7e93030c09bd004d7fcf](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/b6c02373873b77c5603f7e93030c09bd004d7fcf/ci/r3-linux-candidate).
- Manual-only workflow restored: [7f8e28376237102bbe6f3d9335412b6a33f096e7](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/7f8e28376237102bbe6f3d9335412b6a33f096e7). No recurring or push build should be enabled.
- Original upstream kernel: [omnipha cf43bd497a4775d2adc996d1a97f0af552e5874c](https://github.com/omnipha/linux-samsung-s10-exynos9820/tree/cf43bd497a4775d2adc996d1a97f0af552e5874c), exact public archive SHA256 `1e7b86d82acce16358a605fdc26e11c7cc158dcf1dda1206491247697be608f0`. Six reviewed changes, exact resolved config, separate sensor/DECON source, combined DT source and license notices are preserved in the candidate directory.
- Full candidate source-content tree (94,945 entries) SHA256 `cf2e1b8a61fde172cf3581c28ca1c8e958a56189353a039695aa8f5e3e4c8252`.

## Actual CI recipe

GitHub-hosted Ubuntu 24.04 x86_64; [successful run 52122651426](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/actions/runs/52122651426), job 161170877629. The workflow at `.github/workflows/r3-linux-candidate.yml` is manual-only in the isolated branch; GitHub may require that a dispatchable workflow be present on the default branch. Do not change the default branch or enable an automatic workflow just to run this guide. [Read the exact manual-only workflow](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/7f8e28376237102bbe6f3d9335412b6a33f096e7/.github/workflows/r3-linux-candidate.yml).

`SOURCE-SHA256SUMS` verifies the source bundle. All 17 exact toolchain packages are verified via signed LLVM/Debian/Ubuntu metadata, public verification keys and SHA256; the ordinary target GNU linker comes from signed Ubuntu APT. Clang/LLD 21.1.8, pahole 1.32, binutils-aarch64-linux-gnu 2.42-4ubuntu2.12. Scoped PATH matches the non-Rust local environment; genuine ARM64 user-space link passes. `olddefconfig` must preserve the expected SHA256 or the build stops. Never substitute unverified packages or relax the checks.

## Equivalent host invocation

The following is the existing CI recipe adapted to a fresh Ubuntu 24.04 x86_64 shell; the CI run is verified, this separate local invocation was not rerun. Internet access to the exact pinned public inputs is needed. It is not a fully disconnected offline installer. Use a disposable build directory with several GiB free disk space (CI preflight: at least 7 GiB available), sufficient memory for the four-job kernel build, and the normal signed APT repositories. If exact signed metadata or packages have changed or disappeared, STOP and review provenance; do not lower verification.

```bash
set -euo pipefail
# Ordinary host dependencies, as in the actual CI workflow.
sudo apt-get update
sudo apt-get install -y --no-install-recommends build-essential bc bison flex libssl-dev libelf-dev libdw-dev libstdc++-13-dev libgcc-13-dev rsync cpio kmod zstd python3 gnupg curl xz-utils git
apt-cache show binutils-aarch64-linux-gnu=2.42-4ubuntu2.12 | grep -Fx 'SHA256: 422e040beeb38c2f1dd6beaa0b22eed85e16aa7b2fe85d81961a04f1c3f0451c'
sudo apt-get install -y --no-install-recommends binutils-aarch64-linux-gnu=2.42-4ubuntu2.12
test "$(dpkg-query -W -f='${Version}' binutils-aarch64-linux-gnu)" = 2.42-4ubuntu2.12
# Source-only checkout; no push is needed.
git clone --single-branch -b ci/r3-linux-candidate-20261227 https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64.git r3-source
cd r3-source
git checkout --detach b6c02373873b77c5603f7e93030c09bd004d7fcf
(cd ci/r3-linux-candidate && sha256sum -c SOURCE-SHA256SUMS)
export GITHUB_WORKSPACE="$PWD"
export RUNNER_TEMP="$(mktemp -d)"
test "$(uname -m)" = x86_64
test "$(df --output=avail -B1 "$RUNNER_TEMP" | tail -1)" -ge 7516192768
python3 -u ci/r3-linux-candidate/build-r3-ci.py
(cd r3-ci-artifact && sha256sum -c SHA256SUMS)
```

The script downloads pinned source/toolchain packages, checks the exact pre/post source patch SHA256, verifies 24 ARM64 ELF/BTF/CRC/vermagic modules and compressed module bytes, generates the exact DTB, and creates `r3-ci-artifact/`. No phone installation, signing-policy change, flashing or repartitioning is part of this source-build procedure.

## Verified output

| File / result | Successful CI value |
|---|---|
| Release | `7.2.0-rc2-gcf43bd497a47-fhandle-s10v9-r3` |
| Config | `0a60e6a5c3510f9003a764d84be61f353bcb4f16aa981676f35f6b8e61a67e63` |
| Image | 39,430,656 bytes; `fbd20bbb2cc494962f4917766a9f8acdb61eaf2f3fb681daa67350b194a03c45` |
| DTB | 49,842 bytes; `8bc093da4b3cc85420205954e7abd832ddaa69648f5b15023f85e746c0469b79` |
| Module.symvers | `c0ec474a3b5a498884baf20304ecabe48c53910275dc1027c1503718d80d8a56` |
| Modules | 24/24 ELF64 AArch64, BTF, exact vermagic; 1,400/1,400 import CRCs, 13,292 exported signatures |
| Official artifact | 48,243,478 bytes; ZIP SHA256 `ad9b78f58f417f9b35442407e77a6812d3e2e332c13580ef20058ad978045814` |

ZIP content hashes 6/6, all 24 modules, CRCs and DTB were independently checked. The cloud and separately built local Images differed in only 88 bytes: 60 GNU build-ID bytes, 16 build-time string bytes, and 12 ASCII mtime bytes in the built-in CPIO. No difference in executable sections was observed. This does not establish full source-tree, module or whole-archive identity. Build timestamps/IDs can differ on reruns.

## Next step

Use the [project reporting guide](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/main/REPORTING.en.md) and hardware test workflow separately. Native runtime, combined private initramfs and flashing are outside this source-only guide.
