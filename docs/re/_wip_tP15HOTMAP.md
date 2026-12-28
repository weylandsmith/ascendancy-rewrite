# tP15-HOTFACE-MAP — the strategic-map control row's hot face (task
# tP15-HOTFACE-MAP, 2026-12-28). Law source: docs/re/_wip_tP14PANEPIC.md
# F7..F12 (the generic widget paint pair FUN_000317bc cold / FUN_00031a30 hot,
# dispatched by the mouse-over test at 0x317d4 — a WIDGET-class law, not a
# system-console law). This file records the MAP-ROW evidence.

## F13 THE CENSUS OF THE CORPUS FOR A MAP-ROW HOVER (instrument
scripts/tP15HOTMAP_sweep.py, 4241 640x480 PNGs under work/r1/).
Swept the four map toggle rects (windows.txt ln342-400: TOGLANES 479,403-509,433
TOGEMPIRE 518,403-548,433 TOGSHIPS 557,403-587,433 TOGCOLONIES 596,403-626,433)
for BOTH hot colours — teal idx150 (16,69,77) = the else-arm, and purple idx202
(77,60,85) = the `[win+0xab] == -1` arm — because the three default-ON toggles
render their well as idx80 maroon when cold, so a hovered ON toggle is PURPLE
and a hovered OFF toggle is TEAL. 31 raw hits.
THE DISCRIMINATOR (a hit is worthless until the SCREEN is identified, because
the system view's BatModeWnd row BATROTLEFT/BATROTRIGHT/BATZOOMIN/BATZOOMOUT/
TOGGRID/TOGELEV occupies the SAME y403..433 band — F12's trap): in the system
view the map-TOGLANES rect (479..509) is covered by BATROTLEFT (479,403-493,433)
+ BATROTRIGHT (494,403-509,433), whose wells total 601 px, while on the MAP
screen it is the single full TOGLANES face — 707 px of well. Measured well-fill
of that rect per hit frame: 26 hits read 601 or 0 (system view / the galaxy-size
chooser), 4 read 601 (t338 frames 27/28/29/31 — the SYSTEM-VIEW session, whose
hovered controls are BATROTLEFT/BATZOOMIN/TOGGRID, already recorded in
_wip_tP14PANEPIC F9), and exactly ONE reads 707:
    work/r1/dbg-t434b-a1-20261120-034442/10_ships_screen.png
Corroborating screen class for that frame: the TURNCOUNT panel interior
(windows.txt TURNCOUNT ln521, rect 474,7-632,43) reads 56 LED-green sampled px
there versus 0 in every system-view hit frame. SO: the corpus holds exactly one
map-screen frame with a toggle under the pointer, and F14 measures it.

## F14 DIRECT WITNESS: A MAP TOGGLE UNDER THE POINTER (t434b frame 10).
session.log of that run: `03:46:31 xsend ['click','572','418']` — inside
TOGSHIPS' rect (557,403-587,433) — then a 20 s census window, then the frame.
Measured (scripts/tP15HOTMAP_sweep.py per-rect counts, 961-px rects):

  frame                TOGLANES      TOGEMPIRE    TOGSHIPS      TOGCOLONIES
  09_map_baseline   maroon 707    navy 705     maroon 708     maroon 638
  10_ships_screen   maroon 707    navy 705     TEAL 637       maroon 638

  * The ONLY rect that changed is TOGSHIPS (frame diff: 1018 px total, of which
    739 inside TOGSHIPS' rect and 279 in the field at x<470; the field delta is
    the ship-marker greens 35/33/24 px going to 0 — the SHIPS LAYER turned off,
    so the click was consumed as a toggle and the button's state changed).
  * The mouse arrow (pure white 255,255,255) appears INSIDE the TOGSHIPS rect in
    frame 10 at bbox (573,421)-(577,425) — 15 px — and ZERO white px in that
    band in frame 09. So the pointer was resting on the face when it painted
    teal. TRIGGER = pointer position, PRESENTATION = the well swap. Exactly the
    tP14-HOTFACE law, now on a map-row widget.
  * The change is (89,24,56) -> (16,69,77) on 637 px: the ON-cold maroon well
    (idx 80) is replaced by the HOT colour idx 150, and the remaining ~70 px of
    the 961-px rect are the arrow's black/white/grey edge pixels — the same
    arrow residual t631SHIPBUILD2R2 F4 and tP14-HOTFACE F10 measured.
  * CAVEAT, stated plainly: this frame's hot colour is 150 while the toggle's
    pre-click state was ON, and the t338 system-view TOGGRID witness (F9.2)
    showed ON+hover = 202. The two are consistent only if the click had already
    cleared the layer state at paint time (the field diff says it had: the ship
    markers are gone in the same frame). So F14 proves "the hovered toggle's
    well renders the hot index, and the hot index for a toggle whose state is
    OFF is 150"; the ON+hover = 202 arm on the MAP row stays a CLASS transfer
    from the system-view TOGGRID witness (same TYPE 25, same vtable arm), not a
    map-row witness. The port's live witness (F17) measures BOTH arms on its own
    frames, which is the strongest evidence available without a new capture.

## F15 THE OFF+HOVER ARM IS NOW WITNESSED (this closes F9.2/F11's named seam).
Frame 10's TOGSHIPS is the OFF state (the click toggled it off and the ship
markers vanished), and its cold face is NAVY idx242 — measured independently by
F11 (TOGEMPIRE, BUTTONSTATE 0, un-hovered, in
docs/assets/refcap/original-strategic-map.png: navy idx242 705 px, zero
teal/purple) and again here in BOTH t434b frames (TOGEMPIRE navy 705, pointer
elsewhere). Therefore the teal in frame 10 is NOT the OFF face: it is the hot
face of an OFF toggle. So:
    cold ON  -> well renders idx 80 maroon   (t425c, 900/900 px, + F11, + F14)
    cold OFF -> well renders idx 242 navy    (t425c + F11 + F14)
    hot  ON  -> well renders idx 202 purple  (t338 frames 27/28 TOGGRID, F9.2)
    hot  OFF -> well renders idx 150 teal    (F14 — NEW, direct witness)
The 0x31a30 else-arm that F9.2/F11 had to mark `[inferred]` is now measured.
The port's rule needs no change of shape, only of extension (it already uses
150 for OFF+hover on the system console) — and the map row, which had NO hover
arm at all, takes the same rule with a real witness behind it.

