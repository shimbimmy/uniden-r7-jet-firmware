# How this page stays up to date

[← Back to the front page](../README.md)

The pages follow the finished versions of the theme.

| What | When it changes |
| --- | --- |
| `README.md`, `WARNINGS.md`, `docs/` | When a version, feature, test result or rule changes |
| `media/` | Filmed again when a version changes how something looks |
| `installer/index.html` | A new page for every version, checked for Uniden code before it goes in |
| [Releases](https://github.com/shimbimmy/uniden-r7-jet-firmware/releases) | One for every version from 1.0 on, with that version's installer. The betas are not there |
| `docs/VERSION_HISTORY.md`, `history/` | When a version is finished: its entry, a moving picture, and our part of it. Linked from the changelog only |
| `bench/index.html` | When the bench itself changes |
| `firmware/`, `docs/BUILDING.md` | When a version is finished. The source here has to build the same theme, and the guide is tried on an empty computer |

## For a new version
1. Pick the version number by the rules in [CHANGELOG.md](CHANGELOG.md), and add a row with its build number.
2. Update the numbers in [STATUS.md](STATUS.md), the badges in `media/badges/`, and the table on the front page.
3. Update [FEATURES.md](FEATURES.md) and the gallery if something new can be seen.
4. Describe the theme as it is. No "new in" marks: what changed belongs in the changelog only.
5. Run `bash scripts/check_no_firmware.sh`, pull, commit and push to `main`.
6. Make its [release](#the-release).

## The release
Every version from 1.0 on has its own, so people can always get an older one again.

1. Copy `installer/index.html` and name it after the version, such as `SHIMRADAR_installer_1.1.html`. **That is the only file to attach.** Never a `.bin`, Uniden's or a themed one.
2. On GitHub, open **Releases**, **Draft a new release**. The tag is `v` and the version, such as `v1.1`, on the newest commit of `main`. The title is `SHIMRADAR JET 1.1`.
3. In the text: what changed, what was tested in the emulator and what on a real R7, how to use the file, and the note about your own risk. The text of 1.0 is a good start.
4. Attach the file, tick **Set as the latest release** and publish.
5. Download the file from the release, open it and make a themed file with it. It has to be the same as the one from the web page.

GitHub adds two "Source code" files to every release by itself. They are a copy of this repository, so `check_no_firmware.sh` covers them.

## Pictures and videos
- **Only recordings of a real build** in the emulator. Say which build. A mockup must be labeled as one.
- **Clips:** animated WebP without loss, 3 times the real size without smoothing, 20 pictures a second like the theme, best under 0.5 MB. The banner and `media/watch/` are GIFs. **Videos:** MP4 under 16 MB.
- **`history/`:** `films/` are clips of each build, `originals/` pictures and videos made at the time, `parts/` our bytes of each version and nothing of Uniden's. `history/index.html` puts a part and Uniden's own 1.53 file together.
- **No photos or videos of the owner's real detector.** Banner clips show LOOK AT THE ROAD.
- GitHub does not play the videos in `media/video/` on its pages. Show a GIF from `media/watch/` and link the video only as a download (`?raw=true`).
- `media/social-preview.png` is the picture for shared links, 1280 x 640. After changing it, upload it again in the repository's settings.
- The build itself never goes in here, only what it shows on the screen.

## The web pages
The installer and the bench are opened through GitHub Pages: [https://shimbimmy.github.io/uniden-r7-jet-firmware/installer/](https://shimbimmy.github.io/uniden-r7-jet-firmware/installer/) and [https://shimbimmy.github.io/uniden-r7-jet-firmware/bench/](https://shimbimmy.github.io/uniden-r7-jet-firmware/bench/). Pages serves the files of `main` as they are, so a push updates them after a minute or two. `index.html` in the main folder is the small start page, and `.nojekyll` keeps GitHub from rebuilding anything.
