#!/bin/bash
# tests/profpics/run.sh : the profiles' pictures: how one sits in its circle, what a link leads to (src/core/profpics.c), GIFs frame by frame (src/ui/gif.c)
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/../.." && pwd)"; mkdir -p "$ROOT/build"
cc -std=c11 -D_GNU_SOURCE -Wall -Wextra -Werror -Wno-unused-parameter -O1 -g ${SB_ASAN:+-fsanitize=address,undefined} \
  -I"$ROOT/src" -I"$ROOT/third_party/stb" "$ROOT/tests/profpics/test_profpics.c" "$ROOT/src/core/profpics.c" "$ROOT/src/ui/gif.c" -lm -o "$ROOT/build/profpics_test"
"$ROOT/build/profpics_test"
