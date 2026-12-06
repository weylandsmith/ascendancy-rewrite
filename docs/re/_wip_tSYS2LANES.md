# tSYS2-LANES — D43 item 4: STAR LANES + RED ENEMY LINKS (WIP)

## Assignment
Vendor draws star lanes as the two DIAGONAL yellow streaks in the t338
system-view field (F3: left (141,177)->(145,265), right (397,219)->(393,278))
plus RED enemy links; the port draws NEITHER. Re the endpoint law, the
ds:0x89324 mask read-vs-visible contradiction, the colour selector, then port.

## SITTING CHECK (first act)
live-timeline.jsonl tail = turn 1086 (== ring banked max), ZERO `USER:` lines
in the last 4 MB. No new sitting -> r1_t85g_sitting.py not owed, assignment
stood.

## F1 (READ, work/r331_disasm.txt) — THE LANE ENDPOINT LAW IS THE ENDPOINT
## STARS' OWN XYZ, NOT THE CACHED FLOATS IN THE LANE RECORD.
Lane item kind 1 is drawn by FUN_000284bc arm 0x285fa:
  0x285fa mov ebp,[esi]          ; esi = item (stride 0x15), [esi] = lane rec
  0x28603 mov eax,[ebp+0x0]      ; lane rec +0 = ENDPOINT STAR RECORD A
  0x2860d add eax,0x8  -> call 0x53324   ; project starA+8 (the f32[3] xyz)
  0x28619 mov eax,[ebp+0x4]      ; lane rec +4 = ENDPOINT STAR RECORD B
  0x28623 add eax,0x8  -> call 0x53324   ; project starB+8
  0x28684..0x286e8 0x53374 x2 (pinhole, zoom wnd+0x102, origin wnd+0x574/576)
  0x286ed..0x28715 screen x1,y1,x2,y2 -> item+3/+5/+7/+9 (packed 16-bit pairs)
  depth item+0xd = depthA + depthB times ds:0xfd4 (0x28719..0x2873a)
=> THE CACHED f32 PAIRS AT LANE REC +8..+0x10 / +0x14..+0x1c (the +-1845
   "exact negations" of tSYS2SUN F5) ARE NOT READ BY THE DRAW PATH. The
   tSYS2SUN "lane endpoint cached-float space is NOT the strategic xyz space"
   seam DISSOLVES: endpoints = the two endpoint stars' strategic xyz at
   record+8 (the same triple the kind-0 star arm projects at 0x2854f). The
   cached pair is some other consumer's scratch (writer hunt: F4).
   DEPTH = (depthA+depthB)*ds:0xfd4 — a lane's depth is the SUM of its
   endpoints' depths, which is what feeds the colour band (F2).

## F2 (READ, 0x29bb0..0x29c95 renderer 0x29788 kind-1 arm) — LANE COLOUR LAW.
Dispatch 0x2982f on item kind: <1 -> 0x29e71 (kind 0 star), ==1 -> 0x29bb0
(LANE), ==2 -> 0x29cc6 (kind 2). Colour = last arg to line-drawer 0x5bf71
(0x29cb9, args item+4, x1,y1,x2,y2, 0, colour).
DEPTH BAND c (0..7) from d = (int)(item+0xd depth float + ds:0x105e):
  d > 220 -> 0 ; > 147 -> 1 ; > 73 -> 2 ; > 0 -> 3 ; > -73 -> 4 ;
  > -147 -> 5 ; > -220 -> 6 ; else 7   (0x29bd5..0x29c2f)
PALETTE INDEX (0x29c2f..0x29c92), obj = the window/display-list object:
  obj+0x58a == -1 AND lane WORD[+0x21] != 0
      -> idx = (c>>1) + 0x10 + 4*BYTE[0x12e18 + 0x1ee*viewerRace]
         (the VIEWER RACE COLOUR RAMP base — same 4-per-race ramp family as
          the header emblem ink 0x13+4*T18[owner], tSYSSCR-10)
  obj+0x58a == -1 AND lane WORD[+0x21] == 0
      -> idx = 0x30 + c            (neutral ramp, full 8 bands)
  obj+0x58a NOT -1 (i.e. 0 or other)
      -> idx = 0x68 + c
  OVERRIDE (last, wins) obj+0x58a == 0 AND BYTE[lane+0x23] & 1
      -> idx = 0x70 + (c>>1)
