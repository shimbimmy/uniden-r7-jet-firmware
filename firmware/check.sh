#!/bin/bash
# check.sh [AT_ONCE] : tries the newest build in release/ on the emulated detector, next to Uniden's own firmware. results in out/check/
# a test that ran to its end is not a test that is fine: read what it wrote. docs/BUILDING.md says what to look for
H="$(cd "$(dirname "$0")" && pwd)"; export H O="$H/out/check" FW="$(ls -t "$H"/release/*_UNTESTED.bin | head -1)"; rm -rf "$O"; mkdir -p "$O"; echo "build: $FW"
one(){ IFS='|' read -r n d c <<< "$1"; cd "$H/$d"; t=$(date +%s); timeout 1800 bash -c "$c" > "$O/$n.txt" 2>&1; r=$?; [ $r = 0 ] && w=ended || w="STOPPED ($r)"; printf '%-12s %s after %s s: %s\n' "$n" "$w" $(( $(date +%s)-t )) "$(tail -1 "$O/$n.txt" | cut -c1-150)"; }; export -f one
(cd tools; python3 -c 'import fast'); tr '\n' '\0' < tools/check.txt | xargs -0 -P"${1:-3}" -I{} bash -c 'one "$1"' _ {}
