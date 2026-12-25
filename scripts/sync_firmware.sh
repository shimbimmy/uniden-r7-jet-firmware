#!/usr/bin/env bash
# sync_firmware.sh SOURCE_REPO [BRANCH] : replaces firmware/ with the committed files of the theme's own repository.
# Leaves out firmware, build output and kit pictures. Does not commit or push.
set -euo pipefail
src=$(realpath "${1:?usage: sync_firmware.sh SOURCE_REPO [BRANCH]}"); ref=${2:-HEAD}
cd "$(git rev-parse --show-toplevel)"
id=$(git -C "$src" rev-parse --verify "$ref^{commit}")
tmp=$(mktemp -d); trap 'rm -rf "$tmp"' EXIT
git -C "$src" archive "$id" | tar -x -C "$tmp"
find "$tmp" -depth \( -iname '*.bin' -o -iname '*.hex' -o -iname '*.elf' -o -iname '*.fw' -o -iname '*.o' -o -iname '*.zip' \
  -o -name __pycache__ -o -name stock -o -name ref -o -name release -o -name 'Shimradar_*kit*' \) -exec rm -rf {} +
[ -n "$(ls -A "$tmp")" ] || { echo "Nothing to copy from $ref"; exit 1; }
rm -rf firmware; mkdir firmware; cp -a "$tmp"/. firmware/
printf 'Copied from branch or tag: %s\nCommit: %s\nCommitted: %s\n' "$ref" "$id" "$(git -C "$src" show -s --format=%cI "$id")" > firmware/SOURCE.txt
bash scripts/check_no_firmware.sh
echo "firmware/ now matches $ref ($id)"
