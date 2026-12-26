# Performance

[← Back to the front page](../README.md)

How fast the theme is, how fast alerts come through, and what was tested. Looks are only allowed to use time that alerts do not need.

> **All of this was measured in the emulator, not on a real R7.** The emulator runs the real firmware file and counts processor time from ARM's own tables. A real detector can be a little slower. Tables say which build they come from. **Nothing here is from the previews of 3.6 yet.** Their numbers are measured again on the finished build.

## The short version

| | Uniden's firmware | SHIMRADAR JET 3.3 |
| --- | --- | --- |
| First beep after a signal arrives, on the home screen | 1 ms, 2 at worst | under 1 ms, 1 at worst |
| Alert on the screen after a signal arrives | 13 ms, 14 at worst | 20 ms, 21 at worst |
| Beeps on a steady signal | 100% | 98 to 100% of Uniden's |
| Pictures a second | about 12 | about 20 |
| Alert during a visitor | no visitors | as fast as on the home screen, 23 ms at worst |

1 ms is a thousandth of a second. A blink takes a few hundred.

## Alerts

### From signal to beep and picture
The speed was not measured again for 3.4, which only fixes a drawing limit. In 3.5 an alert picture with four signals is drawn in 25 ms instead of 29. The other times on this page were not measured again.

Measured on 3.3 (build 228), from the moment the radar board reports a signal. Average, with the worst case in brackets.

| When the signal arrives | Beep: Uniden | Beep: JET | Picture: Uniden | Picture: JET |
| --- | --- | --- | --- | --- |
| Home screen | 1 (2) ms | 0 (1) ms | 13 (14) ms | 20 (21) ms |
| Wingman, bats or space station, sandworm | | 0 (2) ms | | 20 (21) ms |
| Night train | | 0 (0) ms | | 19 (20) ms |
| Street race | | 1 (3) ms | | 21 (23) ms |

The picture comes about 7 ms later than Uniden's because the first one is already the whole scene. The beep does not wait for it.

**Moments when both firmwares make you wait.** Uniden's own code does not listen to the radar while it shows some messages. That is the same here:

| When the signal arrives | Beep: Uniden | Beep: JET |
| --- | --- | --- |
| During "GPS lost" | 1.43 (1.91) s | 1.45 (1.93) s |
| While you save a mute memory | 2.69 (4.04) s | 2.71 (4.07) s |
| While you hold MARK | 2.60 (4.86) s | 2.63 (4.89) s |
| With the settings menu open | not until you leave it | the same |

### Beeps
Five seconds of a steady signal on 3.3 (build 228), next to Uniden's firmware. The beeps speed up as the signal grows.

| Band | Weak | Medium | Strongest |
| --- | --- | --- | --- |
| X | 24 of 24 | 37 of 37 | 56 of 57 |
| K | 24 of 24 | 38 of 38 | 58 of 58 |
| Ka | 22 of 22 | 34 of 34 | 49 of 49 |

### Several signals at once
Measured on 3.2 (build 227). The first beep comes about 14 ms after Uniden's on average, and 92 ms at worst. This is the one place where the theme is measurably behind.

### What keeps alerts fast
- **Drawing stops for a signal.** The home screen gives up the picture it is drawing after the current row.
- **Sound goes first.** An alert picture starts the next beep itself, in the middle of drawing, so a big scene never holds up a beep.
- **Everything else is dropped.** Visitors, roadside things, moving clouds and traffic all stop during an alert.
- **The boot film and self test listen too.** A signal ends them, and is heard about a tenth of a second later.
- **Alerts never use the extra memory for anything they need.** If that memory is damaged, alerts still work.
- **Uniden's own code decides** what is a signal, which band it is, how strong it is and when it ends.

## Drawing speed
A picture is due every 50 ms, which gives 20 a second. Whatever is left over is spare time. Uniden's firmware draws one every 80 ms.

### Alerts, on 3.3 (build 228)
Milliseconds for one picture, average and worst.

