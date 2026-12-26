# How this page stays up to date

[← Back to the front page](../README.md)

| What | Who | When |
| --- | --- | --- |
| `README.md`, `WARNINGS.md`, `docs/` | The chat that made the change, plus a scheduled check every 6 hours | When a version, feature, test result or rule changes |
| `media/` | Filmed again from the new build | When a version changes how something looks |
| `installer/index.html` | Handed over by the firmware chat, finished and tested. Check it for Uniden code before adding it | When a new version is ready for the installer |
| `bench/index.html` | One page made from the firmware chat's bench, without personal banner texts. Check it for Uniden code before adding it | When the firmware chat changes its bench |
| `firmware/`, `docs/BUILDING.md` | A clean copy of the firmware chat's source, without personal texts and places. Made by a script, not edited here. The copy has to build the same theme as the finished build, and the guide is tried on an empty computer | When a new version is finished |

GitHub does not see the chats. A change shows up here only after one of these updates runs.

## For a new version
1. Pick the version number by the rules in [CHANGELOG.md](CHANGELOG.md), and add a row with its build number.
2. Update the numbers in [STATUS.md](STATUS.md), the badges in `media/badges/`, and the table on the front page.
3. Update [FEATURES.md](FEATURES.md) and the gallery if something new can be seen.
4. Describe the theme as it is. No "new in" marks: what changed belongs in the changelog only.
5. Run `bash scripts/check_no_firmware.sh`, pull, commit and push to `main`.

## Pictures and videos
- **Only recordings of a real build** in the emulator. Say which build. A mockup must be labeled as one.
- **Clips:** animated WebP without loss, 3 times the real size without smoothing, 20 pictures a second like the theme, best under 0.5 MB. The banner and `media/watch/` are GIFs. **Videos:** MP4 under 16 MB.
- **No photos or videos of the owner's real detector.** The owner does not want them here. The only banner plane text shown is LOOK AT THE ROAD.
- GitHub does not play the videos in `media/video/` on its pages. Show a GIF from `media/watch/` and link the video only as a download (`?raw=true`).
- `media/social-preview.png` is the picture for shared links, 1280 x 640. After changing it, the owner uploads it again in the settings.
- The build itself never goes in here, only what it shows on the screen.

## The web pages
The installer and the bench are opened through GitHub Pages: [https://shimbimmy.github.io/uniden-r7-jet-firmware/installer/](https://shimbimmy.github.io/uniden-r7-jet-firmware/installer/) and [https://shimbimmy.github.io/uniden-r7-jet-firmware/bench/](https://shimbimmy.github.io/uniden-r7-jet-firmware/bench/). Pages serves the files of `main` as they are, so a push updates them after a minute or two. `index.html` in the main folder is the small start page, and `.nojekyll` keeps GitHub from rebuilding anything.

## Going public
Only the owner does this. The links to the installer and the bench do not open before step 2.
1. **Settings**, **General**, at the bottom: **Change repository visibility**, **Public**.
2. **Settings**, **Pages**: under **Branch** choose `main` and `/ (root)`, then **Save**.
3. **Settings**, **General**, **Social preview**, **Edit**: upload `media/social-preview.png`.
4. Open the installer and the bench from the front page, make a file, load it on the bench, and flash it.
