# tDATA-COB-OPTIONAL (2026-12-21) — the .cob archives become OPTIONAL at launch

QUEUE ROW: STATE.md Q11 (verbatim text preserved in commit b65b6955,
"tDATA-COB-OPTIONAL"). Evidence role: **USER-RULING / PORT-SIDE** (same class
as tLAUNCH-0ARGS D47). Nothing here claims vendor law — the vendor is a DOS
game launched from its own directory and always had its archives; the thing
being changed is the PORT's own data-directory acceptance rule.

## F1 MEASURED CURRENT STATE (read 2026-12-21, pre-change)
- `dataRootUsable` (rewrite/src/game/launchpaths.cpp:13-23) required BOTH
  `extracted/ascend00` AND `ascend00.cob` (root or `game/`). A candidate
  missing only the archive was skipped with the trace text
  "needs extracted/ascend00 + ascend00.cob", and if no candidate passed,
  main.cpp:573-581 printed the searched list and `return 1`.
- `loadGameData` (main.cpp:227-254) treated a missing archive as FATAL:
  `*err = "missing archive <path>"; return false` -> main.cpp:693-696
  printed "data load FAILED: ..." and `return 1`.
- WHO READS THE ARCHIVES AFTER BOOT: nobody. Census (grep CobArchive over
  rewrite/src, 2026-12-21): the only consumer outside formats/cob.* is
  main.cpp:222/237/241 — `GameData::archives` is read ONLY by the boot report
  printf at main.cpp:697-699 (archive count + entry counts) and the
  `bin_tables` tally at :699. `archives` is otherwise dead after load.
  Every gameplay/UI reader goes through `dataRoot/extracted/...`:
  buildCampaign (restree/planitem/gizmos/starstat/names/help+raceNN.dip,
  main.cpp:274-341), title.cpp (ascend01 art, ascend02 intro.flc),
  ui.cpp (ascend01 shape libs, ascend02 drydock lib), audio.cpp
  (ascend00 soundfx.txt, ascend01 .voc/.raw, ascend02 .raw), shipdesign.h
  kDrydockLibDir = "extracted/ascend02/data".
- WHAT the .bin parse actually cross-checks: the 7 `.bin` members live in
  ascend02.cob ONLY (`python3 scripts/cob.py list` 2026-12-21: battle.bin
  50032, beginnew.bin 18424, galactic.bin 24688, planet.bin 83128,
  ship.bin 52072, species.bin 28768, tutintro.bin 9232 = 7/7; ascend00 and
  ascend01 hold zero .bin members). gate.sh:162 greps the boot line for
  '(.bin tables parsed: 7)'. So the cross-check is an ascend02-side
  container check, and gate 4b runs on the full-data tree where the archives
  are present -> keeping the parse when present keeps that grep true.
- The three media smokes (--flic, --fonts, --intro) already run BEFORE
  loadGameData and read extracted/ (plus dataRoot/game/logic.flc for --flic),
  so they were never archive-gated.

## F2 PORT CHANGE (this task, per the queue row)
1. `dataRootUsable(dir)` = `dir/extracted/ascend00` is a directory. The
   archive test moves OUT of usability into a new reported field
   `LaunchPaths::archives` ("<dir> (ascend00.cob + ascend02.cob)" /
   "<dir> (game/ascend00.cob)" / "" when absent) so the boot line can name
   what was skipped instead of refusing.
2. Trace text for a rejected candidate is now
   "needs extracted/ascend00 (<candidate role>)"; the failure text names
   `extracted/ascend00` only.
3. `loadGameData` degrades: a MISSING archive appends to `GameData::skipped`
   and boot continues; a PRESENT archive that fails to PARSE is still loud
   (it means corrupt supplied data, not absent data) and lands in
   `skipped` with the parse reason. Either way the `.bin` parse runs over
   whatever loaded, and the boot line prints
   `archives: <count> <n0> <n1> <n2>  (.bin tables parsed: N)` when any
   loaded, or `archives: SKIPPED <what> ...` naming each skipped archive and
   why. The D47 line gains ` archives <loaded>/<probed>` so a log reader can
   see the degrade without hunting for the warning.
4. README §Supply your own data: extracted/ is what the game reads; the
   archives are optional (kept = container cross-check).

## F3 WITNESS (what DONE means here — MEASURED PASS 2026-12-21)
- unit pins test_launchpaths_tdatacob1.cpp x4: extracted-only dir IS usable
  (and resolves through the normal search with `archives` empty); the
  container dir is REPORTED (root form, game/ form, and ascend02.cob ALONE
  counts, since the .bin cross-check lives there) or empty; `--data` override
  still beats every candidate and carries the archives field; containers with
  NO extracted/ascend00 are still refused and the refusal reason names
  extracted/ascend00 ONLY; precedence order and the tLAUNCH-0ARGS saves law
  unchanged. test_launchpaths_tlaunch0args.cpp is INVERTED at its old pin
  "extracted/ present but the .cob pair missing is ALSO unusable — loadGameData
  needs the archives" (that premise is what this task refutes). SUITE 1096/0.
- MUTATION CHECK: restoring the old conjunctive usability rule -> 10 unit
  failures; silencing the skip warning (silent `continue` instead of
  recording the skip) -> the witness fails at leg (b).
- scripts/tDATACOB1_witness.sh (real binary under Xvfb, scratch dir holding
  ONLY copied extracted/ascend00+01+02 — no container, no game/): (a) launch
  line `launch: data /tmp/tdatacob1/launch/data  saves ...  archives none
  (optional, cross-check skipped)  ui default-on`; (b) `archives: SKIPPED 3 of
  3 (.cob containers are optional — everything playable reads extracted/)`
  plus one `skipped ascendNN.cob: not found under ...` line for each of the
  three, then `archives: 0  (.bin tables parsed: 0)`; (c) the title screen is
  reached (`ui window 640x480`, `ui title art ok`, `ui title exit: quit`) with
  ZERO `data load FAILED`. Leg (d): the same dir + ascend02.cob ONLY ->
  `archives /tmp/.../data`, `archives: SKIPPED 2 of 3`, `archives: 1 89`,
  `(.bin tables parsed: 7)` — the container cross-check still RUNS when a
  container is present (the queue row's explicit requirement). Leg (e)
  control: `--data <dir with ascend00.cob and no extracted/>` exits non-zero
  with `Expected a directory holding extracted/ascend00 (the .cob archives are
  OPTIONAL ...)` and no archive blame.
- gate stage 4b-2 (scripts/gate.sh) keeps the law in BOTH directions: an
  extracted-only tree (symlinked, no container) must BOOT AND PLAY
  (`--ui --resume --campaign 3 --autoplay` -> `ui ok: turn 3`) with the skip
  warning present and no `data load FAILED`, and a container-only dir must
  still be refused naming extracted/ascend00. Gate 4b's own
  `(.bin tables parsed: 7)` on the full-data tree is unchanged. Full gate
  GATE_EXIT=0; LEDGER AUDIT OK + LEDGER INDEX OK.

