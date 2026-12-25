# Flashing

[← Back to the front page](../README.md)

Read [WARNINGS.md](../WARNINGS.md) first. This repository has no firmware file. The firmware chat hands builds to the owner directly.

## Before
1. Check the version in [STATUS.md](STATUS.md): was it only tested in the emulator?
2. Check that its build number is higher than the one on the detector. The updater skips anything else.
3. Try the file in the [bench](BENCH.md) and look at the start-up and the alerts.
4. Keep two files at hand: the version to go back to, and Uniden's own.

## Flash
Builds go on with Uniden's own R-series update tool.
1. Get the tool from [Uniden's download page for the R7](https://www.uniden.info/download/index.cfm?s=R7) and install it.
2. Connect the R7 with its USB data cable. Do not power the RJ11 port.
3. Uniden's guide starts an update from the **Update** tab with **Start Update**. That downloads Uniden's firmware. How a custom file is chosen has not been written down here yet.
4. Wait for **Update Completed!** before unplugging.

If the tool does not see the detector, Uniden suggests another data cable, Windows driver updates or another COM port. See [their guide](https://support.uniden.com/support/solutions/articles/153000192832-updating-an-r-series-radar-detector).

## Check it while parked
- [ ] It starts four or five times in a row, each time with the boot film, self test and home screen.
- [ ] A button ends the boot film at once.
- [ ] Mute, volume and the menu react to the first press.
- [ ] Your settings are still there after a restart.
- [ ] The speed is easy to read at your brightest and dimmest setting.
- [ ] The horizons change from start to start. **Plain hills every time mean the extra memory did not pass its check.** Write it down and go back.

## Go back if
- it restarts, freezes or shows garbage, even once
- a signal you know is there makes no sound, or a late one
- turns go the wrong way or come late
- GPS gets lost in the open

Write down what happened, with the time and speed. It decides what [STATUS.md](STATUS.md) may claim.
