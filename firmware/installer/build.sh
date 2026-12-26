#!/bin/bash
# installer/build.sh VERSION NUMBER : makes installer/out/SHIMRADAR_installer.html from the newest file in release/, for example: bash installer/build.sh 1.1 240
# NUMBER is the build number the installer gives its files. the tests with every option need "npm install playwright" for the last step only
set -e; cd "$(dirname "$0")"; V=${1:?VERSION NUMBER}; N=${2:?VERSION NUMBER}; F=$(ls -t ../release/*_UNTESTED.bin | head -1); mkdir -p out
python3 make_theme.py "$N" "$V" "$F" "$PWD/../theme/shark.elf"; python3 shots.py out/shots.raw ../theme/shark.elf; python3 build_page.py out/shots.raw
node test_core.js; node test_options.js out/options; python3 test_options.py out/options ../theme/shark.elf
if node -e "require('playwright')" 2>/dev/null; then node test_page.js; else echo "the page itself was not tried: playwright is not installed"; fi
