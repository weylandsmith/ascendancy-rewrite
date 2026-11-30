# WIP tTITLE-SAVE + tTITLE-LOAD-ART (D34 rows; started 2026-11-30)

Assignment (docs/STATE.md NEXT ACTION): (1) title SAVE button does nothing —
derive the vendor title-menu save entry law (hypothesis: opens the save-game
window, art 2savegam.shp), wire + pin; (2) title LOAD screen background is a
"historical curiosity" image per the user (D34 verbatim) — re-verify WHICH
record the vendor load screen paints, cite, ship. Budget <=2.

Pre-flight: live-timeline.jsonl unchanged (mtime 2026-11-26 < last landing
2026-11-30) => no new sitting, r1_t85g_sitting.py NOT run. No OQ row covers
either D34 title row (grep 'tTITLE' docs/OPEN-QUESTIONS.md = 0 hits) — the
honest-negative finish is pre-known; the deliverable is the MEASURED law + the
port wiring.

## F1 windows.txt verbatim [verified, extracted/ascend00/windows.txt L104-175]
- LOAD   TYPE 0 PARENT NONE STATE "1 0" (159,360)-(477,390) SHAPEFRAME -1
  SENDMESSAGE 1 SENDPARAM1 4 SENDPARAM2 1 HELPINDEX loadgame
  TEXTITEM 0 `Load^Game 2 0 4` + TEXTITEM 0 `Alt-L 2 0 18`
- SAVE   TYPE 0 PARENT NONE STATE "1 0" (159,400)-(477,430) SHAPEFRAME -1
  SENDMESSAGE 1 SENDPARAM1 2 SENDPARAM2 1 HELPINDEX savegame
  TEXTITEM 0 `Save^Game 2 0 4` + TEXTITEM 0 `Alt-S 2 0 18`
  (NOTE verbatim: the NAME field is `SAVE      ` — trailing spaces in the
  record name, L144. Harmless but it is what the record says.)
- EXITTODOS SENDMESSAGE 2 (the only non-1).
- The title SENDPARAM1 values are the STATE ids the message selects:
  INTRO 6, PLAYTUTORIAL 15, FRESHGAME 3, RESUME 1, LOAD 4, SAVE 2.
  => [inferred from the table alone] msg 1/p opens state p; SAVE selects
  STATE 2, LOAD selects STATE 4. Consistent with the state-numbered art
  family (2savegam.shp / 4loadgam.shp) and with LOADSCREEN's STATE list.
- LOADSCREEN TYPE 11 PARENT NONE STATE "3 2 4 15" (7,7)-(632,37) SHAPEFRAME -1
  SENDMESSAGE 0 (L685-697 verbatim). LOADLIST TYPE 10 PARENT LOADSCREEN
  STATE "3 2 4 15" (7,46)-(632,472) SHAPEFRAME 7 (L702-716 verbatim).
  => The load/save screen is ONE screen reused by FOUR states: 3 (newgame
  LOADSCREEN rung), 2 (save), 4 (load), 15. The SAVE entry therefore opens
  THE SAME window chrome as LOAD — only the state id (and hence the backdrop
  art) differs. This is the structural half of the tTITLE-SAVE law.
- help.txt L120-134 [verified]: `help savegame` text "Save Game" / "Press
  this button to enter the Save Game Screen, where you can save the current
  game." => the SAVE button's documented destination is a SCREEN, not an
  immediate write. (help loadgame exists too, L~100.)

## F2 state-numbered .shp naming family [verified by name census]
0opening(0) 2savegam(2) 4loadgam(4) 7racesel(7) 8shipdes(8) 13negot(13)
14intel(14) 16battle(16) 17np(17) 20res(20) — the eight states WITH a
TYPE-100 block name their SHAPEFILE as `<STATENUMBER><word>.shp` (boot.md
L34-36, t387/t391 census). States 2/4/15 have NO TYPE-100 block (t391
verified over all 132 records), so windows.txt CANNOT name their backdrop;
the engine must resolve the name itself.

