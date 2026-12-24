# tP10-LOAD — load-a-save must ENTER the game (user ruling 2026-12-24 01:59)

User verbatim (docs/DECISIONS.md playtest-10 General-2): "When I load a save,
it should go to the galaxy screen. In this build, it drops back to the title
screen, and I can't actually access the saved game. When I click return to
current game in the title screen, it returns to a different game that's at
day 0. Weirdly, this day-0 game ... has no species selected."

## F1 — ROOT CAUSE 1 (measured from source, rewrite/src @ 0ddc70ae):
the title-screen Load pick is a NAMED SEAM that was never wired.
`runTitleScreen`'s Load branch (title.cpp:1501-1512) calls
`runLoadScreen(...)`, and on an accepted pick (pick >= 0) it does NOTHING but
`st = BootState::Title`. The comment at title.cpp:1505-1508 states the seam
outright: "importing it into a live Campaign is the named seam (Observer is
read-only by contract, t382) — so the screen returns to Title with the pick
banked on stdout." The restore machinery HAS existed since tSHIPYARD-5-SAVE
(`game/camsave.h loadCampaignSave` -> `deserializeCampaign`, full restore
tested by test_camsave_tshipyard5.cpp pins P1/P2), but no UI path ever called
it. Symptom "drops back to the title screen, can't access the saved game" =
exactly this branch. The in-campaign Alt-L path (ui.cpp ~1517-1526) has the
SAME dead seam (pick -> nothing; only kLoadQuit is honoured).

## F2 — ROOT CAUSE 2: RESUME ("Return to Current Game") enters a
pre-built FRESH scenario, never a restored one. main.cpp:778 builds
`camp = buildCampaign(o)` BEFORE the title loop; boot.cpp bootClick
RESUME -> BootState::Campaign (boot.cpp:18-19, 44-48); main.cpp:1012 runs
`runCampaignUi(*camp, ...)` on that pre-built campaign. The pre-built
campaign is `--seed` default seed=1, `playerSpecies` default -1
(main.cpp:100) => the user's exact witness: "a different game that's at day
0 ... no species selected". docs/re/boot.md §1: the vendor's RESUME resumes
the IN-PROGRESS game, "it is NOT 'load last save' (that is LOAD, msg 1/4)" —
the vendor always HAS an in-progress game at the title; the port's cold-title
pre-built default scenario is the port-side fiction that produced the bug.

## F3 — the restore machinery is complete and pinned:
loadCampaignSave(path, tables, err) (camsave.cpp:909) -> deserializeCampaign
(camsave.cpp:788): header guards (magic CSAV, version 3, POD sizes, table
counts + dip fingerprint), cfg+galaxy peek ctor, readCampaignStateInto.
CampaignSaveTables{tree,items,gizmos,aiDip} — the SAME table set the save was
written with must be supplied. main.cpp's buildCampaign already loads
tree/items/gizmos (statics) and the ai dip files — the tables the LIVE
campaign was built with are exactly the ones the save needs (same dataRoot).

## F4 — fix shape (port-side; no vendor claim needed for the restore
mechanics; the vendor-side TRIGGER for "click a load-screen row" is
windows.txt LOADSCREEN msg 1/4 + help loadscr, cited boot.md §1; the vendor
row-click restore itself was never witnessed — REFUTED-ROUTES keeps the
"supply-your-own slots only" note; the USER RULING is the authority that a
pick must ENTER the game, same standing as D40 for the save writer):
1. main.cpp: expose buildCampaign's table set (out-param CampaignSaveTables)
   so a load can restore with the live table set; keep aiDip copy for re-loads.
2. title.cpp Load branch: accepted pick -> set *loadPathOut = savesDir/name,
   st = Campaign.
3. title.cpp cold-title RESUME: precedence LIVE campaign > newest port save
   (loadable header) > pre-built fresh (last resort, preserves gate 4c-b's
   no-saves RESUME->campaign behaviour). liveCampaign param + newest-save
   param feed the decision; a load pick sets loadPathOut too.
4. main.cpp loop: loadPathOut set -> loadCampaignSave; on success REPLACE
   camp (re-apply dbg witness hooks); on failure print named reason and stay
   at Title (no loop: fresh fallback only via the RESUME precedence).
5. in-campaign Alt-L: accepted pick -> set outLoadPath + quit to title loop
   (tESC-1 loop reloads the named slot and re-enters).