| Alert | Mountains | City | Neon city | Volcano |
| --- | --- | --- | --- | --- |
| Ka, strongest | 22 / 24 | 22 / 24 | 23 / 24 | 22 / 24 |
| Ka with other signals | 29 / 32 | 30 / 32 | 30 / 33 | 29 / 32 |
| K | 23 / 24 | 23 / 25 | 23 / 25 | 23 / 25 |
| X | 23 / 25 | 23 / 25 | 23 / 26 | 23 / 25 |
| Laser | 16 / 18 | 16 / 18 | 16 / 18 | 16 / 18 |
| Speed camera | 16 / 18 | 17 / 19 | 17 / 19 | 16 / 19 |
| Overspeed | 20 / 20 | 20 / 21 | 21 / 21 | 20 / 20 |

The slowest alert picture found was 36 ms, when a jet flies off at the end.

### Home screen, on 3.3 (build 228), over the plain hills
| | Day | Night |
| --- | --- | --- |
| 62 mph | 15 / 16 | 20 / 21 |
| 90 mph with streaks | 17 / 18 | 22 / 23 |
| Hard turn | 17 / 19 | 23 / 24 |
| Thick snow, turning, 90 mph | 21 / 22 | 27 / 28 |

The four horizons add about 0.5 to 3 ms. A roadside thing right beside you adds 1 to 5.

### The heaviest scenes, on 3.2 (build 227)
Everything at once: night, thick snow, a hard turn, a visitor and a roadside thing next to it.

| Scene | Worst picture |
| --- | --- |
| Street race, neon city | ⚠️ 51.6 ms |
| Formula car, neon city | ⚠️ 51.1 ms |
| Sandstorm | 48.3 ms |
| Stampede | 46.8 ms |
| Police chase | 43.3 ms |

Two of them go a hair over 50 ms. You would see one picture come a moment late. An alert still cuts them off at once.

## Start-up
- **Boot film:** 2.75 seconds. It was 8.2 before version 2.0.
- **Self test:** 7 seconds with voice and 3.7 without, the same as Uniden's.
- **GPS:** the chip runs Uniden's own code and searches just as long. Because the film is shorter, you see more of the search than before.

## Memory
| | Used | Of |
| --- | --- | --- |
| Main code area | 31,369 bytes | 33,630 |
| Extra flash | 37,710 bytes | 65,024 |
| Stack in the working memory, deepest found | 3,712 bytes | 4,096 |
| Colors | 228 | 256 |

Measured on 3.2 (build 227). 3.5 leaves about 3,000 bytes of the stack free. More about the hardware is in [HARDWARE.md](HARDWARE.md).

## How it is tested
The tests run the finished firmware file on an emulated detector: the real main loop, radar messages, laser pulses, GPS data and button presses.

| Kind of test | What it asks |
| --- | --- |
| Side by side | Same drive on Uniden's firmware and on this one. Same band, direction, sound and timing? |
| Beeps | Do steady signals beep as often as they should? |
| Bad moments | A signal in the middle of every visitor, card, message and start-up step |
| "Does this make sense" | Random drives, judged by the picture alone. Beeping with an empty bar? Number on the wrong screen? |
| Rough treatment | Power cuts, scrambled data, button mashing |
| Drawing time | The slowest picture of every scene |
| Memory | Does anything write where it should not? |
| Looks | Do visitors and landmarks ever pop in or out? |

The full round for 3.2 was 128 checks. What was run on which version is in [STATUS.md](STATUS.md).

### The alert checker
A second opinion on the alerts. It plays the same fake signals to Uniden's firmware and to this theme, then compares the radar decisions, the sounds and the settings. The side by side test above asks the same questions. The difference is that **somebody else wrote this one**, for [r7-theme-kit](https://github.com/Pubbb/r7-theme-kit), with its own emulator. So it could catch a mistake that our own tests share.

- **Run once so far:** the quick set on 3.3 (build 228), in the emulator. All 14 situations matched Uniden's firmware. The clock speed had to be corrected first, because the kit assumes 84 MHz and this theme's timing uses about 50.
- **Not run:** the long set, and anything on 3.4 or 3.5.
- **Planned:** make it part of the full test round.
- **It does not judge our pictures.** It looks for the kit's own lettering and layout, so our own tests keep doing that.

**What no test here can show:** real radar reception, how it sounds, how the screen looks in sunlight, and how the GPS behaves on the road. Only the real R7 can.
