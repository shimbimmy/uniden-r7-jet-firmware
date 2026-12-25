# SHIMRADAR JET for the Uniden R7

A personal fighter-jet HUD theme for the Uniden R7 radar detector. It replaces the look of the screen and leaves the sound database and the GPS chip's code as Uniden made them.

> [!WARNING]
> **Unofficial and experimental.** Uniden did not make, approve or support this. Flashing modified firmware can leave a detector unusable and may affect its warranty. Read [WARNINGS.md](WARNINGS.md) before you flash anything.

> [!IMPORTANT]
> **There is no firmware file in this repository, and there must never be one.** The `.bin` files contain Uniden's copyrighted code. This repository holds only the theme's own source, tools and documentation.

## What it does

- A green jet-style HUD with speed, compass and gunsight over ground that moves with the car and leans in turns.
- One of four horizons picked at every power-on: mountains, city, neon city or volcano. The sky follows the time of day.
- Visitors that pass through now and then, such as an airliner, a street race, a black hole or a stampede.
- Alerts that always come first. A radar, laser or camera alert cuts off whatever is on screen.

The full list is in [docs/FEATURES.md](docs/FEATURES.md).

## Where it stands

See [docs/STATUS.md](docs/STATUS.md) for the current version, what is being built, and what has and has not been tried on a real R7.

## What is in here

| Path | What it holds |
| --- | --- |
| [WARNINGS.md](WARNINGS.md) | Risks, legal notes and the rules for firmware files |
| [docs/STATUS.md](docs/STATUS.md) | Current version, testing and what comes next |
| [docs/FEATURES.md](docs/FEATURES.md) | Everything the theme shows |
| [docs/DECISIONS.md](docs/DECISIONS.md) | Design and safety rules the owner has set |
| [docs/HARDWARE.md](docs/HARDWARE.md) | Screen, processor, memory and time limits |
| [docs/FLASHING.md](docs/FLASHING.md) | How updates reach the detector, and what to check first |
| [docs/BENCH.md](docs/BENCH.md) | The browser emulator for trying a build without a detector |
| [docs/UPDATING.md](docs/UPDATING.md) | How this repository keeps up with the chats |
| `firmware/` | Copy of the theme's source, tools, tests and working notes |
| `scripts/` | The copy script, and the check that keeps firmware files out |

`firmware/` is filled from the chat where the firmware is built. If it is missing, that first copy has not arrived yet.

## Trying a build

Use the [R7 firmware bench](bench/index.html). It runs a firmware file you already have on an emulated R7 processor in your browser. It cannot check sound, buttons, radar reception, the update process or the real screen's colours.

## Licence

No licence has been chosen, so all rights are reserved for the theme's own code. Uniden and R7 are names of their owners, used here only to say which device this is for.
