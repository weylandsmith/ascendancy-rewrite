# tP10-FONTS WIP — "Fonts are too small" (playtest-10 General note 1)

Started 2026-12-25. Inputs: scratchpad/t728-rewrite-vs-original-frame-around-
buttons-and-text-too-small.png (1291x485, user-supplied rewrite-vs-original
composite, planet-square popup screen), docs/re/fnt.md, docs/re/typography.md,
docs/re/ui-runtime.md S-popup pitch.

## F1 THE COMPOSITE IS A 1:1 PAIR — the complaint is NOT window scale [verified]
Both halves are the same pixel scale, so every ratio below is scale-free.
Evidence (scripts/tP10FONTS_measure.py, ink census on the composite; seam at
x=642/643 — column std 0.38/0.40 vs >=5.3 elsewhere, i.e. a flat gutter):
  - popup interior band y250..320 x200..450: LEFT black(0,0,0) 7803 px /
    (12,12,16) 4879 / (12,12,12) 3582 / (40,20,32) 615; RIGHT 7785 / 4892 /
    3583 / 615 — the SAME interior in px counts (<=0.2% diff), so the two
    panels are the same size in pixels.
  - popup left bevel column x=153 (LEFT) vs x=155 (RIGHT): 2 px offset, no
    scale factor. Button band y=355: well edges 153/320/386/540 (LEFT) vs
    155/322/386/541 (RIGHT).
  => the 512x384 WM-scale issue (t394, fixed by applyLogicalSize ui.cpp:109)
     is NOT this complaint. Cause (b) SCALE/BLIT is REFUTED for this witness.

