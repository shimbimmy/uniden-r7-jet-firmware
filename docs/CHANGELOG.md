# Versions

[← Back to the front page](../README.md)

## How the numbers work
Versions are now written as **MAJOR.MINOR**, for example 3.4.

| Change | Number | Example |
| --- | --- | --- |
| A new look or a big step | First number goes up, second goes back to 0 | 2.4 to **3.0**, four horizons |
| A small update: fixes, polish, one new thing | Second number goes up by one | 3.2 to **3.3**, smoother start |
| A working or test build that is not a real release | No version number | Builds 222, 223 and 230 |

The second number simply counts up, so 1.10 comes after 1.9.

**Every version also has a build number**, and that is the number the detector shows. Uniden's updater reads it. It must be a whole number that goes up every time, or the updater skips the file. Version 3.5 is build 233. The next small update is 3.6, with build 238 or higher.

The old numbers (v171 to v228) are the build numbers. Nothing in the firmware changed because of the new names.

## In the works: 3.6
The owner approved the new look, and **builds 235, 236 and 237 are previews of it, for the bench or a parked car only.** They have no version number of their own. The finished 3.6 will be build 238 or higher.

| New | |
| --- | --- |
| **Alert jet** | Turns away slowly and in full 3D, lights its burners, drops flares, and leaves a trail when it flies off |
| **Visitors** | Police chase, street race, formula car, both dragons, tornado, rocket, black hole, both UFO visits, helicopters, jet formation, trains, fireball, comet, meteors, shooting stars and rainbow drawn again |
| **Light and air** | Trails, light on the road and the hills, reflections at night, shimmering hot air |
| **Start-up film** | A new one, still 2.7 seconds |
| **Fixed** | The [wrong colors](STATUS.md#known-limits) beside the road, which came in with 3.5. Fixed in build 238, not in the previews |

Checked in the emulator only. Build 238 is going through the full test round now. The pictures on these pages are from build 237. Speed and alert numbers follow with the finished build.

## 3.x: the world
| Version | Build | Date | What changed | On the real R7 |
| --- | --- | --- | --- | --- |
| **3.5** | 233 | Dec 25, 2026 | Same look as 3.4. Uses 24 KB of the extra working memory: more room to spare, and an alert picture with four signals is drawn in 25 ms instead of 29. [Installer](INSTALLER.md) with options. Some roadside things have [wrong colors](STATUS.md#known-limits) | No report yet |
| **3.4** | 229 | Dec 25, 2026 | The cars of the street race are always drawn, also when the detector starts without the boot film. The same for the airliner and the tornado | **Driven**, works, as build 232 from the installer |
| 3.3 | 228 | Dec 25, 2026 | After a start, the compass and skyline swing to the first direction instead of jumping | No report yet |
| 3.2 | 227 | Dec 25, 2026 | 27 roadside things, reflectors, lava cracks. **Fixes the freeze of 3.0 and 3.1** | No report yet |
| 3.1 | 226 | Dec 25, 2026 | Airliner no longer flickers. ⛔ Can freeze | No report |
| 3.0 | 225 | Dec 25, 2026 | Four horizons. New visitors: black hole, street race, sandstorm, shark fin, stampede. Seven visitors redrawn. ⛔ Can freeze | No report |

**Other build of 3.5:** 234 is the edition the installer makes now. If you type in the number on your detector, your file gets the next number after that.

**Other builds of 3.4:** 231 is the same with only a higher number, so that it can go on after test build 230. 232 is the edition the first installer made, without options.

Not released: build 230 (a parked test of the working memory with the look of 2.4, not for driving), build 224 (the new visitors on the old hills, also able to freeze), build 223 (a test of the extra memory, which the owner ran on the real R7: it said HIGH OK through restarts and power cuts), build 222 (a working number).

## 2.x: the audit
| Version | Build | Date | What changed | On the real R7 |
| --- | --- | --- | --- | --- |
| **2.4** | 221 | Dec 25, 2026 | The jet leaves after every alert. Card for a deleted mute memory. Marked spots announced once. Steadier jet and bars. No stray frequency on the mute screen. **The version to go back to** | No report recorded |
| 2.3 | 217 | Dec 24, 2026 | Snow on the peaks only, frequencies in the self test, faster beeps during start-up, second round of review | **Driven.** The owner was very pleased and found the bugs fixed in 2.4 |
| 2.2 | 214 | Dec 24, 2026 | Jets in the self test turn and leave as in a real alert | Not recorded |
| 2.1 | 213 | Dec 24, 2026 | A really random visitor order at every start. The cow comes back | Not recorded |
| 2.0 | 212 | Dec 24, 2026 | Every part checked and fixed. Beeps keep Uniden's pace. New 2.7 second boot film. New: falcon and eagle, space station, jet tricks, new ghosts | Tried parked |

Not released: builds 209 to 211 (steps of the audit), 215, 216, and 218 to 220 (steps towards 2.3 and 2.4).

## 1.x: the jet
| Version | Build | What changed | On the real R7 |
| --- | --- | --- | --- |
| 1.17 | 208 | "Mute On" card | **Driven**, worked well |
| 1.16 | 207 | Visitors dealt from a shuffled deck, self test reaches full bars | |
| 1.15 | 206 | Red clouds in the boot film fixed, snow timing | |
| 1.14 | 205 | Alert page lined up, scope turns faster with the signal | |
| 1.13 | 204 | CLEAR after every radar and laser alert | |
| 1.12 | 203 | Radar scope, night sky, snow, speed on the laser page | |
| 1.11 | 202 | Softer leans, visitor varieties, nose dip, speed streaks | Tried parked |
| 1.10 | 201 | Shorter turns, sharper HUD, 7 second self test | **Driven**, leans a bit too steep |
| 1.9 | 200 | Uniden's own GPS code back, turning repaired | **Driven**, turning fine |
| 1.8 | 199 | New rainbow, self test timing | Most likely the build that broke turning on the road |
| 1.7 | 198 | Older visitors redrawn, sandworm added | |
| 1.6 | 197 | Polish | |
| 1.5 | 196 | Ground visitors tilt in turns, a try at exact heading | |
| 1.4 | 195 | Fixes after the first bench tests | **Driven**, leaned on straight roads |
| 1.3 | 193 | UFO and cow, leaning in turns, hills, GPS and mute cards | |
| 1.2 | 192 | New boot film | |
| 1.1 | 191 | Real sky by date and time, INBOUND and OUTBOUND, first visitors | |
| 1.0 | 190 | The first JET | |

All from December 22 to 24, 2026. An empty last column means nothing was recorded, not that it never ran.

## 0.x: the shark
The theme started as a shark, builds 171 to 182. They are 0.1 to 0.12 in the new numbers.

| Version | Build | What changed |
| --- | --- | --- |
| 0.12 | 182 | Boot sound removed. The last shark |
| 0.8 to 0.11 | 178 to 181 | Tries with a custom boot sound |
| 0.7 | 177 | Shark alerts, moving all the time |
| 0.5 and 0.6 | 175, 176 | New alert screens |
| 0.2 to 0.4 | 172 to 174 | Full shark theme and full-screen home |
| 0.1 | 171 | "Lite", the first try |
