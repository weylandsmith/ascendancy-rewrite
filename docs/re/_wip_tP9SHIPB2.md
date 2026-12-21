# tP9-SHIPBUILD-B2 (2026-12-20) — the design screen's MIDDLE-TOP box shows the
# SELECTED device (art + name). Vendor law MEASURED; port paints nothing there.

Assignment (STATE.md NEXT ACTION, queue Q6 B2): user ruling 2026-12-20
"The currently-selected device should be shown (text and art) in the middle
top box". Ledger row OQ-SHIPBUILD2 / OQ-P9-SHIPBUILD B2. Witness
scratchpad/t688-shipbuilder-rewrite-vs-original.png.

## W0 — SITTING CHECK

live-timeline.jsonl last 3 MB: turn 1086 only (wall 21:49..22:09, autosave
ring turning). NO new sitting, so scripts/r1_t85g_sitting.py is not owed and
the assigned task stands.

## W1 — THE WITNESS MEASURED (which box, which half)

Composite scratchpad/t688-shipbuilder-rewrite-vs-original.png is 1540x583;
the cyan frame columns put the LEFT (rewrite) half at x 0..773 (scale
774/640 = 1.2094) and the RIGHT (original) half at x 784..1539 (756/640 =
1.18125); vertical scale 583/480 = 1.2146. Measuring the vendor's
middle-top box rect (see W2) guest {315,7}..{476,105} in both halves:

    LEFT  (rewrite):  mean RGB [16.5 17.1 24.8]  bright px   252/22848  teal 1
    RIGHT (original): mean RGB [26.1 44.6 59.5]  bright px  3020/22134  teal 51

i.e. the rewrite's box is EMPTY background; the original's holds a teal well
+ icon + a white name line. B2 REPRODUCES at the named rect. (For contrast the
same census on the right rail GIZLIST 485,86-632,471 is bright in BOTH halves —
16775 vs 12143 — so the rail already works and is not the defect.)

## W2 — THE VENDOR LAW, MEASURED (scripts/tSHIPYARD2_disasm.py
## RANGE="0x4e900 0x4ea70" start 0x4e940; work/ascend_restored.bin, linear ==
## file offset per OQ-008). Block 0x4e940..0x4ea3c of the SHIPDESSCREEN paint
## FUN_0004e6fc, class table 0x88ac4 slot3 (tSHIPYARD-2 F6). EVIDENCE ROLES:

TRIGGER  — [win+0xbb] = the selected gizmo id (tSHIPYARD-3 F8). Writer chain
           in flight below (W4).
PREDICATE 0x4e95d `cmp byte [win+0xbb],0xff / je 0x4ea3c` — with NO gizmo
           selected the whole box body is skipped (frame only). This is the
           ONLY gate on the leg: there is no dirty-flag test here (contrast
           the drydock leg at 0x4ea3f which gates on [win+0xc1]). So the box
           repaints on EVERY design-screen paint pass.
