#!/bin/bash
set -euo pipefail
: "${WDK_INCLUDE:?SDK/WDK exact Include version directory}"
: "${WDK_ARM64_LIB:?matching km/arm64 library directory}"
: "${MSVC_INCLUDE:?MSVC include directory}"
: "${BUILD_DIR:?new empty output directory}"
mkdir -p "$BUILD_DIR"
if [[ -n $(ls -A "$BUILD_DIR") ]]; then echo "Output directory is not empty" >&2; exit 1; fi
BUILD_DIR=$(realpath "$BUILD_DIR")
cd "$(dirname "$0")"
SG_DIR=${SG_DIR:-../20261227-native-ufs-r8-request-lifetime-review}
flags=(--target=aarch64-pc-windows-msvc -std=c17 -ffreestanding -fms-extensions -fms-compatibility -D_ARM64_=1 -D_ARM64_WINAPI_PARTITION_DESKTOP_SDK_AVAILABLE=1 -D_KERNEL_MODE=1 -D_WIN64=1 -DNTDDI_VERSION=0x0A00000C -D_WIN32_WINNT=0x0A00 -isystem "$MSVC_INCLUDE" -isystem "$WDK_INCLUDE/km" -isystem "$WDK_INCLUDE/shared" -isystem "$WDK_INCLUDE/ucrt" -I"$SG_DIR" -Wall -Wextra -Werror -O2)
for n in sg_review sg_review_wdk; do "${CLANG:-clang-19}" "${flags[@]}" -c "$SG_DIR/$n.c" -o "$BUILD_DIR/$n.arm64.obj"; done
"${CLANG:-clang-19}" "${flags[@]}" -c build_review_wdk.c -o "$BUILD_DIR/build_review_wdk.arm64.obj"
"${LLD_LINK:-lld-link-19}" /dll /noentry /nodefaultlib /machine:arm64 /subsystem:native /export:G973fPrepareReadBuildReview /export:G973fConsumeReadBuildReview "/out:$BUILD_DIR/BUILDIO-REVIEW-NOT-A-DRIVER.dll" "$BUILD_DIR/sg_review.arm64.obj" "$BUILD_DIR/sg_review_wdk.arm64.obj" "$BUILD_DIR/build_review_wdk.arm64.obj" "$WDK_ARM64_LIB/storport.lib" "$WDK_ARM64_LIB/ntoskrnl.lib"