#!/bin/bash
# tools/ci/all-tests.sh <folder>: every test under tests/, one after the other; each log and the summary into the folder
O="$PWD/${1:-out}"; mkdir -p "$O/pages"; bad=0
mkdir -p build/cl && ln -sf "$(command -v clang)" build/cl/cc
one() { # <name> <command...>
  local n=$1 t=$SECONDS r=0; shift; timeout 600 "$@" > "$O/$n.log" 2>&1 || r=$?
  if [ $r = 0 ]; then echo "ok    $n  $((SECONDS - t)) s" | tee -a "$O/summary.txt"; else bad=$((bad + 1)); echo "FAIL  $n  (code $r)" | tee -a "$O/summary.txt"; tail -25 "$O/$n.log" | cut -c1-500; fi; }
for d in tests/*/; do n=$(basename "$d"); [ -f "$d/run.sh" ] || continue
  case $n in
    best|dts|face|picsubs|reports) echo "--    $n  (needs the Mac preview, or a file given by hand)" | tee -a "$O/summary.txt" ;;
    homeslots|profiles|resample|forced|metarescue|proftrakt|sbx|taste|traktrows|traktwatch) one "$n" env PATH="$PWD/build/cl:$PATH" CC=clang bash "$d/run.sh" ;;
    calendar|catpick|topbar|folders|pick|still|eight|seven|four|more4) one "$n" env SB_ASAN=1 bash "$d/run.sh" "$O/pages" ;;
    picframe) one "$n" bash "$d/run.sh" "$O/pages" picture.png ;;
    *) one "$n" env SB_ASAN=1 bash "$d/run.sh" ;;
  esac; done
[ -f tests/mkvseek/run.py ] && one mkvseek env CFLAGS="-O1 -g -fsanitize=address,undefined" python3 -B tests/mkvseek/run.py
[ -f tests/kids/exit.sh ] && one kids-exit env SB_ASAN=1 bash tests/kids/exit.sh
echo "$bad failed"; exit $((bad > 0))
