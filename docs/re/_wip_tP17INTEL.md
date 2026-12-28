# tP17-HOTFACE-INTEL — the Intelligence row's hover face on the SPECIES MENU

Task tP17-HOTFACE-INTEL (2026-12-28), assigned by STATE.md NEXT ACTION as the
last unmeasured rail surface after tP16-HOTFACE-RAIL. Question: does the
Intelligence rail button (windows.txt ln843, TYPE 0, STATE "1 7", rect
474,303-632,333, SHAPEFRAME -1, SENDMESSAGE 1/p1 14, HELPINDEX `inteli`) have a
hover face on its OTHER active screen — the species menu (screen 7)?

Prior state (do not re-derive): tP16 F9 S6 measured the MAP — at (553,325)
neither navy nor teal appears, the row area there is chrome texture
(74,113,115), so the map draws NO button fill for Intel and the port's
`railActive(Intelligence, map) == false` already matches. The species-menu
hover was the named seam (tP16 F8 "do not touch INTEL until measured"), and
the shipped pin `test_railhover_tp16hotrail.cpp` P0 asserts
`!railHasHoverFace(Intelligence)`.

## F1 THE MEASUREMENT IS UNAMBIGUOUS BECAUSE THE OVERLAP DOES NOT AMBIGUATE IT
The Intel rect (y303-333) overlaps RACES (y286-316) by 14 rows in the table
(tP16 F5.3), so a naive rect census could be measuring the RACES row. Two
independent controls kill that:
  (a) TABLE CONTROL (work/r1/game-t288/windows.txt, parsed 132 records): among
      ALL windows whose STATE list contains 7 AND whose rect overlaps
      474,303-632,333, exactly ONE window qualifies — Intelligence itself.
      Nothing else on screen 7 can paint that rect.
  (b) BAND CONTROL (scripts/tP17INTEL_census.py): the rect splits into a
      RACES-exclusive band y286-302, the overlap y303-316, and an
      INTEL-exclusive band y317-333 that NO other rail rect covers. The
      measurement moves the pointer only into y317-333.

## F2 LIVE WITNESS: THE INTELLIGENCE ROW DOES HAVE A HOVER FACE (screen 7)
scripts/tP17INTEL_live.py — LIVE production vendor session (display :9, dosbox
pid 1745952, idle t=1086). Pointer motion ONLY via r287_vncinput.py
(RFB->XTEST, the only channel SDL accepts — r287 header law); captures
`DISPLAY=:9 import -window root` (root 800x600, game origin +80+100, t250);
census tolerance L1<=6 for the live x11 colour drift (navy measures (8,32,49)).
ONE click for the whole protocol (the RACES rail button at (553,295) — chosen
ABOVE the overlap band so the click cannot land on Intel; inside the species
menu: MOVE ONLY, never click, so no diplomacy row can be triggered). Frames in
work/r1/tP17INTEL/.

Per-band census (navy = pal 242 (12,32,48), teal = pal 150 (16,69,77);
RACES-only y286-302 / overlap y303-316 / INTEL-only y317-333):

  frame            RACES-only      overlap         INTEL-only
  S0 map neutral   n=2057 t=0      n=1835 t=0      n=0    t=0     (no Intel fill on map)
  S1 click RACES   n=0    t=0      n=2096 t=0      n=2612 t=0     (screen 7 open, COLD)
  S2 park (200,400) n=0   t=0      n=2144 t=0      n=2453 t=0     (COLD baseline)
  S3 hover (553,325) n=0  t=0      n=0  t=2144     n=0    t=2399  TEAL
  S4 hover (500,320) n=0  t=0      n=0  t=2144     n=0    t=2361  TEAL (2nd point)
  S5 park (200,400) n=0   t=0      n=2144 t=0      n=2612 t=0     CLEARED
  S6 Escape/S7 map  n=0   t=0      n=2144 t=0      n=2612 t=0     (back to map)

Whole-rect counts for the Intel rect: cold n=4756 t=0 -> hover n=0 t=4691
(the ~207 px not teal are the white label glyphs — 173 white px measured cold
in the same rect, so text is UNCHANGED by the swap).

VISION VERIFY (2x crops S2_scr7_cold_rail2x.png / S3_scr7_hover_rail2x.png):
the bottom button reads "Intelligence" on a navy fill cold, and on a teal fill
with the mouse arrow sitting on it when hovered; the chrome band above it is
unchanged in both frames. Independent of the pixel census.

## F3 LAW (TRIGGER -> PREDICATE -> PRESENTATION, all three witnessed)
TRIGGER:      mouse-move into the button rect on screen 7 (XTEST motion only;
              S3/S4 moved, never clicked; two different points inside the rect
              both light it, S5 moving out clears it — hover, not sticky).
