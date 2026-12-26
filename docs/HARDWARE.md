# Hardware and limits

[← Back to the front page](../README.md)

These are findings from working on the theme, not Uniden's specifications.

| Part | Value |
| --- | --- |
| Screen processor | ARM Cortex-M4 at about 50 MHz. Chip ID 44209, which is Nuvoton's number for the NUC442VG8AE. Read on the owner's real R7 |
| Screen | OLED, 176 x 60, 16-bit color, drawn row by row without a picture memory |
| Time per picture | 50 ms, 20 pictures a second. Uniden's own takes 80 ms |
| Main code area | 33,630 bytes |
| Extra flash | 65,024 bytes. The roadside takes about 7,300 of it |
| Working memory (RAM) | 64 KB on the owner's real R7. The theme uses the first 8 KB and 24 KB more |
| Colors | 228 of 256 used |
| Direction | The screen gets only 8 compass directions from the GPS chip, about once a second |

**The two kinds of extra memory are different things.** The extra flash is storage for pictures and code. A test on the real R7 proved it. The extra working memory is scratch space while drawing. Another test on the real R7 found it. The theme uses 24 KB of it, after a check at every start. If the check fails, the theme runs the old way. Other R7s have not been checked.

**The extra flash is checked at every start.** Nothing in it may run if the check fails. That is why alerts, the home screen and falling snow stay in the main area.

The theme is based on Uniden's R7 firmware 153.150.127. The sound part stays at version 131 and the GPS part at 129, so the updater skips the sounds and a flash stays quick.
