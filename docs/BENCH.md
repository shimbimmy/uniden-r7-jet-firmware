# The bench

[← Back to the front page](../README.md)

**Made your own theme with the [installer](https://shimbimmy.github.io/uniden-r7-jet-firmware/installer/)? Play around with it here.**

### [Open the bench →](https://shimbimmy.github.io/uniden-r7-jet-firmware/bench/)

The bench is an R7 in your browser. Give it a firmware file and it runs the real program on an emulated R7 processor, so you see what that file does **before** it goes on a detector.

<p align="center"><img src="../media/bench/bench.webp" alt="The bench: a dragon passes, then a laser alert" width="70%"></p>

## Use it
1. Open the [**bench**](https://shimbimmy.github.io/uniden-r7-jet-firmware/bench/) in your browser.
2. Click **Load firmware** and choose a `.bin` file: the one the [installer](INSTALLER.md) saved for you, or Uniden's own.
3. Go through the tabs below and try things.

Your files stay in your browser and nothing is uploaded.

_For later without internet: save the page from your browser as "HTML only" and open that file. It works the same._

## What you can try
| Tab | What it does |
| --- | --- |
| **Startup** | Start-up film, self test, GPS search and GPS off |
| **Scanning** | Time and date, a whole day in fast motion, speed, direction and altitude, turns and hills, snow, the four horizons with their landmarks, and every visitor with its varieties |
| **Alerts** | Every band, laser with the name of the gun, cameras and overspeed. Strength, direction, frequency, mute and other signals. "Drive past it" plays a whole alert |
| **Messages** | The cards, every other message and the volume screen |

Pause, single pictures and slow motion are at the top. More than one file can be loaded, so you can switch between two versions.

## What it takes
Files for the R7 based on version 153.150.127, Uniden's or modified. It refuses anything else.

## What it can't show
Sound, buttons, radar reception, the update itself, and how the colors look on the real screen. The drawing speed it shows is an estimate. **A file that runs well here can still go wrong on a real detector.**

## What was tested
In Chromium, offline, from an empty folder with only this file in it:
- **Version 1.0:** build 238 and two files from the installer (build 239, standard and with a new name, color, background and banner text) all ran: the four kinds of start, all visitors, every kind of alert and every message.
- Uniden's own file and a beta file loaded and ran too.
- It refused a file that is not firmware.
- It loaded nothing from the internet and reported no errors.

The clips in this repository were filmed with the same emulator.