## F5 — pin: test_loadentry_tp10load.cpp (4 pins, suite 1115/0)
P1 load_with_tables_for_roundtrip_tp10load: write -> loadCampaignSaveWithTablesFor
-> campaignStateEqual full-inventory + turn/species/seed identity. P2
peek_save_config_and_foreign_refusal: peek reads seed/aiCount/playerSpecies/day;
a PK-zip file refuses with "magic" named. P3 newest_loadable_save: newest by
mtime wins; foreign (PK) and torn (<4B) files SKIPPED even when newer; missing
dir -> empty. P4 source pins: title Load branch assigns loadPathOut before
exiting Campaign; main restores via loadCampaignSaveWithTablesFor; ui.cpp
Alt-L sets *outLoadPath; the pre-fix "banked on stdout" dead-end comment gone.

## F6 — SHIPPED SHAPE (what changed)
- camsave.h/.cpp: SaveCfgPeek + peekSaveConfig (header + first six cfg
  fields, exact writer order) + loadCampaignSaveWithTablesFor(path, dataRoot)
  — rebuilds CampaignSaveTables from extracted/ascend00 with the dip set in
  speciesRosterDraw(seed, aiCount+1, playerSpecies) order (the ONLY order
  passing the dip-fingerprint guard; roster prefix law campaign.h).
- menulaw.{h,cpp}: newestLoadableSave(dir) — newest mtime .sav whose header
  passes readCampaignSaveHeader; foreign/torn skipped. The port-side RESUME
  store (vendor RESUME.GAM REFUTED, R-t439).
- title.cpp: Load pick -> *loadPathOut = savesDir/name, exits Campaign
  (was: print + return to Title — the defect). Cold-title RESUME with a
  loadable save present -> *loadPathOut = newest loadable (live-eject leg
  keeps resuming the RAM game; no save -> fresh default, gate 4c-b intact).
- ui.cpp runCampaignUi: new outLoadPath param; in-campaign Alt-L accepted
  pick sets it + quitCause "load-pick" + toTitle (rides the tESC-1 window
  handoff). main.cpp: loop folds pendingLoad (mid-game pick) and the title's
  loadReq into ONE restore point before runCampaignUi; restore failure prints
  the named reason and re-enters the title (never plays a half-read game,
  never a silent fallback); dbg witness hooks re-applied onto the restored
  campaign via applyDbgHooks.
- Pins updated for the arg-count change (tWIN1 tail, tP9SAVETITLE arg,
  tESC1 two-setter law + rfind re-entry, tPF1d 7 quits/8 causes).

## F7 — E2E WITNESS (xvfb + xsend, real binary) — RUN 2026-12-24, PASS
scripts/tP10LOAD_witness.sh, scratch saves dir /tmp/tp10load_witness.
Verbatim log lines (a.log then b.log = cold restart):
  ui title click RESUME -> campaign
  ui save wrote 01.sav
  ui quit cause=escape-key-at-bottom turn=1
  ui to title
  ui title click LOAD -> load
  ui load open slots=1 backdrop=none chrome=measured (...)
  ui title load pick 01.sav -> restore
  load restore /tmp/tp10load_witness/01.sav turn 1 species -1 seed 5
  ui quit cause=escape-key-at-bottom turn=1
  ui to title
  ui title click EXITTODOS -> quit
  --- cold restart (b.log) ---
  ui title resume restore /tmp/tp10load_witness/01.sav
  ui title click RESUME -> campaign
  load restore /tmp/tp10load_witness/01.sav turn 1 species -1 seed 5
  ui quit cause=sdl-window-close turn=1
The load pick ENTERS THE GAME at the saved turn (turn 1, not a fresh day-0
campaign); cold RESUME restores the newest save instead of entering a blank
game (the ruling's second defect: "returns to a different game that's at
day 0 ... no species selected" — species -1 here is the human default for a
--race-less scripted launch, not the defect).

## Residues / honest negatives
- The LOAD-screen row click TRIGGER on the vendor side (windows.txt LOAD
  SCREEN msg 1/4 is the button; the row-click-enters-game behaviour is the
  USER RULING implemented on the port's own screen, not a vendor-observed
  flow — D46 satisfied: the affordance already existed, this wires its
  effect, no new affordance added).
- A load of a FOREIGN (vendor .SAV) slot still refuses by name (magic) —
  vendor save import remains out of scope (REFUTED route).
- loadCampaignSaveWithTablesFor caches tree/items/gizmos per dataRoot
  (thread_local statics); the dip set is re-read per load (6 small files).
