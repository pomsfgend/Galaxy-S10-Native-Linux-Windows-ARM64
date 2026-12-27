#!/bin/bash
set -euo pipefail
: "${WDK_INCLUDE:?SDK/WDK exact Include version directory}"
: "${MSVC_INCLUDE:?MSVC include directory}"
: "${BUILD_DIR:?new empty output directory}"
mkdir -p "$BUILD_DIR"
if [[ -n $(ls -A "$BUILD_DIR") ]]; then echo "Output directory is not empty" >&2; exit 1; fi
BUILD_DIR=$(realpath "$BUILD_DIR")
cd "$(dirname "$0")"
flags=(--target=aarch64-pc-windows-msvc -std=c17 -ffreestanding -fms-extensions -fms-compatibility -D_ARM64_=1 -D_ARM64_WINAPI_PARTITION_DESKTOP_SDK_AVAILABLE=1 -D_KERNEL_MODE=1 -D_WIN64=1 -DNTDDI_VERSION=0x0A00000C -D_WIN32_WINNT=0x0A00 -isystem "$MSVC_INCLUDE" -isystem "$WDK_INCLUDE/km" -isystem "$WDK_INCLUDE/shared" -isystem "$WDK_INCLUDE/ucrt" -Wall -Wextra -Werror -O2)
for n in g973f_cold_hci expected_hci_wdk; do "${CLANG:-clang-19}" "${flags[@]}" -c "$n.c" -o "$BUILD_DIR/$n.arm64.obj"; done