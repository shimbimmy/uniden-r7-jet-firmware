#!/bin/bash
# nvbuild.sh: builds this tree's theme/ and prints the free bytes of all areas together. nothing outside this tree is written
cd "$(dirname "$0")/../theme"; o=$(bash cc.sh 2>&1); r=$?; echo "$o" | grep "free\|rror\|needs\|undefined" | head -8; [ $r = 0 ] || { echo BUILD FAILED; exit 1; }
[ "$1" = size ] && exit 0; o=$(python3 patch.py 2>&1) || { echo PATCH FAILED; echo "$o" | tail -3; exit 1; }; mkdir -p ../release; mv R7*_UNTESTED.bin ../release/; ls ../release/R7*_UNTESTED.bin
