# Status

[← Back to the front page](../README.md)

_Last updated December 25, 2026._

| | |
| --- | --- |
| **Version 1.0** (build 238) | Finished, and going through its full test round in the emulator. If a test finds something, the build number goes up |
| **1.0 on a real R7** | Not yet |
| **The installer** | Still makes beta 3.5 (build 234). The one for 1.0 replaces it |
| **Last driven on a real R7** | Beta 3.4 (build 232). It works |

"Emulator" means the real firmware file running on an emulated R7 processor. It cannot prove how the detector behaves on the road. Only the owner's own report counts as tried on a real R7.

What was tested on each beta is in the [changelog](CHANGELOG.md#what-was-tested-on-the-betas).

## Known limits
- **The busiest scenes can miss a beat.** A picture is due every 50 ms. In the police chase, street race, black hole, jet formation and rocket launch some take 53 to 56, and up to 69 for a moment after an alert while the jet flies off. You would see a picture come late. Alerts still cut in at once.
- **Wrong colors beside the road in beta 3.5 (builds 233 to 237).** The log cabin has a purple roof, the radio tower's red lamps are missing, and the water tower turns white and red at sunset. It changes nothing about alerts. Fixed in 1.0. The file the installer makes now and the clips on these pages still have it.
- A sharp S bend can still announce a marked spot twice.
- After you press MARK, new signals wait about 3.6 seconds. Uniden's firmware waits about 3.3.
- On a road that runs right between two compass directions, the ground can lean although you drive straight. The owner chose to leave turning alone.
- Sunrise and sunset are worked out for one fixed place, which you pick in the installer.

## What the owner's own R7 has shown
| Version | Build | Result |
| --- | --- | --- |
| beta 3.4 | 232 | Made with the first installer, the one without options. **Driven, works.** No details yet |
| Test build | 230 | Parked. Found 64 KB of working memory and chip ID 44209. No problem in 7 minutes, and unplugging and replugging went fine |
| Test build | 223 | Extra memory reported HIGH OK through several restarts and power cuts |
| beta 2.3 | 217 | Driven. Very pleased. Reported the mute, flare, bar and marked spot bugs that beta 2.4 fixes |
| beta 2.0 | 212 | Parked. Boot film, self test and visitors looked right |
| beta 1.17 | 208 | Driven, worked well |
| beta 1.11 | 202 | Tried parked |
| beta 1.10 | 201 | Driven. Turn timing good, leans too steep (softened in beta 1.11) |
| beta 1.9 | 200 | Driven. Turning fine |
| beta 1.8 | 199, most likely | Turning broke on the road although the emulator showed it working |
| beta 1.4 | 195 | Driven. Leaned on straight roads |

## Next
1. 1.0 finishes its test round. Then the owner takes it for a drive.
2. The installer moves to 1.0, and people pick their own area for sunrise and sunset in it. Its options have not been on a real R7 yet.
3. Speed and alert numbers of 1.0 go on the [performance page](PERFORMANCE.md), and the clips with roadside things are filmed again.
4. The source code is added here, with a build guide.
5. The owner tries going back to Uniden's file once, parked at home. This is a suggestion, not agreed yet. The steps are in [FLASHING.md](FLASHING.md).
