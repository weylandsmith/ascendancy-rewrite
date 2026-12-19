# tLAUNCH-0ARGS (2026-12-19) — zero-switch launch (D47 user ruling)

USER VERBATIM (docs/DECISIONS.md D47, 2026-12-18/19): "I want to be able to
launch it with no command-line switches and have it just work - pick up the
data files (it's OK if we say the data files have to go in a particular
location), it should launch with the UI by default, and I shouldn't have to
specify any command-line options in order to be able to save a game." +
"For tLAUNCH-0ARGS, let's have the executable first search ./data/ off of the
folder that the game was launched from. Saves should be saved to either the
folder that the game was launced from, or to ./savegames/ off of the folder
that the game was launched from."

This is a USER-RULING task (D47), not a vendor-RE row: no TRIGGER/PREDICATE
chain applies (the behaviour being changed is the PORT's own argv handling;
the vendor is a DOS game launched from its own directory). Evidence role for
everything ported-side stays USER-RULING; nothing here claims vendor law.

## F1 MEASURED CURRENT STATE (main.cpp read 2026-12-19, pre-change)
- `Options::dataRoot = ASCENDANCY_SOURCE_DIR` (main.cpp:47; the macro is
  compiled in by rewrite/CMakeLists.txt:28 as `${CMAKE_SOURCE_DIR}/..`), so a
  bare run only found data next to a checkout.
- `Options::ui = false` (main.cpp:54) — a bare launch ran the stub turn loop.
- saves dir (main.cpp:719-724): `o.savesDir.empty() ? dataRoot/"saves" :
  savesDir`, and only accepted when `fs::is_directory` — so a bare launch got
  the empty string and Alt-S hit the named refuse at ui.cpp:1496-1499
  ("ui save refuse: no saves dir (supply --saves DIR)").