## F3 the .COB banks carry a fixed-width PATH TABLE (new instrument)
scripts/tTITLE_cob_strings.py (added this iteration, read-only) found in
game/ascend01.cob a NUL-padded path table of 50-byte (0x32) stride starting
at offset 0x9: data\10status.tmp, 13negot.tmp, 16battle.tmp, 1starmap.tmp,
20res.tmp, 3cfgnew.tmp, 7racesel.tmp, 8shipdes.tmp, then data\0opening.shp
(0x199), 10status.shp (0x1cb), 13negot.shp, 14intel.shp, 16battle.shp,
17np.shp, 1starmap.shp, 20res.shp, 2savegam.shp (0x329), 3cfgnew.shp,
4loadgam.shp (0x38d), 7racesel.shp, 8shipdes.shp, blueexit.shp, bullet00...
A second table region holds data\game.pal / logo.pal / subfont.pal /
0opening.gif (0x2d8b) + .voc samples.
[verified] 2savegam.shp and 4loadgam.shp are NAMED in the vendor's own
overlay bank ascend01.cob (offsets above), each exactly ONCE.
[unverified, next probe] what the table means (overlay asset manifest vs
prewarm list vs something else) and whether a consumer gates the blit.

## F4 payload string tables [verified, work/ascend_payload.bin offsets]
- 0x846d6..0x8470b region (helpwin.cpp neighbours): "%d." "savescr" "loadscr"
  "tutscr" "LOADLIST" "%02d.sav" ".tsv" ".bin" "%02d.sav". => the SAVE/LOAD
  screens have their OWN help ids (savescr/loadscr) distinct from the title
  buttons' helpindexes (savegame/loadgame), and the slot file template is
  `%02d.sav`. [verified literal presence; the consumer decompile is NOT done]
- 0x863a2..0x86450 (winmgr.cpp region): a NUL-delimited table of
  DATA\<lib>.tmp names in this verbatim order: 1starmap, 3cfgnew, 7racesel,
  8shipdes, 9ENDGAME, 12start, 13negot, 16battle, 20res, 10status.
  On disk (extracted/ascend01/data) only EIGHT .tmp exist (the same list
  MINUS 9ENDGAME/12start) at 22-58 KB each. So the winmgr table names a
  per-lib .tmp cache that is NOT the same set as the .shp art set —
  notably NO 0opening/2savegam/4loadgam/14intel/17np .tmp exists.
  get_xrefs_to 0x863a2 = 0 refs (static string table, no direct immediate;
  same class as the t424b census). [inferred] the .tmp family is a
  window-shape cache keyed by lib, unrelated to the state-2/4 backdrops.
- .shp format-strings in the payload are ONLY the %02d families
  (SMRACE/LGRACE/SMSHIP/DKSHIP 0x83713-0x8374f, planal%02d 0x84a2f) +
  literal planets/suns/mouse/resring/smhome/0opening.gif. There is NO
  "%d<word>.shp" template => the state-numbered lib names must come from
  the windows.txt TYPE-100 SHAPEFILE fields (the eight states that HAVE
  one) or from a table, NOT from a printf pattern. For states 2/4/15
  (no TYPE-100 block) the name cannot come from windows.txt [verified t391
  over all 132 records].
- ascend01.cob path table (F3) is a 0x32-stride NUL-padded list; the .shp
  sub-list (0x199..0x38d) is ALPHABETICAL (0opening,10status,13negot,
  14intel,16battle,17np,1starmap,20res,2savegam,3cfgnew,4loadgam,7racesel,
  8shipdes,blueexit,...) => it is an install/overlay MANIFEST, not a
  state-keyed dispatch table. It names 2savegam/4loadgam exactly once each.

## F5 2savegam vs 4loadgam are ALMOST the same picture [measured]
~/tools/revenv PIL diff of the two RESTORED rec0 PNGs (639x479):
changed px 44,045 / 306,081 (14.4%); ImageChops bbox = (4,7)-(636,241).
=> Below y=241 the two records are PIXEL-IDENTICAL; they differ only in the
TOP region (y 7..241) — consistent with one shared screen chrome plus a
different header/title block. Colour counts 20 (4loadgam) vs 17 (2savegam).
Consequence for the witness: a screen-level diff (title -> load) cannot
distinguish 2savegam from 4loadgam; the discriminator is the TOP band
y 7..241 content.

## Witness plan (in flight)
R-tNGS3c banked law: PRODUCTION dosbox-x + scratch game-wp + own Xvfb +
own x11vnc FIRES title clicks (run c3-20261122-215511: orange 0.679 -> 0.006
on RFB double-click). R13 amendment allows identification-by-context of
vendor art (t193/t196 law) — reading a vendor SCREENSHOT to answer "does the
SAVE button open a screen, and which record is the load backdrop" is exactly
that class; geometry claims still come from windows.txt only.
Session scripts/tTITLE_title_screens.py: title baseline -> RFB click LOAD row
(game centre 318,375 per windows.txt L113-127; refcap.md measured band centre
root 413 = game 373 — agree) -> shots; Escape back; RFB click SAVE row
(318,415; refcap root 453) -> shots. Classification is PALETTE-FREE: for each
candidate record compute the written/skipped mask (t391 rowwalk) and score
"fraction of the record's SKIPPED px where the vendor screen still equals the
title baseline pixel" (backdrop-through witness) plus full-frame repaint
coverage. Self-skips cleanly if x11vnc/dosbox absent.

