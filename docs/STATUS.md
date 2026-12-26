# Status

[← Back to the front page](../README.md)

_Last updated December 26, 2026._

| | |
| --- | --- |
| **Version 1.0** (build 238) | Finished. In the emulator, 133 of 137 tests ended clean and four could not run |
| **1.0 on a real R7** | **Driven by the owner on December 25, 2026. It went great** |
| **The installer** | Makes 1.0, as build 239. **Driven by the owner on December 25, 2026, with options of their own. Everything worked** |

"Emulator" means the real firmware file running on an emulated R7 processor. It cannot prove how the detector behaves on the road. Only the owner's own report counts as tried on a real R7.

## Tested in the emulator
The full round on 1.0 was 137 tests.
- **133 ended clean.** No crash, freeze, restart or missed alert was found.
- **4 could not run.** They compare the look of the black hole, shark fin, sandstorm and stampede with older recordings that no longer exist. They would have shown a change in how those four look. They do not test alerts. The tests for speed, crashes and making way for a signal did cover those four visitors.

How fast alerts are next to Uniden's firmware is on the [performance page](PERFORMANCE.md). What was tested on each beta is in the [changelog](CHANGELOG.md#what-was-tested-on-the-betas).

## Known limits
- **Two signals at the same instant can beep late.** In 2 of 16 simulated drives the first beep came 5 to 61 ms after Uniden's. It depends on how fast the GPS chip answers, and nobody has measured that on a real R7. [More](PERFORMANCE.md#two-signals-at-the-same-instant)
- **Camera and speed warnings** start up to 21 ms after Uniden's.
- **The busiest scenes can miss a beat.** A picture is due every 50 ms. In the police chase, street race, black hole, jet formation and rocket launch the slowest take 50 to 56, and up to 69 for a moment after an alert while the jet flies off. You would see a picture come late. Alerts still cut in at once.
- A sharp S bend can still announce a marked spot twice.
- After you press MARK, new signals wait about 3.6 seconds. Uniden's firmware waits about 3.3.
- On a road that runs right between two compass directions, the ground can lean although you drive straight. The owner chose to leave turning alone.
- Sunrise and sunset are worked out for one fixed place, which you pick in the installer.

## What the owner's own R7 has shown
| Version | Build | Result |
| --- | --- | --- |
| Uniden's own 1.53 | 153 | **Put back on after the theme, without Recovery Mode. It works.** The settings were still there |
| **1.0 from the installer** | 239 | **Driven, with real alerts. "Alerts were great, everything worked".** Options in that file: HUD color, start-up name, banner texts, fewer visitors, one fixed background and always day. The snow option and picking an area were not mentioned |
| **1.0** | 238 | **Driven, "it was perfect".** Visitors behaved correctly and the horizons worked. Alerts were clear, mute and unmute worked, and so did a marked spot. The messages had the right background behind them |
| beta 3.4 | 232 | Made with the first installer, the one without options. **Driven, works** |
| Test build | 230 | Parked. Found 64 KB of working memory and chip ID 44209. No problem in 7 minutes, and unplugging and replugging went fine |
| Test build | 223 | Extra memory reported HIGH OK through several restarts and power cuts |
| beta 2.3 | 217 | Driven. Very pleased. Reported the mute, flare, bar and marked spot bugs that beta 2.4 fixes |
| beta 2.0 | 212 | Parked. Boot film, self test and visitors looked right |
| beta 1.17 | 208 | Driven, worked well |
| beta 1.13 | 204 | Driven, worked great. No alert came up on that drive |
| beta 1.11 | 202 | Tried parked |
| beta 1.10 | 201 | Driven. Turn timing good, leans too steep (softened in beta 1.11) |
| beta 1.9 | 200 | Driven. Turning fine |
| beta 1.8 | 199, most likely | Turning broke on the road although the emulator showed it working |
| beta 1.4 | 195 | Driven. Leaned on straight roads |
| beta 1.0 | 190 | Tried in the car. The owner loved it |
| beta 0.x, the shark | 171 to 176, 178, 181 | Tried. It ran, with a few screen bugs. The boot sound was scratchy and cut in and out, so it was dropped |
