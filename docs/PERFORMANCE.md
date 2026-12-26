# Performance

[← Back to the front page](../README.md)

How fast the theme is, how fast alerts come through, and what was tested. Looks are only allowed to use time that alerts do not need.

> **All of this was measured in the emulator, not on a real R7**, on the finished version 1.0 (build 238), next to Uniden's own firmware 1.53. The emulator runs the real screen program of both. The same radar messages arrive at the same moments, and it notes when each one starts a sound and a picture. The clock is set to the chip's 50.19 MHz. A real detector can be a little slower.

## The short version

| | |
| --- | --- |
| **First beep, one signal** | Within 1 ms of Uniden's own firmware, earlier or later |
| **Two signals at the same instant** | The first beep [can be later](#two-signals-at-the-same-instant), 61 ms at worst |
| **Camera and speed warnings** | Start up to 21 ms later |
| **Whole alert picture on the screen** | 21 to 22 ms, Uniden's 13 to 14 |
| **Beeps on a steady signal** | The same number as Uniden's |
| **Pictures a second** | About 20, Uniden's about 12 |

1 ms is a thousandth of a second. A blink takes a few hundred.

## Alerts

### Next to Uniden's firmware
| What | Result |
| --- | --- |
| First beep, one signal. 201 drives, every band and laser | 1 ms earlier to 1 ms later |
| First alert picture starts, same drives | 1 ms earlier to 1 ms later |
| First beep, several signals. 40 drives | 1 ms earlier to 2 ms later when the GPS chip answers at once. Otherwise see [below](#two-signals-at-the-same-instant) |
| Whole alert picture on the screen, from the home screen | 21 to 22 ms, Uniden's 13 to 14. So about 8 ms later |
| New signal on another band while an alert is already sounding | Heard after 28 ms on average, 38 at worst. Uniden's 11, and 20 at worst |
| First sound of camera, speed limit and overspeed warnings. 16 drives with GPS | Up to 21 ms later |
| Beeps on a steady signal | The same number as Uniden's |

The picture is complete about 8 ms later than Uniden's because the first one is already the whole scene. The beep does not wait for it.

### Two signals at the same instant
**This is where the theme can be behind.** When two radar messages came in the same instant, the first beep was late in 2 of 16 drives.

How late depends on the GPS chip. Uniden's own code asks it a question at every X and K message and waits for the answer:

| The GPS chip answers | First beep in those two drives |
| --- | --- |
| At once | Within 2 ms of Uniden's |
| After 3 ms | 5 ms late |
| After 20 ms | 22 ms late |
| Never | 61 ms late |

Nobody has measured how fast the chip in a real R7 answers. 61 ms is about a sixteenth of a second.

### A signal in the middle of something
| When the signal arrives | How long until the picture makes way |
| --- | --- |
| Any home picture with any visitor, 12,777 signals | Typically 0.2 ms. 99 in 100 under 0.8 ms. Slowest 4.5 ms, during the stampede |
| During the boot film | 1.1 ms on average, 19 at worst, on its very last picture |
| Anywhere in the start-up, film and self test, 48 tries | 72 ms at worst, at the start of the self test |

**Uniden's own code does not listen to the radar while it shows some messages**, such as "GPS lost", saving a mute memory, or while you hold MARK. That takes seconds with both, and up to about 0.3 seconds longer here after MARK. With the settings menu open, no signal comes through until you leave it.

### What keeps alerts fast
- **Drawing stops for a signal.** The home screen gives up the picture it is drawing, also in the middle of a visitor.
- **Sound goes first.** An alert picture starts the next beep itself, in the middle of drawing, so a big scene never holds up a beep.
- **Everything else is dropped.** Visitors, roadside things, moving clouds and traffic all stop during an alert.
- **The boot film and self test listen too.** A signal ends them.
- **Alerts never use the extra memory for anything they need.** If that memory is damaged, alerts still work.
- **Uniden's own code decides** what is a signal, which band it is, how strong it is and when it ends.

## Drawing speed
A picture is due every 50 ms, which gives 20 a second. Whatever is left over is spare time. Uniden's firmware draws one every 80 ms.

| What | Time for one picture |
| --- | --- |
| Home screen, no visitor | 20 ms on average, 25 at worst |
| All visitors together, 60 random pictures of each | 27 ms on average |
| Alert, one signal | 21 to 22 ms, 23 at worst |
| Alert, Ka and three more signals | 25 ms, 26 at worst |
| Laser alert | 15 ms, 17 at worst |

### The slowest scenes
Over whole visits, in milliseconds. After an alert, the visitor is back while the jet is still flying off, so there is more to draw.

| Visitor | Average | Worst | Worst just after an alert |
| --- | --- | --- | --- |
| Police chase | 38 | ⚠️ 56 | ⚠️ 69 |
| Black hole | 46 | ⚠️ 56 | ⚠️ 64 |
| Street race | 31 | ⚠️ 55 | ⚠️ 66 |
| Jet formation | 40 | ⚠️ 53 | ⚠️ 62 |
| Rocket launch | 36 | 50 | ⚠️ 61 |

⚠️ is over the 50 ms. You would see that picture come a moment late. **It does not hold up an alert**, because a signal cuts the picture off.

## Start-up
- **Boot film:** 2.75 seconds. It was 8.2 in the early betas.
- **Self test:** 7 seconds with voice and 3.7 without, the same as Uniden's.
- **GPS:** the chip runs Uniden's own code and searches just as long. Because the film is shorter, you see more of the search than before.

## Memory
- **Storage is full.** The theme's own space is about 121,200 bytes, and 88 of them are free.
- **Working memory:** the screen processor has 64 KB. Uniden's firmware uses the first 8 KB, and the theme the other 56. Of those, 32 KB are a sheet on which it draws visitors. It checks this memory at every start. If the check fails, it runs without it and leaves some visitors out.

More about the hardware is in [HARDWARE.md](HARDWARE.md).

## How it is tested
The tests run the finished firmware file on an emulated detector: the real main loop, radar messages, laser pulses, GPS data and simulated button presses.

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

**The full round on 1.0 was 137 tests, and 133 ended clean.** No crash, freeze, restart or missed alert was found. The other four could not run: they compare the look of the black hole, shark fin, sandstorm and stampede with older recordings that no longer exist. They have nothing to do with alerts, and the tests for speed, crashes and making way for a signal did cover those four visitors.

**Rough treatment on 1.0:** 48 power cuts and 16 rounds of scrambled data went without a problem. 62 kinds of broken memory were each found at the start, and the theme ran without that memory. 27 rounds of button mashing: no crash. In 5 of them the saved settings ended up different from those on Uniden's firmware.

What was run on the betas is in the [changelog](CHANGELOG.md#what-was-tested-on-the-betas). You can run a part of these tests yourself: [BUILDING.md](BUILDING.md#test-it).

### The alert checker
A second opinion on the alerts. It plays the same fake signals to Uniden's firmware and to this theme, then compares the radar decisions, the sounds and the settings. The side by side test above asks the same questions. The difference is that **somebody else wrote this one**, for [r7-theme-kit](https://github.com/Pubbb/r7-theme-kit), with its own emulator. So it could catch a mistake that our own tests share.

- **Run once so far:** the quick set on beta 3.3 (build 228), in the emulator. All 14 situations matched Uniden's firmware. The clock speed had to be corrected first, because the kit assumes 84 MHz and this theme's timing uses about 50.
- **Not run:** the long set, and anything on 1.0.
- **It does not judge our pictures.** It looks for the kit's own lettering and layout, so our own tests keep doing that.

**What no test here can show:** real radar reception, how it sounds, how the screen looks in sunlight, and how the GPS behaves on the road. Only the real R7 can. What it has shown so far is on the [status page](STATUS.md#what-the-owners-own-r7-has-shown).
