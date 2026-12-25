# Hardware and limits

[← Back to the front page](../README.md)

From the firmware chat's working notes. These are findings, not Uniden's specifications.

| Part | Value |
| --- | --- |
| Screen processor | ARM Cortex-M4 at about 50 MHz. Chip ID 44209, which is Nuvoton's number for the NUC442VG8AE. Read on the owner's real R7 |
| Screen | OLED, 176 x 60, 16-bit colour, drawn row by row without a picture memory |
| Time per picture | 50 ms, 20 pictures a second. Uniden's own takes 80 ms |
| Main code area | 33,630 bytes. 2,261 free in 3.2 |
| Extra flash | 65,024 bytes. 3.2 uses 37,710, of which the roadside takes about 7,300 |
| Working memory (RAM) | 64 KB on the owner's real R7. Up to 3.4 the theme used only the first 8 KB. 3.5 uses 24 KB more. In 3.2 the stack had 4,096 bytes, and the deepest use found was 3,712. In 3.5 about 3,000 bytes stay free |
| Colours | 228 of 256 used |
| Direction | The screen gets only 8 compass directions from the GPS chip, about once a second |

The numbers were measured on 3.2 (build 227). 3.3 and 3.4 each make only a small fix.

**The two kinds of extra memory are different things.** The extra flash is storage for pictures and code. Test build 223 proved it, and the theme has used it since 3.0. The extra working memory is scratch space while drawing. Test build 230 found it on December 25, 2026. 3.5 uses 24 KB of it, after a check at every start. If the check fails, the theme runs the old way. Other R7s have not been checked.

**The extra flash is checked at every start.** Nothing in it may run if the check fails. That is why alerts, the home screen and falling snow stay in the main area.

The theme is based on Uniden's R7 firmware 153.150.127. The sound part stays at version 131 and the GPS part at 129, so the updater skips the sounds and a flash stays quick.