PREDICATE:    the button is drawn (STATE list contains the current screen id —
              "1 7", so screen 7 only) AND the pointer is inside its
              windows.txt rect 474,303-632,333.
PRESENTATION: whole-rect fill pal 242 (12,32,48) -> pal 150 (16,69,77); label
              text unchanged; NO SHAPEITEM icon on this row (WINITEMS 0).
This is the SAME face as the five map rail rows (tP16 F6/F9) — same palette
pair, same full-rect fill swap, same leave-clear behaviour. The rail hover
face is therefore UNIVERSAL across all six rail buttons; what differs per
button is only WHICH SCREEN it draws on (the STATE list), which the port
already models with `railActive`.
The map-side negative stands: on screen 1 the Intel row draws no fill at all
(tP16 F9 S6), so `railActive(Intelligence, map) == false` stays correct and
the tP16 exclusion `railHasHoverFace(Intelligence) == false` was an artefact
of generalising that map-side absence to the hover law.

## F4 PORT CONSEQUENCE
`railHasHoverFace` (rewrite/src/ui/hudlayout.h) loses its Intelligence
exclusion: hover is universal, screen-gating is `railActive`'s job
(statuslaw.cpp:37 — Intelligence active iff screen == kScreenSpecies, already
correct). Pin P0 flips to `railHasHoverFace(Intelligence)` TRUE with this
witness cited; mutation "exclusion re-added" must now be killed by P0.

## F4b PORT SHIPPED + PORT WITNESS (this iteration)
PORT: hudlayout.h `railHasHoverFace` loses the Intelligence exclusion — hover
is UNIVERSAL across all six rail buttons; screen-gating stays
`railActive`'s job (statuslaw.cpp:37: Intelligence active iff screen ==
kScreenSpecies — already correct, unchanged). ui.cpp comment updated; the
paint leg is unchanged code (it already calls railFillColour(b, inRect(...))
for every ACTIVE rail button, so the species-menu row now lights for free).
PINS (rewrite/tests/test_railhover_tp16hotrail.cpp, updated in place):
P0 flips to railHasHoverFace(Intelligence) TRUE + railFillColour(Intel,true)
== pal150 (16,69,77) with this witness cited; P2 gains the screen-7 geometry
arm: (553,325)/(500,320) hit exactly ONE active row on screen 7 and ZERO on
the map, (553,295) hits zero active on screen 7 (RACES inactive there) and
one on the map — the overlap never double-lights on either screen.
MUTATION: re-adding `b != Intelligence` -> 4 P0 failures (verified by
building the mutant and running the suite); restored -> 1192/0.
PORT WITNESS scripts/tP17INTEL_witness.sh + tP17INTEL_pcensus.py (Xvfb :97,
warp-only protocol mirroring the vendor run: load -> click RACES (553,295) ->
park -> warp (553,325) -> (500,320) -> park -> Escape). CENSUS_EXIT=0:
  00-map        INTEL-only band n=0 t=0        (no fill on the map — matches vendor)
  01/02 scr7    INTEL rect n=4380 t=0          cold navy (vendor 4756/0)
  03/04 hover   INTEL-only t=2512, overlap t=1868  (vendor 2399/2144)
  05 leave      INTEL rect n=4380 t=0          cleared
  06 map-back   INTEL-only t=0
Port teal magnitudes track the vendor within the label/icon px ratio, same
agreement tP16 F10 recorded for the map rows.

## F5 OPERATIONAL NOTES (measured this iteration)
- The live production session (display :9, dosbox pid 1745952) sits in-game;
  tP17INTEL_live.py opened the species menu with ONE RFB click at (553,295)
  and closed it with Escape via r287_vncinput — the census then showed the
  menu STILL open (RFB Escape did not land on the DOSBox window). xsend by
  title "Ascendancy" fails on :9 ("window not found"); the real title is
  "DOSBox-X 2025.02.01: ASCEND - 100%" (xwininfo -root -tree). Sending Escape
  via `DISPLAY=:9 ./tools/xsend "DOSBox-X 2025.02.01: ASCEND - 100%" key
  Escape` closed it (census returned to the exact S0 map baseline:
  3771/3912/3859/3502/3733 navy, INTEL_ONLY n=0). Session left healthy on the
  map, ring banking (47.sav age 3s post-test).
- The tP16 pin header comment "Intelligence has no hover face on the map"
  stays TRUE as a map statement; only the exclusion is gone.

## F6 LEDGER DISPOSITION
tP16 STILL-OPEN (a) "Intelligence hover on the SPECIES MENU — unmeasured" is
CLOSED by this measurement (F2/F2b: positive witness, TRIGGER->PREDICATE->
PRESENTATION all witnessed). (b) map-chrome question and (c) NEXTTURN
D46-block stay open, unchanged. The rail hover surface family is now fully
measured: five map rows (tP16) + Intelligence on screen 7 (tP17).
