# Warnings

## Your detector
- Modified firmware can leave an R7 unusable. **No recovery method for a failed flash is documented here**, so do not assume there is one.
- It may affect the warranty. Ask Uniden if that matters to you.
- Never flash a file named `UNTESTED` unless you accept that it has only run in an emulator.
- Keep a build you trust before trying a new one. See the fallback in [docs/STATUS.md](docs/STATUS.md).

## While driving
- Do not rely on this firmware as your only warning. An alert that works in the emulator is not proof that it works on the road.
- Real radar reception, sound and buttons cannot be tested in the emulator.
- Do not flash, set up or film the detector while driving.
- Radar detectors are restricted or illegal in some places and vehicles. Check the law where you drive.

## While updating
These come from [Uniden's R-series update guide](https://support.uniden.com/support/solutions/articles/153000192832-updating-an-r-series-radar-detector):
- Do not power the RJ11 port during an update. It can damage the unit.
- The display stays dark while the detector is connected by USB. That is normal.

## Firmware files and copyright
- Stock and modified `.bin` files contain Uniden's copyrighted firmware. Never commit, attach, release or share them, even though this repository is private.
- The same goes for anything cut out of stock firmware, and for the reference pictures of the design kits.
- `scripts/check_no_firmware.sh` looks for firmware files by name, folder and size. It cannot recognise stock code pasted into a source file, so a person or Claude still has to look.
- **Before making this repository public**, review every file and the whole history. Deleting a file does not remove it from the history.
