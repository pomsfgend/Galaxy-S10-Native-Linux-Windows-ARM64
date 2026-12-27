#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
SG_DIR=${SG_DIR:-../20261227-native-ufs-r8-request-lifetime-review}
build=$(mktemp -d)
trap 'rm -f -- "$build/test"; rmdir -- "$build"' EXIT
${CC:-gcc} -std=c17 -Wall -Wextra -Werror -fsanitize=undefined -O1 -Ihost-fixture -I"$SG_DIR" "$SG_DIR/sg_review.c" "$SG_DIR/sg_review_wdk.c" build_review_wdk.c test_build_review.c -o "$build/test"
"$build/test"