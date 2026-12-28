# tP14-PANEPIC — the Other^Items pane, PIXEL WITNESS for the ruling page
# (task: tP10-PANECTRLS-PLAYTEST, STATE.md NEXT 2026-12-27). Nothing here is a
# new law: the law is _wip_tP10OTHERITEMS.md F1-F11. This file records the
# PORT-SIDE PIXELS (the unseen half) and the ruling-page ask.

## F1 THE PORT'S MODE-1/MODE-4 PIXELS, MEASURED (this iteration).
Harness: /tmp/p14_shot.sh (throwaway; the durable copy of the drive steps is
tP13_playtest13_witness.sh's nav — title LOAD click (318,375) -> slot row 1
(318,61) -> `ui home star Crell at 218,263` -> star click -> state 16). Build
= HEAD 78ffafff (the Other^Items port), save = work/r1/evidence/
tp10shipcmd_repro_03.sav (Crell, day 391, species 19), Xvfb :96, xsend warp +
click. App log lines are the port's OWN instrumentation, not inference:
  ui system view Crell (state 16)
  ui sysview row0 ship art smship19 rec 1 dest 496,164 96x42 (team block 0x600)
  ui sysview row1 sphere rec 38 dest 508,234 size 71x70
  ui sysview pane -> other-items list (Other^Items 0x158f3)
  ui sysview row 0 select planet (marker)
  ui sysview pane -> object list (My^Items 0x158c0)
MODE 1 (My^Items, own star Crell), image /tmp/p14/03-system-myitems.png:
  row 0 = own ship "Red Dwarf": ship art WITH the team-colour block, race
  flag at left, pips column at right; row 1 = own colony "Crell II": sphere +
  race flag + GREEN name (pal19). Matches F7 own-row arm and F10 own-planet ink.
MODE 4 (Other^Items, same star), image /tmp/p14/04-system-otheritems.png:
  the own ship row is GONE; ONE row remains — "Crell I", the UNCOLONISED orbit.
  Pixel census of the name band (x492-570, y144-162, PIL Counter over the raw
  PNG): text pixels are pure (255,255,255) — WHITE, 61 px; the flag column
  (x470-496, y140-175) contains NO flag pixels (top colours are the black
  field + chrome ramp, no race-flag hue). That is exactly F10's uncolonised
  arm: 0x14c81 `je` skips BOTH flag and ramp, ink = 0xf white.
  Row click on that row logs `ui sysview row 0 select planet (marker)` — the
  F6 shared click arm — and My^Items restores the two-row list.
SEED LAW WITNESSED: entering own Crell seeded mode 1 (list showed own items
without any button press); the 805 button press logged and repainted.

## F2 WHAT THE PORT CANNOT SHOW BY ITSELF (why the ruling page is the ask).
Crell is the viewer's star, so mode 4 there lists UNCOLONISED orbits only — no
foreign ship row (no foreign ship is in Crell in this save) and no FOREIGN-
COLONY row (F11's per-planet gap: the port models one colony per star, so a
foreign colony inside a player star is unrepresentable). The two F10/F7 arms
that need pixels only the ORIGINAL can supply are therefore the user's to
judge: (a) a foreign SHIP row (art without team colour, flag drawn, white
name, NO pips), (b) a FOREIGN-COLONY planet row (flag drawn, name in the
race ramp 0x13+4*T18[owner], not white).

## F3 THE ORIGINAL-SIDE WITNESS STATUS (honest negative).
The only original-side list pixels in the corpus are the user's D48c witness
work/r1/evidence/windows-txt-button-labels.png: three rows (Erchamion,
Ignatz, Ichor) ALL ship rows with flag + WHITE name + pip columns — i.e. the
original's My^Items paint, which agrees with F7's own-row arm. No captured
original-side Other^Items pixel exists.
ATTEMPT LOG (this iteration): the live production dosbox (pid 1745952, mount
work/r1/game, ring 41-60, turn 1086, idle since 17:09 wall) must not be
disturbed and a second dosbox on that ring dir is forbidden (two-writer law
t266), so an original-side capture needs its own scratch copy + own ring; the
attempt and its outcome are recorded in the LANDED block, not here.

