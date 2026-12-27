# First test on a PC

[Русский](README.md)

No phone is required. This fetches two pinned source revisions, then builds and runs five groups of checks. It is not an OS installer and will not flash a device.

1. Use Ubuntu 24.04 x86-64. On Windows 10/11 install [Ubuntu 24.04 in WSL2](https://learn.microsoft.com/windows/wsl/install) with `wsl --install -d Ubuntu-24.04` in PowerShell; run the following in the **Ubuntu terminal**.
2. This block downloads one small file from a fixed commit, verifies its checksum **before execution**, and creates a workspace. Network access is required. Do not run Python as root.

```bash
sudo apt update && sudo apt install git curl python3 clang-19 gnupg gpgv util-linux e2fsprogs
mkdir -p ~/s10-check && cd ~/s10-check
curl -fL https://raw.githubusercontent.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/3150d491c53babf2c3541372d21eadb278015f91/build/s10-bootstrap.py -o s10-bootstrap.py &&
printf '%s  %s\n' fd96c3fec600c3ae1f84ed1fff13e9046ea917f9886bf7e36c09c11cd5a64d84 s10-bootstrap.py | sha256sum -c - &&
python3 s10-bootstrap.py
```

3. Success: the last line starts with `PASS: published offline host tests`. This is a PC result. On `STOP:`, note the command, OS and first meaningful error, not just the final line, then [report it](../REPORTING.en.md). Reruns can reuse clean pinned checkouts; do not delete local edits to make a run pass.
4. **For developers:** inspect the build plan without writing a device:

```bash
cd s10-build-workspace/linux/linux-autobuilder
python3 builder.py plan
python3 builder.py --help
python3 adapters.py --help
```

[Full build recipe and options](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/linux/linux-autobuilder/BUILD-RECIPE.md) · [historical kernel and U-Boot build audit](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/tree/linux/builder/reviews/clean-baseline-20261226) · [Mu #123 source inputs](mu123-reproducibility-review-20261227/README.md) · [bootstrap verification record](verified-checkpoint.md).

Optional: `python3 s10-bootstrap.py --fetch-inputs` fetches the locked inputs (~1.45 GB minimum plus source and outputs). Availability of historical upstream files is not guaranteed. The historical kernel uses Clang/LLD 21.1.8 and pahole 1.32; U-Boot uses AArch64 GCC 13.3. These are separate from Clang 19 used in the PC test. A dedicated ARM64 worker is needed for rootfs assembly. Windows driver development: [Microsoft WDK](https://learn.microsoft.com/windows-hardware/drivers/download-the-wdk). [Previous full recipe](https://github.com/pomsfgend/Galaxy-S10-Native-Linux-Windows-ARM64/blob/3150d491c53babf2c3541372d21eadb278015f91/build/README.md).
