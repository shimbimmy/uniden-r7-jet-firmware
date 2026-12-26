# How this page stays up to date

[← Back to the front page](../README.md)

The pages follow the finished versions of the theme.

| What | When it changes |
| --- | --- |
| `README.md`, `WARNINGS.md`, `docs/` | When a version, feature, test result or rule changes |
| `media/` | Filmed again when a version changes how something looks |
| `installer/index.html` | A new page for every version, checked for Uniden code before it goes in |
| `bench/index.html` | When the bench itself changes |
| `firmware/`, `docs/BUILDING.md` | When a version is finished. The source here has to build the same theme, and the guide is tried on an empty computer |

## For a new version
1. Pick the version number by the rules in [CHANGELOG.md](CHANGELOG.md), and add a row with its build number.
2. Update the numbers in [STATUS.md](STATUS.md), the badges in `media/badges/`, and the table on the front page.
3. Update [FEATURES.md](FEATURES.md) and the gallery if something new can be seen.
4. Describe the theme as it is. No "new in" marks: what changed belongs in the changelog only.
5. Run `bash scripts/check_no_firmware.sh`, pull, commit and push to `main`.

## Pictures and videos
- **Only recordings of a real build** in the emulator. Say which build. A mockup must be labeled as one.
- **Clips:** animated WebP without loss, 3 times the real size without smoothing, 20 pictures a second like the theme, best under 0.5 MB. The banner and `media/watch/` are GIFs. **Videos:** MP4 under 16 MB.
- **No photos or videos of the owner's real detector.** Banner clips show LOOK AT THE ROAD.
- GitHub does not play the videos in `media/video/` on its pages. Show a GIF from `media/watch/` and link the video only as a download (`?raw=true`).
- `media/social-preview.png` is the picture for shared links, 1280 x 640. After changing it, upload it again in the repository's settings.
- The build itself never goes in here, only what it shows on the screen.

## The web pages
The installer and the bench are opened through GitHub Pages: [https://shimbimmy.github.io/uniden-r7-jet-firmware/installer/](https://shimbimmy.github.io/uniden-r7-jet-firmware/installer/) and [https://shimbimmy.github.io/uniden-r7-jet-firmware/bench/](https://shimbimmy.github.io/uniden-r7-jet-firmware/bench/). Pages serves the files of `main` as they are, so a push updates them after a minute or two. `index.html` in the main folder is the small start page, and `.nojekyll` keeps GitHub from rebuilding anything.
