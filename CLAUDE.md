# Working in this repository

This is the owner's private home for the SHIMRADAR JET theme for the Uniden R7. Use they/them for the owner.

- Never commit firmware: no `.bin`, nothing cut out of stock, no kit reference pictures. Run `bash scripts/check_no_firmware.sh` before every push.
- Never make the repository public, and never create a release with a firmware file.
- `firmware/` is a copy made by `scripts/sync_firmware.sh`. Do not edit it here. `firmware/CLAUDE.md` describes the theme itself.
- When a chat changes the version, a feature, a test result or a rule, update the matching page in `docs/` in the same turn and push to `main`. Pull first; other chats push here too. Never force-push.
- `docs/STATUS.md` separates emulator results from the real R7. Only the owner's own report counts as tried on a real R7. Never write that something passed if it was not run.
- `docs/DECISIONS.md` holds only rules the owner stated.
- Write in plain language. Leave out private details of the owner.