Then 0x5bf71(item+4, x1,y1,x2,y2, 0, idx).
OPEN: what obj+0x58a is in the state-16 system view (writers 0x26e03 = 0,
0x27b41, 0x29308), and which branch produced the t338 yellow. pal144 is
0x90 — NONE of 0x10/0x30/0x68/0x70 bands reach it, so either the streaks in
the capture come from another path or the palette ramp mapping needs
measuring. MEASURE THE CAPTURE PIXEL INDICES (F3) before believing either.

## F3 (MEASURED 56.sav + capture pixels, scripts/tSYS2lanes_probe1.py) —
## THE MASK CONTRADICTION IS THE DOUBLE-OFFSET TRAP; THE RED-LINK BRANCH IS
## THE 0x70 RAMP.
- MASK RESOLVED: tSYS2SUN read ds:0x89324 at B+0x82bb0+0x89324 — the exact
  double-offset ships.md L9 warns about (image 0x89324 IS payload/data-seg
  0x6774). THE CORRECT READ (B+0x82bb0+0x6774) OF 56.sav = 0x01 (race-0
  viewer), and it ADMITS 49/58 LANES INCLUDING ALL THREE ICARUS LANES
  (rec0 Vega<->Icarus mask 0x03, rec22 Pulveran 0x01, rec33 Willy 0x01).
  Read-vs-visible contradiction GONE — no new law needed, the t194/t195
  viewer-mask law stands.
- CACHED-FLOAT LAW SETTLED (58/58): the +8..+0x1c pairs are EXACT negations
  of each other in EVERY record, |c| 2096..2200 (roughly constant radius),
  NOT equal to either endpoint star's xyz and NOT (A-B). They are a
  direction x fixed-length pair, UNUSED BY THE DRAW PATH (0x285fa reads
  [lane+0]+8 / [lane+4]+8 = the STAR records). Writer of the cached pair
  stays a named seam (not needed for the port: the drawer ignores them).
- PIXEL MEASUREMENT (10_state16_screen.png, exact game.pal match): the two
  diagonal streaks are PURE palette 144 (211,255,8) — the SAME index as the
  planet/sun stalks — 1px wide, left x141@y155 -> x145@y265, right
  x397@y219 -> x393@y278. AT EACH BOTTOM END the adjacent px are palette
  0x6d (105,154,203) — INSIDE the 0x68+c blue ramp at c=5 (band d in
  (-147,-73]) — i.e. the lane-drawer's own colour family appears at the
  streak ENDS while the streak body is pal144. Two-drawer explanation
  (lane line blue-ramp + a pal144 overlay) is the working hypothesis; the
  kind-0/other-arm split of who paints pal144 on the streak body is NOT yet
  pinned (named seam G1).