PRESENTATION (in order, all inside the same rect struct at [ebp+0x32]):
  0x4e940  rect := {surface 0x484f8, win+0xc, win+0x8, win+0x10, win+0x14}
           (the window rect) — call 0x55208 (clip-in).
  0x4e96a  rect := {0x484f8, X0=0x13b, Y0=7, X1=0x1dc, +0x10=0x69}
           = guest {315,7}..{476,105}.  <-- THE MIDDLE-TOP BOX.
  0x4e983  push 0xf2; call 0x5e940  -> FILL the rect with palette 0xf2.
           0xf2 is the same dialog-fill palette the port already uses for the
           notice/ability popups (ui.cpp ~7845 "palette 0xf2").
  0x4e9a0  arg = (X1-X0)>>1 = (0x1dc-0x13b)>>1 = 80, plus the constant 0x3a=58.
  0x4e9b0  record = [win+0xb8] >> 0x18  == byte [win+0xbb] = THE SELECTED
           GIZMO ID (same field the ghost icon uses, tSHIPYARD-4c F3).
  0x4e9c3  eax = 0x9f10c (shape cache), dx = [ebp+0x7a] = WORD [0x6fd7c] =
           28 = GIZMOS.SHP (the same lib as the grid icons, tSHIPYARD-4b) ->
           call 0x1fc34 (cache fetch; extra args 80/58 = the box half-extents
           the fetch centres within).
  0x4e9da  call 0x5caac (struct, payload, record, arg4, arg5) — the SAME blit
           idiom as tSHIPYARD-4c F5 (dest = struct.x0 + arg4 + bbox.L,
           struct.y0 + arg5 + bbox.T; clip = the rect). So the icon anchor is
           guest (315+80, 7+58) = (395, 65), CLIPPED to the box.
  0x4e9e2  five movsd copy the rect struct into 0x7d38a — the TEXT CONTEXT's
           rect (text object 0x7d382, rect field +8) — so the name line is
           laid out INSIDE THE SAME BOX (centred by the text helper).
  0x4e9e7  eax = ([win+0xb8]>>0x18) * 0x6a + 0x7650c -> THE GIZMO TABLE ROW
           of the selected gizmo (stride 0x6a = 106 = the gizmos.txt record
           stride, table base 0x7650c; name at row+0 — the same table the cost
           sum reads at +0x46, tSHIPYARD-6 F2).
  0x4e9fc  push 0x280c = pool index 0x280c = the format string "%s"
           (verified literal at file offset 0x82bb0+0x280c = 0x853bc).
  0x4ea05  call 0x76c79 (sprintf) -> buf [ebp-0x72] = the gizmo NAME.
  0x4ea0d  call 0x2fb38 (the window text-draw helper, text object eax=0x7d382,
           edx=ebx=3, stack args 0x42, colour 0xf3, 0xff, 0) -> DRAW THE NAME
           centred in the box in palette 0xf3.
  0x4ea37  call 0x55240 (restore the window clip).
  0x4ea3c  falls into the drydock leg (0x4e940's block ENDS by flowing into
           the viewport predicate — paint order: grid, NAME BOX, drydock).

So the vendor's middle-top box = {fill 0xf2} + {gizmos.shp icon of the
selected gizmo centred at (395,65)} + {the gizmo's NAME from the gizmo table,
centred, palette 0xf3}, and NOTHING ELSE (no stats, no cost, no class name).

## W3 — WINDOWS.TXT CORROBORATION

extracted/ascend00/windows.txt ln 867 SHIPDESSCREEN = TYPE 8 rect
7,114-476,472; its children are GIZLIST 485,86-632,471 (SHAPEFRAME 7) and the
eight category buttons 485,7-632,76. NO window record covers 315,7-476,105 —
the middle-top box is CODE-DRAWN inside the parent window, which is exactly
what the 0x4e96a rect says. It is therefore NOT a GIZLIST child and must not
be painted as part of the rail.

## W4 — TRIGGER CHAIN (COMPLETE, reusing tSHIPYARD-3 F8/F9, no re-derivation)

TRIGGER: the rail's SELECT-CHANGE message 0x1c01 -> handler 0x4ddaf writes
`byte [win+0xbb] = [gizlist + idx*8 + 0xcb]` (accessor 0x32f34) when the value
CHANGES, then repaints via class slot +c (docs/re/_wip_tSHIPYARD3.md F8/F9 —
banked there, cited not re-derived). The rail CLICK msg 0x1c02 (0x4dde5) does
NOT write the field. The CATEGORY buttons (msg 50..55/57 -> 0x4e5e4) reset
[win+0xbb] to 0xff and then AUTO-SELECT the rail's first row when the rail is
non-empty (`WORD [[win+0xc5]+0x8c7] != 0`), and the window-open msg 1 arm
0x4dfb8 opens on CATEGORY 4 = ENERGY when nothing was selected. So the box is
non-empty on open whenever the ENERGY rail has a research-available row.
PREDICATE: 0x4e95d `[win+0xbb] == 0xff -> skip the WHOLE box body` (fill, icon
and name alike — with no selection the box shows only the backdrop art).
PRESENTATION: W2. No state mutation anywhere on the leg.

