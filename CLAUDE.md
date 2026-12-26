# Working in this repository

This is the home of the SHIMRADAR JET theme for the Uniden R7. Use they/them for the owner.

- Never commit firmware: no `.bin`, nothing cut out of stock, no design kit files. Run `bash scripts/check_no_firmware.sh` before every push.
- Only the owner changes who can see the repository or turns on GitHub Pages. Never create a release with a firmware file.
- `firmware/` is a clean copy of the firmware chat's source of a finished build. **No personal texts, places or notes in it**, and nothing of Uniden's. It is made by the export script in the project files (`github-page-tools/source-export/`), so do not edit it here. `docs/BUILDING.md` belongs to it.
- When a chat changes the version, a feature, a test result or a rule, update the matching page in the same turn and push to `main`. Pull first; other chats push here too. Never force-push. The steps are in `docs/UPDATING.md`.
- The finished build is 1.0, the first public release. Versions before it are betas, such as beta 3.5 (build 233). A small update is +0.1. The rules are at the top of `docs/CHANGELOG.md`.
- Pages describe the theme as it is: no "new in 1.1", no "coming" (owner, December 25, 2026). What changed goes in the changelog only.
- The installer and the bench are `installer/index.html` and `bench/index.html`, opened through GitHub Pages. Keep those names. The number inside the firmware stays a whole number that goes up with every build.
- `docs/STATUS.md` separates emulator results from the real R7. Only the owner's own report counts as tried on a real R7. Never write that something passed if it was not run.
- `docs/DECISIONS.md` holds only rules the owner stated.
- `media/` holds only recordings of a real build in the emulator. Name the build and label mockups. **Never add photos or videos of the owner's real detector** (owner, December 25, 2026). The only banner plane text shown is LOOK AT THE ROAD.
- Write in plain language. Leave out private details of the owner.
