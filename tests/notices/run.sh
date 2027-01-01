#!/bin/bash
# tests/notices/run.sh : which notices are red with the warning sign: every one the app's sources say, by the app's own function
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/../.." && pwd)"; B="$ROOT/build/notices"; mkdir -p "$B"
python3 - "$ROOT" "$B" <<'P'
import glob,json,re,sys
R,B=sys.argv[1:]; s=open(R+'/src/core/app.c',encoding='utf-8').read(); a=s.index('enum { TK_NONE'); open(B+'/part.h','w',encoding='utf-8').write(s[a:s.index('void toast(const char *msg',a)])
assert 'warn' in json.load(open(R+'/assets/icons.json',encoding='utf-8'))
said=set()
for f in glob.glob(R+'/src/**/*.c',recursive=True):
    for m in re.finditer(r'\btoast\((.*?);',open(f,encoding='utf-8').read()): said|=set(re.findall(r'"((?:[^"\\]|\\.){6,})"',m[1]))
open(B+'/said.h','w',encoding='utf-8').write('static const char *SAID[] = { '+', '.join('"%s"'%x for x in sorted(said))+' };\n')
P
cc -std=gnu11 -D_GNU_SOURCE -Wall -O1 -g ${SB_ASAN:+-fsanitize=address,undefined} -I"$B" "$ROOT/tests/notices/test_notices.c" -o "$B/test"
"$B/test"