## W5 — THE NAME STRING SOURCE AND THE TEXT CALL

0x4e9e7 `eax = ([win+0xb8]>>0x18) * 0x6a + 0x7650c` -> push eax -> push 0x280c
("%s", verified literal at file 0x853bc) -> sprintf -> THE GIZMO TABLE ROW'S
+0 FIELD IS THE NAME POINTER (runtime table base 0x7650c, stride 0x6a = 106;
the same table the cost law reads at +0x46 == 0x7650c+0x46, tSHIPYARD-6 F2).
tSHIPYARD-3 F8's "table at 0x7653e stride 0x6a, entry[+0] == category" is the
SAME table with the base taken 0x32 further in (0x7653e - 0x7650c = 0x32), so
category is row+0x32 and the name is row+0x00 — no contradiction, and the port
already models the name as campaign gizmoAt(id)->name.
The draw call 0x4ea0d..0x4ea2a: eax = 0x7d382 (THE SMALL-FONT TEXT OBJECT —
distinct from the readout's 0x7d3a2 big-font object at 0x4ec75; the B2 text
measures 8 px tall on the witness = smfont h=8 per fnt.md, the readout 11 px =
bigfont), edx = 3, ebx = 3, ecx = the sprintf buffer, stack args
(0x42, 0xf3, 0xff, 0). PEN = 0xf3 (0x2fb96..0x2fb9d stores the low byte of
stack arg2 into [surface+0xf3]) = game.pal[0xf3] = (63,63,63)x4 = WHITE; the
witness's text ink is (186,191,196)/(153,162,168) = white blended at the
composite's 1.18 scale. NO FILL from the text call: flags 0x42 has bit7 clear,
and 0x2fb52..0x2fb57 skips the fill leg on bit7 clear — the box's 0xf2 fill
comes ONLY from the explicit 0x4e983 call.

## W6 — GEOMETRY VERIFIED AGAINST THE WITNESS (the anchor law is right)

