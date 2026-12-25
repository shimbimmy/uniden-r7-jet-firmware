#!/usr/bin/env bash
# Fails if a file that git tracks, or would add, looks like firmware.
set -euo pipefail
cd "$(git rev-parse --show-toplevel)"
bad=0
while IFS= read -r -d '' f; do
  [ -f "$f" ] || continue
  why=
  case "/${f,,}" in
    *.bin|*.hex|*.elf|*.fw|*.o|*.zip|*.7z|*.exe) why="file type" ;;
    */stock/*|*/ref/*|*/release/*) why="folder" ;;
  esac
  [ -n "$why" ] || [ "$(wc -c < "$f")" -le 3000000 ] || why="larger than 3 MB"
  [ -z "$why" ] || { echo "NOT ALLOWED ($why): $f"; bad=1; }
done < <(git ls-files -z --cached --others --exclude-standard)
[ "$bad" = 0 ] && echo "No firmware files found."
exit "$bad"