## F4 ORIGINAL-SIDE mode-4 PIXEL WITNESS (found in the t338 corpus, this
iteration). work/r1/dbg-t338-20261107-224027/ frames, original DOS game,
star Icarus (player home, Icarus I/II/III ALL colonised, no foreign ship),
frame-to-click mapping from work/r1/t338_run.out xsend lines + frame mtimes.
Button-state census = mean luminance over the two button rects (My 479,103-
548,133 / Other 557,103-626,133): unpressed fill (12,32,48) lum 50.4/44.2,
pressed fill (16,69,77) lum 66.1/64.1. List census = px over kBatListWnd body
474,142-632,394 (green name px / white name px / flag-colour px).
  12_pre (pre-click)      MY-pressed   list 912/0/498 (3 green colony rows)
  15/16 (Other click 22:44:29, +59s) OTHER-pressed, list PIXEL-IDENTICAL to
      mode 1 (diff 0 over the 158x252 list rect) -- STALE PAINT: the 805
      handler repaints the BUTTON BAR (0x1590a generic repaint call), the list
      window is NOT repainted by the press.
  21/22 (Other click 22:47:31, +67s) OTHER-pressed, list STILL identical.
  23/24 (next click 22:48:39, +58s)  OTHER-pressed, list EMPTY (diff 10805,
      census 0/0/0). THE FIRST TRUE MODE-4 PAINT AT A FULLY-OWNED STAR IS AN
      EMPTY LIST -- LOOP B = orbits you do NOT own is CONFIRMED from the
      original side (Icarus I-III owned -> nothing to show), which matches the
      port at Crell showing exactly its one uncolonised orbit (F1 above).
  25-32 (after a click inside the list body at 553,200) BOTH buttons unpressed
      (50.4/44.2), list empty -- a list-body click clears BOTH pane buttons.
  33/34 (My click 22:53:43) MY-pressed, list restored 912/0/498.
M-E REPAINT-LAG LAW (original): pressing Other^Items repaints the button bar
immediately but the list lags until the next list-window repaint (measured lag
>= 2 button presses / ~4 min in this session). The port repaints the list
synchronously on the button press. DIVERGENCE IS TIMING-ONLY (cosmetic); the
CONTENT law matches (owned orbits never appear in mode 4). The repaint trigger
that finally flushed the list in the t338 session is NOT identified (the click
at 611,118 whose btn_hdlr window record names 'Auto' rect 479,103-509,133 -- a
record that does not contain the click point; hit-test window records at that
breakpoint are unreliable). NOT PORTED (presentation timing, no state effect).
M-E MISLABEL CORRECTION (t338 evidence quality): ROWS_A w_btn/s_btn/z_btn/
i_btn at (494/533/572/611, y=118) land INSIDE the My^Items rect (479-548) and
the Other^Items rect (557-626) -- those four "gizmo category button" clicks in
the t338 A-phase were My/Other button clicks (the frames prove the button
luminance flips exactly with them). The real W/S/Z/I gizmo row is lower, under
the ship header (D48 note). Any t338 conclusion drawn from A_w_btn..A_i_btn is
about the PANE buttons, not the gizmo buttons.

## F5 PORT GAP MEASURED (this iteration): the pane buttons have NO pressed
state. Same luminance census as F4 applied to the port shots (/tmp/p14):
  03 (mode 1)   MY lum 53.4  OTHER lum 44.2
  04 (mode 4)   MY lum 53.4  OTHER lum 44.2   <- IDENTICAL: no highlight moved
