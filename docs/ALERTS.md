# Alerts and screens

[← Back to the front page](../README.md)

**Alerts come first.** Any signal cuts off the start-up film, the self test or a visitor. Only Uniden's own code can make a signal wait: while it shows certain messages, while you hold MARK and in the settings menu. [More about that](PERFORMANCE.md#a-signal-in-the-middle-of-something).

If looks and alerts ever compete, alerts win.

> Filmed from version 1.0 (build 238) running in the emulator, at the 20 pictures a second the theme really draws. The colors of the real screen look a little different.

<img src="../media/watch/alerts.gif" alt="Radar, laser, camera and speed alerts" width="100%">

[Download the longer video](../media/video/alerts.mp4?raw=true) · [How fast alerts are](PERFORMANCE.md) · [How the screen reacts to driving](MOTION.md)

**On this page:** [The parts of an alert](#the-parts-of-an-alert) · [The radar scope](#the-radar-scope) · [From first contact to CLEAR](#from-first-contact-to-clear) · [CLEAR](#clear-the-jet-flies-away) · [Several signals](#several-signals-at-once) · [Bands](#radar-bands) · [Laser, cameras and speed](#laser-cameras-and-speed) · [Quiet signals](#quiet-signals) · [Cards](#cards) · [Start-up](#start-up-and-driving)

## The parts of an alert

<img src="../media/alerts/how-to-read.png" alt="The parts of an alert: state, jet, your speed, scope with arrow and dot, band, frequency, strength and other signals" width="100%">

## The radar scope

The round scope in the middle answers two questions at a glance: **where** is it, and **how strong** is it?

### The arrow: where it comes from

<img src="../media/alerts/scope-directions.webp" alt="Scope with a signal from the front, the side and the rear" width="75%">

| Arrow | Word below | The signal comes from |
| --- | --- | --- |
| Up | FRONT | ahead of you |
| Both ways | SIDE | left or right. The R7 does not say which side, so the scope does not either |
| Down | REAR | behind you |

### The dot: how strong it is

<img src="../media/alerts/scope-strength.webp" alt="The dot slides in from 1 bar to 8 bars" width="100%">

- **The white dot is the signal.** It sits where the signal comes from: at the top, at the bottom, or one on each side.
- **The stronger the signal, the closer the dot is to the middle.** A weak one sits right at the rim.
- It swells for a moment each time the beam passes over it, like on a real radar screen.
- It shows strength, not distance. A strong signal is usually a close one, but a detector cannot measure how far away it is.

### The beam: a second look at the strength

| Signal | One turn of the beam |
| --- | --- |
| Weak, 1 bar | about 2 seconds |
| Medium, 5 bars | about 1.3 seconds |
| Full, 8 bars | just under 1 second |

**The scope follows the signal, not your speed.** Your own speed shows in two other places: the small box at the bottom left, and the road under the jet, which keeps running as fast as you drive. How the screen reacts to driving when there is no alert is on [It moves with you](MOTION.md).

## From first contact to CLEAR

<img src="../media/alerts/ka-drive-by.webp" alt="A whole Ka alert" width="100%">

1. **INBOUND.** The jet of that band comes closer as the signal grows. Big letters show the band, with the frequency below.
2. **The bars** show the strength, from 1 to 8. One bar always stays lit while it beeps.
3. **LOCKED** at six bars and up. The sky turns red. At eight bars the whole frame flashes.
4. **OUTBOUND.** The signal has been dropping for about a second. The jet turns away, lights its burners and drops flares.
5. **CLEAR.** The signal is gone and [the jet flies away](#clear-the-jet-flies-away).

<img src="../media/alerts/outbound.webp" alt="The jet turns away with flares, then flies off after the alert" width="100%">

## CLEAR: the jet flies away
The signal is gone. You are back on the road at once, and the jet that was guarding you pulls up past your speed and away to the right, burners lit. **CLEAR** opens behind it.

<img src="../media/alerts/clear-slow.webp" alt="The Ka jet, the K jet and the X jet flying away at the same time, slowed down" width="100%">

_The three jets side by side, three times slower than real._

<table>
<tr>
<td width="50%" align="center"><img src="../media/alerts/clear-ka.webp" alt="The Ka jet flies away" width="100%"><br><b>The Ka jet</b><br><sub>Two tails, two burners. Also after MRCD, Gatso RT3 and Gatso RT4</sub></td>
<td width="50%" align="center"><img src="../media/alerts/clear-k.webp" alt="The K jet flies away" width="100%"><br><b>The K jet</b><br><sub>One tail, one big burner, one trail. Also after POP</sub></td>
</tr>
<tr>
<td width="50%" align="center"><img src="../media/alerts/clear-x.webp" alt="The X jet flies away" width="100%"><br><b>The X jet</b><br><sub>Wide wings, two small burners</sub></td>
<td width="50%" align="center"><img src="../media/alerts/clear-laser.webp" alt="CLEAR after a laser alert" width="100%"><br><b>Laser</b><br><sub>No jet here, only CLEAR</sub></td>
</tr>
</table>

- **It is the jet of the band you just had,** and it leaves after every radar alert. One bar gets the same exit as eight.
- **It is quick.** The jet is gone in under a second, and CLEAR stays for a little over one. The trail behind it glows out.
- **It never holds up a new signal.** If something comes back while the jet is still leaving, the alert is on the screen again right away.
- Speed cameras, red light cameras and overspeed end without CLEAR.

## Several signals at once

<img src="../media/alerts/several-signals.webp" alt="Several signals" width="100%">

The strongest signal gets the big jet and the scope. Up to three others stand in the list at the top right:

- **The small shape** is the direction: ▲ front, ▼ rear, ◆ side.
- **The letter** is the band, in its color.
- **The small bar at the edge** is the strength. It grows taller and goes from green to red.

Their jets fly along in the background, smaller.

## Radar bands

<table>
<tr>
<td width="50%" align="center"><img src="../media/alerts/ka.webp" alt="Ka" width="100%"><br><b>Ka</b><br><sub>Red, twin-tail jet</sub></td>
<td width="50%" align="center"><img src="../media/alerts/k.webp" alt="K" width="100%"><br><b>K</b><br><sub>Amber, one tail and one engine</sub></td>
</tr>
<tr>
<td width="50%" align="center"><img src="../media/alerts/x.webp" alt="X" width="100%"><br><b>X</b><br><sub>Green, wide wings</sub></td>
<td width="50%" align="center"><img src="../media/alerts/several-signals.webp" alt="Several signals" width="100%"><br><b>Several signals</b><br><sub>The strongest gets the jet</sub></td>
</tr>
<tr>
<td width="50%" align="center"><img src="../media/alerts/mrcd.webp" alt="MRCD" width="100%"><br><b>MRCD</b></td>
<td width="50%" align="center"><img src="../media/alerts/pop.webp" alt="POP" width="100%"><br><b>POP</b></td>
</tr>
<tr>
<td width="50%" align="center"><img src="../media/alerts/gatso-rt3.webp" alt="Gatso RT3" width="100%"><br><b>Gatso RT3</b></td>
<td width="50%" align="center"><img src="../media/alerts/gatso-rt4.webp" alt="Gatso RT4" width="100%"><br><b>Gatso RT4</b></td>
</tr>
</table>

## Laser, cameras and speed

<table>
<tr>
<td width="50%" align="center"><img src="../media/alerts/laser.webp" alt="Laser" width="100%"><br><b>Laser</b><br><sub>Opens with a red flash, names the gun</sub></td>
<td width="50%" align="center"><img src="../media/alerts/overspeed.webp" alt="Overspeed" width="100%"><br><b>Overspeed</b></td>
</tr>
<tr>
<td width="50%" align="center"><img src="../media/alerts/speed-camera.webp" alt="Speed camera" width="100%"><br><b>Speed camera</b><br><sub>Distance in feet or meters</sub></td>
<td width="50%" align="center"><img src="../media/alerts/red-light-camera.webp" alt="Red light camera" width="100%"><br><b>Red light camera</b></td>
</tr>
</table>

A spot you marked yourself shows a cyan pin, **MARKED SPOT** and the distance. It is announced once, not over and over in slow traffic.

## Quiet signals

<table>
<tr>
<td width="50%" align="center"><img src="../media/alerts/muted-friendly.webp" alt="Friendly" width="100%"><br><b>Friendly</b><br><sub>A signal your mute memory knows</sub></td>
<td width="50%" align="center"><img src="../media/screens/auto-mute.webp" alt="Auto mute memory" width="100%"><br><b>Auto mute memory</b></td>
</tr>
</table>

## Cards

<table>
<tr>
<td width="50%" align="center"><img src="../media/screens/gps-connected.webp" alt="GPS found" width="100%"><br><b>GPS found</b></td>
<td width="50%" align="center"><img src="../media/screens/gps-lost.webp" alt="GPS lost" width="100%"><br><b>GPS lost</b></td>
</tr>
<tr>
<td width="50%" align="center"><img src="../media/screens/mute-on.webp" alt="Mute on" width="100%"><br><b>Mute on</b></td>
<td width="50%" align="center"><img src="../media/screens/mute-off.webp" alt="Mute off" width="100%"><br><b>Mute off</b></td>
</tr>
<tr>
<td width="50%" align="center"><img src="../media/screens/mute-memory.webp" alt="Saved to mute memory" width="100%"><br><b>Saved to mute memory</b></td>
<td width="50%" align="center"><img src="../media/screens/delete-mute-memory.webp" alt="Delete a mute memory?" width="100%"><br><b>Delete a mute memory?</b><br><sub>A second card confirms it</sub></td>
</tr>
</table>

## Start-up and driving

<table>
<tr>
<td width="50%" align="center"><img src="../media/screens/boot-film.webp" alt="Start-up film" width="100%"><br><b>Start-up film</b><br><sub>2.7 seconds</sub></td>
<td width="50%" align="center"><img src="../media/screens/self-test.webp" alt="Self test" width="100%"><br><b>Self test</b><br><sub>About 7 seconds with voice</sub></td>
</tr>
<tr>
<td width="50%" align="center"><img src="../media/screens/gps-search.webp" alt="Searching for GPS" width="100%"><br><b>Searching for GPS</b></td>
<td width="50%" align="center"><img src="../media/moves/turn-left.webp" alt="A turn at night" width="100%"><br><b>Driving</b><br><sub>More on <a href="MOTION.md">It moves with you</a></sub></td>
</tr>
<tr>
<td width="50%" align="center"><img src="../media/screens/volume.png" alt="Volume" width="100%"><br><b>Volume</b></td>
<td width="50%" align="center"><img src="../media/screens/settings.png" alt="Settings" width="100%"><br><b>Settings</b><br><sub>Uniden's own menu text over the horizon</sub></td>
</tr>
</table>
