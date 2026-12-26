# The theme's source

How to build it, change it and test it: [docs/BUILDING.md](../docs/BUILDING.md).

There is no Uniden code in here. The build needs Uniden's own firmware file, which you download yourself and put in the folder `stock`. `stock`, `ref`, `release` and `out` stay on your computer. Never upload what is in them.

| Folder or file | What it is |
| --- | --- |
| `build.sh` | Makes the firmware file |
| `check.sh` | Tries the newest file on an emulated detector |
| `theme/shark.c` | The heart of the theme: scanning screen, alerts, messages, sky, turning, and which visitor comes next |
| `theme/boom.c` | The start-up film |
| `theme/bg*.c`, `bg_*.py` | The four horizons. The Python files draw them, the C files move them |
| `theme/road*.c`, `road_*.py` | What stands beside the road |
| `theme/nv*.c` | The visitors. The first line of each file says which |
| `theme/hot.c` | The few loops that have to be fast |
| `theme/gen.py`, `h.py`, `models.py` | Colors, letters, small pictures and jets |
| `theme/place.py` | The place and time zone for sunrise and sunset |
| `theme/patch.py` | Puts the theme into Uniden's file, and stops if anything outside the theme would change |
| `theme/r7file.py` | Reads and writes the update file |
| `bench/` | The parts of the [bench](../docs/BENCH.md). `build_bench.py` makes the page |
| `installer/` | The parts of the [installer](../docs/INSTALLER.md) page |
| `tools/` | Tests and the emulator |

The code is short and dense on purpose: the theme has to fit into very little memory. A few tables (`solids.h`, `heli.h`, `jetturn.h`) come from 3D models that are not in here, so their first lines name a file you won't find.

MIT license, like the rest of this repository. The font in `fonts/` has its own free license beside it.
