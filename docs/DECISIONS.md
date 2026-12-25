# Decisions

Rules the owner has set in the firmware chat. A newer message from the owner wins over this page.

## Safety
- Alerts come first. If looks and alerts ever compete, alerts win.
- Every picture is drawn in under 50 ms, even with the heaviest visitor in a hard turn, at night, in snow.
- Never touch the sound database (frozen at version 131) or the GPS chip's code (version 129).
- Leave turning and lean as they are. v199 broke turning after the emulator said it was fine.
- Stock code is not dead until it is proven dead. Much of it is reached through jump tables.
- Never weaken or skip a test to get a pass, and never say something passed if it was not run.
- Never say something works on the detector because the emulator says so.

## Look
- An aggressive fighter-jet HUD. Not cute, cartoonish, retro or cluttered.
- No custom sounds.
- Eclipses stay rare.
- The street race never leaves skid marks. By day it has no underglow, headlights or tinted smoke.
- The laser alert stays as it is, and Ka in the self test is not shortened.

## Way of working
- Improvements nobody asked for go on a list first. They are not built without an OK.
- Every build gets a new screen version number, or Uniden's updater skips it.
- Keep v208 and v221 as safe copies.
- Leave at least half of the extra flash free.

## Repository
- December 25, 2026: the owner asked for this GitHub repository, with all documentation and automatic updates. It was made private. Firmware files stay out.
