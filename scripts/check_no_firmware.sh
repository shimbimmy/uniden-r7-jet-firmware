#!/usr/bin/env bash
# Fails if a file that git tracks, or would add, looks like firmware.
# media/ and the pictures in history/ may be bigger, but only real pictures and videos.
# history/parts/ holds our own bytes of each version, so those stay small.
set -euo pipefail
cd "$(git rev-parse --show-toplevel)"
bad=0
while IFS= read -r -d '' f; do
  [ -f "$f" ] || continue
  why=
  low="${f,,}"
  case "/$low" in
    *.bin|*.hex|*.elf|*.fw|*.o|*.zip|*.7z|*.exe|*.raw) why="file type" ;;
    */stock/*|*/ref/*|*/release/*) why="folder" ;;
  esac
  limit=3000000
  if [ -z "$why" ] && [[ "$low" =~ ^(media|history/(films|originals|thumbs))/ ]]; then
    limit=16000000
    head="$(head -c 12 "$f" | od -An -tx1 | tr -d ' \n')"
    case "$low:$head" in
      *.png:89504e47*|*.gif:47494638*|*.jpg:ffd8ff*|*.mp4:????????66747970*|*.svg:3c737667*|*.webp:52494646????????57454250) ;;
      *) why="not a real picture or video" ;;
    esac
  fi
  [[ "$low" != *.r7part ]] || limit=200000
  [ -n "$why" ] || [ "$(wc -c < "$f")" -le "$limit" ] || why="too large"
  [ -z "$why" ] || { echo "NOT ALLOWED ($why): $f"; bad=1; }
done < <(git ls-files -z --cached --others --exclude-standard)
[ "$bad" = 0 ] && echo "No firmware files found."
exit "$bad"
