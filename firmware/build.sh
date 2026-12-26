#!/bin/bash
# build.sh : makes release/R7_Shimradar_JET_v<NUMBER>_UNTESTED.bin from this source and Uniden's file in stock/. the number is VER in theme/patch.py: raise it for every file you flash
cd "$(dirname "$0")"; for t in clang llc-18 ld.lld llvm-readelf llvm-nm readelf nm python3; do command -v $t >/dev/null || { echo "missing: $t. see docs/BUILDING.md"; exit 1; }; done
clang --version | grep -q "version 18\." || echo "note: made with clang 18.1.3. another version makes other code, which may not fit"
(cd theme; python3 r7file.py) && bash tools/nvbuild.sh
