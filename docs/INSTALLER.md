# The installer

[← Back to the front page](../README.md)

The themed firmware contains Uniden's code, so it cannot be shared. The installer solves that: **you bring Uniden's own file, and it adds the theme on your computer.** Nothing is uploaded, and the page holds none of Uniden's firmware.

> [!WARNING]
> **The installer makes version 3.5 (build 234). That version and its options were tested in the emulator only, not on a real R7 yet.** The first installer, without options, made 3.4 (build 232). The owner drove with that one and it works.

**On this page:** [Use it](#use-it) · [Options](#options) · [Good to know](#good-to-know) · [What was tested](#what-was-tested) · [Risks](#risks)

## Use it
1. Open [**SHIMRADAR_installer.html**](../installer/SHIMRADAR_installer.html) on GitHub and click **Download raw file**, the arrow at the top right of the file. GitHub shows only the code of the page, so it has to be on your computer.
2. Open the downloaded file in your browser. It also works without internet.
3. Get Uniden's firmware **1.53 for the R7**, US version, from [Uniden's download page](https://www.uniden.info/download/index.cfm?s=R7). Unzip it if needed. **Keep this file.** You need it to go back.
4. Drop the `.bin` file on the installer page.
5. Pick your options, or leave everything as it is. The preview runs the very file you are about to save.
6. Read the risks, tick the box and click **Download the themed file**.
7. Put it on the detector. The steps are in [FLASHING.md](FLASHING.md).

<img src="../media/installer/options.png" alt="The installer page with the live preview and some of the options" width="100%">

## Options
| Option | Choices |
| --- | --- |
| Name in the start-up film | Up to 9 letters: A to Z, 0 to 9, space, dash, dot and ! |
| Banner plane | Up to three texts of 19 characters. The first one comes about half of the time. No text means no plane |
| HUD colour | Green, blue, red, purple, cyan or amber |
| Background | A surprise at every start, or always mountains, city, neon city or volcano |
| Sky | Real day and night for your area, always day, or always night |
| Snow from December to February | On or off |
| Visitors | Untick the ones you do not want. At least 4 by day and 4 by night have to stay |
| Build number | Type the number that is on your detector now, and the new file gets the next one |

<img src="../media/installer/hud-colors.png" alt="The six HUD colours: green, blue, red, purple, cyan and amber" width="100%">

_Pictures of 3.5 (build 234) in the emulator._

**Alerts come first.** The colours of the alerts are the same with every HUD colour, and the options are not meant to change when or how an alert sounds. They only change stored texts, colours and numbers, not the program itself.

## Good to know
- **Build number:** Uniden's tool skips a file whose number is not higher than the one on the detector. Changing your options later? Fill in the last option.
- **Sunrise and sunset** are usually right to about 5 minutes up to latitude 45. In midwinter they are 10 to 25 minutes off near latitude 50, and more than an hour near 60. Places beyond 60 cannot be chosen.
- **The clock** is Uniden's own. Set its time zone in the R7's menu.
- **Snow** follows the northern winter, also in the southern half of the world.
- **Only Uniden's untouched US file, version 1.53 for the R7,** is accepted. Any date of the camera list is fine.

## What was tested
**On the real R7**
- ✅ 3.4 (build 232) from the first installer, without options: the owner drove with it and it works.
- ❌ 3.5 and the options: not tried yet.

**In the emulator**
- Every option.
- Alerts with two mixes of options, 66 drives next to Uniden's firmware. 65 matched. In the other one, with two signals and mute on, the screen moved to the second signal about 0.1 seconds late. The options did not cause it.
- The full test round of 3.5 was ended early. The numbers are in [STATUS.md](STATUS.md).

**Checked again before it was added here**
- With Uniden's file and no options, it made exactly the file that was tested.
- It refused a damaged file, an incomplete file and one that already had the theme.
- It worked offline and did not try to load anything from the internet.
- It holds no piece of Uniden's file of 16 bytes or more, apart from plain filler where the same byte or two repeat.

## Risks
- **A bad flash can leave the detector unusable.** Recovery is [untested](FLASHING.md#if-the-detector-does-not-start) and not guaranteed.
- **A bug in the theme could delay or hide an alert.** An emulator cannot prove how a real detector behaves.
- **Nobody can test every mix of options** on a real R7.
- Uniden's file holds a second screen program for R7s with another chip. The theme leaves that one alone, so it should simply not show up on such an R7. Nobody has tested one.
- It may affect the warranty, and radar detectors are restricted or illegal in some places.

## Not in it
Your own mix of backgrounds needs a little new firmware code, and day and night on a timer needs more. Both are left out for now.
