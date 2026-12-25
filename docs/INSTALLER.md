# The installer

[← Back to the front page](../README.md)

> [!NOTE]
> **Built, but not released.** The first version works and is private: only the owner has it. There is nothing to download here. **The owner has driven with the file it makes, and it works on their real R7** (3.4, build 232). The version with options makes different files, so this result does not cover it.

The themed firmware contains Uniden's code, so it cannot be shared. The installer solves that: **you bring Uniden's own file, and it adds the theme on your computer.** Your file is not uploaded anywhere.

## How it works
1. Download the US firmware **1.53 for the R7** from Uniden.
2. Open the installer page and choose that file.
3. Read the risks and save the themed file.
4. Put it on the detector with Uniden's tool. The steps are in [FLASHING.md](FLASHING.md).

## What you get
- Version **3.4**, with build number **232**. It is the same theme as build 229, except that the banner plane has three messages instead of five.
- The page works without internet. It holds only the theme's own bytes and none of Uniden's code.
- There is nothing to choose yet.
- **Day and night follow the owner's area for everyone.** In another part of the world, sunrise and sunset on the screen will be off.
- The clock is Uniden's own. Set your time zone in the R7's menu, as before.

## Tested so far
- **Real R7:** the owner drove with it by December 25, 2026 and reports that it works. No details yet.

In the emulator:
- From Uniden's file it made exactly the file that was tested.
- It refused every wrong, damaged or already themed file it was given.
- The themed file passed the alert, GPS, screen and power cut checks that were run.

## Options being added
The owner has asked for the options marked "No" in the last column. They are being built now, and none is finished. The last column comes from reading the source, so each one still needs building and testing.

| Idea | Choices | New firmware code? |
| --- | --- | --- |
| Text in the boot film | Up to 9 letters, 7 different ones | No |
| Visitors | Leave some out, if enough stay in | No |
| Horizons | One that always comes up | No |
| Horizons | Your own mix | A little |
| Snow | Yes or no | No |
| Colour of the HUD | Green, blue, red, purple, cyan or amber | No |
| Banner plane | Your own text, up to 19 characters | No |
| Sunrise and sunset | Your area | No |
| Light | Always day or always night | No |
| Light | Day and night on a timer | Yes |

## What it has to get right
- **Alerts come first.** Nothing the installer does may delay, hide or change an alert.
- **Only the right file.** It accepts the untouched US 1.53 for the R7 and refuses anything else.
- **Proof before release.** From the stock file, it must make exactly the file the firmware chat tested.
- **No Uniden code** in the installer or in this repository.
- **A version the owner has driven** is suggested for the first public release. 3.4 (build 232) is one. The choice is not made yet.

## Risks
- A bad flash can leave the detector unusable.
- A bug in the theme could delay or hide an alert.
- Uniden's file holds a second screen program for R7s with another display chip. The theme leaves that one alone, so it should simply not show up on such an R7. Nobody has tested one.
- It may affect the warranty, and radar detectors are restricted or illegal in some places.
