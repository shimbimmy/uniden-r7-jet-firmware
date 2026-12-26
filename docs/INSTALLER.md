# The installer

[← Back to the front page](../README.md)

The themed firmware contains Uniden's code, so it cannot be shared. The installer solves that: **you bring Uniden's own file, and it adds the theme on your computer.** Nothing is uploaded, and the page holds none of Uniden's firmware.

> [!WARNING]
> **The installer makes version 3.5 (build 234). That version and its options were tested in the emulator only, not on a real R7 yet.** The first installer, without options, made 3.4 (build 232). The owner drove with that one and it works.
>
> It moves to 3.6, the version in most pictures of this repository, after the owner has driven with that one.

**On this page:** [Use it](#use-it) · [Play around with it first](#play-around-with-it-first) · [Options](#options) · [Good to know](#good-to-know) · [What was tested](#what-was-tested) · [Risks](#risks)

## Use it
1. Open [**SHIMRADAR_installer.html**](../installer/SHIMRADAR_installer.html) on GitHub and click **Download raw file**, the arrow at the top right of the file. GitHub shows only the code of the page, so it has to be on your computer.
2. Open the downloaded file in your browser. It also works without internet.
3. Get Uniden's firmware **1.53 for the R7**, US version, from [Uniden's download page](https://www.uniden.info/download/index.cfm?s=R7). Unzip it if needed. **Keep this file.** You need it to go back.
4. Drop the `.bin` file on the installer page.
5. Pick your options, or leave everything as it is. The preview runs the very file you are about to save.
6. Read the risks, tick the box and click **Download the themed file**.
7. [Play around with it on the bench](#play-around-with-it-first) first.
8. Put it on the detector. The steps are in [FLASHING.md](FLASHING.md).

## Play around with it first
The preview on the installer page shows only a few scenes. The [**bench**](BENCH.md) shows everything: load the file you just saved, then drive, turn, change the time of day, call up any visitor and set off every alert.

<p align="center"><img src="../media/bench/your-theme.png" alt="The bench running a file from the installer: purple HUD, city at midnight, a street race passing" width="70%"></p>

Not happy with something? Go back to the installer, change the option and save the file again.

## Options
Eight things can be changed. Leave them alone and you get the standard theme.

| Option | Choices | Standard |
| --- | --- | --- |
| [Name in the start-up film](#name-in-the-start-up-film) | Up to 9 letters: A to Z, 0 to 9, space, dash, dot and ! | SHIMRADAR |
| [Banner plane](#banner-plane) | Up to three texts of 19 characters, or no plane | Three texts |
| [HUD color](#hud-color) | Green, blue, red, purple, cyan or amber | Green |
| [Background](#background) | A surprise at every start, or always mountains, city, neon city or volcano | Surprise |
| [Sky](#sky) | Real day and night for your area, always day, or always night | Real |
| [Snow](#snow) | December to February, or never | On |
| [Visitors](#visitors) | 36 boxes to tick or untick | All |
| [Build number](#build-number) | The number on your detector now, so the new file gets the next one | Empty |

**You see it before you save it.** The page runs the themed file on a small emulated R7. Buttons show the start-up film, day, night, the banner plane and a Ka alert with your options.

<p align="center"><img src="../media/installer/options.png" alt="The installer page with the live preview and the options" width="62%"></p>

### HUD color
<img src="../media/installer/hud-colors.webp" alt="The six HUD colors: green, blue, red, purple, cyan and amber" width="100%">

It colors the speed box, the compass, the texts and the road. Alerts keep their own colors: Ka red, K amber, X green.

### Name in the start-up film
<img src="../media/installer/name.webp" alt="The start-up film with the name NIGHT OWL" width="60%">

### Banner plane
<img src="../media/installer/banner.webp" alt="The banner plane" width="60%">

The first text comes about half of the time. Leave all three empty and the plane stays away.

### Background
<img src="../media/installer/backgrounds.webp" alt="Mountains, city, neon city and volcano" width="100%">

### Sky
<img src="../media/installer/sky.webp" alt="Daylight at 9:30 PM and night at 12:30 PM" width="100%">

"Real day and night" follows the sunrise and sunset of a place you pick: one of 33 US cities, or any other spot by latitude and longitude. The clock on the screen is not affected.

### Snow
<img src="../media/installer/snow.webp" alt="The mountains with snow and without" width="100%">

### Visitors
<p align="center"><img src="../media/installer/visitors.png" alt="The list of visitors with boxes to tick" width="75%"></p>

36 boxes cover all 42 visitors, because six boxes hold a pair, such as falcon and eagle. At least 4 by day and 4 by night have to stay. What each one looks like is on the [visitors page](VISITORS.md).

### Build number
Uniden's update tool skips a file whose number is not higher than the one on the detector. So when you change your mind later, type in the number the detector shows now.

_Clips on this page: version 3.5 (build 234) in the emulator, from files this installer made._

**Alerts come first.** The colors of the alerts are the same with every HUD color, and the options are not meant to change when or how an alert sounds. They only change stored texts, colors and numbers, not the program itself.

## Good to know
- **Sunrise and sunset** are usually right to about 5 minutes up to latitude 45. In midwinter they are 10 to 25 minutes off near latitude 50, and more than an hour near 60. Places beyond 60 cannot be chosen.
- **The clock** is Uniden's own. Set its time zone in the R7's menu.
- **Some colors beside the road are wrong** in 3.5, such as a purple roof on the log cabin. Alerts are not affected. The fix comes with 3.6.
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
- A file it made with four options changed (name, color, background, banner texts) loaded and ran on the [bench](BENCH.md): start-up film, a visitor and a Ka alert.
- It holds no piece of Uniden's file of 16 bytes or more, apart from plain filler where the same byte or two repeat.

## Risks
- **A bad flash can leave the detector unusable.** Recovery is [untested](FLASHING.md#if-the-detector-does-not-start) and not guaranteed.
- **A bug in the theme could delay or hide an alert.** An emulator cannot prove how a real detector behaves.
- **Nobody can test every mix of options** on a real R7.
- Uniden's file holds a second screen program for R7s with another chip. The theme leaves that one alone, so it should simply not show up on such an R7. Nobody has tested one.
- It may affect the warranty, and radar detectors are restricted or illegal in some places.

## Not in it
Your own mix of backgrounds needs a little new firmware code, and day and night on a timer needs more. Both are left out for now.
