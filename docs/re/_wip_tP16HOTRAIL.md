# tP16-HOTFACE-RAIL — does the RAIL button row have a hot face at all?
(task tP16-HOTFACE-RAIL, 2026-12-28). Assigned by STATE.md NEXT ACTION after
tP15-HOTFACE-MAP F18(c) named the rail as the largest surface still
unpainted by the generic 242->150 well law.

## Prior state (do not re-derive)
- t400-rail-hover.md S3 (2026-11-15): "RAIL hover: NO witness exists (map
  original's cursor sits above the cluster; no hovered rail button in any
  pinned shot) and no data law — rail hover deliberately NOT implemented."
  That census was TWO pinned screenshots, not the corpus. The corpus has grown
  since (8078 PNGs under work/r1 excluding dbx-build, 2026-12-28 count).
- tP15-HOTFACE-MAP F18(c): the six rail buttons carry SHAPEFRAME -1 (no
  SHAPEFRAME at all) so the 242->150 SHAPEFRAME well swap does NOT apply
  verbatim; their art is `SHAPEITEM 1 data\1starmap.shp <k> 109 0` + text.
- D46: a RESOLVER/paint finding never licenses a behaviour; and a hot face is
  a PRESENTATION claim that still needs a TRIGGER witness (pointer-in-rect)
  before the port may paint it.

## F1 THE SIX RAIL RECTS (windows.txt, verbatim, this iteration)
All PARENT NONE, MOUSEFOCUS 1, SHAPEFRAME -1, SOUNDCHANNEL 0:
  NAME          ln   rect                 STATE    SENDMESSAGE/p1   WINITEMS
  STATUS        482  474,130-632,160      1 1      1 / p1 10        TEXTITEM "Planets"   + SHAPEITEM k5
  FLEET         461  474,169-632,199      1 1      1 / p1 18        TEXTITEM "Ships"     + SHAPEITEM k4
  RESEARCH      440  474,208-632,238      1 1      1 / p1 20        TEXTITEM "Research"  + SHAPEITEM k3
  SPECIALAB     501  474,247-632,277      1 1      5 / p1 0         TEXTITEM "Special^Ability" + SHAPEITEM k7
  RACES         181  474,286-632,316      1 1      1 / p1 7         TEXTITEM "Species"   (no SHAPEITEM)
  Intelligence  844  474,303-632,333      1 7      1 / p1 14        WINITEMS 0           (no SHAPEITEM)
NOTE the RACES/Intelligence y-overlap (303..316) is real in the table, not a
typo. Rail fill colour (12,32,48) = game.pal (t400 S5, palette.md S4); icon
blit origin law (x0+109, cy-h/2) is t400 S1 (VERIFIED).
Rail is MAP-SCREEN-ONLY: rail buttons' STATE lists contain no sub-screen id
(t405 F1, 123/123 table census) — so "rail pixels present" doubles as the
screen classifier, which is exactly the discriminator tP15 F12/F16 needed
against the system-view same-coordinate trap.

## METHOD (this iteration)
scripts/tP16HOTRAIL_sweep.py — corpus sweep over every 640x480 PNG under
work/r1 (dbx-build excluded):
  step 1 classify rail-present frames by the rail fill census in the six rects;
  step 2 per-rect colour census across ALL such frames -> per-rect modal
         (cold) palette; a hover candidate is a frame whose rect deviates from
         the mode while the rest of the rail stays cold;
  step 3 arrow test — the vendor cursor is a software-composited white/black
         bitmap (tP14 F10: 102 px residual at the click point), so a pointer
         inside a rect is detectable independently of colour;
  step 4 classify before believing (tP15 F12 lesson): report the frame's own
         screen class + which rect + deviation size + arrow px, and read the
         frames with vision before claiming anything.

## F2 CORPUS SWEEP v1/v2 REFUTED-BY-CONSTRUCTION, v3 IS THE VALID INSTRUMENT
- v1 (per-rect global colour mode) and v2 (per-pixel median baseline over all
  map frames) are BOTH confounded: the median baseline bakes in whichever rail
  rect was highlighted in the majority of frames, so the COLD rects show up as
  the "deviation". v2's top hits were exactly this artefact (whole-rect 159x30
  diffs on frames from t299/dbg-t330 runs — the median itself was teal there).
- v3 scripts/tP16HOTRAIL_states.py classifies each rect directly by absolute
  colour: navy (12,32,48)=cold fill (t400 S5), teal (16,69,77)=palette 150 the
  SAME hot fill the widget law uses (tP14/tP15), purple (77,60,85)=202.
  Map+rail classifier: >=4 of 6 rects navy-dominant + TURNCOUNT LED-green.
  RESULT over 1672 map+rail frames (4241 pngs scanned): per-rect navy counts
  1631-1664, and **teal-dominant instances exist for EVERY rail button**:
    STATUS 32, FLEET 41, RESEARCH 12, SPECIALAB 9, RACES 8, INTEL 8.
  The teal is FULL-RECT (3135-3810 px of ~4898 = whole button face, not a
  bevel), exact palette-150 teal. Sources: dbg-t330/t330b (the click-each-rail
  sessions), dbg-tP10SYSROWW, tP9Q10-20261222.
