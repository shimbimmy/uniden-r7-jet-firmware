<div align="center">

<img src="media/hero.gif" alt="SHIMRADAR JET: boot film, horizons, a black hole and a Ka alert" width="100%">

# SHIMRADAR JET

**A fighter-jet HUD for the Uniden R7 radar detector.**

![Version](https://img.shields.io/badge/version-3.3-3ff09a?style=flat-square&labelColor=0b1016)
![Build](https://img.shields.io/badge/build-228-3ff09a?style=flat-square&labelColor=0b1016)
![Based on](https://img.shields.io/badge/based_on-stock_153.150.127-5fd8ff?style=flat-square&labelColor=0b1016)
![Tested](https://img.shields.io/badge/3.3-emulator_only-ffb02e?style=flat-square&labelColor=0b1016)
![Private](https://img.shields.io/badge/unofficial-personal_use-ff4a3d?style=flat-square&labelColor=0b1016)

[**Horizons**](docs/HORIZONS.md) · [**Visitors**](docs/VISITORS.md) · [**Roadside**](docs/ROADSIDE.md) · [**Alerts and screens**](docs/ALERTS.md) · [**Performance**](docs/PERFORMANCE.md) · [**All features**](docs/FEATURES.md) · [**Versions**](docs/CHANGELOG.md) · [**Warnings**](WARNINGS.md)

</div>

SHIMRADAR JET turns the R7's little 176 x 60 screen into the view from a cockpit. You fly over a green grid that moves with your car, past one of four horizons, under a sky that follows the real time and date. Every so often something passes by. When radar or laser shows up, all of that is gone at once and a jet locks on to the threat.

The beeps, the voices and the GPS chip's own code stay as Uniden made them.

> [!WARNING]
> **Unofficial and experimental.** Uniden did not make, approve or support this. Modified firmware can leave a detector unusable. Read [WARNINGS.md](WARNINGS.md) first. **There is no firmware file in this repository.**

## Watch it

| Video | What it shows |
| --- | --- |
| ▶ [**The tour**](media/video/tour.mp4) (2 min) | Boot film, horizons, some visitors, a turn and alerts |
| ▶ [**All horizons**](media/video/horizons.mp4) | Four horizons by day, at sunset, at night and in snow |
| ▶ [**Visitors in the sky**](media/video/visitors-sky.mp4) | Everything that flies |
| ▶ [**Visitors on the ground**](media/video/visitors-ground.mp4) | Everything that runs, rolls or crawls |
| ▶ [**All alerts**](media/video/alerts.mp4) | Self test, radar, laser, cameras, mute |

## Four horizons

One is picked by chance every time you switch on. It stays for the whole drive, behind every screen.

<table>
<tr>
<td width="50%" align="center"><img src="media/horizons/mountains-sunset.gif" alt="Mountains" width="100%"><br><b>Mountains</b><br><sub>A big peak with a waterfall</sub></td>
<td width="50%" align="center"><img src="media/horizons/city-night.gif" alt="City" width="100%"><br><b>City</b><br><sub>A glass tower and a cable bridge</sub></td>
</tr>
<tr>
<td width="50%" align="center"><img src="media/horizons/neon-city-night.gif" alt="Neon city" width="100%"><br><b>Neon city</b><br><sub>Twin towers with a halo</sub></td>
<td width="50%" align="center"><img src="media/horizons/volcano-eruption.gif" alt="Volcano" width="100%"><br><b>Volcano</b><br><sub>It erupts</sub></td>
</tr>
</table>

Each one has its own day, sunset, night and snow. [**See them all →**](docs/HORIZONS.md)

## 38 visitors

About every 42 seconds something passes by. They are dealt like a deck of cards, so you see each one before any comes back, in a new order after every start.

<table>
<tr>
<td width="50%" align="center"><img src="media/visitors/black-hole.gif" alt="Black hole" width="100%"><br><b>Black hole</b></td>
<td width="50%" align="center"><img src="media/visitors/street-race-drift.gif" alt="Street race" width="100%"><br><b>Street race</b></td>
</tr>
<tr>
<td width="50%" align="center"><img src="media/visitors/sandworm.gif" alt="Sandworm" width="100%"><br><b>Sandworm</b></td>
<td width="50%" align="center"><img src="media/visitors/stampede.gif" alt="Stampede" width="100%"><br><b>Stampede</b></td>
</tr>
<tr>
<td width="50%" align="center"><img src="media/visitors/ufo-takes-cow.gif" alt="UFO takes the cow" width="100%"><br><b>UFO takes the cow</b></td>
<td width="50%" align="center"><img src="media/visitors/formula-gold.gif" alt="Formula car" width="100%"><br><b>Formula car</b></td>
</tr>
<tr>
<td width="50%" align="center"><img src="media/visitors/northern-lights.gif" alt="Northern lights" width="100%"><br><b>Northern lights</b></td>
<td width="50%" align="center"><img src="media/visitors/police-chase.gif" alt="Police chase" width="100%"><br><b>Police chase</b></td>
</tr>
</table>

[**See all 38 with their varieties →**](docs/VISITORS.md)

## Alerts come first

Any signal cuts off whatever is on the screen. The jet comes closer as the signal grows, locks on, then peels away with flares when it fades.

<table>
<tr>
<td width="50%" align="center"><img src="media/alerts/ka-drive-by.gif" alt="Ka" width="100%"><br><b>Ka</b><br><sub>From first contact to CLEAR</sub></td>
<td width="50%" align="center"><img src="media/alerts/laser.gif" alt="Laser" width="100%"><br><b>Laser</b><br><sub>With the name of the gun</sub></td>
</tr>
<tr>
<td width="50%" align="center"><img src="media/alerts/several-signals.gif" alt="Several signals" width="100%"><br><b>Several signals</b><br><sub>Strongest in front, the rest on the list</sub></td>
<td width="50%" align="center"><img src="media/alerts/speed-camera.gif" alt="Speed camera" width="100%"><br><b>Speed camera</b><br><sub>With the distance</sub></td>
</tr>
</table>

[**See every alert, card and screen →**](docs/ALERTS.md)

## Built for speed

| | Uniden's firmware | SHIMRADAR JET 3.3 |
| --- | --- | --- |
| Signal to first beep | 1 ms | under 1 ms |
| Signal to alert on the screen | 13 ms | 20 ms |
| Beeps on a steady signal | 100% | 98 to 100% |
| Pictures a second | about 12 | about 20 |

Measured from the home screen in the emulator, not on a real R7. With several signals at once, the first beep can be up to 92 ms behind Uniden's. [**All the numbers →**](docs/PERFORMANCE.md)

## Features at a glance

| | |
| --- | --- |
| **Flight view** | Ground grid at your real speed, leans in turns, nose dips when you brake, streaks above 70 mph |
| **Home screen** | Speed, compass, altitude or voltage, clock, detection mode |
| **Real sky** | Day, sunset, night and moon phase from the GPS date and time |
| **4 horizons** | Mountains, city, neon city, volcano, each with a landmark |
| **27 roadside things** | Deer, cabins, cranes, billboards, robots, lava pools, sorted by horizon |
| **38 visitors** | Many with varieties: car colours, liveries, dragons, train types, jet tricks |
| **Winter** | Snow from December to February, settling on everything |
| **Radar alerts** | X, K, Ka, MRCD, Gatso RT3 and RT4, POP, each band with its own jet and colour |
| **Other alerts** | Laser with gun name, speed cameras, red light cameras, overspeed, marked spots |
| **Radar scope** | Shows front, side or rear, and turns faster as the signal grows |
| **Cards** | GPS found and lost, mute on and off, mute memory, auto mute, delete |
| **Start-up** | A 2.7 second boot film. Any signal or button ends it |
| **Self test** | Every band flies in, locks and leaves |
| **Screen care** | The picture shifts a little to protect the OLED from burn-in |

The complete list is in [docs/FEATURES.md](docs/FEATURES.md).

## Where it stands

| Version | Build | State |
| --- | --- | --- |
| **3.3** | 228 | **Newest.** Emulator only, with a short test round. Not yet reported on a real R7 |
| 3.2 | 227 | Full test round passed in the emulator. Not yet reported on a real R7 |
| 3.0 and 3.1 | 225, 226 | ⛔ **Do not drive with these.** They can freeze |
| **2.4** | 221 | **The version to go back to** |
| 2.3 | 217 | The newest version the owner has driven with |

Details and known limits: [docs/STATUS.md](docs/STATUS.md). How the numbers work: [docs/CHANGELOG.md](docs/CHANGELOG.md).

## Documentation

| Page | What is in it |
| --- | --- |
| [HORIZONS](docs/HORIZONS.md) · [VISITORS](docs/VISITORS.md) · [ROADSIDE](docs/ROADSIDE.md) · [ALERTS](docs/ALERTS.md) | The galleries |
| [PERFORMANCE](docs/PERFORMANCE.md) | Alert speed, beeps, drawing speed, memory and how it is tested |
| [FEATURES](docs/FEATURES.md) | Everything the theme does |
| [STATUS](docs/STATUS.md) | What was tested, where, and the known limits |
| [CHANGELOG](docs/CHANGELOG.md) | Version numbers and history |
| [WARNINGS](WARNINGS.md) · [FLASHING](docs/FLASHING.md) | Read before putting anything on a detector |
| [BENCH](docs/BENCH.md) | Try a build in the browser |
| [HARDWARE](docs/HARDWARE.md) | Screen, memory and time limits |
| [DECISIONS](docs/DECISIONS.md) | The owner's design and safety rules |
| [UPDATING](docs/UPDATING.md) | How this page stays up to date |

The theme's source code is not here yet. The owner adds it when the firmware is finished.

## Licence

No licence has been chosen, so all rights are reserved. Uniden and R7 are names of their owners, used here only to say which device this is for.