Calibration correction FIRST: the right half's frame edge puts my naive
guest-x mapping 4.3 px low (the fill run at guest y=100 begins at x 310.7
where the static rect says the fill begins at 315), so every right-half guest
x below carries +4.3. With that correction, in the ORIGINAL half:
  BOX FILL  colour (12,32,48) == game.pal[0xf2] (3,8,12)x4 EXACTLY — the
            static `push 0xf2; call 0x5e940` at 0x4e983 confirmed by pixel.
  ICON      measured ink bbox guest x 362.8..431.4, y 30.8..79.4 (68.6 x 48.6).
            PREDICTED from the static law for the witness's gizmo: the label
            reads "Subatomic Scoop" = gizmos.txt row 28, whose gizmos.shp
            record 28 header quad is L=-33 T=-33 R=34 B=15 (68x49 px), and the
            anchor law (rect.x0 + ((x1-x0)>>1), rect.y0 + 58) = (315+80, 7+58)
            = (395, 65) predicts ink x 362..429, y 32..80. MEASURED vs
            PREDICTED: x 362.8..431.4 (centre 397.1 vs 395), y 30.8..79.4
            (centre 58.8 vs 56) — agrees within the +-2 px the composite's
            1.18 scale allows, and the SIZE agrees to 0.6 px (68.6x48.6 vs
            68x49). THE ANCHOR LAW IS CONFIRMED: dest = (315+80+bbox.L,
            7+58+bbox.T), clipped to the rect.
  NAME      measured ink bbox guest x 356.9..438.1 (centre 397.5), y 13.1..20.5
            = 8 px tall (smfont). Box centre x = (315+476)/2 = 395.5, so the
            name IS horizontally centred on the box (397.5 vs 395.5) and sits
            at the TOP of the box (top y ~13 = box y0 + 6), NOT vertically
            centred (the icon is: measured centre y 58.8 vs box centre 56).
  TEXT PLACEMENT — CLOSED BY THE FLAG CENSUS + THE tSTYLEBLOCK CALIBRATION
  (the earlier "residue" note is RESOLVED, not carried): the full flag-bit
  census of 0x2fb38 (scripts/tSHIPYARD2_disasm.py over 0x2fb38..0x2fe20) is
  `and al,` IMM 0x80 (0x2fb52 fill, again 0x2fdb3), 0x10 (0x2fc59 right-align
  x = ebx - w), 0x1 (0x2fc71 CENTRE), 0x4 (0x2fc95), 0x8 (0x2fcd5), 0x2
  (0x2fce2), 0x20 (0x2fcef). BIT 0x40 IS NEVER TESTED anywhere in the function,
  so the B2 site's flags 0x42 = 0x2 | 0x40 exercises EXACTLY the same legs as
  the tSTYLEBLOCK readout call's flags 0x2. Both sites also pass the SAME
  register args: ebx = 3 (0x4ea1c here, 0x4ec66 there) and the same rect
  struct shape {handle, x0, y0, x1, y1} copied by 5 movsd into the text object
  (+8). tSTYLEBLOCK measured the readout's placement against a native witness:
  x = x0 + (x1-x0-w)/2 CENTRE, y = box y0 + 3 (ink rows 10..20 = bigfont h=11
  at y0+3, work/screens/t253/design2_defenses_game.png, +-1 px). Applying the
  SAME law to the B2 rect {315,7,476,105} predicts ink top = 7+3 = 10; the
  witness's B2 text ink measures 9.4..16.8 after calibration (7.4 px tall =
  smfont h=8 at y=10) and its centre x 397.5 vs the box centre 395.5 — agrees
  within the +-2 px calibration error of the composite. THE B2 NAME LINE IS
  THEREFORE: small font (0x7d382, h=8), pen 0xf3, x = 315 + (161 - w)/2,
  y = 10. No residue.
  CALIBRATION METHOD (so the +-2 px is auditable, not hand-waved): the right
  half's own frame columns at img x 565/750 map to guest 476/632 (windows.txt
  SHIPDESSCREEN X1 = 476, GIZLIST X1 = 632) giving scale 1.18590 + 0.5 offset,
  and the box fill's own run at guest y=100 spans naive 310.7..474.1 against
  the static x0/x1 = 315/476 — the two agree that the naive 756/640 map is
  ~4.3 px low in x and ~3.7 px low in y, which is the correction applied to
  every witness number above.
  ICON ANCHOR (the same measurement): record 28's bbox quad is L=-33 T=-33
  R=34 B=15 (68x49) and the static anchor law (0x4e9a0 arg4 = (x1-x0)>>1 = 80,
  0x4e9ab arg5 = 0x3a = 58, 0x5caac adds struct+4/+8 = the rect corner)
  predicts ink x 362..429 y 32..80; measured (corrected) x 362.8..431.4
  y 30.8..79.4 — centre (397.1, 55.1) vs predicted (395.5, 56). The competing
  "rect-centred" hypothesis predicts the same centre for THIS record (its bbox
  is near-symmetric), so the witness does not discriminate x0+80 from the rect
  centre; the STATIC law is primary and is what the port implements. Clip:
  census of all 76 gizmos.shp records — the widest is 70x52 (rec 20, L=-34
  T=-36), so dest 361..430 x 29..80 is inside the box for EVERY record; the
  0x5caac clip never bites in practice but is implemented anyway.

## W7 — WHAT THE PORT DOES TODAY (the defect)

rewrite/src/ui/ui.cpp paints the design screen's grid (0x4e7cd leg), the
drydock viewport (0x4ea3f leg) and the readout, but has NO code for the
0x4e940..0x4ea3c box: no 0xf2 fill of {315,7,476,105}, no selected-gizmo
icon, no name line. designSelGizmo (ui.cpp:290) already exists and is written
by the rail's row click (ui.cpp:1948) — the TRIGGER exists, only the
PRESENTATION is missing. Witness census of that rect in the composite
(W1): rewrite side mean [16.5 17.1 24.8] with 252 bright px (its own dark
panel + frame), original side mean [26.1 44.6 59.5] with 3020 bright px.

