#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
build=$(mktemp -d)
trap 'rm -f -- "$build/pure" "$build/wrapper"; rmdir -- "$build"' EXIT
${CC:-gcc} -std=c17 -Wall -Wextra -Werror -fsanitize=undefined -O1 g973f_cold_hci.c test_expected.c -o "$build/pure"
"$build/pure"
${CC:-gcc} -std=c17 -Wall -Wextra -Werror -fsanitize=undefined -O1 -Ihost-fixture g973f_cold_hci.c expected_hci_wdk.c test_expected_wdk.c -o "$build/wrapper"
"$build/wrapper"