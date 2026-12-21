# tP9-SAVETITLE — save from the TITLE screen with a game in progress (WIP)

Task: STATE NEXT ACTION Q7 (ledger OQ-P9-SAVETITLE, port-side only).
Pre-flight: playcap dir is ONE continuous sitting since Dec 19 (pid 832745
started Sat Dec 19 19:22, still the same process), so
scripts/r1_t85g_sitting.py is NOT owed.

## W1 THE REFUSAL IS A PLUMBING GAP, NOT A STATE GAP [verified, code]
- rewrite/src/ui/title.cpp:1500-1520 (BootState::Save branch): opens
  runLoadScreen(saveMode=true) with NO writer lambda, so every pick hits
  vendortext.cpp:683's refusal string "no campaign writer t382: title screen
  has no live campaign".
- The premise of that comment is FALSE on the eject leg: main.cpp:838 already
  hands camp.get() into runTitleScreen (as the const `previewCamp`, used only
  for the New Game preview star count/seed at title.cpp:194/223/1103), and the
  tESC-1 eject law (main.cpp:905-914) keeps that Campaign ALIVE in RAM across
  the eject. So the object to serialise is already in the title loop's scope;
  it was never wired to game/camsave.h.
- The in-game writer exists and is the reuse target: ui.cpp:1515-1530 (Alt-S
  seam, tSHIPYARD-5-SAVE) = saveSlotsFor(savesDir) + runLoadScreen(saveMode,
  lambda{create_directories; writeCampaignSave(camp, savesDir/name)}).
- Writer signature: bool writeCampaignSave(const Campaign&, path, err)
  (camsave.h:96) — takes a CONST Campaign, so previewCamp's constness is no
  obstacle. Atomic .tmp+rename; torn-slot law t366/t369.

## W2 COLD TITLE vs LIVE TITLE — the distinction the ledger row draws
The ledger row says "save from title screen must work WHEN A GAME IS IN
PROGRESS". At a cold title (boot, never entered play) the port still holds a
pre-built default-scenario campaign (main.cpp:715 builds before the title
loop) — saving THAT would write a turn-0 default game the player never chose.
The vendor has no in-memory scenario at a cold title. DECISION: the title
writer is armed only on the eject leg (a game HAS been in play); a cold title
keeps the named refusal, reworded to the honest reason ("no game in progress").
Signal: main.cpp knows the eject leg (`if (!toTitle) break;` at :911) — pass
the live pointer only after the first campaign run.

## W3 VENDOR RETURN-STATE LAW FOR A TITLE-SCREEN SAVE PICK [cited, already banked]
help.txt `help savescr`: "Clicking on an entry will save the current game in
that slot, and take you to the Galactic Display" (cited in title.cpp:1503 and
ui_internal.h:170). The port's "Galactic Display" equivalent from the title
loop is BootState::Campaign — which main's tESC-1 loop already handles by
re-entering runCampaignUi on the SAME live Campaign (no rebuild: newGame is
reset per entry, main.cpp:836). So a successful title save returns Campaign,
exactly mirroring the in-game Alt-S behaviour.

## W4 THE SAVECHROME PREMISE IS ALREADY MEASURED — AND REFUTED
The row's second half claims "vendor LOADSCREEN/SAVE window records carry the
frame art". Two measurements on disk kill the .shp-art reading:
- docs/re/_wip_tTITLE_w.md W4 (run tTITLE-w-20261130-061828, 20_save.png,
  640x480): the vendor SAVE screen = RED header band "Save Game" + per-slot
  DYNAMIC summary rows (index "N.", race emblem, race name, "Day 1066", file
  date/time, race portrait circle, Fleet/Colonies/Discoveries icon grids) over
  a FLAT dark-navy body. The RESTORED 2savegam/4loadgam rec0 art is a
  different layout entirely (narrow file list over black) and its band/mode
  colours are INVERTED vs the live screens (art2 green / art4 red vs live
  SAVE red / LOAD green) — the art family predates/diverges from the shipped
  screens. W6 (run tTITLE-wl-20261130-063600, 10_load_t1.png): LOAD = solid
  GREEN header RGB(0,85,40), body flat navy RGB(12,32,48), same row layout;
  load-vs-save diff bbox (7,47)-(633,480) = band colour + caption + dates only.