## F16 THE MAP ROW'S OWN TYPE-0/TYPE-25 SPLIT (windows.txt, read this iteration)
ROTRIGHT ln223 / ROTLEFT ln240 / ROTUP ln257 / ROTDOWN ln274 / ZOOMOUT ln291 /
ZOOMIN ln308 / CENTERHOLO ln325 are TYPE 0 with NO BUTTONSTATE line; TOGLANES
ln342 / TOGEMPIRE ln360 / TOGSHIPS ln378 / TOGCOLONIES ln396 are TYPE 25 with
BUTTONSTATE 1/0/1/1; and NEXTTURN ln540 (TYPE 0, no BUTTONSTATE, rect
474,52-548,82, SHAPEFRAME 65) and NEXTTURNCONT ln557 (TYPE **25**, BUTTONSTATE
0, rect 557,52-632,82, SHAPEFRAME 66) are the rail's own pair. So the port's
hot arm for the map row must be: TYPE 25 + layer ON -> 202, everything else hot
-> 150. NEXTTURNCONT being TYPE 25 with BUTTONSTATE 0 means it takes the 150 arm
until its continue-turn state is set ([win+0xab] == -1) — the port has no model
of that state, so it paints 150; NAMED SEAM, do not invent a state.
WITNESS STATUS for the map row's OTHER controls: no capture frame anywhere in
the corpus holds a spin/zoom control, NEXTTURN or NEXTTURNCONT on the MAP screen
under the pointer. The sweep's 136 raw teal/purple hits in those rects are all
system-view frames (the system console's Pass/Repeat/Auto row at y55..85 sits
inside the NEXTTURN/NEXTTURNCONT rects, and the system view's own art fills the
CENTERHOLO rect) — F12's same-coordinate trap again, recorded so a future sweep
does not mistake them for map witnesses. Their hot faces are therefore a CLASS
transfer from the witnessed rows (t338 frames 29/31 BATROTLEFT/BATZOOMIN TYPE 0
-> teal; F14 TOGSHIPS TYPE 25 OFF -> teal), not a direct witness.