- loadGameData (main.cpp:205-227) wants game/*.cob (or *.cob directly under
  dataRoot) and every other reader wants dataRoot/extracted/ascend00/*.
- ui.cpp save-mode list = `listSaveSlots(savesDir)` verbatim: an EMPTY dir
  shows no clickable row (vendortext.cpp:617-620 draws the refuse line), so a
  fresh default dir could not be saved INTO — the tSHIPYARD5SAVE F2 virtual
  slot was documented but never implemented.
- gate invocations that must keep working verbatim (censused
  scripts/*.sh 2026-12-19): `--headless --turns 3`, `--turns 2` (xvfb stub
  loop, greps 'video driver: x11'), `--headless --campaign 65/1600`,
  `--ui --resume --campaign N [--autoplay]`, `--ui --campaign N`,
  `--intro N`, `--data DIR ...`, `--saves DIR`. NONE relies on the bare
  launch being headless; `--turns`/`--campaign` WITHOUT `--ui` must stay the
  harness stub loop (gate.sh:166 greps 'ok' from that loop).

## F2 PORT DESIGN (this task)
1. `ascend::game::resolveLaunchPaths(launchDir, exeDir, envData, compiledIn,
   dataOverride, savesOverride)` in src/game/launchpaths.{h,cpp} (ascend_core,
   no SDL — pinnable). Data candidate order EXACTLY the D47 order:
   launchDir/"data", exeDir/"data", $ASCENDANCY_DATA, compiledIn. Candidate
   is USABLE iff it has extracted/ascend00 AND ascend00.cob (at its root or
   under game/) — the two things loadGameData + every table reader need.
   First usable wins; every candidate searched is recorded so the failure
   message names them all (D47 requirement (2)).
2. saves default = launchDir/"savegames", created lazily at the first save
   (create_directories in the ui.cpp writer, BEFORE writeCampaignSave); if the
   launch dir is not writable the fallback is the launch dir itself — the
   user's other named option — and the writer's named refusal is the honest
   outcome if that fails too. Supply-your-own law unchanged: NEVER inside a
   data dir's game/ subtree; `--saves DIR` overrides everything.
3. ui default ON: `o.ui = uiExplicit || !(headless || turns>0 || campaign>0
   || flic || fonts || introFrames>=0 || saveFile set)` — the bare launch
   opens the title screen; any harness switch keeps the old non-UI path, so
   every existing invocation behaves byte-identically (F1 census).
4. save-mode slot list = `saveSlotsFor(dir)` (menulaw): real .sav files
   sorted, then synthetic "%02d.sav" rows (the vendor's own slot template,
   payload 0x846f5 per _wip_tSHIPYARD5SAVE F2) up to the LOADLIST frame
   capacity (472-46+1)/39 = 10 rows, so a fresh default dir has clickable
   slots. The 10 is FRAME CAPACITY, not a measurement — OQ-SAVESLOTS stays
   open (tSHIPYARD5SAVE F2).

## F3 WITNESS (what "DONE" means here, measured)
- pin tests: precedence order (4 candidates incl. the override), unusable
  candidate skipped + named in `searched`, saves default + fallback, and the
  ui-default rule (bare => ui; --turns/--campaign/--headless => not ui).
  TESTED: rewrite/tests/test_launchpaths_tlaunch0args.cpp (5 TESTs, suite
  1068 tests / 0 failed 2026-12-19).
- live witness (scripts/tLAUNCH0ARGS_witness.sh, MEASURED PASS 2026-12-19):
  temp launch dir holding ONLY a ./data symlink to the data root; the binary
  runs with ZERO args under Xvfb; log shows
  `launch: data /tmp/tl0_launch/data  saves /tmp/tl0_launch/savegames  ui default-on`
  then xsend clicks RESUME, sends Alt+S, clicks row 1, and
  <launch>/savegames/01.sav exists (36006 B) with 'CSAV' magic at offset 4
  (camsave layout: day u32@0, magic u32@4, version u32@8 — camsave.cpp:717).

## F4 MEASURED: synthetic Alt chords need REAL modifier key events
`xsend key s s` (plain) and a lone KeyPress with state|=Mod1Mask BOTH fail to
give SDL KMOD_ALT — SDL2's X11 backend derives keysym.mod from its OWN
tracked modifier state, which only a modifier KeyPress updates (measured
2026-12-19: state-field-only Alt+S did NOT open the save screen; an Alt_L
press/release chord around the key did). tools/xsend `keyalt KEYSYM [ch]`
now sends the real chord. The old in-file comment "synthetic modifiers
unverified" is superseded by this measurement.

## F5 LANDED FACTS (2026-12-19)
- rewrite/src/game/launchpaths.{h,cpp} (ascend_core, no SDL): the pure
  precedence law + uiDefaultFor; pinned.
- main.cpp: resolveLaunchPaths after parseArgs (exeDir via /proc/self/exe);
  data-not-found prints EVERY searched candidate with its reason and exits 1;
  `launch: data ... saves ... ui ...` line on every boot; --save (observer)
  returns BEFORE the data search (it never needed dataRoot).
- ui.cpp Alt-S writer now create_directories(savesDir) lazily at the pick
  (D47 "created on first save"), and lists via saveSlotsFor (menulaw.cpp):
  real .sav rows + virtual "%02d.sav" rows to the 10-row LOADLIST frame
  capacity; virtual rows print "(empty)", never a fake day. Load mode keeps
  listSaveSlots unchanged (gate 4c-c 'ui save open slots=1' preserved).
- gate stage 4c-e runs the witness; .gitignore gains savegames/ (the D47
  default dir must never dirty the repo tree).
- OQ-SAVESLOTS stays OPEN: the 10-row cap is FRAME capacity ((472-46+1)/39),
  not a measured vendor slot count (tSHIPYARD5SAVE F2 unchanged).
- D47 is a USER-RULING task: no vendor TRIGGER/PREDICATE chain applies;
  nothing here claims vendor behaviour (the %02d.sav template string IS
  vendor-cited, payload 0x846f5, per tSHIPYARD5SAVE F2).