## F6 DYNAMIC WITNESS ATTEMPTS — BOTH INPUT CHANNELS DEAF AT THE TITLE
Two sessions this iteration, production /usr/bin/dosbox-x, scratch mounts only,
own Xvfb + own x11vnc, kills own pids only:
- work/r1/tTITLE-both-20261130-050914 (Xvfb 800x600x24, game-wp): RFB PointerEvent
  hover at (250,295) -> 0 px changed; click pair -> 0; Alt-L -> 0; SAVE row
  click pair -> 0; Alt-S -> 0. x11vnc RECEIVED everything (statistics:
  PointerEvent 10, KeyEvent 4) so the wire is live; the game never reacted.
- work/r1/tTITLE-save-20261130-045550 (800x600, game-wp): the SAVE-row leg on
  its own — rung A hover (250,295 channel proof) 0 px, B click pair on the SAVE
  row (318,415) 0 px, C press-HOLD 1.2 s 0 px, D Alt-S hotkey 0 px; x11vnc
  statistics PointerEvent 10 / KeyEvent 4 (the wire delivered, the game never
  reacted). So the SAVE row was probed with FOUR distinct input shapes across
  two sessions, all negative.
- work/r1/tTITLE-ch-20261130-051439 (Xvfb 640x480x24 = the r1_adcapture
  geometry, scratch work/r1/game): tools/xsend warp(250,295) -> 0 px; click x2
  -> 0 px (xsend stderr: "window died before release"); title teal band steady
  at rows 240..270 the whole run.
CONTRADICTION, BANKED HONEST: R-tNGS3c (run c3-20261122-215511) fired the SAME
row through the SAME channel shape (orange 0.679 -> 0.006 on RFB click pair at
250,295, hover census 280..310). Today's identical ladder does not fire. So the
route is NOT refuted — something in the environment/harness drifted between
Nov 22 and Nov 30 (dosbox-x build/flags and x11vnc flags verified IDENTICAL by
log diff; Xvfb geometry ruled out by running both). The title-menu screen
witness therefore stays OPEN, and the next iteration should attack the drift
first (candidate: the r1_adcapture driver itself, whose scheduled boot click at
318:293 demonstrably enters the campaign in dozens of runs — that is the third,
banked-WORKING title input channel and the one to use).
Also banked: r287_vncinput.keyev() packs ">BBB3sI" = 9 BYTES; the RFB KeyEvent
is 8 (u8 type, u8 down, u16 pad, u32 key). The extra byte desynced the stream —
x11vnc logged "keyboard: skipping 0x0 keysym" then "unknown message type 255
... closing connection" (run tTITLE-20261130-044203). scripts/
tTITLE_title_ladder.py sends its own correct 8-byte event; FIX r287_vncinput if
that helper is used for keys again.

## F7 winmgr lib table: NO 2savegam/4loadgam entry [verified payload census]
work/ascend_payload.bin 0x863a2..0x86450 (winmgr.cpp string region) holds a
NUL-delimited lib list, verbatim order: 1starmap.tmp, 3cfgnew.tmp,
7racesel.tmp, 8shipdes.tmp, 9ENDGAME.tmp, 12start.tmp, 13negot.tmp,
16battle.tmp, 20res.tmp, 10status.tmp. The numeric prefixes are STATE ids
1,3,7,8,9,12,13,16,20,10 — the same set as the windows.txt TYPE-100 blocks
(states 0,1,3,7,8,13,16,20; 0opening loads as .gif) PLUS 9ENDGAME/12start/
10status. States 2 and 4 (save/load) have NO entry here and NO TYPE-100 block
in windows.txt (t391 + re-verified verbatim this iteration at
game/ascend00.cob 0x2c2fe-0x2c3f0 = the LOADSCREEN/LOADLIST records).
=> There is NO cited route by which the vendor engine loads 4loadgam.shp (or
2savegam.shp) as a state-4/state-2 backdrop. Our port's blit rests on the t387
[inferred] name-match guess. The user's D34 complaint ("incorrect background
art — another one of those 'not used anywhere' pieces") is consistent with the
static record, and D1 ruled all three of 10status/2savegam/4loadgam
keep=True-as-historical-curiosity (DECISIONS.md 2026-11-09 12:45:01 + 12:45:31
verbatim) — i.e. the user's own standing position is that this family is NOT
drawn in the vendor game.

