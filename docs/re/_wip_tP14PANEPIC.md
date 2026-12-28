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
