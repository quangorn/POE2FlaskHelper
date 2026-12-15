# POE2FlaskHelper — release notes (English)

The English version history of `1.major.minor` bumps (the rules are in `CHANGELOG.ru.md`).
Entries are added by `./version.sh major|minor|series "desc" --en "English note"`
(newest-first) and serve as the body of the GitHub releases published by `release.sh`
(SPEC §2.4). The Russian history lives in `CHANGELOG.ru.md`.

Releases before 1.3.0 have no English entry (the upload flow appeared in 1.3.0). For an
offsets-only release (same exe version, new game patch) `release.sh` writes its own
body and needs no entry here.
## 1.5.0 — 2026-12-15 — major

Multiple thresholds with individual cooldowns per Vital: a thresholds list in config.json (the canonical written form) on one shared per-Vital cooldown timer; the legacy scalar threshold/cooldownMs format is still readable as a single rule

## 1.4.1 — 2026-12-11 — minor

rev35 offsets for game patch 1.0.0: CLU Capacity moved to bucket+0x30 (a second StdVector follows Data), LocalPlayers at AreaInstance+0x5D0, Ward at 0x330; the poe_scan.py scanner and the app chain walk read Capacity via the new optional CLU_Capacity offsets.json key

## 1.4.0 — 2026-11-23 — major

Tray menu item 'Edit config' opens config.json in the editor associated with .json (verb edit) with a notepad.exe fallback; a failed launch logs a warn with no message box. The menu has three items with a separator before Exit, and no WAV plays on this item. Saving the file applies through the existing 5 s hot-reload cycle (config.json reloaded ... + reload.wav). PostMessageW(WM_COMMAND, 1003) is the documented hook for Edit config. SPEC §1/§2.3/§3/§4.2/§4.3/§7/§8/§9, English and Russian README updated.

## 1.3.0 — 2026-11-08 — major

Strict config validation: an unknown key makes config.json invalid — startup shows a message box and exits, runtime keeps the current config. Press/held log lines print '% <='. Vitals are logged at info level on the first fetch. config.json is generated on first run (no longer shipped in the archive). The game patch version (GameVersion) is written into offsets.json and carried in the archive name. English and Russian user documents. GitHub release upload, disable with --no-upload.
