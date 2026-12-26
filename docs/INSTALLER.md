# The installer

[← Back to the front page](../README.md)

**You bring Uniden's own file, and the installer adds the theme to it in your browser.** Nothing is uploaded, and the page holds no Uniden code.

### [Open the installer →](https://shimbimmy.github.io/uniden-r7-jet-firmware/installer/)

> [!CAUTION]
> **At your own risk.** This is a hobby project, not made, approved or supported by Uniden. Modified firmware can leave your R7 unusable, and the way to rescue one that no longer starts is [**untested**](FLASHING.md#what-has-been-tried). It may affect the warranty. If losing the detector is not acceptable, do not flash.

> [!NOTE]
> **It makes version 1.0 (build 239).** The owner has driven with a file from this installer on a real R7, with real alerts, and everything worked. [Which options were in it](#what-was-tested)

**On this page:** [Use it](#use-it) · [Play around with it first](#play-around-with-it-first) · [Options](#options) · [Good to know](#good-to-know) · [What was tested](#what-was-tested) · [Risks](#risks)

## Use it
1. Open the [**installer**](https://shimbimmy.github.io/uniden-r7-jet-firmware/installer/) in your browser.
2. Get Uniden's firmware **1.53 for the R7**, US version, from [Uniden's download page](https://www.uniden.info/download/index.cfm?s=R7). Unzip it if needed. **Keep this file.** You need it to go back.
3. Drop the `.bin` file on the installer page.
4. **Pick your area**, for sunrise and sunset. It is the one thing you have to choose, unless you want it to be always day or always night. It stays on the page and in your file.
5. Pick your other options, or leave them as they are. The preview runs the very file you are about to save.
6. Read the risks, tick the box and click **Download the themed file**.
7. [Play around with it on the bench](#play-around-with-it-first) first.
8. Put it on the detector. The steps are in [FLASHING.md](FLASHING.md). The steps there are for a Windows PC.

**To keep, or without internet:** each version's installer is on the [Releases page](https://github.com/shimbimmy/uniden-r7-jet-firmware/releases) as one small file. Download it and open it in your browser. It works the same. The web page always has the newest version. Older ones stay on the Releases page.

## Play around with it first
The preview on the installer page shows only a few scenes. The [**bench**](https://shimbimmy.github.io/uniden-r7-jet-firmware/bench/) shows everything: load the file you just saved, then drive, turn, change the time of day, call up any visitor and set off every alert.

<p align="center"><img src="../media/bench/your-theme.webp" alt="The bench running a file from the installer with a purple HUD: a street race, then a Ka alert" width="60%"></p>

Not happy with something? Go back to the installer, change the option and save the file again.

## Options
Only your area has to be picked. Leave the rest alone and you get the standard theme.

| Option | Choices | Standard |
| --- | --- | --- |
| [Sky and your area](#sky-and-your-area) | Real day and night, always day, or always night. For your area, 33 US cities or a spot of your own | Real. **You pick the area** |
| [Name in the start-up film](#name-in-the-start-up-film) | Up to 9 letters: A to Z, 0 to 9, space, dash, dot and ! | SHIMRADAR |
| [Banner plane](#banner-plane) | Up to three texts of 19 characters, or no plane | Three texts |
| [HUD color](#hud-color) | Green, blue, red, purple, cyan or amber | Green |
| [Background](#background) | A surprise at every start, or always mountains, city, neon city or volcano | Surprise |
| [Snow](#snow) | December to February, or never | On |
| [Visitors](#visitors) | 36 boxes to tick or untick | All |
| [Build number](#build-number) | The number on your detector now, so the new file gets the next one | Empty |

**You see it before you save it.** The page runs the themed file on a small emulated R7. Buttons show the start-up film, day, night, the banner plane and a Ka alert with your options.

<p align="center"><img src="../media/installer/options.png" alt="The installer page with the live preview, the sky and the area" width="55%"></p>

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

### Sky and your area
<img src="../media/installer/sky.webp" alt="Daylight at 9:30 PM and night at 12:30 PM" width="100%">

"Real day and night" follows the sunrise and sunset where you are. Pick the city nearest to you, or **Somewhere else** and type in latitude and longitude. No area is set for you, and without one this choice can't be saved. "Always day" and "always night" need none. The clock on the screen is not affected.

### Snow
<img src="../media/installer/snow.webp" alt="The mountains with snow and without" width="100%">

### Visitors
<p align="center"><img src="../media/installer/visitors.png" alt="The list of visitors with boxes to tick" width="75%"></p>

36 boxes cover all 42 visitors, because six boxes hold a pair, such as falcon and eagle. At least 4 by day and 4 by night have to stay. What each one looks like is on the [visitors page](VISITORS.md).

**Leaving some out does not change how often something passes by.** It stays about every 42 seconds. The ones you keep just come back sooner: with only four, you see the same one again after about 3 minutes.

### Build number
Uniden's update tool may skip a file whose number is not higher than the one on the detector. So when you change your mind later, type in the number the detector shows now.

_Clips on this page: version 1.0 (build 239) in the emulator, from files this installer made._

**Alerts come first.** The colors of the alerts are the same with every HUD color, and the options are not meant to change when or how an alert sounds. They only change stored texts, colors and numbers, not the program itself.

## Good to know
- **Sunrise and sunset** are usually right to about 5 minutes up to latitude 45. In midwinter they are 10 to 25 minutes off near latitude 50, and more than an hour near 60. Places beyond 60 cannot be chosen.
- **The clock** is Uniden's own. Set its time zone in the R7's menu.
- **Snow** follows the northern winter, also in the southern half of the world.
- **Only Uniden's untouched US file, version 1.53 for the R7,** is accepted. Any date of the camera list is fine.

## What was tested
**On the real R7**
- ✅ A file from this installer (build 239): the owner drove with it, got real alerts, and everything worked. It had another HUD color, start-up name and banner texts, fewer visitors, one fixed background and always day.
- ✅ Version 1.0 itself (build 238): the owner drove with it and it went great.
- ✅ Beta 3.4 (build 232), a file from an earlier installer without options: driven, works.
- ❔ The snow option, and day and night by the area you pick: no report yet.

**In the emulator**
- Every option, 62 checks, all good.
- The build behind it went through the full test round. 133 of 137 tests ended clean, and four could not run. More is on the [status page](STATUS.md#tested-in-the-emulator).

**Checked again before it was added here**
- It refused a damaged file, an incomplete file and two that already had the theme.
- With real day and night, it did not make a file before an area was picked.
- It did not try to load anything from the internet, and it holds no Uniden code.
- Two files it made, one standard and one with a new name, color, background and banner text, ran on the [bench](BENCH.md): start-up, all visitors, every kind of alert and every message.

## Risks
- **A bad flash can leave the detector unusable.** Rescuing one that no longer starts is [untested](FLASHING.md#if-the-detector-does-not-start) and not guaranteed.
- **A bug in the theme could delay or hide an alert.** An emulator cannot prove how a real detector behaves.
- **Nobody can test every mix of options** on a real R7.
- Uniden's file holds a second screen program for R7s with another chip. The theme leaves that one alone, so it should simply not show up on such an R7. Nobody has tested one.
- It may affect the warranty, and radar detectors are restricted or illegal in some places.

## Not in it
Your own mix of backgrounds, and day and night on a timer. Both would need other firmware code. The [source](BUILDING.md) is here if you want to try.
