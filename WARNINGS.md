# Warnings

[← Back to the front page](README.md)

> [!CAUTION]
> **Do not drive with 3.0 or 3.1 (builds 225 and 226), or with test build 224.** They can freeze and give no alerts until they restart. Details are in [docs/STATUS.md](docs/STATUS.md).

## Your detector
- Modified firmware can leave an R7 unusable. **The recovery steps are untested.** The owner has never used them on their R7. They come from another project and are in [docs/FLASHING.md](docs/FLASHING.md). They may not work.
- It may affect the warranty. Ask Uniden if that matters to you.
- A file named `UNTESTED` has only run in an emulator.
- Keep a version you trust, and Uniden's own file, before you try a new one. The version to go back to is in [docs/STATUS.md](docs/STATUS.md).

## While driving
- Do not rely on this firmware as your only warning. An alert that works in the emulator is not proof that it works on the road.
- Radar reception, sound and buttons cannot be tested in the emulator.
- Do not flash, set up or film the detector while driving.
- Radar detectors are restricted or illegal in some places and vehicles. Check the law where you drive.

## While updating
From [Uniden's update guide](https://support.uniden.com/support/solutions/articles/153000192832-updating-an-r-series-radar-detector):
- Do not power the RJ11 port during an update. It can damage the unit.
- The display stays dark while the detector is connected by USB. That is normal.

Also, do not touch the detector, the cable or the PC until the tool says it is finished.

## Firmware files and copyright
- Uniden's firmware and every modified `.bin` contain Uniden's copyrighted code. Never commit, attach, release or share them, even though this repository is private.
- The same goes for anything cut out of Uniden's firmware, and for the files of the design kits.
- The pictures and videos in `media/` are recordings of the theme's own screens, made in the emulator. They hold no firmware. Some screens show Uniden's own menu text.
- `scripts/check_no_firmware.sh` looks for firmware by name, folder, size and type. It cannot recognize Uniden's code pasted into a text file, so somebody still has to look.
- **Before making this repository public**, review every file and the whole history. Deleting a file does not remove it from the history.
