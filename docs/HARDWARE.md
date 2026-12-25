# Hardware and limits

From the firmware chat's working notes. These are findings, not Uniden's specifications.

| Part | Value |
| --- | --- |
| Processor | ARM Cortex-M4 at 50 MHz |
| Screen | OLED, 176 x 60, 16-bit colour, drawn row by row |
| Time per picture | 50 ms at most. About 33,500 instructions take 1 ms |
| Stack | 4,096 bytes. Deepest use found on v225 was 3,592 |
| Main code area | 33,630 bytes. 2,381 were free in v226 |
| Extra flash | 65,024 bytes at 0x2fa00 to 0x3f7ff. v226 uses 30,320 |
| Colours | 228 of 256 used in v225 |

The extra flash is checked at power-on. Nothing in it may run if the check fails, so alerts, the home screen and falling snow must stay in the main area.

The theme is based on stock R7 firmware 153.150.127.