- VISION VERIFY (this iteration): dbg-t330-.../23_scr_specialab.png shows the
  strategic map with the mouse arrow ON the Special Ability row and that row
  teal while Planets/Ships/Research/Species are navy; 11_scr_status.png shows
  the arrow on the Planets row with Planets teal. Same frame set, per-button
  teal follows the clicked/hovered row.

## F3 THE DISCRIMINATOR: HOVER vs LAST-CLICK STICKY (in progress)
The dbg-t330 frames are click-sessions (click rail N, esc, precheck) so the
pointer stays where it was clicked — teal-with-arrow-in-rect alone cannot
separate HOVER from a sticky last-click highlight. Discriminator running in
scripts/tP16HOTRAIL_arrowfill.py: frames where the arrow sits in rect A while
rect B is teal REFUTE hover; the tP9Q10-20261222 FLEET-teal frames show
arrow_px=0 in the right third (pointer parked elsewhere while FLEET stays
teal) — if confirmed with the arrow verifiably OUTSIDE the FLEET rect, teal
is a STICKY/SELECTED state, not a hover.

## F4 THE RAIL DOES HAVE A SECOND FACE, AND IT IS NOT A HOVER (decisive census)
Instrument scripts/tP16HOTRAIL_arrowfill.py over 1672 map+rail frames (4241 pngs
scanned). Per rect, absolute-colour classes: navy(12,32,48)=cold, teal(16,69,77)
= palette 150 full-face (>300 px of 4898). Contingency vs "arrow blob inside the
rect":
  FLEET    navy 1631  teal 41 (arrow-in-rect 0)
  RACES    navy 1664  teal  8 (arrow-in-rect 0)
  RESEARCH navy 1660  teal 12 (arrow-in-rect 0)
  STATUS   navy 1627  teal 32 (arrow-in-rect 0; 13 frames arrow-in-rect NAVY)
  SPECIALAB navy 15   teal  9 (arrow-in-rect 1648 — see F5 caveat)
The teal is a FULL-FACE repaint in palette 150 — the same index the widget-law
hot face uses (tP14/tP15) — but it does NOT follow the pointer.
FRAME SEQUENCE (dbg-t330-20261107-073530, the click-each-rail session; the
numbered frames are the +40-row captures, t386 shift law — the `_raw_*` twins
are unshifted, which is why the first pass double-counted rows):
  04_entered .. 10_precheck  ALL FIVE ROWS NAVY (pre-click baseline)
  11_scr_status   STATUS teal, others navy
  12_esc0 13_ewc0 14_precheck  STATUS STILL teal after Escape (back on map)
  15_scr_fleet    FLEET teal, STATUS back to navy
  19_scr_research RESEARCH teal, FLEET navy
  23_scr_specialab SPECIALAB teal, others navy
  27_scr_races    RACES teal, others navy
  31_scr_intel    ALL NAVY again (Intelligence sends msg 1 p1 14, STATE "1 7")
=> THE RAIL'S SECOND FACE IS AN EXCLUSIVE SELECTED/OPEN-SCREEN INDICATOR THAT
   STICKS ACROSS THE ESCAPE BACK TO THE MAP, not a pointer hover. At most one
   row is ever teal (1672-frame census: no frame has two teal rows at the
   correct shift), and it moves only when a rail button is CLICKED.
This is the answer the task asked for: NO HOVER FACE IS WITNESSED; a SELECTED
FACE IS. Porting a hover face for the rail would be inventing behaviour (D46).

## F5 MEASUREMENT TRAPS FOUND THE HARD WAY (record so no future sweep repeats)
1. Dual-shift OR-detection double-counts: the +40 capture shift means the
   shift-0 read of the STATUS band lands on the NEXTTURN arrow row (light-blue
   arrows, ~teal-ish), which produced the phantom "STATUS teal" rows in the
   first pass. Shift MUST be resolved per frame (max-navy) before classifying.
2. The bright blob at x607-617 y260-269 (capture coords) present in EVERY
   rail-visible frame at a CONSTANT position is the Special Ability row's
   SHAPEITEM icon (1starmap k7, dx=109 -> x474+109=583, icon spans ~583-623),
   NOT the mouse cursor. Any "arrow in rect" test that keys on near-white blobs
   in x>600 measures the icon. The dbg-t330 session frames contain NO captured
   cursor in the right third at all -> those frames cannot witness a hover
   either way from cursor position; the multi-row/one-row sequence (F4) is the
   evidence, not the cursor.
