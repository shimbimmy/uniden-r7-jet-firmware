# The installer

[← Back to the front page](../README.md)

> [!NOTE]
> **Planned, not ready yet.** The owner asked for it on December 25, 2026, and the firmware chat is building it. There is nothing to download here. Everything below is the plan and can still change.

The themed firmware contains Uniden's code, so it cannot be shared. The installer solves that: **you bring Uniden's own file, and it adds the theme on your computer.** Your file is not uploaded anywhere.

## How it will work
1. Download firmware **1.53 for the R7** from Uniden.
2. Open the installer page and choose that file.
3. Read the risks and save the themed file.
4. Put it on the detector with Uniden's tool. The steps are in [FLASHING.md](FLASHING.md).

## Ideas for later
The first installer is plain: it adds the theme as it is. Choices that need new code in the firmware are left out for now (owner, December 25, 2026). These may come later:

| Idea | Choices |
| --- | --- |
| Text in the boot film | Your own words |
| Visitors | Switch each one on or off |
| Horizons | Which of mountains, city, neon city and volcano may come up |
| Snow | Yes or no |
| Colour of the HUD | Green, blue, red, purple, cyan or amber |
| Banner plane | Your own text |
| Clock, sunrise and sunset | Your time zone and area. Today they are set for one fixed place |

## What it has to get right
- **Alerts come first.** Nothing the installer does may delay, hide or change an alert.
- **Only the right file.** It accepts the untouched 1.53 for the R7 and refuses anything else.
- **Proof before release.** From the stock file, it must make exactly the file the firmware chat tested.
- **No Uniden code** in the installer or in this repository.
- **A version the owner has driven** is suggested for the first public release. That is not decided yet.

## Risks
- A bad flash can leave the detector unusable.
- A bug in the theme could delay or hide an alert.
- Uniden's file holds a second screen program for R7s with another display chip. The theme leaves that one alone, so it should simply not show up on such an R7. Nobody has tested one.
- It may affect the warranty, and radar detectors are restricted or illegal in some places.
