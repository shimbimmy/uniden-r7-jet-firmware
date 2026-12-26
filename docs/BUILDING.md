# Build it yourself

[← Back to the front page](../README.md)

Want to change or fix something the [installer](INSTALLER.md) has no option for? Here is the theme's source, in [`firmware/`](../firmware/README.md), and how to turn it into a file for the R7.

> [!CAUTION]
> **A change in here can break alerts or leave a detector unusable.** The tests run in an emulator and cannot prove how a real detector behaves. Read [WARNINGS.md](../WARNINGS.md) first, and never share the file you build: it contains Uniden's code.

**On this page:** [What you need](#what-you-need) · [Build it](#build-it) · [Your first change](#your-first-change) · [Where things are](#where-things-are) · [Test it](#test-it) · [Rules that keep alerts safe](#rules-that-keep-alerts-safe) · [When it goes wrong](#when-it-goes-wrong) · [Make your own installer](#make-your-own-installer)

## What you need
- **Ubuntu 24.04.** On Windows, install it as [WSL](https://learn.microsoft.com/windows/wsl/install).
- **clang 18.** Another version makes slightly different code, which may not fit.
- **Uniden's firmware 1.53 for the R7**, US version, from [Uniden's download page](https://www.uniden.info/download/index.cfm?s=R7)

```bash
sudo apt update
sudo apt install git clang lld llvm binutils python3-venv nodejs
git clone --depth 1 https://github.com/shimbimmy/uniden-r7-jet-firmware.git
cd uniden-r7-jet-firmware/firmware
python3 -m venv ~/r7 && source ~/r7/bin/activate
pip install -r requirements.txt
```

## Build it
1. Make a folder `stock` inside `firmware` and put Uniden's `.bin` file in it.
2. Run `bash build.sh`. It takes under a minute.
3. The finished file is in `release/`.

The build checks that your file is Uniden's own. At the end it checks that nothing outside the theme was changed. It also says how much room is left, because the theme fills nearly all of it.

## Your first change
Give the banner plane another text:

1. In `theme/shark.c`, look for `NOT TODAY OFFICER` and type something else, up to 19 characters. Capital letters, numbers, space and `. : / -` work, and `;` gives an exclamation mark. The text is there twice, so it comes more often.
2. In `theme/patch.py`, raise the number in `VER=`. **Every file you flash needs a higher number than the one on the detector**, or Uniden's tool may skip it.
3. Run `bash build.sh`.
4. Load the new file on the [bench](BENCH.md) and call up **Banner plane**.

## Where things are
| You want to change | Look in `theme/` |
| --- | --- |
| Place for sunrise and sunset | `place.py`. It starts out as Chicago |
| Colors, letters, the name in the film | `gen.py` |
| Scanning screen, alerts, cards, messages | `shark.c` |
| Which visitor comes when | `pick()` in `shark.c` |
| A visitor | the `nv_*.c` file with its name, or `v_...` in `shark.c` |
| Something beside the road | `road_*.py` |
| A horizon | `bg_*.py`, then run that file in `theme/`. What moves is in `bg_*.c` |

All files are listed in [firmware/README.md](../firmware/README.md).

## Test it
**First on the bench.** Look at the start-up, day and night, turns, snow, your change, and every alert.

**Then the tests:**

```bash
bash check.sh
```

They run your file and Uniden's on an emulated detector and compare them. It takes a few minutes. The results are in `out/check/`. What a good run looks like:

| Test | Good |
| --- | --- |
| `duel1` to `duel4` | `0 differ`: same bands, sounds, directions and timing as Uniden's |
| `duel3` also plays several signals at once | With 1.0 the first sound is up to 16 ms later here. The test has no GPS chip that answers, and Uniden's code [waits for it](PERFORMANCE.md#two-signals-at-the-same-instant) |
| `sense` | `wrong 0` on every line |
| `midalert`, `restart`, `highguard`, `setup` | `all good` |
| `midbeep` | How long a signal waits while a visitor is drawn. The slowest should stay under about 5 ms |
| `statecheck` | `0 differ` |
| `time_...` | Milliseconds for one picture, average and worst. Over 50 is too slow |

These are a part of the tests the theme itself goes through. **A clean run does not mean it is safe to rely on.** Put it on the detector only while parked at first, with the list in [FLASHING.md](FLASHING.md#check-it-while-parked).

## Rules that keep alerts safe
- **Alerts come first.** A picture has to stop when a signal comes. Anything that draws a visitor for longer than about 1 ms has to ask `look()` in between, and a message or film has to ask `cut()`.
- **An alert may never depend on the extra flash or the extra memory.** Both can be missing or damaged. Visitors may use them, alerts may not.
- **50 ms for a picture**, and there is no picture memory: the screen is drawn row by row.
- **Leave the sounds and the GPS part alone.** An earlier try at the GPS part worked in the emulator and broke turning on the road.
- **No variables of your own.** They would land in flash and never change. The build stops if it finds one.

## When it goes wrong
| Message | What to do |
| --- | --- |
| `Put Uniden's R7 firmware 1.53...` | The folder `stock` is empty, or holds more than one file |
| `The file in "stock" is not Uniden's own...` | Download it again. It has to be 1.53 for the R7, not a themed file |
| `... bytes do not fit` | Your change does not fit. Make something else smaller |
| `missing: ...` | Install the program it names |
| `STOPPED` in `check.sh` | That test failed or could not run. The reason is in its file in `out/check/` |

## Make your own installer
`bash installer/build.sh 1.1 240` packs the newest file in `release/` into an installer page, here with version 1.1 and build number 240. It ends up in `installer/out/SHIMRADAR_installer.html`, and every option in it is tested on the way. It takes about two minutes.

- **You may share the page.** It holds only the theme's own bytes. The firmware file in `release/` you may not.
- The installer starts with three banner texts of its own. They are in `installer/options.js` and `installer/make_theme.py`, not in `shark.c`.

Give your version its own name if you share it, so that nobody mistakes it for this one.