## F2 THE MEASUREMENT: the port draws the 8-row face where the vendor draws
## the 10-row BIG face — cause (a) FACE SELECTION [verified, 4 runs]
Ink rows/cols measured on the two halves (lum>600 threshold), against the
decoded .fnt faces (extracted/ascend01/data/{smfont,bigfont}.fnt, h=8/11,
advance==width, fnt.md):

  text run                 LEFT(port)        RIGHT(vendor)   smfont   bigfont
  "White Square" title     rows 168..175=8   154..164=11     w60      w67
                           cols 292..351=60  290..356=67
  "White squares are ..."  rows 225..235=11  214..224=11     w267     w282
   (body, multi-glyph row;  cols 188..511=324 183..464=282    (267+space)
    LEFT's 241..243 tail is the vendor-paint 'p' descender row group)
  "Build" button label     rows 352..358=7   349..358=10     w20      w23
                           cols 232..251=20  232..254=23
  "Cancel" button label    rows 352..358=7   349..358=10     w30      w33
                           cols 387..416=30  387..419=33
  "No Project" box (top-   rows 22..29=8     22..32=11       w51      w57
   right current-project)  cols 524..574=51  523..579=57

  LEFT ink widths match smfont EXACTLY on all four runs (60/20/30/51);
  RIGHT ink widths match bigfont EXACTLY on all four runs (67/23/33/57).
  LEFT cap heights 7-8 rows = smfont (cap ink rows 0..6, fnt.md S1);
  RIGHT cap heights 10 rows + 1 descender row = bigfont (caps 0..9,
  descenders 3..10).
  => LEFT is the port's smfont at 1:1; RIGHT is the vendor's big face at 1:1.
     The face CHOICE is the defect. Not a blit scale, not a window scale.

## F3 The LEFT half is an OLD port capture (chrome pre-tP9-POPUPCHROME) —
## the TEXT finding survives it [verified]
Button band colour census: LEFT carries (150,130,110) 307 px (the invented
outline tP9-POPUPCHROME DELETED) and ink (235,235,235) = the old kText pen;
RIGHT carries (255,255,255) 125 px ink and NO (150,130,110) — the vendor
chrome (fill 0xf2 (12,32,48) both sides, which the port now matches). So the
composite's rewrite half predates tP9-POPUPCHROME. The FACE finding is
independent of chrome: the current port still draws these runs `false`
(smfont) — ui.cpp popup/box sites below — so the text defect is live.

## F4 The vendor popup face and bigfont agree in METRICS [verified pixel-wise,
## [inferred] identity]
docs/re/layout.h S-LINE PITCH LAW (0x2fc42 `add eax,2`: pitch = faceH+2) + the
measured popup pitch 12 => vendor popup faceH = 10 = bigfont's CAP height.
The popup family draws through a .shp font record (0x1fc34(0x9f10c, lib 7,
rec WORD[0x6fd52+race*2])) which is UNDECODED (named seam since tP9-POPUPCHROME
residual (b)). What is measured here is stronger than the height law: the
vendor's per-string ink SPANS equal bigfont's spans exactly on four
independent strings, so drawing bigfont reproduces the vendor's pixels at
these sites. EVIDENCE-ROLE: PRESENTATION only (paint path), no state mutation.

## F5 Port sites still on the small face (txt.draw(..., false, ...))
grep of rewrite/src/ui/*.cpp: 14 `false` sites vs 8 `true`. Sites this
witness covers: the planet-square popup (title/body/Build/Cancel) and the
current-project box ("No Project" / project name). Other `false` sites are
NOT covered by a vendor witness and stay as-is (see F6).

## F6 PIXEL-FIT PROOF (the decisive measurement, scripts run inline 2026-12-25)
Method: render each candidate face (.fnt, advance==width) for the exact string,
slide it over the measured ink mask (lum>600) at the exact ink-row band, take
IoU. Face height must equal the band height, so sm(8)/big(11) compete only in
their own band. Results (IoU of the BEST offset):
  "White Square"  LEFT 8-row band: sm 1.000 | RIGHT 11-row band: big 1.000
  "White squares are ordinary habitable surface squares."
                  LEFT: sm 1.000 (inter 563/union 563) | RIGHT: big 1.000
                  (inter 712/union 712) — the FULL body string, 56 glyphs,
                  pixel-exact on both faces.
  "Build"         LEFT sm 1.000 | RIGHT big 1.000
  "Cancel"        LEFT sm 1.000 | RIGHT big 1.000
  "No Project"    LEFT sm 1.000 | RIGHT big 1.000
Near-miss offsets score <=0.44 (wrong row band kills IoU), so 1.000 is not a
threshold artifact. CONCLUSION [verified]: the vendor draws EVERY text run of
the planet-square popup AND the current-project box with the 11-row BIG face
(the .fnt bigfont's pixel-exact metrics); the port draws all of them with the
8-row smfont. Cause (a) FACE SELECTION confirmed; cause (b) SCALE refuted at
this witness (chrome is 1:1 both halves, F1).
Honest scope: this witness covers the planet-square popup (title/body/Build/
Cancel) and the current-project box ("No Project"). Other `false` sites in
the port are NOT witnessed here and stay smfont until witnessed.

## F7 THE PORT SITES (this witness's surfaces)
- planet-square popup text: ui.cpp ~6068-6090 (`planetPopup` loop, title band
  pr.y0+34, body pr.y0+91, pitch kPopupLinePitch=12, popupCentreX) — draws
  `false` (smfont) for title AND body.
- current-project box: the "No Project"/project-name painter (projbox lines
  via ui.cpp; tSHIPYARD-6-style readout at ui.cpp:8197 draws `true` for the
  shipyard name box — that site is already big).
- ability popup ui.cpp ~8500-8520 also draws title+body `false` at the same
  popup-family law (0x2fb38 flags bit1, help.txt pos anchors). The popup
  FAMILY law is what F6 witnesses: every popup-family run the vendor draws
  big. Port pitch 12 = faceH+2 with faceH=10 == bigfont cap height (layout.h
  LINE PITCH LAW 0x2fc42) — the pitch law itself was evidence the popup face
  was 10 rows, NOT smfont's 8; F6 is the pixel proof.

## F8 BUTTON-WELL GEOMETRY (same witness, column x=240 through the Build well)
LEFT (old port capture) and RIGHT (vendor) button-well column 330..379:
well fill (12,32,48) spans rows 341..370 (LEFT, incl. its invented
(150,130,110) outline rows 341/371) vs 341..371 (RIGHT). The port's
popupButtonRects y band 337..367 + fill is ALREADY vendor-exact at this
witness (the well geometry agrees). Ink: LEFT cap rows 352..358 (sm, 7 rows
+desc 358); RIGHT ink rows 349..358 (big caps 349..357, 'd' descender 358).
=> vendor label draw-TOP = well y0(337) + 12 (ink top 349 = draw-top for the
big face, caps begin cell row 0, typography.md S1). The port's current
b.y0+11 (sm draw top 351 -> ink 352) keeps the same INK TOP with the big face
when draw y = b.y0+12. MEASURED LAW: big face, label y = well y0 + 12.
Popup frame rows at x=200: LEFT bright bevels 112/113+125/126 (port frame),
RIGHT 112..114+125..127 (vendor, 1px thicker bevel = the help.shp frame art).
Popup TOP edge agrees between halves -> the two halves are anchor-comparable.
ANCHOR DISCIPLINE: smfont caps AND bigfont caps both begin at CELL ROW 0
(fnt.md S1), so flipping the face PRESERVES every existing draw-TOP anchor.
This witness measures the FACE (F6, IoU 1.000), not the anchors — the
existing cited anchors (title frameTop+44, body frameTop+101) stay. The old
LEFT capture's title ink at 168 predates tPOPUPLAYOUT-1's anchor move, so it
cannot re-arbitrate them (the ±3 bevel-definition ambiguity in "frameTop"
here is NOT resolved by this witness — named residue).

## F9 PORT CHANGE (this iteration) — SUPERSEDED BY F12 for the y offsets
Face flips false->true (smfont->bigfont, the pixel-exact vendor face F6) at:
  1. planet-square popup title+body loop (ui.cpp planetPopup draw, ~6084)
  2. planet popup button labels (ui.cpp ~6124): face true AND y b.y0+11 ->
     b.y0+12 (F8 measured ink-top law; well band 337..367 unchanged)
  3. current-project box lines 1+2 (ui.cpp ~5176/5189 "No Project" etc):
     draw y pb.y0+10 already matches the vendor ink top 22 (box top 12 +
     caps-at-row-0 law); only the face flips.
  4. ability popup title/body/charge-line (ui.cpp ~8501..8530) — SAME popup
     family (0x2fb38 flags-bit1 painter, layout.h pitch law); the F6 proof is
     a property of that painter's face, not of this one string. NAMED
     RESIDUE: no direct vendor witness of the ability popup's face yet.
NOT touched (no vendor witness, stay smfont): system-view header name rows
(7506/7548/7550 — test_sysheader_tsysscr10 PINS the false at 7548), cosmos
readout 4688, event-list 4988/5014, research pane 6636, sys hover 7416/G2
8064, shipbuilder labels 8583/8806, load list 757, intro wells 986/1038.

## F10 PITCH WITNESS AT SCALE 1.0 (the banked t298 notice popup, scale 1.0)
work/r1/t298-run2-swallowed-popup/_raw_11_popup.png (800x600 raw, guest =
img-(80,100), the tP9-POPUPCHROME witness — ALREADY ON DISK, no capture run):
white-ink row groups (thr sum>600) in the body band: ink tops guest y 250,
263, 289; bands 250..260 (11 rows), 263..272 (10), 289..299 (11).
LINE PITCH = 13 (250->263) and 26 = 2x13 (paragraph break). The band heights
10-11 rows = BIGFONT (caps 0..9 + descenders 3..10), NOT smfont's 8.
Button label ink rows 345..354 = 10 rows = big caps (banked note already
recorded "ink height 10 (the popup .shp face)" — the .shp popup face and
bigfont agree at 10-11 rows; F6 proves bigfont's GLYPHS are pixel-exact).
CONSEQUENCE for the 0x2fc42 law pitch = faceH + 2: with faceH=11 the law
gives 13, and the scale-1.0 witness MEASURES 13. The banked kPopupLinePitch
= 12 came from the 512x398 refcap ("10 capture rows / 0.829 = 12.06") — a
SCALE-CONVERTED measurement; at 0.8-0.83 scale a true 13 reads 10.4-10.8
rows, i.e. the 12.06 reading cannot distinguish 12 from 13. THE SCALE-1.0
WITNESS WINS: pitch 13.
ALSO FROM THIS WITNESS: notice body ink top 250 = win.y0(120)+130 = help.txt
`pos 120` + the +10 content inset — the tP9-POPUPCHROME NAMED SEAM ("dialog
BODY ink sits at win.y0+130 vs the port's +120") is CLOSED by this witness.
And button-label ink top 345 = band y0(337)+8 with big caps (row 0): the
port's notice-button y0+8 anchor is ALREADY the vendor law once the face is
big (it was 3px low while drawing sm caps at +8... no: sm caps also start at
row 0, so +8 was right for the ink TOP all along; the face fix does not move
it). The PLANET popup button label (t728 RIGHT, scale 1.0): ink 349..358 =
band 337+12 -> that family's label draw y = b.y0+12 (port had +11 sm).

## F11 PORT CHANGES MADE (tP10-FONTS)
Face flip false->true (smfont->bigfont) + anchor fixes at the WITNESSED
popup-family sites only (D46: no extrapolation to unwitnessed sites):
  1. planet-square popup title/body (ui.cpp planetPopup loop) — F6 IoU 1.000;
     wrap width lambda switched to the big face too (wrap must match draw).
  2. planet popup button labels: face true + y b.y0+11 -> b.y0+12 (F10
     t728-RIGHT ink top 349 = band 337+12).
  3. current-project box line1 y pb.y0+10 -> pb.y0+14 + face true (F6/F10:
     "No Project" vendor ink top 22 = PLBUILD rect y0 8 + 14, big caps row 0;
     the +10 was the F7 labelled CHOICE, now MEASURED). line2 keeps its
     cited 0x50/0x19 anchors, face flips.
  4. ability popup title/body/charge-line: face true (SAME 0x2fb38 painter
     family; anchors untouched — NAMED RESIDUE: no direct ability-popup
     pixel witness).
  5. notice (EVENTWIN) body: face true + ly nw.y0+120 -> +130 (F10 ink-top
     witness; closes the tP9-POPUPCHROME named seam). Notice button label:
     face true, y0+8 UNCHANGED (already the measured ink-top law).
  6. kPopupLinePitch 12 -> 13 (F10; law 0x2fc42 pitch=faceH+2 with faceH=11
     MEASURED; pin test_poplayout updated 12->13 with the witness cited).
  7. research pane centred() lambda: face true — the VENDOR pane was already
     WITNESSED bigfont at 0.00 mismatch/char (docs/re/_wip_tP9RSHOVERETA_Q12
     .md W2, DP-tile decode "Current Project" y134 / "(37 days)" y232, pitch
     13) — the tP9Q12B residual "the port's pane face is smfont where the
     vendor's was bigfont" is CLOSED by this flip. NOTE the tP9Q12B port-side
     witness SCRIPT decoded the port render with the sm face band y168..176;
     after this flip that script's band must move to y168..178 (not a gate
     pin; noted for whoever re-runs it).
NOT touched (unwitnessed face, stay smfont, named as follow-up): sys header
7506/7548/7550 (tsysscr10 PINS 7548 false), sys hover 7354/7358, cosmos
readout 4688, status detail 4988/5014, rr label 7416, G2 label 8064, ability
button labels 8583, ship-name edit 8806, load list 757, intro wells
986/1038. typography.md S2 ("every TEXTITEM face field renders BIG") makes
big the prior for these, but strict-close says measure per surface first.

## F12 CAPTURE-OFFSET CORRECTION TO F8/F9 (do the arithmetic in GUEST coords)
The t728 composite carries a +4 px y OFFSET (both halves' screen top-chrome
bevels sit at img rows 4..5, so guest y = img y - 4; x offset 0 — both halves
show the popup frame outer edge at img 111 = guest 107). Re-derived in guest
coords:
  - button label ink img 349..358 = GUEST 345..354 = band y0 337 + 8 —
    EXACTLY the banked t298 scale-1.0 witness (ink top 345 = 337+8, tP9-
    POPUPCHROME). F8's "draw y = y0+12" is WITHDRAWN; the law is INK TOP =
    band y0 + 8, big caps at cell row 0 -> draw y = y0 + 8 (the port's
    b.y0+11 sm draw put ink at +11, 3 px LOW — now also fixed).
  - "No Project" ink img 22..32 = GUEST 18..28 = PLBUILD y0 8 + 10: the
    port's pb.y0+10 anchor is ALREADY vendor-exact; F9's "+14" is WITHDRAWN,
    face flip only (big caps start cell row 0 like sm, so ink tops are
    face-invariant — the t728 title/body anchors need NO change either).
  - title ink guest 150..160 (11 rows, big) = frame outer 107 + 43..53:
    consistent with the cited title law frameTop+44 within the +-2 bevel
    ambiguity; body ink guest 210..220 vs cited frameTop+101 = 208 (+2,
    same bevel ambiguity, refcap law kept).