The original's pressed fill is (16,69,77) lum 66.1/64.1 vs unpressed
(12,32,48) lum 50.4/44.2 (F4 census). The port's list CONTENT switches
correctly (ink census 03: green 697/white 0/flag 315 -> 04: green 310/white
61/flag 0 — the uncolonised orbit in white, no flag, exactly F10's arm) but
kSysCtl never paints a pressed face for 804/805. PRESENTATION-ONLY GAP
(EVIDENCE-ROLE: the original's pressed fill is PRESENTATION at the 0x1590a
repaint; the TRIGGER/PREDICATE/RESOLVER chain is already ported). Named seam:
"pane-button pressed face" for the tP10-SHIPCMD-L2 paint-pass row.

## F6 RULING PAGE POSTED (2026-12-27/28 session).
scripts/tP13_ruling_page.py gained Question 6 ("the Other Items list") with a
4-image pair: port Crell My/Other (/tmp/p14 shots, banked to
work/r1/d1page/img/p14/port-crell-{myitems,otheritems}.png) vs ORIGINAL Icarus
My/Other-empty (t338 frames 12_precheck/23_ewc0, banked as
orig-icarus-{myitems,other-empty}.png). Radio values uncolonised-ok /
only-foreign / look-wrong / not-yet -> POST field 'P13 other-items list ='.
Page regenerated (10309 B), served live on :8613 (HTTP 200, img/p14/* 200).
POST round-trip SELF-TESTED per tPUSH9/F7 on scratch port 8699 with
D11_DECISIONS_FILE=/tmp/rulingscratch/DECISIONS.scratch: both fields appended
verbatim, scratch server killed by PID, port verified closed (000), real
docs/DECISIONS.md untouched (0 occurrences). The ruling ANSWERS F2/F5 —
uncolonised-ok closes the content law by user witness; look-wrong reopens
F5's pressed-face seam as a fix task.

## F7 PRESSED-FACE MECHANISM MEASURED (tP14-PRESSEDFACE, 2026-12-28).
Instrument: full 42-frame census of work/r1/dbg-t338-20261107-224027/*.png
(non-_raw, 640x480 RGB) over the two pane-button rects, palette-indexed
against extracted/ascend01/data/game.pal with the vendor round(v*255/63)
conversion. Frame-by-frame (navy idx242 px / teal idx150 px per rect):

  frame            MY navy  MY teal | OT navy  OT teal
  10/11/12         1317        0    |  1476       0      (both cold)
  13/14             205     1025    |  1476       0      (MY pressed)
  15/16            1317        0    |     0    1383      (OTHER pressed)
  17/18             174     1051    |  1476       0
  19/20             203     1089    |  1476       0
  21..24           1317        0    |  0/1465/1431       (OTHER pressed)
  25..32           1317        0    |  1476       0      (BOTH cold)
  33..34, 41/42     205     1025    |  1476       0
  35/36             203     1089    |  1476       0
  37/38            1317        0    |     0    1431
  39/40,43..49     1317        0    |  1476       0

F7.1 THE PRESSED FACE IS THE WELL SWAP, NOT A DIFFERENT RECORD. Pixel-diff
of the SAME rect cold->pressed (12_precheck->15_ewc0 on the Other rect;
25_ewc0->33_ewc0 on the My rect): EVERY changed pixel is idx 242 -> idx 150
(navy (12,32,48) -> teal (16,69,77)) — 1383 px on the Other rect, 1025 px on
the My rect. NO other index changes anywhere in the rect: every other index
present cold (65,200,2,67,157,9,112,68,81,10,62,11,64,4,6,176,8,5,7,55,50 and
the green name ramp 19/18/16) is byte-identical pressed. The reverse diff
(15->25, pressed->cold) is the exact inverse map 150->242 with the same
invariant pixel set. So the vendor paints the SAME shape record through the
palette-TRANSLATION blitter with slot 242->150 — the identical mechanism
already ported for the ship-design tab hover (shipdesign.h kTabWellIdx
242 -> kTabWellHoverIdx 150, hot-paint arm 0x31a30 0x31a95..0x31ab2,
FUN_0005cf77/0x5cf96) and the sibling slot 242->80 maroon toggle-ON law
(mapchrome.h t425c). EVIDENCE-ROLE: PRESENTATION at the 0x1590a generic
repaint; TRIGGER/PREDICATE/RESOLVER already ported (tP10-OTHERITEMS).

F7.2 THE TWO RECTS ARE MUTUALLY EXCLUSIVE AND EXACTLY ONE IS WARM while a
pane mode is in force. Frames 10-49 show never both-warm, and exactly one
warm except frames 25-32 (both cold) — the both-cold window follows the
list-body click at (553,200) (F4: a list-body click clears BOTH pane
buttons), which the port already models (sysPaneMode reset, ui.cpp:4031
sets mode 1 / 4053 sets mode 4; the both-cold state has NO port analogue —
see F8 seam).

F7.3 THE WARM PIXEL COUNT IS NOT CONSTANT: MY-pressed is 1025 (13/14,33/34,
41/42) or 1089/1051 (17-20, 35/36) teal px, and OTHER-pressed 1383/1465/1431.
The variance is the DYNAMIC EMBLEM GLYPH inside the button (the My^Items
emblem shows the selected object's class — help myitem, seam S1 in
_wip_tSYSSCR1), not the well: the well area is the idx-242 pixel set, which
diffs 1:1. Cold MY has 1317 navy px, pressed 205/174/203 navy px remaining
(the emblem covers the rest).

## F8 THE TEAL FACE IS THE MOUSE-HOT FACE, NOT A PRESSED/MODE FACE (2026-12-28,
## tP14-PRESSEDFACE). F7 established the MECHANISM (same-record 242->150 well
## swap). The next question — what PREDICATE selects the warm face — was
## answered by censusing EVERY console-button rect in all 40 state-16 frames
## (10..49) of the t338 corpus against the click log (work/r1/t338_run.out
## xsend lines; frames are captured BEFORE their following click, so frame N
## shows the state produced by click N-1 and the mouse parked at click N-1's
## coordinates).
## WARM = >250 px of (16,69,77) inside the rect; cold = >250 px of (12,32,48).
##
##  frame   last click      Pass Repeat Auto  My Other ROT_L ZOOM_IN
##  10-12   (238,282)        cold cold cold cold cold  cold  cold
##  13,14   (513,118) My     cold cold cold WARM cold  cold  cold
##  15,16   (591,118) Other  cold cold cold cold WARM  cold  cold
##  17-20   (494/533,118)My  cold cold cold WARM cold  cold  cold
##  21-24   (572/611,118)Oth cold cold cold cold WARM  cold  cold
##  25-28   (553,200) list   cold cold cold cold cold  cold  cold
##  29,30   (486,418) ROT_L  cold cold cold cold cold  WARM  cold
##  31,32   (533,410) ZOOM_I cold cold cold cold cold  cold  WARM
##  33,34   (513,118) My     cold cold cold WARM cold  cold  cold
##  37,38   (611,118) Other  cold cold cold cold WARM  cold  cold
##  39,40   (553,200) list   cold cold cold cold cold  cold  cold
##  41,42   (513,118) My     cold cold cold WARM cold  cold  cold
##  43,44   (553,200) list   cold cold cold cold cold  cold  cold
##  45,46   (500,70)  Pass   WARM cold cold cold cold  cold  cold
##  47,48   (604,70)  Auto   cold cold WARM cold cold  cold  cold
##  49      (552,70)  Repeat cold WARM cold cold cold  cold  cold
##
## F8.1 THE WARM RECT IS ALWAYS THE RECT CONTAINING THE LAST CLICK POINT, and
## it CLEARS as soon as the pointer leaves. Frames 29/30 (ROT_L) -> 31/32
## (ZOOM_IN) prove it for two buttons that have NO state to display: rotate
## left and zoom in are momentary (msg 50/54, the hold-axis family — sysHold
## in the port), so no "pressed mode" can explain their warm faces; a resting
## cursor explains all 40 frames in one model. Pass->Auto->Repeat going warm
## one-at-a-time in frames 45-49 likewise rules out a cumulative state model
## (Ascendancy's Repeat is a modifier that co-operates with Auto; a state face
## would show both warm).
##
## F8.2 THE DECISIVE COUNTER-TEST FOR THE MODE MODEL: frames 25..32. The pane
## mode is still 4 (the list is EMPTY — Icarus I/II/III are all the player's,
## so mode 4 has nothing to show; mode 1 at Icarus paints 912 green px and the
## 25..32 frames do NOT), the mouse is parked OFF both pane buttons (553,200 /
## 572,418 / 486,418 / 533,410) — and BOTH pane buttons are COLD. A pane-mode
## pressed face would show Other WARM in those eight frames. It does not.
##
## F8.3 THEREFORE: the STATE.md premise for tP14-PRESSEDFACE ("draw the
## pressed face for the ACTIVE pane button, mode 1 -> 804 pressed, mode 4 ->
## 805 pressed") is REFUTED by measurement, and F4's "the original repaints
## the pressed button fill" was a MISREAD of a hover face — the t338 driver
## always parks the pointer exactly where it clicked, so hover and pressed were
## indistinguishable in the frames F4 sampled. EVIDENCE-ROLE LAW (D46) bites
## exactly here: the fill change is PRESENTATION whose TRIGGER is the pointer
## position, not the pane-mode store. Porting it keyed to sysPaneMode would
## invent a state signal the vendor does not have.
##
## F8.4 THE REAL PORT GAP (and the fix that IS licensed): the port paints NO
## hot face on any system-console button. The vendor's mechanism is the same
## one already ported for the ship-design tabs (rewrite/src/ui/shipdesign.h
## kTabWellIdx 242 -> kTabWellHoverIdx 150; hot-paint arm 0x31a30
## 0x31a95..0x31ab2, cold arm plain blit 0x31897/0x3189f, TRIGGER mouse-over
## dispatch 0x317d4 gated on DAT_0007d35e == win+0x41, translation via
## FUN_0005cf77/0x5cf96 slot [pal_base+0xf2] = 0x96 -> well idx 242 renders as
## palette 150 (16,69,77)). See F8.5 for the console-window confirmation.

## F9 THE HOT FACE IS POINTER-POSITION, NOT PRESSED STATE — FULL-RAIL CENSUS
## (tP14-PRESSEDFACE, 2026-12-28; supersedes F4's "pressed fill" reading).
All 40 state-16 frames (10..49) of work/r1/dbg-t338-20261107-224027/, every
console rect, counted (12,32,48)=navy / (16,69,77)=TEAL / (89,24,56)=maroon-ON
/ (77,60,85)=pal202. Mouse position = the last xsend click before the frame
mtime (the t338 driver parks the pointer exactly where it clicked and never
holds a button).

 frame | last click      | Pass Repeat Auto My   Other | ROT_L ROT_R ZOOM_IN TOGGRID
   12  | (238,282) list  | cold  cold  cold  cold  cold | cold  cold  cold  730maroon
   13  | (513,118) MY    | cold  cold  cold  TEAL  cold | cold  cold  cold  730maroon
   15  | (591,118) Other | cold  cold  cold  cold  TEAL | cold  cold  cold  730maroon
   17  | (494,118) MY    | cold  cold  cold  TEAL  cold | cold  cold  cold  730maroon
   19  | (533,118) MY    | cold  cold  cold  TEAL  cold | cold  cold  cold  730maroon
   21  | (572,118) Other | cold  cold  cold  cold  TEAL | cold  cold  cold  730maroon
   23  | (611,118) Other | cold  cold  cold  cold  TEAL | cold  cold  cold  730maroon
   25  | (553,200) list  | cold  cold  cold  cold  cold | cold  cold  cold  730maroon
   27  | (572,418) GRID  | cold  cold  cold  cold  cold | cold  cold  cold  660 PAL202
   29  | (486,418) ROT_L | cold  cold  cold  cold  cold | TEAL  cold  cold  730maroon
   31  | (533,410) ZOOMi | cold  cold  cold  cold  cold | cold  cold  TEAL  730maroon
   33  | (513,118) MY    | cold  cold  cold  TEAL  cold | cold  cold  cold  730maroon
   37  | (611,118) Other | cold  cold  cold  cold  TEAL | cold  cold  cold  730maroon
   39  | (553,200) list  | cold  cold  cold  cold  cold | cold  cold  cold  730maroon
   41  | (513,118) MY    | cold  cold  cold  TEAL  cold | cold  cold  cold  730maroon
   45  | (500,70)  Pass  | TEAL  cold  cold  cold  cold | cold  cold  cold  730maroon
   47  | (604,70)  Auto  | cold  cold  TEAL  cold  cold | cold  cold  cold  730maroon
   49  | (552,70)  Repeat| cold  TEAL  cold  cold  cold | cold  cold  cold  730maroon

F9.1 THE FACE FOLLOWS THE POINTER, NOT THE MODE, NOT THE PRESS. Exactly one
rect is warm in every frame and it is ALWAYS the rect containing the parked
pointer; the moment the pointer leaves (frames 25-32, 39-40, 43-44) EVERY
pane button is cold. Two facts kill the pressed/mode model:
  (a) ROT_L (msg 50) and ZOOM_IN (msg 54) go warm in frames 29/31. These are
      MOMENTARY hold-axis buttons (the port's sysHold family) with no
      displayable state at all — nothing can be "pressed" about them minutes
      after the click. A resting pointer is the only common cause.
  (b) Frames 45/47/49 warm Pass, then Auto, then Repeat, ONE AT A TIME as the
      pointer walks the row. Ascendancy's Repeat is a modifier that co-operates
      with Auto; a state face would show both warm.
  (c) The counter-case for pane MODE: frames 25..32 are still pane mode 4 (the
      list is EMPTY — Icarus I/II/III are all the player's, so mode 4 has
      nothing to list; mode 1 at Icarus paints 912 green list px and these
      frames do not) with the pointer OFF both pane buttons -> BOTH COLD. A
      mode-keyed pressed face must show Other WARM there. It does not.
  (d) xsend click leaves the button UNHELD, and the face is still warm in the
      next frame (~60 s later): the face needs the pointer, NOT a held button.
  F4's "the original repaints the pressed button fill" was therefore a MISREAD
  caused by the t338 driver parking the pointer on its click point — hover and
  press were not separable in the two frames F4 sampled. EVIDENCE-ROLE LAW
  (D46) is exactly the guard here: the fill change is PRESENTATION whose
  TRIGGER is the pointer, not the pane-mode store. The STATE.md assignment
  ("draw the pressed face for the ACTIVE pane button: mode 1 -> 804, mode 4 ->
  805") is REFUTED and must not be built.

F9.2 THE HOT PAINT IS THE 242->150 WELL SWAP ON THE SAME RECORD (no alt art).
Byte-diff of the same rect cold->hot with the list content held IDENTICAL
(12_precheck -> 13_ewc0, both 912 green list px): 1127 of 2170 px change and
EVERY change is (12,32,48) idx242 -> (16,69,77) idx150 (1025 px) plus 102 px
of glyph re-ink (242 -> 0/8/11/7/13/15 — the emblem's own anti-alias set);
every OTHER index in the rect is byte-identical. hot->hot across an
intervening mode switch (13 -> 33, same mode 1) is 0 px changed. Other rect
12 -> 15 (cold->hot): 1383 px 242->150, 0 px of any other change class.
Other hot->hot 15 -> 37: only the 102-px emblem re-inks (36+22+15+15+9+8...).
MECHANISM = the already-ported generic widget hot arm: TRIGGER mouse-over
dispatch 0x317d4 (gate DAT_0007d35e == [win+0x41]), PRESENTATION 0x31a30's
else-arm = remap blit FUN_0005cf77/0x5cf96 through the STEADY slot
[pal_base+0xf2] = 0x96 so well idx 242 renders as palette 150; cold arm
FUN_000317bc = plain blit FUN_0005caac. Full chain in
docs/re/_wip_t631SHIPBUILD2R2.md F5 (ship-design tabs). THE CONSOLE ROWS ARE
THE SAME WIDGET FAMILY, now witnessed: My^Items(k7), Other^Items(k9),
Pass(k16), Auto(k18), Repeat(k17), BATROTLEFT(k1), BATZOOMIN(k3) all go
242->150 under the pointer.
  WITNESS FOR THE STATE-BUTTON HOT ARM: TOGGRID (TYPE 25, BUTTONSTATE 1) is
  maroon idx80 (89,24,56) 730 px in every frame whose pointer is elsewhere,
  and in frames 27/28 — the only frames with the pointer inside its rect
  (572,418) — it is (77,60,85) = game.pal idx 202 (0xca) 660 px. That is
  0x31a30's `[win+0xab] == -1` arm: remap with [pal_base+0xf2] = 0xca, i.e.
  ON+hover = 242->202. First LIVE pixel witness for that arm (t631SHIPBUILD2R2
  F5 had it from the decompile only). Cold+ON = 242->80 (t425c, already ported
  as kToggleWellOnIdx). OFF+hover is UNWITNESSED (both toggles were ON in this
  session); the code's else-arm says 242->150 — ported as such, NAMED SEAM.
  UNWITNESSED RECTS: ABANDON (TYPE 31), RECENTER, BATROTRIGHT, BATZOOMOUT,
  TOGELEV were never hovered in any capture corpus (a scan of every 640x480
  PNG under work/r1/ for teal in those rects returns ZERO frames). They are
  ported on the generic vtable mechanism, not on a per-button witness.

F9.3 HOT FACE IS THE FRAME RECORD SWAPPED, THE CONTENT OVERLAY IS NOT. The
Other button is the single-record case: k9 covers the whole 70x31 rect, cold
navy 1476 px -> hot navy 0 px (full swap). The My button is the tSYSSCR-1
composite (k9 frame at rect, k7 content at bbox (3,1)): cold navy 1317 (of
which 911 inside the k7 bbox), hot navy 205 — all 205 INSIDE the k7 bbox,
and the count varies 205/174/203 across hot frames while the list content is
identical. So the frame swaps fully and something inside the k7 bbox keeps
~200 navy px: the dynamic My^Items EMBLEM glyph (tSYSSCR-1 seam S1 — the
emblem shows the selected object's class, which the port does not model). The
port's hot composite (k9 swapped + k7 plain) therefore lands within the
emblem seam, not within a mechanism error.

F9.4 PORT GAP + FIX SCOPE (what this iteration builds): the port paints NO hot
face on ANY system-console button — ui.cpp blitFace() always calls plain
blitShape (or the 242->80 toggle swap). The fix is the vendor's own law:
  hot = pointer inside the control's rect AND the control is painted
        -> SHAPEFRAME record via blitShapePalSwap(242 -> 150)
        -> toggle (TYPE 25) when ON: 242 -> 202 (F9.2 witness)
  cold = today's plain blit / 242->80 toggle swap (unchanged)
NOT ported: any mode-keyed pressed face (refuted, F9.1), and the vendor's
list-repaint lag (F4, timing-only).

## F10 PORT + LIVE WITNESS (tP14-HOTFACE, shipped this iteration).
PORT (rewrite/src/ui/ui.cpp system-console paint leg + ui/sysview.h constants):
  kSysCtlWellHotIdx = 150 (navy 242 -> teal (16,69,77)) and
  kSysCtlWellOnHotIdx = 202 ((77,60,85), the TYPE-25 ON+hover arm).
  blitFace() now picks the well from the POINTER (SDL_GetMouseState read at
  paint time, the same idiom the ship-design tab leg uses) and always calls
  blitShapePalSwap (from == to is exactly blitShape, so the cold path is
  byte-unchanged by construction): toggle-ON hot -> 202, toggle-ON cold -> 80,
  non-toggle hot -> 150, else 242->242. The wide-row composite's k9 FRAME blit
  takes the same swap (F9.3). The predicate is the pointer ONLY — sysPaneMode
  appears nowhere in the hot-face path (pin P3 asserts its absence).
WITNESS (scripts/tP14HOTFACE_witness.sh + tP14HOTFACE_census.py, scratch save
copy of work/r1/evidence/tp10shipcmd_repro_03.sav, Xvfb :97, WARP-ONLY steps so
the pane mode never leaves 1 — the log shows one "ui system view Crell" line
and zero pane-change lines, which is what makes this a clean hover witness):
  census PASS — exactly ONE console rect is hot per frame, always the hovered
  one, and ALL are cold with the pointer parked at (300,300):
    01-off None | 02 MyItems | 03 Other | 04 RotLeft | 05 ZoomIn |
    06 TogGrid(HOT=purple) | 07 TogElev(HOT=purple) | 08 Pass | 09-off None |
    10 Other. CENSUS_EXIT=0.
  PORT vs VENDOR well-pixel counts (same rects, same palette):
    Other^Items 70x31  cold navy PORT 1476 = VENDOR 1476 EXACT
                     hot  teal PORT 1476,  VENDOR 1383  (delta 93 px)
    My^Items    cold navy PORT 1167, VENDOR 1317; hot teal PORT 1167, VENDOR 1025
    TogGrid ON  cold maroon PORT 730 = VENDOR 730 EXACT; hot purple PORT 730,
                     VENDOR 660 (delta 70 px)
    RotLeft     cold navy PORT 293 = VENDOR 293 EXACT; hot teal PORT 293,
                     VENDOR 269 (delta 24 px)
  THE DELTAS ARE ATTRIBUTED, NOT HAND-WAVED: the vendor's cold->hot diff puts
  its non-teal changed pixels in a box AT THE CLICK POINT — Other rect
  590,117..601,132 for the (591,118) click, RotLeft 486,417..493,432 for
  (486,418) — the 102-px white/black mouse-arrow bitmap, the same residual
  t631SHIPBUILD2R2 F4 measured on the design tabs ("residual = mouse arrow
  only, 0 px outside its box"). The PORT draws a real hardware cursor, so the
  arrow is not composited into the button face and its hot well covers the
  whole face. COLD counts match EXACTLY on three rects, which is the part the
  port controls.
  My^Items' cold 1167 vs vendor 1317 is the pre-existing tSYSSCR-1 seam S1
  (the dynamic emblem glyph the port does not model), NOT a hot-face delta —
  it is present cold in both, and the hot/cold RATIO behaviour matches.
MUTATION TEST: deleting the hot-arm selection (forcing
`well = on ? kToggleWellOnIdx : kToggleWellIdx`) fails BOTH the unit pins (2
failures in test_hotface_tp14hotface.cpp) AND the live witness (7 of the 9
hover frames lose the hot face, CENSUS_EXIT=1), then restores clean at 1184
tests / 0 failed. The pins bite.
PINS (rewrite/tests/test_hotface_tp14hotface.cpp, 3 tests): P1 the three well
indices are what game.pal says (242->(12,32,48), 150->(16,69,77), 202->
(77,60,85), 80->(89,24,56)); P2 geometry — the painted control sets are
mutually exclusive (W/S/Z/I lie inside the My/Other spans and the two sets are
painted in opposite detail modes), so at most one control can be hot: the
vendor's one-warm-rect census falls out of the geometry, no mode test needed;
P3 wiring — the paint leg reads the pointer and swaps the well, and
`sysPaneMode` does NOT appear in the hot-face path (the refuted premise stays
out of the code).
NAMED SEAMS LEFT OPEN: (a) TYPE-25 toggle OFF + hover is UNWITNESSED — both
toggles were ON for the entire t338 session, so only the ON arms (cold 80 /
hot 202) have pixel evidence; the port uses 242->150 for OFF+hover per
0x31a30's else-arm, which is an [inferred] reading of code with no pixel
witness. (b) ABANDON, RECENTER, BATROTRIGHT, BATZOOMOUT, TOGELEV were never
hovered in ANY capture corpus (a scan of every 640x480 PNG under work/r1/ for
teal in those rects returns zero frames) — ported on the generic vtable
mechanism, not on a per-button witness. (c) the vendor's list-repaint LAG
(F4/earlier) stays NOT ported (timing-only, no state effect).

## F11 THE TOGGLE-OFF COLD WELL, CORROBORATED (same iteration).
The t338 session has both system-view toggles ON, so OFF+hover has no witness
there. The strategic-map refcap (docs/assets/refcap/original-strategic-map.png,
png = screen + 40 per refcap.md S1, the same mapping
scripts/t425c_toggle_state_law.py uses) supplies the OFF side: TOGEMPIRE
(BUTTONSTATE 0) reads navy idx 242 705 px with ZERO teal/purple, while the
three ON toggles read maroon idx 80 (707/708/638 px). So the toggle cold well
is 242 when OFF and 80 when ON — exactly the port's cold path, unchanged by
this work. OFF+hover (242 -> 150 teal) remains [inferred] from 0x31a30's
else-arm: the same function whose ON arm (242 -> 202) IS witnessed in t338
frames 27/28. Named seam, not a measurement.

## F12 NEGATIVE CONTROL, LOGGED (same iteration). A sweep of every 640x480 PNG
## under work/r1/ (8316 files) for teal inside the STRATEGIC-MAP toggle rects
## found two hits (r1size-20261012-040859/shot-08.png and -033341/shot-08.png,
## TOGLANES-region teal 247/230 px). BOTH ARE FALSE POSITIVES: vision read of
## the frame shows the GALAXY-SIZE SELECTION screen (Star Density / Species /
## Atmosphere / Player Colour buttons along its bottom edge), not the
## strategic map — the same x/y window lands on that screen's own teal button
## chrome. Recorded so a future sweep does not mistake it for an OFF-toggle+
## hover witness. Net result stands: NO capture anywhere holds a strategic-map
## toggle under the pointer, so F9.2's OFF+hover arm stays [inferred].
