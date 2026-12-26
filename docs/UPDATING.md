# How this page stays up to date

[← Back to the front page](../README.md)

| What | Who | When |
| --- | --- | --- |
| `README.md`, `WARNINGS.md`, `docs/` | The chat that made the change, plus a scheduled check every 6 hours | When a version, feature, test result or rule changes |
| `media/` | Filmed again from the new build | When a version changes how something looks |
| `installer/` | Handed over by the firmware chat, finished and tested. Check it for Uniden code before adding it | When a new version is ready for the installer |
| `bench/` | One page made from the firmware chat's bench, without personal banner texts. Check it for Uniden code before adding it | When the firmware chat changes its bench |
| `firmware/` | Copied with `scripts/sync_firmware.sh` | **On hold** until the finished 3.6 |

GitHub does not see the chats. A change shows up here only after one of these updates runs.

## For a new version
1. Pick the version number by the rules in [CHANGELOG.md](CHANGELOG.md), and add a row with its build number.
2. Update the numbers in [STATUS.md](STATUS.md), the badges in `media/badges/`, and the table on the front page.
3. Update [FEATURES.md](FEATURES.md) and the gallery if something new can be seen.
4. Run `bash scripts/check_no_firmware.sh`, pull, commit and push to `main`.

## Pictures and videos
- **Only recordings of a real build** in the emulator. Say which build. A mockup must be labeled as one.
- **Clips:** animated WebP without loss, 3 times the real size without smoothing, 20 pictures a second like the theme, best under 0.5 MB. The banner and `media/watch/` are GIFs. **Videos:** MP4 under 16 MB.
- **No photos or videos of the owner's real detector.** The owner does not want them here. The only banner plane text shown is LOOK AT THE ROAD.
- GitHub does not play the videos in `media/video/` on its pages. Show a GIF from `media/watch/` and link the video only as a download (`?raw=true`).
- The build itself never goes in here, only what it shows on the screen.