## F17 PORT + LIVE WITNESS (this iteration; census CENSUS_EXIT=0)
PORT (rewrite/src/ui/ui.cpp map-cluster leg, rewrite/src/ui/mapchrome.h):
  kMapCtlWellHotIdx = 150 / kMapCtlWellOnHotIdx = 202 (same generic widget arm
  as sysview.h kSysCtlWellHotIdx/kSysCtlWellOnHotIdx — asserted equal by pin P1
  so the two surfaces of one widget law can never drift apart).
  The map-cluster paint leg now reads the pointer at paint time (the same idiom
  as the system-console leg and the ship-design tab leg) and blits EVERY
  SHAPEFRAME through blitShapePalSwap: TYPE-25 toggle ON+hover -> 202,
  TYPE-25 toggle OFF+hover -> 150, TYPE-0 hot -> 150, cold -> 242->242 (exactly
  blitShape, so the cold path is byte-unchanged by construction). RACECONTROLS
  (TYPE 3, SHAPEFRAME 19, ln216) is NOT a button and gets no hot arm.
WITNESS scripts/tP15HOTMAP_witness.sh + scripts/tP15HOTMAP_census.py — WARP-only
steps (no clicks, so no layer state changes) over the four layer toggles and
three spin/zoom controls plus two pointer-parked frames, asserting (a) exactly
one control hot per frame and it is the hovered one, (b) a default-ON toggle
goes PURPLE idx202 while the default-OFF TOGEMPIRE goes TEAL idx150, (c) nothing
is hot with the pointer parked. RESULT (all 9 frames, CENSUS_EXIT=0):
    01-off None | 02 TogLanes HOTp 706 | 03 TogEmpire HOTt 705 |
    04 TogShips HOTp 708 | 05 TogColonies HOTp 638 | 06 RotLeft HOTt |
    07 ZoomIn HOTt | 08 CenterHolo HOTt | 09-off-again None
