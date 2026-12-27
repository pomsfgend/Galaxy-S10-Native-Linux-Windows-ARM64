#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
build=$(mktemp -d)
trap 'rm -f -- "$build/pure" "$build/wrapper"; rmdir -- "$build"' EXIT
${CC:-gcc} -std=c17 -Wall -Wextra -Werror -fsanitize=undefined -O1 sg_review.c test_sg_review.c -o "$build/pure"
"$build/pure"
${CC:-gcc} -std=c17 -Wall -Wextra -Werror -fsanitize=undefined -O1 -Ihost-fixture sg_review.c sg_review_wdk.c test_wrapper.c -o "$build/wrapper"
"$build/wrapper"