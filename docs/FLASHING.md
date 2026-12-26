# Flashing and recovery

[← Back to the front page](../README.md)

> [!CAUTION]
> **Modified firmware can leave the detector unusable, and recovery is not guaranteed.** Read [WARNINGS.md](../WARNINGS.md) first. If losing the detector is not acceptable, do not flash.

**On this page:** [Before](#before-you-start) · [Flash](#flash-a-new-version) · [Check](#check-it-while-parked) · [Go back](#go-back-to-an-older-version-or-to-unidens) · [It will not start](#if-the-detector-does-not-start) · [Tool problems](#if-the-tool-does-not-see-the-detector)

You make your own file from Uniden's own file with the [installer](INSTALLER.md), or [build it from the source](BUILDING.md).

## What has been tried
The owner has flashed many builds on their own R7, so flashing itself works. Which buttons they used was never written down. The steps below come from [Uniden's guide](https://support.uniden.com/support/solutions/articles/153000192832-updating-an-r-series-radar-detector) and from the flashing page of [r7-theme-kit](https://github.com/Pubbb/r7-theme-kit/blob/main/docs/FLASHING.md), another project for the same detector.

| Step | Comes from | On the owner's R7 |
| --- | --- | --- |
| Flash a build with a higher number | Uniden, r7-theme-kit | ✅ Builds were flashed. ❔ These exact clicks are not confirmed |
| Save and restore the settings | r7-theme-kit | ❔ No report |
| Go back to Uniden's 1.53, without Recovery Mode | Uniden | ✅ **Done, it works** |
| Go back to an older themed version | r7-theme-kit | ❌ **Untested** |
| Recovery Mode | r7-theme-kit | ❌ **Untested** |
| Rescue a detector that does not start | r7-theme-kit | ❌ **Untested** |

## Before you start
**You need**
- a Windows PC with Uniden's R Series Tool, from [Uniden's download page for the R7](https://www.uniden.info/download/index.cfm?s=R7). There is also a tool for Mac, but these steps were not written for it and nobody has tried it with the theme
- a USB cable that carries data, plugged straight into the PC and not into a hub
- the file you want to flash
- **something to fall back on:** Uniden's own version 1.53 (153.150.127), and the last themed file that worked for you

**Then**
1. Look up the version in [STATUS.md](STATUS.md). Was it only tested in the emulator?
2. Check that its **build number is higher** than the one on the detector. The tool may skip a version that is not newer.
3. Try the file on the [bench](BENCH.md). Look at the start-up and the alerts.
4. Unplug the power cord from the RJ11 port. Uniden warns that power there during an update can damage the unit.

## Flash a new version
1. Connect the R7 to the PC with the USB cable. The display stays dark. That is normal.
2. Open the tool. It should show that the R7 is connected.
3. Save your settings: **User Setting**, **Load from unit**, **Save file**. _No report from the owner's R7._
4. Open the **Download Files** tab. If no current version is shown, press **Read Version**.
5. Click **Open** and choose the file.
6. Click **Start Download** and follow the messages. **Do not touch the detector, the cable or the PC until the tool says it is finished.**
7. Unplug the detector and start it.

> The **Update** tab with **Start Update** does something else: it downloads Uniden's newest firmware and puts that on the detector. That removes the theme.

If your settings are gone afterwards, open the saved file in **User Setting** and use **Store to unit**. _No report from the owner's R7._

## Check it while parked
- [ ] It starts four or five times in a row, each time with the boot film, self test and home screen.
- [ ] A button ends the boot film at once.
- [ ] You hear the voice and the beeps in the self test.
- [ ] Mute, volume and the menu react to the first press.
- [ ] Your settings are still there after a restart.
- [ ] The speed is easy to read at your brightest and dimmest setting.
- [ ] The horizons change from start to start. **Plain hills every time mean the extra memory did not pass its check.** Write it down and go back.

### Go back if
- it restarts, freezes or shows garbage, even once
- a signal you know is there makes no sound, or a late one
- turns go the wrong way or come late
- GPS gets lost in the open

Write down what happened, with the time and speed, and put it in a [bug report](../../../issues/new?template=bug_report.yml).

## Go back to an older version, or to Uniden's
> **The owner has gone back to Uniden's 1.53 on their R7, and it works.** They did not tick Recovery Mode, and their settings were still there afterwards. Going back to an older themed version is untested. Do it at home the first time, parked, and not when you need the detector that day.

Leave **Recovery Mode** unticked. The owner did not need it, and Uniden's own guide for going back does not mention it.

1. Save your settings first, to be safe.
2. Open **Download Files**, click **Open** and choose the older file, or Uniden's 1.53.
3. Click **Start Download** and wait until the tool says it is finished.
4. Start the detector and [check it while parked](#check-it-while-parked). With Uniden's file you see Uniden's own screens again.

If the tool skips the file because its number is lower, r7-theme-kit says that ticking **Recovery Mode** makes it accept the file. That is untested here, and it can reset your settings.

## If the detector does not start
> **Untested.** The owner has never done this on their R7, and it is not in Uniden's guide. The r7-theme-kit authors write that other owners nearly always rescued a failed update this way, but that they know of no test with a badly broken theme. **Never break a detector on purpose to try this.**

1. Unplug it completely, USB and power.
2. Hold **VOL-** and **VOL+** together while you plug in the USB cable.
3. Open the tool, then **Download Files**. Click **Open** and choose **Uniden's own 1.53**, not a themed file.
4. Tick **Recovery Mode** and click **Start Download**. Wait until the tool says it is finished.
5. If the tool does not see the detector, work through the list below and start again at step 1.

If that does not help, stop and contact Uniden.

## If the tool does not see the detector
- Use the cable that came with it, or another one that is known to carry data.
- Try another USB port and restart the PC.
- In Windows Update, look under **Advanced options**, **Optional updates** for a USB driver.
- In Device Manager under **Ports**, find **Silicon Labs CP210x USB to UART Bridge** and choose another COM port under **Properties**, **Advanced**.

## Did you try one of the untested steps?
[Say what you clicked and what happened](../../../issues/new?template=bug_report.yml). The table at the top says what the owner has tried on their own R7.