3. The INTEL rect (474,303-632,333) OVERLAPS RACES (474,286-632,316) by 14 rows
   (windows.txt ln844 vs ln181 — real, not a typo), so an INTEL-rect colour
   census is contaminated by the species flags (1583/1672 frames classify
   "other"). INTEL cannot be measured by rect census; needs a sub-rect below
   y317.

## F6 LIVE WITNESS: THE RAIL DOES HAVE A HOVER FACE (tP16, DECISIVE)
scripts/tP16HOTRAIL_live.py drives the LIVE production vendor session
(display :9, dosbox pid 1745952, idle t=1086) through r287_vncinput.py
(RFB->XTEST, the only motion channel SDL accepts — r287 header law) and
captures via `DISPLAY=:9 import -window root` (root 800x600, game origin
+80+100 t250; the live x11 output drifts colours by +-1 — navy measures
(8,32,49) — so the census uses L1<=6 tolerance on THIS channel only).
Protocol neutral->FLEET->STATUS->neutral->RESEARCH, per-step navy/teal census
of the five rail rects (shift-resolved). RESULT (work/r1/tP16HOTRAIL-live/):
  S0 neutral (200,400):  ALL FIVE NAVY (n=3771/3912/3859/3502/3733, t=0)
  S1 pointer (553,184):  FLEET teal 3810 (navy 0), all others NAVY
  S2 pointer (553,145):  STATUS teal 3664, FLEET back to NAVY 3912
  S3 neutral:            ALL FIVE NAVY again (teal vanishes on leave)
  S4 pointer (553,223):  RESEARCH teal 3757, others NAVY
=> THE RAIL HOVER FACE EXISTS: full-face fill swap navy(12,32,48)=pal242 ->
   teal(16,69,77)=pal150 — THE SAME hot fill as the SHAPEFRAME widget law
   (tP14/tP15) — text/icon pixels unchanged (FLEET 3912 fill px -> 3810 teal
   + ~102 text px). It FOLLOWS the pointer and CLEARS on leave. TRIGGER:
   mouse-move (XTEST motion), PRESENTATION effect. This SUPERSEDES t400 S3
   ("NO witness exists" — true then: two pinned screenshots only).

## F7 THE CORPUS TEAL IS THE SAME HOVER, AND THE CORPUS CAN'T SEE THE LEAVE
The 1672-frame corpus census (scripts/tP16HOTRAIL_hovervsel.py): teal appears
ONLY in sessions that warped-clicked a rail row (xsend click at 553,145/184/
223/262/301 = the row centres) and then left the pointer parked there. The
xsend warp does NOT deliver SDL-accepted motion (r287 law), so the game's
mouse-MOVED repaint path never fires: dbg-t330 frames 19-22 show FLEET+RESEARCH
BOTH teal (the click at y=223 painted RESEARCH hot; FLEET's cold repaint never
happened because no move event was delivered). That is WHY the corpus looks
"sticky" and the live XTEST session looks "hover". The corpus can witness
HOT-ON but can never witness LEAVE-CLEAR; the live session witnesses both.
Corpus teal census (per row, exclusive): FLEET 41, STATUS 32, RESEARCH 12,
SPECIALAB 9, RACES 8 frames; ZERO frames with two teal rows at the resolved
shift among the clean click-sessions (dbg-t330 double-teal explained above).
INTEL row (y303-333 overlapping RACES y286-316) could not be censused cleanly
and was NOT live-tested; its hover state is UNMEASURED (its STATE list "1 7"
also differs — active on map AND screen 7).

## F8 WHAT THE PORT MUST DO (and must NOT)
DO: rail rows STATUS/FLEET/RESEARCH/SPECIALAB/RACES paint fill pal-242 navy
cold, pal-150 teal when the pointer is inside the windows.txt rect (F1),
cleared on leave; text + SHAPEITEM icon unchanged; no well/frame (SHAPEFRAME
-1 — the swap is a FILL-COLOUR swap, not a SHAPEFRAME well swap, so the
tP15 mapCtl well code does NOT transfer; the colour pair does).
DO NOT: port a click-sticky selected state (the corpus stickiness is a
capture artefact of warped clicks, F7); do not touch INTEL until measured;
do not touch the NEXTTURN pair (D46 BLOCKED) or fleet rows (0xf3 law).
STATIC CHECK PENDING: the TYPE-0 paint path FUN_000317bc/FUN_00031a30
(tP14 law) with SHAPEFRAME==-1 — confirm the -1 branch fills the hot colour
rather than a well index (ghidra headless 8089).

