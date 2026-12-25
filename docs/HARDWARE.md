# Hardware and limits

[← Back to the front page](../README.md)

From the firmware chat's working notes. These are findings, not Uniden's specifications.

| Part | Value |
| --- | --- |
| Processor | ARM Cortex-M4 at about 50 MHz |
| Screen | OLED, 176 x 60, 16-bit colour, drawn row by row without a picture memory |
| Time per picture | 50 ms, 20 pictures a second. Uniden's own takes 80 ms |
| Main code area | 33,630 bytes. 2,261 free in 3.2 |
| Extra flash | 65,024 bytes. 3.2 uses 37,710, of which the roadside takes about 7,300 |
| Working memory | 8 KB. The stack has 4,096 bytes, and the deepest use found in 3.2 was 3,712 |
| Colours | 228 of 256 used |
| Direction | The screen gets only 8 compass directions from the GPS chip, about once a second |

The numbers were measured on 3.2 (build 227). 3.3 and 3.4 each make only a small fix.

**The extra flash is checked at every start.** Nothing in it may run if the check fails. That is why alerts, the home screen and falling snow stay in the main area.

The theme is based on Uniden's R7 firmware 153.150.127. The sound part stays at version 131 and the GPS part at 129, so the updater skips the sounds and a flash stays quick.
