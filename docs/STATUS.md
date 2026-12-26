# Status

[← Back to the front page](../README.md)

_Last updated December 25, 2026._

| | Version | Build |
| --- | --- | --- |
| **In the works** | 3.6 | previews 235, 236 and 237 |
| **Newest finished version** | 3.5 | 233, installer 234 |
| **Newest with a full test round** | 3.2 | 227 |
| **Go back to** | 2.4 | 221 |
| **Newest the owner has driven** | 3.4 | 232 |

**3.4 works on a real R7**, the owner reports. They have driven with it, as build 232 from the first [installer](INSTALLER.md). They gave no details yet, such as whether there were alerts. "Emulator" means the real firmware file running on an emulated R7 processor. It cannot prove how the detector behaves on the road.

## ⛔ Do not drive with 3.0 or 3.1
If an alert interrupts the street race and the black hole comes later, builds 224, 225 and 226 can freeze until the detector restarts itself. **There are no alerts during that time.** In the emulator the old code froze in 39 of 1,005 tries. Version 3.2 froze in 0 of 1,775.

## 3.6, in the works
Builds 235, 236 and 237 are previews of the new look: [what is new](CHANGELOG.md#in-the-works-36). **They are for the bench or a parked car only, not for driving.** The visuals were checked in the emulator. The review, the full test round and the speed numbers belong to the finished build and are not done yet.

## 3.5 (build 233, installer 234), emulator
It looks the same as 3.4. It uses 24 KB more working memory, after a check at every start. If the check fails, it runs the old way.
- **Full round:** it has 130 checks. 107 ran, with no new problem. 4 could not run, because their reference films are missing. 19 were skipped, because the owner ended the round early.
- **Broken memory:** the theme fell back to the old way every time.
- **Rough treatment:** power cuts, scrambled data and button mashing gave the same results as 3.4.
- **Installer options:** every option was tried. Of 66 alert drives with two mixes of options, 65 matched Uniden's firmware. In one, with two signals and mute on, the screen moved to the second signal 97 ms late. The options did not cause it.
- **Not on a real R7 yet.**

## 3.4 (build 229), emulator
It is 3.3 with one fix. When the detector started without the boot film, parts of the street race, the airliner and the tornado could be missing. Uniden's firmware skips that film only after the detector has restarted itself, so a normal power-on was never affected. The owner saw it in clips for this page and on the bench. Nobody has reported it from a real R7.
- **Every visitor after a start without the film:** 0 of 5,280 pictures wrong. 3.3 had 384 wrong.
- **After a normal start:** 3,000 random pictures were identical to 3.3.
- **Also run:** 52 screen, GPS and alert tests, no new problem found. One K alert drive showed a difference in the log once. It was gone when all 24 K drives were repeated.
- **Could not run:** one test (`nvhole`), because its reference films are not in the backup.
- **Not run on 3.4 at the time:** the rest of the full test round, power cuts, scrambled data and button mashing.

## 3.3 (build 228), emulator
It is 3.2 with one change to how the compass starts. The owner asked for a short test.
- **Run:** 30 screen, GPS and alert tests. All matched 3.2. A new test of the first swing in 8 directions passed.
- **Same as 3.2, byte for byte:** the sound part and the GPS part.
- **Also run for the [performance page](PERFORMANCE.md):** 18 steady signals next to Uniden's firmware (98 to 100% of the beeps), a signal in 12 different moments, and drawing times of every scene.
- **Second opinion:** the quick set of the [alert checker](PERFORMANCE.md#the-alert-checker), written by somebody else. Radar decisions, sounds and settings matched Uniden's firmware in all 14 situations.
- **Not run on 3.3:** the full test round, power cuts, scrambled data and button mashing.

## 3.2 (build 227), emulator
- **Full round:** 128 checks on the final file.
- **"Does this make sense" test:** 24 random drives over all four horizons, 0 wrong.
- **Rough treatment:** 48 power cuts, 8 rounds of scrambled data and 10 of button mashing, 0 wrong.
- **Review:** three fresh reviewers. The real bugs they found were fixed.
- **First beep:** within 2 ms of Uniden's firmware with one signal. With several at once up to 92 ms later, about 14 on average.

## Known limits
- **Wrong colors beside the road, 3.5 and the 3.6 previews (builds 233 to 237).** Some roadside things point at the wrong colors: the log cabin has a purple roof, the radio tower's red lamps are missing, and the water tower turns white and red at sunset. 3.4 has the right colors. It changes nothing about alerts. Found in the emulator on December 25, 2026. A fix has been tried on a copy and passed on to the firmware chat.
- In the very worst case (hard turn, night, snow, neon city), the street race and the formula car take 51 to 52 ms for a picture. The aim is 50.
- A sharp S bend can still announce a marked spot twice.
- After you press MARK, new signals wait about 3.6 seconds. Uniden's firmware waits about 3.3.
- On a road that runs right between two compass directions, the ground can lean although you drive straight. The owner chose to leave turning alone.
- Sunrise and sunset are worked out for one fixed place.

## What the owner's own R7 has shown
| Version | Build | Result |
| --- | --- | --- |
| 3.4 | 232 | Made with the first installer, the one without options. **Driven, works.** No details yet |
| Test build | 230 | Parked. Found 64 KB of working memory and chip ID 44209. No problem in 7 minutes, and unplugging and replugging went fine |
| Test build | 223 | Extra memory reported HIGH OK through several restarts and power cuts |
| 2.3 | 217 | Driven. Very pleased. Reported the mute, flare, bar and marked spot bugs that 2.4 fixes |
| 2.0 | 212 | Parked. Boot film, self test and visitors looked right |
| 1.17 | 208 | Driven, worked well |
| 1.11 | 202 | Tried parked |
| 1.10 | 201 | Driven. Turn timing good, leans too steep (softened in 1.11) |
| 1.9 | 200 | Driven. Turning fine |
| 1.8 | 199, most likely | Turning broke on the road although the emulator showed it working |
| 1.4 | 195 | Driven. Leaned on straight roads |

## Next
1. 3.6 is finished and tested in the emulator. Then the owner takes it for a drive.
2. After that drive, the installer moves from 3.5 to 3.6. Its options have not been on a real R7 yet either.
3. The owner says how 3.4 did on the drive: alerts, the first swing, normal turns, roadside things and brightness.
4. The owner tries going back to Uniden's file once, parked at home. This is a suggestion, not agreed yet. The steps are in [FLASHING.md](FLASHING.md).
5. The source code is added here with the finished 3.6.
