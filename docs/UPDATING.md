# How this repository stays up to date

| What | Who | When |
| --- | --- | --- |
| `firmware/` | The firmware chat runs `scripts/sync_firmware.sh` | After it commits a finished change |
| `README.md`, `WARNINGS.md`, `docs/` | The chat that made the change, plus a scheduled check | With the change, and a few times a day |

The scheduled check reads what is new in the firmware chat and the project's threads. It commits only when a fact on these pages has changed.

GitHub does not see the chats. A change appears here only after one of these updates runs.

## Copying the source by hand
```
scripts/sync_firmware.sh PATH_TO_THEME_REPO BRANCH
git add -A && git commit && git push
```
The script copies committed files only, leaves out firmware and kit pictures, and stops if the check finds something that must not be here.

`firmware/` is a copy. Edit the original in the firmware chat, or the next copy overwrites the change.