## F8 help.txt corpus, verbatim (extracted/ascend00/help.txt)
- L104-118 `help loadgame`: "Load Game / Press this button to enter the Load
  Game Screen, where you can load [saved games]."
- L120-134 `help savegame`: "Save Game / Press this button to enter the Save
  Game Screen, where you can save the current game."
- L699-718 `help loadscr`: "Load Game Screen / The Load Game Screen allows you
  to load previously saved games. Clicking on a non-empty entry will load the
  saved game and take you to the Galactic Display."
- L721-737 `help savescr`: "Save Game Screen / The Save Game Screen allows you
  to load previously saved games. Clicking on an entry will save the current
  game in that slot, and take you to the Galactic Display." (the first sentence
  is the vendor's own copy-paste bug — verbatim, do not "fix" it in quotes)
=> VENDOR LAW for the title SAVE button [verified from text]: SAVE opens a
SAVE GAME SCREEN (a screen, state 2 per SENDPARAM1), and a slot CLICK WRITES
the current game into that slot then goes to the Galactic Display. So the
vendor's SAVE is NOT a no-op and NOT an immediate single-file save.
Payload corroboration: "savescr"/"loadscr" help ids at 0x846da/0x846e2 next to
the slot template "%02d.sav" (0x846f5) — one code path serves both screens.

## F9 Port state today (the D34 defect sites)
- rewrite/src/ui/title.cpp:1500 `st == BootState::Save` -> seamLoop("save
  chrome lands t388 (STATUSWND)") -> NOTHING VISIBLE. That IS the user's
  "save game button does nothing".
- rewrite/src/ui/vendortext.cpp:457 runLoadScreen() blits 4loadgam.shp k0 at
  (0,0) (the F7 uncited guess); gate.sh:640 pins the log line
  'ui load open slots=1 backdrop=4loadgam'.
- rewrite/src/ui/ui.cpp:853 campaign Alt-S prints "ui save seam: no campaign
  writer (t382)" — the rewrite has NO save writer at all, so a faithful save
  SCREEN cannot function yet (writing slots == OQ-003/savegame.md work, not a
  one-iteration build).

## DECISION THIS ITERATION (given F6 blocks the live witness)
1. tTITLE-LOAD-ART: REMOVE the uncited 4loadgam k0 blit from runLoadScreen and
   label the backdrop a named seam (the screen keeps its cited chrome:
   LOADSCREEN strip + LOADLIST rects, windows.txt). Rationale: keeping art the
   static record says the vendor never loads is shipping a guess as fact; the
   user's D34 + D1 rulings both say this family is not drawn. Update gate.sh
   4c-c's pin to the new honest log line.
2. tTITLE-SAVE: do NOT fake a save. Ship the measured law + the two-step
   reality: the button routes to BootState::Save (already pinned by bootClick)
   and the screen it must open needs a writer the port lacks. Replace the dead
   seamLoop with a visible refusal line naming the missing capability, so the
   button is demonstrably wired and the gap is on-screen, not silent. Flagged
   for user ruling (D40 ASK) with the option to commission the save writer.

## Answers (final)
Q1 YES, CITED: SAVE = SENDMESSAGE 1/SENDPARAM1 2 -> state 2, and help.txt
   savegame+savescr make it a SCREEN whose row pick WRITES the slot then goes
   to the Galactic Display (F1, F8). Port shipped the screen with the pick
   refused-with-reason (no writer, t382); D40 asks whether to commission one.
Q2 NO CITED RECORD EXISTS (F7, two independent tables). 4loadgam k0 is indeed
   from the user's D1 "historical curiosity" family (A6/A7/A8 keep=True). The
   port no longer blits it; the backdrop is a named seam. What the vendor
   paints instead stays UNMEASURED — title input was deaf in both rigs tried
   (F6); next iteration attacks it via the r1_adcapture boot-click channel
   (STATE.md NEXT = tTITLE-WITNESS).
Q3 FIXED this iteration (title.cpp BootState::Save opens runLoadScreen in
   saveMode; gate 4c-c pins route+open+refusal and trips on any 4loadgam
   regression). Campaign-side Alt-S seam (ui.cpp) intentionally UNCHANGED —
   same writer gap, already labelled a port addition.

STATUS: LANDED 2026-11-30. Law -> docs/re/boot.md "tTITLE-SAVE + tTITLE-LOAD-ART"
section. Ask -> docs/DECISIONS.md D40. Gate green, suite 679/0/0.