## W8 — PORT (this iteration)

rewrite/src/ui/shipdesign.h gains the law block (kSelDeviceBox {0x13b,7,0x1dc,
0x69}, kSelDeviceIconDx 80, kSelDeviceIconDy 0x3a, selDeviceNameX,
kSelDeviceNameY = y0+3, kSelDeviceFillPal 0xf2). rewrite/src/ui/ui.cpp paints
the leg BETWEEN the hull-grid loop and the drydock leg — the vendor's own
order (grid 0x4e7cd..0x4e93b, this leg 0x4e940..0x4ea3c, drydock 0x4ea3f):
predicate designSelGizmo >= 0 (the [win+0xbb] != 0xff gate), fill the box with
chromePaletteArgb(0xf2), clip to the box, blit gizmos.shp record
designSelGizmo at (x0+80+bbox.left, y0+58+bbox.top) via the existing blitShape,
then txt.draw the gizmo name on the SMALL face (txt.width(nm,false)) centred
at selDeviceNameX, y0+3, pen chromePaletteArgb(0xf3). The trigger already
exists port-side: designSelGizmo (ui.cpp:290) is written by designAutoSelect()
(the 0x4e5e4 auto-select-first-row law, already ported) and by the rail row
click at ui.cpp:1948 — B2 was PRESENTATION-ONLY, no state change.
PINS rewrite/tests/test_seldevice_tp9shipb2.cpp (rect, anchor, the A/B/C
hypothesis coincidence stated honestly, the name-centring values, the fill
palette, plus a source-anchor wiring pin that the leg sits between the grid
and the drydock legs and clips to the box). Suite 1082/0; MUTATION-CAUGHT
(kSelDeviceIconDy 0x3a->0x50 -> 4 pin failures; disabling the whole paint leg
-> the wiring pin fails; both restored, 1082/0).

COORDINATE-SPACE NOTE (checked because it could have hidden the box): the
box rect's y 7..105 lies ABOVE the SHIPDESSCREEN windows.txt rect (7,114..
476,472), yet the witness shows it drawn — so the paint's coordinates are
SCREEN-absolute and the window's windows.txt Y0 is not the paint clip. The
category buttons (windows.txt y 7..76) and the GIZLIST (y 86..471) are in the
same space, which corroborates it: every SHIPDESSCREEN child sits above the
parent's stated Y0.

RESIDUES LEFT OPEN (named, not guessed): (a) the icon-anchor hypothesis is
under-determined by THIS witness (W6) — any gizmo whose bbox is asymmetric in
y discriminates A from B/C; the static immediates are primary. (b) The
0x2fb38 flag bit 0x40 is never tested anywhere in the function (census
0x80/0x10/0x1/0x4/0x8/2/0x20), so the placement legs the B2 call exercises are
the same ones the already-calibrated readout call exercises with flags 0x2 —
the placement law borrows that calibration rather than deriving 0x40. CLIP: the leg is bracketed by 0x55208 (set) at 0x4e940 and 0x55240 (restore).
0x55208 is a VALIDATED CLIP SETTER, not a plain rect copy: it loads two words
[eax+0x3006] / [eax+0x300a], calls 0x5b732, and on `eax == -1` reports an
assertion via 0x2a428 (file id 0x4ab, line 0x2cf0) — i.e. an empty clip
intersection is a hard error for the vendor. WHAT RECT IT INSTALLS IS NOT
DERIVED here (the caller's arg registers at 0x4e940 are not traced), so the
port's choice is a CONSERVATIVE READING, not a measured law: it clips the icon
and the name to the BOX. That is observationally identical for every one of the
76 gizmos.shp records (max bbox 70x52, record 20 L=-34 T=-36, which at anchor
(395,65) lands 361..430 x 29..80 — inside the box), and it is the only
behaviour the single witness can see. NAMED, NOT CLOSED.


