# Flashing

Read [WARNINGS.md](../WARNINGS.md) first.

This repository does not provide a firmware file, and the exact steps for flashing a modified build have not been written down here yet. The firmware chat hands builds to the owner directly.

## Before a flash
1. Check that the screen version is new. The updater skips a version it already has.
2. Read [STATUS.md](STATUS.md) to see what was tested only in the emulator.
3. Load the file in the [bench](BENCH.md) and look at the start-up and alerts.
4. Keep the fallback build at hand.

## Stock updates from Uniden
1. Get the update tool from [Uniden's download page for the R7](https://www.uniden.info/download/index.cfm?s=R7) and install it.
2. Connect the R7 to the computer with its USB data cable. Do not power the RJ11 port.
3. Open the tool's **Update** tab, choose **Start Update** and follow the prompts.
4. Wait for **Update Completed!** before unplugging.

If the tool does not see the detector, Uniden suggests another data cable, optional USB driver updates in Windows, or another COM port number for the CP210x device. See [their guide](https://support.uniden.com/support/solutions/articles/153000192832-updating-an-r-series-radar-detector).

## After a flash
Check start-up, self test, sound, buttons and GPS while parked. Write down what you saw, because it decides what [STATUS.md](STATUS.md) may claim.
