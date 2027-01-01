#!/bin/bash
# tests/marksfx/run.sh : a mark taken on the card at a film's end: kept at once, its motion, then the card goes
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/../.." && pwd)"; B="$ROOT/build/marksfx"; mkdir -p "$B/GLES2"
echo 'typedef unsigned GLuint; typedef int GLint; typedef unsigned GLenum; typedef float GLfloat; typedef int GLsizei;' > "$B/GLES2/gl2.h"
python3 -c "import json,sys; d=json.load(open(sys.argv[1],encoding='utf-8')); assert all(k in d for k in ('tm_love','tm_none','tm_like','tm_no'))" "$ROOT/assets/icons.taste.json"
cc -std=gnu11 -D_GNU_SOURCE -Wall -Wno-unused -Wno-misleading-indentation -Wno-format-truncation -O1 -g -ffunction-sections -fdata-sections -Wl,--gc-sections -I"$B" -I"$ROOT/tests/profiles/stub" -I"$ROOT/src" -I"$ROOT/third_party/cjson" "$ROOT/tests/marksfx/test_marksfx.c" -lm -o "$B/test"
"$B/test"