- chrome.md §1.1 (t422): SHAPEFRAME governs WIDGET frames, not backdrops
  (cross-screen pixel identity at fixed screen coords rules out per-window
  tiling). windows.txt LOADSCREEN carries SHAPEFRAME -1 (ln 687-699, re-read
  this iteration) and LOADLIST SHAPEFRAME 7 (ln 704-716, the TYPE-10 generic
  listbox widget lib, NOT a screen backdrop).
=> The mineral-frame premise is REFUTED for the backdrop. What the port
   ACTUALLY lacks vs the measured vendor screen is (a) the MODE COLOUR of the
   header band (port paints one beige 150,130,110 for both modes; vendor
   SAVE=red, LOAD=green) and (b) the per-slot summary row CONTENT. (a) is a
   measured port delta this iteration can ship; (b) needs the save-header
   fields the port's CSAV format carries (day/race/fleet/colony census) and
   stays OPEN as its own sub-row.

## W5 SAVE/LOAD SCREEN GEOMETRY + COLOURS MEASURED [numpy over the banked
vendor shots work/r1/tTITLE-w-20261130-061828/20_save.png and
tTITLE-wl-20261130-063600/10_load_t1.png, both 640x480 root = emulator coords]
The W4 "flat navy + mode band" note is now MEASURED EXACTLY (all values are
exact RGB triples, save/load identical except the band colour):
- MODE BAND: rect x 7..632, y 47..77 SOLID — SAVE rgb(142,0,0), LOAD rgb(0,85,40).
  Palette indices under the established round(v*255/63) law (t426): red =
  idx 115 (raw 35,0,0 -> 142,0,0; floor would give 141, so the round law is
  corroborated again), green = idx 16 (raw 0,21,10 -> 0,85,40).
  The band sits at the windows.txt LOADSCREEN rect (7,7)-(632,37) + (0,+40):
  height 31 EXACT, x EXACT, y offset +40 measured. CAUSE OF THE +40 UNKNOWN
  (the dosbox mode switched 640x400->640x480 on entering the screen, per the
  tTITLE-w W3 dosbox log; the title screen's own buttons land at windows.txt
  coords with NO offset in the same capture family, so the offset belongs to
  this screen's paint, not the capture). NAMED, NOT CLOSED.
- CAPTION: white rgb(255,255,255) large-font "Save Game"/"Load Game", ink bbox
  x 291..348 y 55..64 in BOTH shots (identical bbox = centred, 58px wide,
  10 tall); centre x 319.5 == screen centre 320.
- BEVELS (widget frame, LOADLIST SHAPEFRAME 7 family — chrome.md: SHAPEFRAME
  governs widget frames): rows ABOVE the band y40..46 and BELOW y78..86, full
  width x0..639. Column x=300 samples: above (77,113,117),(85,125,125),
  (69,105,109),(48,77,81),(24,48,40)x2,(28,28,28); below (85,125,125),
  (125,182,182)x2,(85,125,125),(69,105,109),(48,77,81),(56,85,89),(36,56,60)x2.
  Row y41 is uniform (85,125,125) across all 640 px (measured x0..639). Flat
  per-row ramp = approximation of the frame art; exact SHAPEFRAME-7 lib art
  stays a NAMED SEAM.
- MARGINS: cols x0..6 and x633..639 are the SAME screen-fixed chrome texture
  as the map margins (chrome.md Markov law): col x0 y90..470 is 380/380 rows
  PIXEL-IDENTICAL to docs/assets/refcap/original-strategic-map.png col x0
  (x639 480/480 identical; inner cols differ because the map screen paints
  sidebar content there). First non-black pixel of the margins: y=40 on BOTH
  columns — margins start at the bevel, rows 0..39 are BLACK across the full
  width (measured census 21120/21120 black at y7..40).
- BODY: flat rgb(12,32,48) == palette idx 242 (the known well-navy) from y87
  to the bottom edge, x7..632. Mode census y86..440: navy is the mode colour
  by 10:1 over everything else. The port's current (10,12,26) clear colour is
  NOT a palette entry and is WRONG.
- ROWS (measured, supersedes the [inferred] RACE-census pitch 39): content
  bands start at y 88,174,260,347,432 -> PITCH 86, first row top 87 (row rect
  top = LOADLIST.y0 46 + 40 + 0..1; content ink starts +1/+2), row content
  ~66 tall, gutter ~20. FIVE slot rows visible (index "1.".."5."), the 5th
  clipped at the screen bottom 479. Vendor slot COUNT beyond 5 stays
  OQ-SAVESLOTS-open (no shot with >5 files; no scrollbar visible).
- Bottom edge: NO bottom bevel (body/content runs to y479; x=300 y473..479
  is navy + row ink, x=1 y472..479 is margin texture).

## W6 PORT PLAN (this iteration) derived from W1+W5
1. FUNCTION (the ledger row's core): arm the title SAVE writer with the LIVE
   campaign. title.cpp gains a `liveCampaign` param (nullptr at a cold title —
   the cold-title refusal stays, reworded to the honest reason; the vendor's
   cold-title SAVE behaviour is UNMEASURED, named default, D46 TRIGGER note);
   main.cpp sets it ONLY on the tESC-1 eject leg (camp.get() stable there —
   the newGame rebuild happens before runCampaignUi, never while the title
   holds the pointer). Success returns BootState::Campaign per help savescr
   "take you to the Galactic Display" (already cited W3); the tESC-1 loop then
   re-enters runCampaignUi on the SAME live Campaign. Title branch switches
   listSaveSlots -> saveSlotsFor (virtual rows, same law as the in-campaign
   Alt-S seam tSHIPYARD-5-SAVE).
2. CHROME: black clear + texture margins x0..6/x633..639 y40..479
   (textureColourAt, same screen-fixed law as the map => pixel-identical
   margins per the W5 identity measurement) + bevel ramps y40..46/y78..86 +
   mode band y47..77 x7..632 (palette 115 save / 16 load) + caption centred
   white large at y55 + navy 242 body y87..479 + rows at top 86 pitch 86
   height 66 cap 5 (loadRowAt + saveSlotsFor updated to the MEASURED law;
   test_menulaw_t387's inferred-law pins retargeted to the measurement).
3. NOT this iteration (stays open under P9-SAVECHROME): the vendor row CONTENT
   (index "N.", race emblem, race name, Day, file date/time, portrait circle,
   Fleet/Colonies/Discoveries icon grids) — needs save-header fields the CSAV
   format does not yet carry; named residue.

## W7 THE "+40" IS A CAPTURE ARTIFACT, NOT A PAINT OFFSET [measured, W5
superseded on geometry — READ THIS INSTEAD OF THE OFFSET IN W5]
W5 recorded the band at png y47..77 and called it "+40 vs windows.txt". WRONG
INTERPRETATION, corrected here: the tTITLE-w captures carry the SAME +40 y
letterbox t426 already named for the map captures (t426 BORDER LAW: "the
pinned +40-shift capture confirms rows 0..439"). Proof, three-way:
 1. band png y47..77 MINUS 40 = y 7..37 = the windows.txt LOADSCREEN rect
    (7,7)-(632,37) EXACTLY (x already exact);
 2. first row top png 86 MINUS 40 = 46 = LOADLIST.Y0 EXACTLY;
 3. the "bevel above the band" png y40..46 MINUS 40 = screen rows 0..6 =
    EXACTLY the t426 top chrome band (rows 0..6 full-width chrome on the map
    screen), and the save shot's png y41 row is uniform (85,125,125) full
    width — the same teal chrome family the map refcap shows at png y41.
(The title screen showing buttons at windows.txt coords in the same capture
family is NOT a contradiction: the title runs 640x400 TOP-ANCHORED (W1: teal
band at root rows 240..270 = PLAYTUTORIAL exactly), the save screen runs the
640x480 mode whose content the capture letterboxes +40 — W3's mode-flip log.)
=> PORT LAW (screen coordinates == windows.txt coordinates, as everywhere
else in the port): MODE BAND (7,7)-(632,37) solid pal 115 save / 16 load;
caption centred white large at band y+8; BEVEL RAMP rows 38..46 (measured
x300 column, png 78..86 minus 40: (85,125,125),(125,182,182)x2,(85,125,125),
(69,105,109),(48,77,81),(56,85,89),(36,56,60)x2); top band rows 0..6 = the
measured ramp (77,113,117),(85,125,125),(69,105,109),(48,77,81),(24,48,40),
(24,48,40),(28,28,28) full width; MARGINS x0..6/x633..639 = the map-margin
Markov field at the SAME screen coords (chrome.md cross-screen identity);
BODY navy 242 x7..632 y47..472 = LOADLIST rect interior, edge columns
x7/x632 (36,56,60); ROWS top = LOADLIST.y0 (46, the OLD law's top — only the
PITCH changes), pitch 86, height 68, cap 5 (rows 46/132/218/304/390, last
ends 458 <= 472 — no clipping; the "5th row clipped" note in W5 was the
artifact). Screen rows 473..479 were NEVER CAPTURED (the +40 letterbox ate
them); the port extends the t426 bottom chrome band there — NAMED
EXTRAPOLATION, not measurement.

## W8 — SHIPPED (2026-12-21): the title SAVE path, measured law implemented

What landed (all three legs witnessed live, scripts/tP9SAVETITLE_witness.sh,
ALL LEGS PASS against the built binary on Xvfb):

1. TRIGGER chain is complete: title SAVE button (windows.txt SAVE
   SENDMESSAGE 1 / SENDPARAM1 2, rect 159,400-477,430) -> bootClick "save" ->
   runLoadScreen(saveMode=true). PREDICATE: a live campaign must exist —
   main.cpp arms liveForTitle ONLY after the eject break (mutating that to
   arm-before-break FAILS test main_arms_live_save_writer_only_on_eject).
   RESOLVER: the existing writeCampaignSave writer via the saveWriter
   std::function handed into runLoadScreen; a pick writes slot NN.sav
   (CSAV magic, day = live turn — witnessed 34712 bytes day 1) and returns
   BootState::Campaign ("goes to the Galactic Display", help savescr).
2. COLD-TITLE LAW (no game entered since boot): the SAVE screen LISTS the
   real .sav files exactly like the load screen (listSaveSlots), but carries
   NO writer, so a pick refuses with the named reason
   "no game in progress to save (tP9-SAVETITLE cold-title refusal)" and
   writes NOTHING (witness: 01.sav still 4 bytes after the click). The
   live (eject-leg) title pads to kLoadRowCap with the vendor "%02d.sav"
   virtual rows because there IS a game to write into them.
3. MEASURED CHROME now painted by runLoadScreen in both modes: mode band
   LOADSCREEN rect (7,7)-(632,37) — save red pal 115 (142,0,0), load green
   pal 16 (0,85,40); body flat navy pal 242 (12,32,48); margins the map
   Markov texture law at the SAME pixel columns; rows pitch 86, height 68,
   cap 5, tops 46/132/218/304/390. Witnessed pixel-exact: LEG1b asserts
   (300,22)=(142,0,0) save, (300,22)=(0,85,40) load, (300,200)=(12,32,48)
   body, margin column x0..6 non-black.
4. The open line gained "backdrop=none" so the tTITLE-LOAD-ART gate pin
   (never paint 4loadgam.shp) keeps guarding both modes; gate.sh refusal
   grep updated to the new named reason.

Test pins: rewrite/tests/test_savetitle_tp9savetitle.cpp (3 tests, all
mutation-caught: arm-before-break, missing-resume-return, pitch-drift).
Suite 1087/0. gate.sh exit 0.

STATUS: the port-side task is DONE and witnessed. What the ledger row may
NOT claim: that the vendor's cold-title SAVE screen was witnessed on the
original (the cold-lists-real-files law is an ANALOGY from the load screen,
NAMED as such; the live-eject leg is the measured one — help savescr +
witnessed port behaviour). Row may close on the port behaviour; the
vendor-cold-title cell stays UNKNOWN in this ledger.