- GEOMETRY HONESTY: under the F9 ground-plane camera the two streaks do NOT
  pass through the sun foot (236,322) and do not match star-endpoint or
  cached-float projections (probe2: best lane-chord fit err >= 141 px). The
  F9 law is a GROUND-PLANE inverse, not the full 3D pinhole (0x53324 takes
  the f32[3] point + zoom wnd+0x102 + origin wnd+0x574/576; lane endpoints
  are 3D with z +-30..+-675). The static endpoint law stands (endpoints =
  the endpoint STARS' xyz triples); the full 3D system-camera fit is NAMED
  SEAM G2 — the port projects through its OWN systemCam per the task text.
- RED-LINK BRANCH (static): 0x29c81 `test BYTE [lane+0x23],0x1` with
  obj+0x58a==0 (init default, 0x26e03) -> colour 0x70+(c>>1) = the RED ramp
  pal 112..115 (72,0,0)-(141,0,0) — THE "red enemy links" family. Non-red
  default = 0x68+c blue ramp; w21!=0 && obj+0x58a==-1 -> 0x10+4*raceColour+
  (c>>1) race ramp. lane+0x21 is set to 1 by the lane loader 0x24397 and
  cleared 0x2525e; +0x23 census in 56.sav: SEE F4.

## F4 (READ 0x2446c..0x24829 + 0x4cbfd/0x4cc0e + 0x29bb0 census) — THE
## RED-LINK FLAG IS lane+0x23 BIT 0; WRITERS FOUND.
- lane+0x23 WRITERS (whole-image grep): 0x247f7 `or BYTE [esi+0x23],0x1`
  (SET) inside fn 0x2446c: iterates star records [eax+0x30701] stride 0x19e
  (count [eax+0x32dd1]), per-ship nearest-star search (loop over the star's
  ship list [esi+0x190], squared-distance 0x76da0 against the ship's parent
  star 0x21ad8(starA,ship-parent-star)); on a FOUND lane 0x21ad8(esi,edi)
  sets +0x23 |= 1 AND or's BYTE [starA+0x18]|=1 + [starB+0x18]|=1. CLEAR
  pair 0x4cbfd `and +0x23, ~2` + 0x4cc0e `or +0x23, 2` (bit-1 bookkeeping,
  fn at 0x4cb.. = the event-loop consumer; 0x440a6 or-bl 0x2 is a DIFFERENT
  +0x23 (race-row context)). SEMANTICS: bit0 SET while a ship transits/
  occupies the lane's systems (the "activity" flag the red ramp keys on);
  the exact clear trigger (turn tick vs event) = named seam G3.
- COLOUR LAW CENSUS IN THE CAPTURE (probe3, palette 6->8-bit scale (v<<2)|
  (v>>4) — EXACT 307200/307200 px match, the *255//63 scale was WRONG by 1
  and found ZERO px — banked pitfall): blue ramp 0x68..0x6f = 385 px (dom
  0x69) in ~14 fragments (x182..192 y334..346 n41; x386..396 y210..215;
  x128..138 y146..151; ...); red ramp 0x70..0x73 = 16 px in 8 tiny clusters
  x157..244 y211..247 (near the BODY cluster); pal144 = 563 px incl the two
  streaks (141..145 y155..265 n111; 393..397 y219..278 n60) + 7 verticals.
  THE LAW PREDICTS: default lane = 0x68+c (BLUE — the 385-px family IS the
  lane colour, c=1), enemy lane = 0x70+(c>>1) RED (the 16 px); obj+0x58a
  mode 2 = 0x68+c, mode -1+w21 = race ramp 0x10+4*raceColour+(c>>1).
  obj+0x58a = 0 at window init (0x26e03), toggled 0<->-1 by the key handler
  at 0x27b29 (`+0x58a = (old==-1) ? 0 : -1` — a display MODE toggle).
- UNRESOLVED PIXEL HONESTY (G1): the two long streaks are pal144 (the stalk
  colour), NOT the 0x68 ramp; the kind-1 arm (0x285fa) stores endpoints and
  its 0x29bb0 renderer draws 0x68-ramp lines, so the streaks are NOT kind-1
  lane lines at the captured state. The 0x69 fragments (small, near bodies)
  are the kind-1 lines as drawn THIS frame (both-endpoints depth-gated at
  0x28632..0x2867e: a lane whose endpoint depth misses the window draws
  NOTHING). The streaks' x-drift 1px/5rows is consistent with a 3D line to
  an off-view star; WHO paints them pal144 is UNPROVEN (candidates: the
  kind-0 arm's 0x2986d branch — the kind-0 arm ALSO stores TWO projected
  points (0x2854f projects src+8; item+0x5/+0x7 = first projected point)
  and 0x2986d draws the kind-0 item with a 3-branch colour ladder 3/1/2 by
  depth; the 0x2986d colour path was NOT fully read this iteration).
- 0x29cc6 (kind-2 = ships) colour read partially: kind-2 ship items gate on
  parent-star visibility (star+0x17 & viewer mask 0x29dd6) and draw via
  0x53e58; not lane-relevant beyond that.

## F5 (READ, 0x29bb0..0x29c95 EXACT + capture census) — THE LANE COLOUR LAW,
## COMPLETE. THE YELLOW STREAKS ARE THE VIEWER-RACE RAMP, NOT A MYSTERY.
Colour index passed to line-drawer 0x5bf71 for a kind-1 lane item:
  d    = (int)(itemDepth + ds:0x105e)   (itemDepth = (depthA+depthB)*ds:0xfd4,
         0x28719..0x2873a; the float->int call 0x76e08 at 0x29826)
  c    = band(d): >220 -> 0 | >147 -> 1 | >73 -> 2 | >0 -> 3 | >-73 -> 4 |
         >-147 -> 5 | >-220 -> 6 | else 7                       (0x29bd5..29c2f)
  mode = DWORD [cosmos-wnd + 0x58a]  (init 0 at 0x26e03; KEY-TOGGLED 0 <-> -1
         at 0x27b29: `+0x58a = (old==-1) ? 0 : -1`; option-dialog write
         0x29308 from the popup result struct)
  mode == -1 AND lane WORD[+0x21] != 0  -> idx = 0x10 + 4*BYTE[race-row
         0x12e18+0x1ee*viewer] + (c>>1)   THE VIEWER-RACE COLOUR RAMP
         (0x29c45..0x29c68; same 4-per-race ramp family as the header emblem
         ink 0x13+4*T18, tSYSSCR-10)
  mode == -1 AND lane WORD[+0x21] == 0  -> idx = 0x30 + c   (neutral ramp)
  mode ==  0 (or anything != -1)        -> idx = 0x68 + c   (blue depth ramp)
  OVERRIDE wins (0x29c78..0x29c92): mode == 0 AND BYTE[lane+0x23] & 1
         -> idx = 0x70 + (c>>1)           THE RED RAMP = "enemy links"
THE t338 CAPTURE IS CONSISTENT (probe3, exact-palette census, 6->8-bit scale
(v<<2)|(v>>4) — 307200/307200 exact): the two diagonal streaks are PURE
pal144 = 0x10 + 4*32 + (0>>1) with BYTE[0x12e18]=32 (race-0 colour index —
MEASURE IN 56.sav, F6) => the captured session was in display MODE -1 and
the streaks ARE THE KIND-1 LANE LINES in the viewer-race ramp; depth band
c=0..1 constant along each streak (one straight line, one depth). The blue
0x68-ramp 385 px = the perspective GRID family (fragments at grid rows, not
lines between stars); the 16 red px are planet-sprite antialiasing near the
body cluster (mode -1 CANNOT draw red per the law). F3/F4's "streaks are not
kind-1 lines" worry is RESOLVED: they are, in the race ramp.
LANE VISIBILITY (already law, restated with the F3 mask fix): item builder
0x2914e admits lane i iff BYTE[lane_pool 0x16147+0x27*i + 0x20] & viewerMask
(data-seg 0x6774, NOT image-0x89324+DS — double-offset trap, ships.md L9);
56.sav mask 0x01 admits 49/58 lanes incl ALL THREE Icarus lanes (masks
0x03/0x01/0x01). Kind-1 draw ALSO gated by wnd+0xc4 (lane-display option) OR
mode != 0 (0x29bb4).
RED FLAG lane+0x23 bit0 WRITER (F4 refined): fn 0x2446c (window repaint
helper, iterates the window's star snapshot [wnd+0x30701] stride 0x19e,
count [wnd+0x32dd1]): for each star with ships, per-ship nearest-star search
(squared distance 0x76da0 vs threshold word table), then lane = 0x21ad8(
starA, ship's parent star); FOUND -> lane+0x23 |= 1 AND starA+0x18 |= 1 AND
starB+0x18 |= 1 (0x247f7..0x24808). CLEAR: 0x4cbfd `and +0x23, ~2` +
0x4cc0e `or +0x23, 2` are BIT-1 bookkeeping (a DIFFERENT bit — bit0 has NO
clear site found; named seam G3: bit0 stickiness across turns).

## F6 (MEASURED 56.sav + extracted/ascend01/data/game.pal) — F5'S RACE-RAMP
## IDENTIFICATION OF THE STREAKS IS REFUTED; COLOUR-LAW STRUCTURE STANDS.
- game.pal pal144 = (211,255,8) (6->8-bit (v<<2)|(v>>4)); the capture's two
  streaks are EXACTLY pal144 (probe3, 307200/307200-exact census).
- RACE RAMP MEASUREMENT: race rows at data-seg 0x12e16 stride 0x1ee, colour
  index byte at row+2 (aicode.md L1260 law). 56.sav colourIdx:
  race0=0 -> base 16 ramp (0,85,40)..(0,170,81) GREEN; race1=1 base 20
  purple; race2=6 base 40 orange; race3=2 base 24 GOLD (166,101,4)..
  (255,235,97); race4=4 base 32 brown. NO race ramp contains pal144
  (211,255,8), and byte[0x12e18]=0 (race-0 viewer) -> race-ramp branch would
  draw GREEN (0x10+c>>1) lanes, not yellow. F5's "streaks = viewer-race ramp,
  colourIdx=32" was WRONG (byte at 0x12e18 is 0, not 32). RETRACTED.
- NEUTRAL RAMP 0x30+c: pal 0x30..0x37 — measure: (0x30+96=0x90 needs c=96,
  impossible; c in 0..7 -> pal 48..55). So NO colour-law branch of the
  0x29bb0 kind-1 renderer yields 144 for ANY mode/c/race combination:
  0x10+4*ci+(c>>1) covers 0x10..0x3f-ish (ci<=? measure ci range 0..6 in
  56.sav), 0x30+c = 48..55, 0x68+c = 104..111, 0x70+(c>>1) = 112..115.
  144 IS OUTSIDE ALL FOUR BRANCHES.
=> CONCLUSION (honest): the t338 yellow streaks are NOT drawn by the
   0x29bb0 kind-1 LANE renderer at the captured state. They are drawn by
   another path that uses pal144 — the SAME index as the planet/sun stalks
   (tSYS2-SUN landed the stalk drawer). Candidate owners: the kind-0 arm's
   0x2986d drawer (kind-0 items store TWO projected points too) or the
   stalk/line drawer at 0x5bf71 called from 0x277b1 (the cosmos-window
   function itself). NAMED SEAM G1 REMAINS OPEN, now narrowed: the caller
   list of 0x5bf71 is 0x277b1 (cosmos window), 0x2986d, 0x29cb9 (lane),
   0x29e71-region (kind-0) — the pal144 argument must be traced at those
   call sites, NOT at 0x29bb0.
- RED FLAG census (56.sav lane pool): BYTE[lane+0x23] == 1 on 8/58 lanes,
  0 on 50; WORD[+0x21]==1 on 22/58 (all three Icarus lanes w21=1, b23=0).
  With mode=0 the 8 flagged lanes draw RED ramp 0x70+(c>>1) = pal 112..115
  — matches the 16-px red clusters near the body cluster ONLY IF mode==0 at
  capture; with mode==-1 red is impossible. Mode at capture is therefore NOT
  pinned by colour alone (yellow streaks are not lane lines at all per
  above); the mode question folds into G1.

## F7 (MEASURED full-frame palette census + 0x5bf71 caller survey) — THE
## pal144 STREAK PAINTER IS NOT ANY 0x29bb0 BRANCH; COLOUR COMES FROM AN ITEM
## FIELD AT THE OTHER CALL SITES.
- FULL-FRAME exact-palette census of 10_state16_screen.png (game.pal, scale
  (v<<2)|(v>>4)): race ramps 0x10..0x3f = 27772 px (UI chrome dominates:
  0x37 3764, 0x38 5373 — the frame/rail art uses the same index RANGE as the
  neutral ramp, so band membership alone is NOT proof of lane drawing);
  blue 0x68..0x6f = 1233 px (0x69 dominant 386); red 0x70..0x73 = 118 px
  spread over all four indices (a depth-ramp signature would concentrate in
  1-2 bands — 28/25/26/39 is FLAT, so the red px are NOT a lane-ramp line,
  they are chrome/sprite colours); pal144 = 564 px (two streaks + 7 verticals).
- 0x5bf71 CALLER SURVEY (10 sites): 0x29cb9 (kind-1 lane renderer, colour =
  computed 0x29bb0 law), 0x277b1 (cosmos-window CURSOR BOX, colour immediate
  0xf1, not a lane), 0x2986d (kind-0 star arm), and EIGHT sites in the
  0x1a5xx/0x1a6xx/0x1b3xx/0x1e3xx/0x1e6xx family (0x1a56d, 0x1a66c, 0x1a6a5,
  0x1a6ce, 0x1aa6c, 0x1b374, 0x1e34f, 0x1e65d) that pass the colour from an
  ITEM FIELD ([esi+0x29]/[esi+0x27]/[esi+0x2b], or a stack slot) — i.e. a
  generic line-object renderer whose colour is stored per-item, NOT computed
  from the lane law. THE pal144 STREAKS ARE ALMOST CERTAINLY DRAWN BY THIS
  FAMILY (the same family that paints the pal144 planet/sun stalks —
  tSYS2-SUN landed stalks as pal144 lines). NAMED SEAM G1 NARROWS TO: which
  of the eight 0x1a5xx-family call sites paints the field streaks, and what
  writes the item's colour field [esi+0x29/27/2b] = 0x90.
- NEXT-ITERATION ENTRY POINT (do not re-derive): fn family 0x1a4f8..0x1a6e0
  (callers 0x1a56d/0x1a66c/0x1a6a5/0x1a6ce) — find the item producer that
  stores colour 0x90 into +0x29/+0x27/+0x2b, and whether its endpoints come
  from the stride-39 LANE pool (then lanes ARE drawn pal144 by this family
  and the 0x29bb0 law is the COSMOS-map lane renderer, a DIFFERENT window) or
  from body->plane drop points (then the streaks are not lanes at all and
  D43 item 4's premise needs restating from the vendor evidence).
