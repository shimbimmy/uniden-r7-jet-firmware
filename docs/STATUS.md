# Status

_Last updated: December 25, 2026, from the firmware chat._

| Build | What it is | Tried on a real R7? |
| --- | --- | --- |
| v227 | Build 2, roadside scenery. **Being built now.** | No |
| v226 | Build 1, four horizons, new and redrawn visitors, airliner flicker fixed. Approved by the owner. | No, emulator only |
| v223 | Test of the extra flash area | Yes. It reported `HIGH OK` through restarts and power cuts |
| v221 | Newest build without the extra flash. **The fallback.** | Not recorded here |
| v208 | Earlier build, kept as a safe copy | Yes. The owner drove with it and said it worked well |

## Checked in the emulator on v226
- The alert display check gave 130 correct and 0 wrong.
- The GPS chip's code matches stock except for its version number, and 3,000 test messages were read identically.
- Alerts arriving in the middle of a new visitor cut it off every time.
- With the extra flash blank, half written or damaged, the detector falls back to the old hills without a crash.

The full test round and the independent review had **not** been run on v226. They are planned for the end of Build 2.

## Next
1. Finish the roadside scenery within 12 KB, reusing colours already in the palette.
2. Have three fresh reviewers check the latest build, and fix what they find.
3. Run the "does this make sense" test on all four horizons, then the full test round.
4. The owner tries the result on a real R7. The old scenery code stays until then.