## F9 LIVE WITNESS, ALL FIVE MAP RAIL ROWS (scripts/tP16HOTRAIL_live.py, this iteration)
Production vendor session (display :9, idle t=1086), pointer moved ONLY via
r287_vncinput RFB->XTEST (SDL-accepted motion), captures via `import -window
root` (root 800x600, game origin +80+100; live x11 output drifts colours +-1,
census tolerance L1<=6 — measured navy (8,32,49) on this channel):
  step (pointer)        STATUS   FLEET    RESEARCH SPECIALAB RACES   (teal px; navy otherwise)
  S0 neutral (200,400)  0n=3771  0n=3912  0n=3859  0n=3502   0n=3733   ALL NAVY
  S1 (553,184)          navy     TEAL 3810 navy    navy     navy
  S2 (553,145)          TEAL 3664 navy   navy      navy     navy
  S3 neutral            ALL NAVY again (leave-clears, no stickiness)
  S4 (553,223)          navy     navy    TEAL 3757 navy     navy
  S5 (553,295)          navy     navy    navy     navy     TEAL 3145 (flags eat fill px)
  S6 (553,325) Intel    NO TEAL — and no navy fill either: the Intelligence row
                       draws NO button fill on the map (its STATE list is
                       "1 7", t405 map-only law — the row area is chrome
                       texture (74,113,115)). Nothing to hover on the map.
  S8 (553,262)          SPECIALAB TEAL 3400 — EXACTLY the corpus value (F7),
                       so the corpus teal and the live hover are the SAME face.
VENDOR MEASUREMENT OF THE FACE (dbg-t330 04_entered vs 11_scr_status, STATUS
rect shift-40): changed px 3925/4929, dominant pair navy(12,32,48)->teal(16,69,77)
= 3823 px; the remaining changed px are the mouse-arrow bitmap (white/greys);
UNCHANGED 1004 px = label text + SHAPEITEM icon (white 126, icon colours).
The border row y130 is fill-coloured in BOTH states (navy 158 cold / teal 158
hot) — the fill covers the whole rect in both states.
LAW (measured, TRIGGER->PREDICATE->PRESENTATION complete):
  TRIGGER: mouse-move into the rail button rect (XTEST motion; the vendor
  repaints without any click — S1/S2/S4/S5/S8 all moved, never clicked).
  PREDICATE: the button is drawn (railActive) and the pointer is inside its
  windows.txt rect (F1). One row max (F4: zero multi-teal frames).
  PRESENTATION: fill colour pal 242 (12,32,48) -> pal 150 (16,69,77) over the
  WHOLE rect; label text and SHAPEITEM icon unchanged. Same palette pair as
  the SHAPEFRAME widget law (tP14/tP15) but a FILL swap, not a well swap
  (SHAPEFRAME -1 rows have no well).
  Intelligence on the species menu (screen 7): UNMEASURED — class transfer
  only if ported there (TYPE 0 like the four witnessed TYPE-0 rows; RACES is
  TYPE 5 and IS witnessed).

## F10 THE PORT IS SHIPPED AND WITNESSED (this iteration)
PORT: hudlayout.h kRailFillCold{12,32,48}/kRailFillHot{16,69,77} +
railHasHoverFace(b) (false ONLY for Intelligence — F9 S6) + railFillColour(b,
hot); ui.cpp rail paint leg reads SDL_GetMouseState at paint time (same
pattern as the tP14 sysview / tP15 map-ctl legs) and fills each active rail
rect with railFillColour(b, inRect(rc.rect, pt)). Label text, icon, and flags
draw unchanged on top. No click-sticky state (F7 artefact).
PINS: rewrite/tests/test_railhover_tp16hotrail.cpp — P0 fill table (values +
Intelligence exclusion), P1 game.pal idx 242/150 exact rgb, P2 geometry (each
witness poke hits exactly ONE active row; Intel inactive on map; neutral point
outside all rects), P3 wiring (paint leg text). MUTATIONS: A hot->false killed
by P3; B hot/cold swap killed by P0 (8 fails); C Intelligence-exclusion removed
killed by P0. Suite 1192/0 (was 1188/0).
PORT WITNESS: scripts/tP16HOTRAIL_witness.sh + tP16HOTRAIL_census.py
(Xvfb :98, warp-only protocol mirroring the vendor live session) CENSUS_EXIT=0,
9/9 frames: parked frames zero teal rows; each hover lights EXACTLY its own row
(FLEET 3695t/0n, STATUS 3549t, RESEARCH 3642t, SPECIALAB 3272t, RACES 3689t)
with every other row cold; the Intel exclusive band (y317-333) never goes teal
(0 px every frame). Cold counts reproduce vendor magnitudes (vendor FLEET 3912
fill px vs port 3695 — the delta is the label/icon px ratio, same law).
REMAINING UNKNOWN (row stays open, honest): the Intelligence row's hover face
on the SPECIES MENU (screen 7) — vendor unmeasured there; and the vendor map
draws NO fill for the Intel row while the port draws its normal chrome — a
separate chrome question, not a hover question.
