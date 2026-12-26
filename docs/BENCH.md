# The bench

[← Back to the front page](../README.md)

**Made your own theme with the [installer](INSTALLER.md)? Play around with it here.**

The bench is an R7 in your browser. Give it a firmware file and it runs the real program on an emulated R7 processor, so you see what that file does **before** it goes on a detector.

<img src="../media/bench/bench.png" alt="The bench with preview build 237: a dragon passes, with sliders for time, speed, heading and altitude below" width="100%">

## Open it
1. Open [**R7_bench.html**](../bench/R7_bench.html) on GitHub and click **Download raw file**, the arrow at the top right of the file. GitHub shows only the code of the page, so it has to be on your computer.
2. Open the downloaded file in your browser. It also works without internet.
3. Click **Load firmware** and choose a `.bin` file: the one the [installer](INSTALLER.md) saved for you, or Uniden's own.

Your files stay in your browser. Nothing is uploaded, and the bench holds no firmware itself.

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
- Uniden's file, build 234 from the installer (standard, and with a new name, color, background and banner text), and preview build 237 all loaded and ran: start, driving, a Ka alert and a message. The two themed files also showed visitors.
- It refused a file that is not firmware.
- It loaded nothing from the internet and reported no errors.
- It holds none of Uniden's program or pictures. The only matches of 16 letters or more are names from the menu, such as "Auto Mute Memory".

The clips in this repository were filmed with the same emulator.
