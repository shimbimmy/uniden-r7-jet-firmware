# It moves with you

[← Back to the front page](../README.md)

The scanning screen is not a loop. It takes your speed, direction and altitude from the GPS and flies along.

> Filmed from **preview build 237** running in the emulator, at the 20 pictures a second the theme really draws. This is how the coming version 3.6 looks. Speed, turns and altitude work the same way in 3.5.

<img src="../media/moves/a-short-drive.webp" alt="A short drive: starting, a turn, faster and uphill, and a stop" width="100%">

_A short drive in the emulator: starting off, a turn to the right, faster and uphill, then slowing down to a stop._

**On this page:** [The screen](#the-screen) · [Speed](#speed) · [Speed lines](#speed-lines-above-70-mph) · [Turns](#turns) · [Braking and gas](#braking-and-gas) · [Altitude](#altitude) · [During an alert](#during-an-alert) · [Without GPS](#without-gps)

## The screen

<img src="../media/screens/how-to-read.png" alt="The parts of the scanning screen: clock, compass, mode, speed tape, speed, gunsight and altitude" width="100%">

## Speed

<img src="../media/moves/four-speeds.webp" alt="The same road at 0, 30, 62 and 95 mph" width="100%">

- **The road runs as fast as you drive.** Twice the speed, twice as fast. Everything beside the road is fixed to it, and so is the tape left of your speed.
- **At a red light it stands still.** Lamps, turbines and clouds keep moving.
- **Falling snow** drifts along with your speed too.
- It works in mph and in km/h.

<img src="../media/moves/speed-up-slow-down.webp" alt="From 0 to 66 mph and back to 0" width="100%">

## Speed lines above 70 mph

<img src="../media/moves/speed-lines.webp" alt="Speed lines from 70 to 98 mph" width="100%">

White lines shoot outward from the gunsight as soon as you go faster than 70 mph.

| Speed | Lines | Length |
| --- | --- | --- |
| 70 mph or less | none | |
| 71 mph | 3 | 9 dots |
| 96 mph and up | 16 | 20 dots |

In between they get more and longer step by step. The faster you go, the faster they fly.

## Turns

<table>
<tr>
<td width="50%" align="center"><img src="../media/moves/turn-right.webp" alt="A turn to the right" width="100%"><br><b>To the right</b></td>
<td width="50%" align="center"><img src="../media/moves/turn-left.webp" alt="A turn to the left" width="100%"><br><b>To the left</b></td>
</tr>
</table>

- **The ground leans** like a jet in a turn. Hard over for about a second, half for another second, then level again.
- **Faster means steeper**, up to about 11 degrees. At low speed it is softer.
- **The compass and the skyline swing** to the new direction, so you really look somewhere else after a turn.
- The GPS reports eight directions (N, NE, E and so on), about once a second. The lean starts when it reports a new one.
- After a start, the view swings to your first direction without a lean.

## Braking and gas

<img src="../media/moves/brake-and-gas.webp" alt="Braking from 64 to 18 mph, then back to 62" width="100%">

The nose dips when you brake and lifts when you step on it. It takes a change of 4 mph or more within a second, and lasts a little over a second.

## Altitude

<img src="../media/moves/climb-and-descend.webp" alt="Climbing from 846 to 1040 feet and back down" width="100%">

- **Uphill** the nose comes up and the horizon sinks. **Downhill** it is the other way round.
- **A small triangle** next to ALT at the bottom right points up or down while it lasts.
- GPS altitude jitters, so the theme averages it first. A change of about 6 feet is enough.

## During an alert

The road under the jet keeps running at your speed, and your speed stays in the small box at the bottom left. The skyline stands still and gets darker, so the alert is easy to read. What the radar scope shows then is explained in [ALERTS.md](ALERTS.md#the-radar-scope).

## Without GPS

While the detector looks for satellites it does not know your speed. The road then runs as at 45 mph, so the screen is not frozen, and the speed box shows the search instead.

<img src="../media/screens/gps-search.webp" alt="Searching for GPS" width="100%">
