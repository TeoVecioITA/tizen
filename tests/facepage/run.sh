#!/bin/bash
# tests/facepage/run.sh [folder] : the page a profile's face is chosen on, by the remote's keys and the mouse; the page as SVG into the folder
# (the page's file whole, what this part of it never calls left out at link time; the faces really drawn)
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/../.." && pwd)"; mkdir -p "$ROOT/build" ${1:+"$1"}
cc -std=gnu11 -D_GNU_SOURCE -Wall -Wextra -Wno-unused -Wno-unused-parameter -Wno-misleading-indentation -Wno-format-truncation -O1 -g -no-pie ${SB_ASAN:+-fsanitize=address,undefined} -Wl,--unresolved-symbols=ignore-all \
  -I"$ROOT/tests/svg" -I"$ROOT/tests/svg/stub" -I"$ROOT/tests/profiles/stub" -I"$ROOT/src" -I"$ROOT/third_party/cjson" \
  "$ROOT/tests/facepage/test_facepage.c" "$ROOT/src/ui/face.c" "$ROOT/src/ui/objface.c" "$ROOT/src/core/profpics.c" -lpthread -lm -o "$ROOT/build/facepage_test"
"$ROOT/build/facepage_test" "$@"