PORT vs VENDOR well-pixel counts, same rects, same palette:
    cold  TOGLANES 707 = vendor 707 EXACT; TOGEMPIRE 705 = 705 EXACT;
          TOGSHIPS 708 = 708 EXACT; TOGCOLONIES 638 = 638 EXACT
          (the vendor's cold counts are t434b f09, and they equal the t425c
          900/900-px refcap fit numbers)
    hot   TOGSHIPS: port 708 purple (its layer still ON in the port's witness)
          vs vendor 637 teal (its layer had just been toggled OFF, and the
          vendor's 961-px rect also holds ~70 px of mouse-arrow black/white/
          grey that the port does not composite into the face — the same arrow
          residual tP14-HOTFACE F10 measured at 93/70/24 px). The port's OFF
          hover is the directly-witnessed case and measures 705 teal on
          TOGEMPIRE, the only OFF toggle.
PINS rewrite/tests/test_maphotface_tp15hotmap.cpp: P1 the four well indices are
what game.pal says and the map pair == the console pair; P2 geometry/state — the
TYPE-25 subset is exactly the enum tail from TogLanes, the default states are
the windows.txt BUTTONSTATE values 1/0/1/1 (so the census can predict which
face a hover must show), and the eleven rects overlap only on documented
one-pixel shared edges that mapCtlFor resolves to exactly one control; P3
wiring — the leg reads SDL_GetMouseState at paint time, routes every control
(including the seven TYPE-0 ones) through blitShapePalSwap, and no mode/screen
state enters the hot predicate.
MUTATION TEST (three mutants, each restored after; the first run exposed a weak
pin and that is recorded too):
  A — hot arms deleted (well = isToggle&&on ? 80 : 242): 3 unit failures in
      test_maphotface_tp15hotmap AND the live census fails 7 of 9 frames
      (every hover frame loses the hot face), CENSUS_EXIT=1.
  D — the two hot indices swapped (150 <-> 202): 3 failures in the new P0
      well-table pin (the four cells are pinned as values, not as text).
  C — `hot` forced false with the constants still referenced through a
      `(void)inRect(...)` decoy: this PASSED the original P3 text pin (a
      substring grep cannot tell a live predicate from a dead one — a real
      weakness, reported honestly). Fixed by moving the law into
      mapCtlWellIdx() (pin P0 pins all four (state,hot) cells as values) and by
      tightening P3 to the exact assignment text
      `const bool hot = inRect(mc.rect, Pt{hfmx, hfmy});`. Re-run: C now fails
      P3 (1 failure) and the live census (7 of 9 frames lose the hot face).
  Restored clean: 1188 tests, 0 skipped, 0 failed.

## F18 CENSUS OF THE REMAINING PAINTED BUTTON SURFACES (no porting, just named).
Enumerated from windows.txt (every record with a SHAPEFRAME, grouped by
PARENT/TYPE) against the port's paint legs:
  HAS THE HOT ARM: the system console (tP14-HOTFACE, ui.cpp blitFace leg);
    the ship-design tabs (t631-SHIPBUILD2-R2, kTabWellHoverIdx 150);
    the strategic-map COSMOSWnd control row ROTLEFT..TOGCOLONIES (THIS
    iteration, kMapCtl's 11 controls only — NOT the NEXTTURN pair, see (b)).
  NO HOT ARM, NAMED, NOT PORTED (each needs its own witness before porting —
  D46: the widget vtable argument is strong but a witness is what closes):
   (a) RACECONTROLS strip (COSMOSWnd TYPE 3 SHAPEFRAME 19 ln216, 474,442-632,472)
       and its seven RACE<N>CONTROL sub-rects — TYPE 3, not 0/25: the vendor's
       TYPE-3 vtable is a different one, so the 242->150 arm is NOT transferable
       by class. The port paints the strip's own face (t425b) with no hot arm.
   (b) NEXTTURN (TYPE 0, SHAPEFRAME 65) + NEXTTURNCONT (TYPE **25**, BS 0,
       SHAPEFRAME 66) — the rail's round-advance pair. The port paints both
       faces with no hot arm. WITNESS STATUS: the t338 corpus has teal in those
       rects (frames 45/47 NEXTTURN 790 teal px, 47/48 NEXTTURNCONT 767 teal px)
       but those frames are SYSTEM-VIEW frames where the console's Pass/Auto row
       sits inside the same rects — the F12/F16 same-coordinate trap. So the
       NEXTTURN-pair hot face is UNWITNESSED on the map screen; and
       NEXTTURNCONT's own TYPE-25 state bit ([win+0xab]) has no port model, so
       porting it would need a state decision, not just a colour. Round-advance
       BEHAVIOUR stays D46-BLOCKED (TRIGGER UNKNOWN, writer 0x21a82 has zero
       call edges) — that is behaviour, not paint, but it is why this row should
       be measured as one flow rather than painted piecemeal.
   (c) The rail buttons (RACES/RESEARCH/FLEET/STATUS/SPECIALAB/Intelligence,
       TYPE 0/5/6, SHAPEFRAME -1 — no SHAPEFRAME at all, drawn from sidebarIcon
       art + text). No SHAPEFRAME means the 242->150 well swap does not apply
       verbatim; the vendor's rail-button hot face (if any) is a different
       mechanism. UNMEASURED — the rail is the largest remaining unpainted-by-
       this-law surface and the next census should start there.
   (d) Fleet-list rows: DIFFERENT law (the 0xf3 hover-ink law,
       docs/re/flowmap-fleetlist.md R1). Do NOT re-port as a well swap.
   (e) The ABANDON button (BatModeWnd TYPE 31, SHAPEFRAME 8) — tP14-HOTFACE F9.2
       already names it as never hovered in any corpus; TYPE 31 is a third
       vtable, so it is not covered by the 0/25 rule either.
