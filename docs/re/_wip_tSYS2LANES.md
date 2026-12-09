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

## F8 (MEASURED 2026-12-05 round2, work/r331_disasm.txt 0x1a4f8..0x1a70a) —
## THE 0x1a4f8 FAMILY IS THE GENERIC DISPLAY-LIST LINE RENDERER; COLOUR 0x90
## IS A PER-ITEM FIELD [esi+0x1f], NOT AN IMMEDIATE.
fn 0x1a4f8(eax=obj, edx=list) loops items esi; per item:
  0x1a525 ebx = [esi+0x1f]
  0x1a528 eax = 0x72 ; if ebx != 0 -> eax = 0x90      <-- pal114/pal144 pair
  0x1a536 if BYTE[esi]==6 AND BYTE[wnd+0xb7]==3 -> eax = 0xf3 (white override)
  0x1a54d..0x1a572 line(item+4, sar16(item+0x25/0x27), sar16(+0x29/0x2b), 0, eax)
  0x1a575 bit tests [esi+0x33]&8 / &4 -> 0x18590 sub-draw
  0x1a5a3 if WORD[esi+5]==0xffff -> skip; kind 8 -> 0x1a6d8 text path (0x1fc34
          font + 0x5d5a1 drawtext); kind 8 branch 0x1a63b/0x1a674/0x1a6ad draws
          THREE lines colour IMMEDIATE 0x6a/0x6a/0x6d between item and [esi+1]
          partner (the drop-line/leader family).
=> THE STREAK COLOUR SOURCE IS FOUND AT THE RENDERER: any item whose +0x1f
   pointer != 0 draws pal144. NEXT: who allocates these items and what writes
   +0x1f (the discriminator between LANE lines and body drop-lines).

## F9 (MEASURED, disasm 0x1c9c7/0x1c9e1 census + 0x1d7dc/0x1d815/0x1d92f) —
## THE +0x1f COLOUR FIELD HAS EXACTLY TWO WRITERS, BOTH IN fn 0x1bfa4, THE
## SYSTEM-VIEW FIELD ITEM BUILDER (obj+0x1d36 list, stride 0x35).
- Whole-image census `mov DWORD PTR [reg+0x1f]`: ONLY 0x1c9c7 (=0xffffffff)
  and 0x1c9e1 (=0), both inside fn 0x1bfa4 (0x1bfe0..0x1c9fe), the per-item
  tail after projecting via 0x53324/0x53374. Renderer 0x1a525: ebx=[esi+0x1f];
  ebx==0 -> colour 0x72 (pal114), ebx!=0 -> 0x90 (pal144); kind==6 &&
  wnd+0xb7==3 overrides 0xf3 white; kind 8 = text (0x1fc34/0x5d5a1).
  0xffffffff != 0 -> THE pal144 LINES ARE ITEMS BUILT BY fn 0x1bfa4.
- SELECTOR at 0x1c9a7..0x1c9e8: float [esp+0xbc] (computed per item in the
  builder) >= 0.0 -> +0x1f=0xffffffff (pal144) else 0 (pal114); kind==6 leg
  first stores WORD[ecx+0xbc]=[ecx+0x4e42]-1 (a frame counter).
- THE LIST IS THE SYSTEM VIEW'S: fn 0x1d7dc clears obj+0x1d36/0x253a/0x2d3e
  (0x1a338) then BUILDS 0x1d36 via 0x1bfa4; the frame fn 0x1d85d renders
  0x2d3e, 0x253a via 0x1a4f8 and 0x1d36 via 0x1a4f8 at 0x1d92f (ebx=3).
  SHIP ITEMS ARE IN THIS LIST: 0x1d6bb `cmp BYTE[ebp+0x58],4` (kind-4
  in-system ship per tSHIP-ORBIT) -> item kind 2, [esi+1]=ship rec, art idx
  WORD[[ebp+0x54]>>16 + 0x6fd60] via 0x1a270. Kind 4 items from table
  0x4348d stride 0xd (ds:0x43502 count) = another member family.
=> NEXT: what source records does 0x1bfa4 iterate (its [ecx+...] loop) and
   does the lane pool ds:0x16147 feed it? If yes the streaks ARE lanes.

## F10 (MEASURED, fn 0x1bfa4 item-list updater + fn 0x1a4f8 renderer full read)
## — THE +0x1f COLOUR FLAG IS A PER-ITEM DEPTH TEST SET EVERY FRAME BY THE
## SYSTEM-VIEW LIST UPDATER; THE 0x1d36 LIST IS THE SYSTEM-VIEW FIELD LIST.
fn 0x1bfa4 (eax = system-view window obj; list = [obj+0x1d2a] stride 0x35,
count [obj+0x1d32], capacity [obj+0x1d2e]=0x80 set at init 0x1cfd0):
- iterates items; kind [esi] 6 = sun item (skip when wnd+0xb7 in {2,3}); 0xff
  = free slot; 4 = SHIP (parent [esi+1], kind check [parent+0x58]==4 at
  0x1d6bb, art WORD[[ship+0x54]>>16*2+0x6fd60]); kind-4 items get +0x25/+0x27
  = projected parent-star pos (0x530b4/0x53374) + +0x2f = z.
- kind != 4 (0x1c37a): source point = 12-byte table [obj+0x4f80] indexed
  ([item+0x31]>>24)*12 when [item+0x33]&0x10; projected 0x53324; camera-rel
  delta vs [esp+0xdc..e4]; 0x76da0 sqrt vs radius [obj+0x4f2a]*ds:0x49e.
- THE COLOUR SELECTOR (0x1c9a7..0x1c9e8): float [esp+0xbc] (source z) vs
  [esp+0x108]: >= -> item+0x1f = 0xffffffff (renderer colour 0x90 = PAL144);
  < -> +0x1f = 0 (colour 0x72 = pal114). kind==6 additionally stores
  WORD[wnd+0xbc] = [wnd+0x4e42]-1 (frame counter).
fn 0x1a4f8 renderer item loop (0x1a51f entry, loop head 0x1a85d, item count
[wnd+0x800], items via pointer array): EVERY item draws a line (item+4,
(x1,y1)=(+0x25>>16,+0x27>>16) -> (x2,y2)=(+0x29>>16,+0x2b>>16), colour
0x72/0x90 by [esi+0x1f], 0xf3 if kind 6 && wnd+0xb7==3). kind 8 = leader
lines to partner [esi+1] (0x6a/0x6a/0x6d); kind != 8 draws TEXT [esi+0xf]
font 0x48c44 colour 0x9f10c; kind 1 with 0x39a00([esi+1])==-1 draws the body
DISC 0x5efb8 colour 0x13+4*T18[owner] (0x1a725..0x1a796 — the body art path);
item==[wnd+0xb3] selected -> white box 0x2fe04 (the tSYS2-A marker);
[esi+0x23]!=0 items skipped unless wnd+0x5042.
=> THE pal144 LINE IS THE DROP LINE OF A DISPLAY-LIST ITEM (body/ship),
   drawn from the item's projected point to its +0x29/+0x2b second point,
   pal144 when the source z passes the +0xbc-vs-[esp+0x108] test. THE LONG
   DIAGONAL STREAKS (111 px, 1px/5row drift = near-vertical) FIT A LONG DROP
   LINE, NOT A STAR-TO-STAR CHORD. STILL OPEN: who creates kind-1 items in
   the 0x1d36 list (the 0x1d4fa..0x1d6a0 producer window, unread) — if they
   come from the LANE pool the streaks are lanes-with-stalks.

## F11 (MEASURED, producer window 0x1d4fa..0x1d6a0 fully read) — THE SYSTEM
## VIEW'S 0x1d36 LIST GETS KIND-3 ITEMS BUILT DIRECTLY FROM THE LANE RECORDS:
## THE STREAKS ARE LANES. DECIDES G1 = LANES-WITH-STALKS.
- 0x1d608: `ebp = ds:0x43504 + ([esp+0x1c6]>>16)*4 + 0x2c` — a POINTER TABLE
  at game-state+0x2c (state base in ds:0x43504). 0x1d60c: `BYTE[esi]=3`
  (KIND 3 = LANE ITEM), `DWORD[esi+1]=ebp` (parent = the endpoint record).
- THE RECORD WALK CONFIRMS THE ROUND-1 ENDPOINT LAW: loop 0x1d659/0x1d67d:
  `cmp eax,[ebp+0]` vs the current-system pointer, `add ebp,8`, and on match
  `ebp+8/+c/+10` (f32 xyz) -> esp+0x1ac/b0/b4 — endpoint records are 8-byte
  ptr-pairs + 12-byte xyz, exactly [lane+0]+8 / [lane+4]+8 xyz of F-round-1.
- FLAGS: 0x1d612..0x1d627 reads `BYTE[ebp+0x23]` bits 0,1 -> value (bit0) +
  2*(bit1) passed as cx to builder fn 0x1ce1c (edi=window, esi=item,
  edx=item, ebx=2, ecx=flagword). THIS IS THE SAME +0x23 BYTE THE 0x29bb0
  COSMOS LANE LAW TESTS (bit0 = red enemy link) — system-view lane items get
  their flag word from the SAME lane record flags.
- DISTANCE: for each endpoint candidate, |xyz - (ebp+14/18/1c)| via 0x76da0
  (sqrt); running MIN kept at [wnd+0x4f1e] (0x1d585..0x1d59e: if new < min,
  store); after the loop [wnd+0x4f1e] += ds:0x5fa (0x1d68b) — nearest-endpoint
  distance + a constant, used as a view metric.
- 0x1d6bb: same loop walks ship records ([ebp+0x58]==4) -> kind-2 items
  (matches F10). Kind-4 items = the other table (ds:0x43502, stride 0xd).
=> CHAIN CLOSED: producer 0x1d60c builds kind-3 lane items from lane records
   (parent = endpoint star record) -> updater fn 0x1bfa4 projects endpoint xyz
   each frame and sets item+0x1f by the z-depth test (>= [esp+0x108] ->
   0xffffffff) -> renderer fn 0x1a4f8 draws EVERY item a line
   (+0x25>>16,+0x27>>16)->(+0x29>>16,+0x2b>>16) in 0x90=pal144 when
   item+0x1f!=0, 0x72=pal114 otherwise. THE YELLOW STREAKS = SYSTEM-VIEW LANE
   LINES, pal144/pal114 by depth — the 0x29bb0 law is the COSMOS-map lane
   renderer, a different window, exactly the branch G1 asked to decide.
   RED-LINK QUESTION FOR THE PORT: whether kind-3 items ever draw red =
   whether the flagword from lane+0x23 bits0-1 reaches a colour in fn 0x1ce1c
   (open: read fn 0x1ce1c's use of ecx flagword; renderer colour sites seen
   so far only 0x72/0x90/0xf3/0x6a — no red seen yet).

## F12 (MEASURED, fn 0x1ce1c item builder + fn 0x1a270 + config table load
## 0x1ae13..0x1ae5f + renderer tail 0x1a5a3/0x1c792) — THE LANE FLAG WORD
## DOES NOT REACH A LINE COLOUR IN THE SYSTEM VIEW: THE SYSTEM-VIEW LANE
## LINE IS pal144/pal114 BY DEPTH ONLY. G1 DECIDED.
- fn 0x1ce1c (item builder called by the lane producer with ebx=2,
  ecx=lane+0x23 bits0-1 flagword): edx = WORD[wnd+0x19c6 + 2*ebx] — a
  NAMED-COLOUR TABLE at wnd+0x19c6, count [wnd+0x1a8e], loaded at window init
  0x1ae13..0x1ae5f: config key 982 (0x3d6) list, each entry string resolved
  via fn 0x1fe20 (strcmp 0x775aa against the palette name table at
  pal+0x7d0, count [pal+0x2ede]>>16) -> palette index. So the builder maps
  caller-class 2 (lane) -> a config-named palette colour stored at
  item+5/WORD and item+7 (fn 0x1a270 0x1a318/0x1a321), plus item+0xb=1.0f.
- BUT THE RENDERER NEVER USES item+5 FOR THE LINE COLOUR: 0x1a5a3 reads WORD
  [esi+5] ONLY as a sprite/text gate (`==0xffff -> skip to 0x1a70a`, i.e. skip
  the body-disc/label tail; the LINE at 0x1a56d was already drawn at
  0x1a52f..0x1a54d with colour 0x72/0x90/0xf3 chosen solely from [esi+0x1f]
  and kind). The flagword reaches item+7 (text/sprite arg via 0x5e14d), not
  the 0x5bf71 colour arg.
- Updater 0x1c792: [item+0x23]==0 -> straight to the colour test 0x1c9a7
  (single-point item, line is a zero-length stalk unless +0x23 set); nonzero
  -> second endpoint projected (0x1c7b4..0x1c86b: camera-rel xyz via
  0x53324 then screen via 0x53374 -> WORD item+0x2b/0x2d; first endpoint at
  0x1c571/0x1c57c -> +0x27/+0x29). Renderer line = (+0x25,>>16 x1 / +0x27 y1)
  -> (+0x29 x2 / +0x2b y2).
=> SEAM G1 ANSWER: the t338 yellow streaks ARE system-view LANE lines —
   producer 0x1d60c builds kind-3 items from the lane pointer table
   (ds:0x43504+0x2c, 8-byte endpoint-pair records with xyz at +8), the frame
   updater 0x1bfa4 projects both endpoint stars and sets item+0x1f by the
   depth test (source z >= [esp+0x108] = cam z + ds:0x5fa-adjacent const ->
   0xffffffff), and renderer 0x1a4f8 draws them pal144 (211,255,8) when
   +0x1f!=0 else pal114. NO red path in this family: lane+0x23 bit0 red ramp
   belongs EXCLUSIVELY to the 0x29bb0 cosmos-map lane law (round 1).
   PORT CONSEQUENCE: the system-view field needs (a) kind-3 lane items from
   the lane record pair, (b) both endpoints through the port systemCam,
   (c) colour = pal144 above / pal114 below the depth plane, (d) the
   named-colour table (config key 982) only gates sprite/label, not lines.
   RED ENEMY LINKS: cosmos map only.

## F13 (PORT tSYS2-LANES-P, 2026-12-06) — READ-BEFORE-WRITE NOTES.
- Producer re-read CONFIRMS F11 shape (disasm 9916..10070 of
  work/r331_disasm.txt): loop over lanes (count [state+0x44], table
  ds:0x43504+0x2c); kind=3, parent=lane rec; flagword = lane+0x23 bits0-1 ->
  builder 0x1ce1c class 2 (sprite/label gate only, F12). THE SOURCE POINT THE
  UPDATER PROJECTS IS THE LANE RECORD'S OWN CACHED TRIPLE, CHOSEN BY ENDPOINT
  IDENTITY: 0x1d659 `cmp current-system-ptr, [lane+0]`; MATCH -> triple at
  lane+8/+c/+10 AND item+0x33 |= 1 (0x1d662); NO MATCH -> triple at
  lane+0x14/18/1c (0x1d533). With F3's exact-negation law (triple2 = -triple1,
  |c| 2096..2200) this IS "the FAR endpoint's position relative to the
  current star, fixed length ~2148" — a DIRECTION STUB of constant radius,
  not the strategic A-B vector. The updater then projects that triple
  (0x53324) and the item's line runs source-point -> second projected point
  (updater 0x1c792 branch; +0x23 set by the dist test 0x1c4f2..0x1c505).
- PORT SHAPE (per STATE.md assignment): ui/src/ui/sysview.{h,cpp} pure fn
  systemLaneLines(camp, star, fc): for each lane incident to `star` and
  visible via camp.laneVisibleTo (port law mirroring lane+0x20 & viewer mask,
  F3), dir = normalize(far.xyz - cur.xyz) in strategic units (Star.x,y,z —
  the t399 z exists), point = cur-plane-centre + dir * kLaneStubCells; line =
  fieldProject(sun foot) -> fieldProject(stub point); colour pal144
  (211,255,8) when the far point's depth Y >= 0 (camera-plane reduction of
  the z >= [esp+0x108] test; t338 capture: BOTH visible streaks pal144 and
  both far endpoints are on the far side), else pal114. Draw BEFORE stalks
  (streak px abut bodies without overpainting them — F3 census).

## F14 (MEASURED 2026-12-06 port-round, work/r331_disasm.txt 0x1c607/0x1c7b4/
## 0x1c9a7/0x1a4f8 re-read at the instruction level) — THE KIND-3 LANE ITEM
## IS A DROPLINE FROM THE CACHED-STUB POINT TO THE CAMERA PLANE, NOT A
## STAR-TO-STAR CHORD. F12'S SECOND-ENDPOINT READING IS CORRECTED.
- KIND DISPATCH (jump table found at file 0x1bfc4, arms of the updater
  switch 0x1c73b): kind3 -> 0x1c607: `if item+0x33 bit0 -> source triple =
  [parent+8,+c,+10] (0x1c613..0x1c62d) else [parent+0x14,+18,+1c] (0x1c63c),
  parent = the LANE RECORD ([esi+1]); bit0 was set at producer 0x1d662 iff
  lane+0 == current-system ptr. THE SOURCE POINT IS THE LANE RECORD'S OWN
  CACHED TRIPLE (the F3 exact-negation pair), NOT [lane+0]+8 star xyz —
  F1's star-xyz law is the COSMOS drawer (0x285fa); the SYSTEM-VIEW kind-3
  item uses the cached stub. (The stub is the far-endpoint DIRECTION at
  constant radius ~2148 per the F3 58/58 negation census.)
- POINT 1 = the stub triple projected (0x1c3c5 0x53324 camera-rel -> 0x1c565
  0x53374 pinhole -> WORD item+0x27=y, +0x29=x).
- POINT 2 (0x1c7b4, gated item+0x23!=0): point (src.x, [esp+0x108], src.z) —
  SAME x/z, Y REPLACED BY THE PLANE CONSTANT [esp+0x108] =
  wnd+0x4f16 * ds:0x83056 + wnd+0x1d22 (0x1c780..0x1c795) — projected ->
  WORD item+0x2b=y, +0x2d=x. THE LINE IS VERTICAL IN WORLD SPACE: endpoint
  stub -> its foot on the camera plane. item+0x23 (draw 2nd point) = source
  DISTANCE test 0x1c4f2: sqrt(camera-rel |p|^2) <= [esp+0x138].
- RENDERER LINE ARGS decoded (0x1a54d..0x1a56d pushes vs 0x5bf71 cdecl):
  line(surface, x=WORD+0x2b, y=WORD+0x2d, x=WORD+0x27, y=WORD+0x29) — i.e.
  point2 -> point1 (y/x stored swapped in the item dwords; the >>16 reads
  take the HIGH word of each dword: dword+0x27>>16 = WORD+0x29).
- COLOUR (0x1c9a7): item+0x1f = 0xffffffff iff stub.y - plane >= 0 (pal144),
  else 0 (pal114) — THE STUB HEIGHT vs THE PLANE, not a depth-along-view.
- GEOMETRY CHECK vs t338: streaks 111px/60px NEAR-VERTICAL (1px/5 rows) ABUT
  the plane near the body cluster — DROPLINES, not chords (a chord between two
  plane-side stars cannot run 110 rows vertically). The F11/F12 "lane lines
  between endpoint stars" phrasing is SUPERSEDED: the streaks are LANE
  DROPLINES from the far-endpoint stubs.

## F15 (MEASURED 2026-12-06, scripts/tSYS2lanes_probe4/5.py on 56.sav +
## t338 capture) — THE STUB LAW IS EXACT: T = unit(B-A) * (25/22*|B-A| +
## 2000), PARALLEL 58/58, |T| 2022.8..2371.9.
- probe4: cos(T0, B-A) = 1.00000000 for ALL 58 resolvable lanes (T1 = -T0
  exact); lstsq |T| = 1.1363638*|d| + 2000.0 (resid max 0.00023 = float32
  noise; 1.13636 = 25/22). THE CACHED TRIPLE IS THE LANE DIRECTION AT A
  RADIUS SLIGHTLY LONGER THAN THE LANE — a stub, exactly what the kind-3
  arm projects (F14). Icarus lanes: Vega |T| 2191.4 (|d| 168.4), Pulveran
  2172.6 (151.9), Willy 2103.0 (90.6) — all mask-admitted (F3).
- probe5 (b): INVERTING THE PORT FIELD CAMERA (F9 law, fieldProject inverse)
  on the two t338 streaks treating them as VERTICAL droplines (foot = bottom
  end at plane z=0, top = stub): left (145,265)->(141,170): foot plane
  (-7.13,10.14) height +7.10 cells, top-end fit err 2.98 px; right
  (393,278)->(397,219): foot (11.33,7.44) height +4.34, err 3.29 px. BOTH
  heights POSITIVE = ABOVE the plane = pal144 branch — matches the capture
  (both streaks pure pal144; probe5 (e): ZERO pal114 pixels in the field,
  the below-plane colour never fires in this frame).
- probe6 (honest negative): NO single proper rotation + uniform scale maps
  the strategic stub triples onto the solved stubs (best scale-consistency
  spread 2.64 across the two streaks; per-streak scales 150.1 vs 80.8
  strategic-units/cell). The vendor's systemCam (0x53324 affine + zoom
  wnd+0x102 + the plane constant wnd+0x4f16*0.125+wnd+0x1d22) is NOT the F9
  ground-plane camera at strategic scale — seam G2 (full 3D system-camera
  fit) STAYS OPEN. WHAT IS SETTLED: the streak GEOMETRY CLASS (vertical
  dropline from a stub above the plane to its plane foot), the stub DIRECTION
  (lane direction, exact), and the colour branch law.

## F16 (PORT DECISION 2026-12-06, tSYS2-LANES-P) — PORT THE MEASURED LAW,
## NAME THE UNMEASURED SCALE.
The STATE.md assignment text ("draw a line between the two endpoint stars'
CURRENT port positions") was written from F11/F12; F14 SUPERSEDES it: the
vendor line is NOT a star-to-star chord, it is stub -> plane-foot. Port law
(ui/sysview systemLaneLines):
  for every lane of the current system admitted by camp.laneVisibleTo
  (port analogue of lane+0x20 & viewer mask, F3 49/58 witness):
    dir = unit(far.xyz - cur.xyz) in strategic units (Star.x,y,z, t399);
    stub plane point = (dir.x, dir.y) * kLaneStubCells rotated by fc.yaw
      (yaw spins the LAYOUT, the same law systemOrbits uses);
    stub height z = dir.z * kLaneStubCells (axis map strategic-z -> port
      height = [UNVERIFIED] named seam — G2; colour branch unaffected: the
      t338 stubs both solved +h -> pal144);
    kLaneStubCells = 14.0 = the solved left-streak horizontal radius 12.58
      and the probe4 fits' solved radius band ~13-14 cells; the STRATEGIC
      scale 25/22|d|+2000 is scale-free after normalisation — the cell
      radius is the G2-seam constant (NOT vendor-cited; named, not hidden);
    line = fieldProject(plane point, z) -> fieldProject(plane point, 0):
      the VERTICAL dropline (vendor 0x1c7b4: same x/z, y := plane);
    colour pal144 (211,255,8) iff z >= 0 (the 0x1c9a7 stub.y - plane >= 0
      test; port plane IS z=0), else pal114 (121,0,0) [game.pal idx 114 via
      the (v<<2)|(v>>4) law];
    draw BEFORE the sun/stalk pass (the t338 streaks abut but never overpaint
      the sun glow bbox x154..349 y197..247; vendor item-list order for
      lanes-vs-sun is UNMEASURED — non-overlapping in the witness, named).

## F17 (MEASURED 2026-12-08 tSYS2LANES-2, D44 item 5 "the LANES THEMSELVES are
## absent and there's nothing at the end of the lines to click on") — THE
## KIND-3 LANE ITEM CARRIES A SPRITE: data\lanes.shp, frame = lane+0x23 bits
## 0/1. F12's "the lane flag word does not reach a line colour" was RIGHT about
## the colour and the renderer has a SPRITE ARM the port never implemented.
- RENDERER fn 0x1a4f8 item dispatch (work/r331_disasm.txt 6500..6700):
  0x1a575 `if (item+0x33 bit3) -> 0x1a70a` (skip sprite), 0x1a585 `if
  (item+0x33 bit2) -> call 0x18590; skip`, 0x1a5a3 `mov dx,[esi+5]; cmp
  edx,0xffff; je 0x1a70a` (NO SHAPE SLOT -> no sprite), 0x1a5b3 `cmp BYTE[esi],
  8; jne 0x1a6d8` -> THE SPRITE ARM for every kind except 8. Kind 3 reaches
  0x1a6d8 whenever item+5 != 0xffff.
- SPRITE ARM 0x1a6d8: pushes frame=[item+0x7], x=WORD[item+0x25]>>16,
  y=WORD[item+0x27]>>16, constant 0x48c44, then `mov eax,0x9f10c; call 0x1fc34`
  (the shape-cache singleton + slot lookup; edx on entry = item+5, live from
  0x1a5a3) -> `push eax(shape); push ebp(drawlist); call 0x5d5a1` (add esp,0x28
  = 10 args). THE SPRITE IS DRAWN AT THE ITEM'S PROJECTED POINT — for a lane
  item that is THE STUB POINT (item+0x25/+0x27 are the projected cached stub per
  F14), i.e. ART AT THE END OF THE LINE, exactly the user's complaint.
- WHERE item+5 / item+7 COME FROM: item builder fn 0x1a270 (disasm 6278..632b):
  0x1a281 `mov DWORD[eax+0xb],0x3f800000` (item scale = 1.0f), 0x1a288 edx =
  shape SLOT -> 0x1fc34(cache 0x9f10c) -> 0x1a318 `mov WORD[esi+5],ax` (SLOT),
  0x1a31c..0x1a321 `mov ax,di; mov DWORD[esi+7],eax` where edi=ebx=THE FRAME
  INDEX. So item+5 = shape-cache slot, item+7 = frame-within-file.
- THE LANE PRODUCER CALLS THE BUILDER WITH A FILE AND A FRAME
  (0x1d60c..0x1d638, disasm 9983..10002): kind=3, parent=lane record, then
  `ax = (lane+0x23 bit0 ? 1 : 0) + (lane+0x23 bit1 ? 2 : 0)` (0x1d612..0x1d627),
  `mov ebx,0x2` (THE TABLE INDEX), `mov cx,ax` (THE FRAME), `call 0x1ce1c`.
  Inside 0x1ce1c: bounds-check the index against [win+0x1a8e] then
  `mov dx,WORD[edi+edx*2+0x19c6]` = THE NAMED-SHAPE TABLE SLOT, then 0x1a270.
- THE TABLE IS batfx.txt, NOT a colour table (CORRECTS F12): loader fn 0x1acd0
  opens "batfx.txt" (string 0x82f6d), `sscanf %d` -> count [win+0x1a8e]
  (bounds < 100 asserted 0x1adef), then per line `sscanf %s` -> fn 0x1fe20 (name
  -> shape-cache SLOT INDEX) -> `mov WORD[win+0x19c6 + 2*i]` (0x1ae4c). THE FILE
  IS SELF-DOCUMENTING: extracted/ascend00/batfx.txt line 3 is the count 81, then
  one shape-file path per line — index 0 data\planets.shp, 1 data\suns.shp,
  **2 data\lanes.shp**, 3 data\nebulae.shp, 4 shield, 5/6 destroy, 7/8
  blue/redexit, 9.. bullet/expl. So the lane item's file IS lanes.shp and the
  DECOR item's is nebulae.shp (decor producer 0x1d745: kind=4, ebx=3, ecx = the
  decor record's type byte) — which is why the renderer dispatches kind 4
  separately at 0x1a876 (a [win+0x504a] gate) and why kind 8 is the only kind
  with no sprite arm.
- CONSEQUENCE FOR THE PORT: the port draws the dropline and NOTHING at its end.
  The vendor draws lanes.shp frame (lane+0x23 bits0-1) AT THE STUB END, and the
  hover/click hit-test fn 0x1a3b8 RECT arm (0x1a44c..0x1a4e3: scale*bbox + the
  item's projected point, INCLUSIVE, iterated BACKWARD 0x1a3da so topmost wins)
  makes that sprite the click target the user is asking for. SEAM H1 (the
  "unmeasured +-4 px band") is now MEASURABLE from lanes.shp's record headers.

## F18 (MEASURED 2026-12-08 tSYS2LANES-2) — lanes.shp MEASURED; THE LANE
## SPRITE IS A 118x119 RING AT THE DROPLINE'S TOP END, FRAME = lane+0x23
## bits0-1, AND THE HIT RECT IS ITS OWN B
## >>> PARTLY REFUTED BY F19 (same session): the disassembly halves of F18
## >>> stand (blit arm 0x1a6d8, lanes.shp = batfx idx 2, hit-rect law, msg
## >>> 0x326), but the PLACEMENT claim "the sprite is visible at the line's
## >>> top end" does NOT — no lanes.shp record painted that disc in the t338
## >>> capture (21.6% best exact-index agreement). Read F19 before acting on
## >>> F18's placement.
##BOX (SEAM H1 CLOSED).
- scripts/tSYS2LANES2_lanesshp.py (run: /home/hrethric/tools/revenv/bin/python):
  lanes.shp has EXACTLY 4 records = the frame law 0..3 range. Records 1..3
  carry the tA1-F2 bbox header (canvas u16 pair (149,149), bbox i32
  (-59,-59,58,59)) -> CONTENT 118x119, and their row-RLE walk consumes the
  directory span EXACTLY at bbox dims (11151/11151, 9149/9149, 9951/9951)
  while the canvas-pair reading OVERRUNS — the bbox-diff dims law (tA1 F2)
  re-confirmed on a library never used by the port. rec0 is the k==0 header
  class (u32 dims 58x58 at rec+0, walk completes at 5013 of 10276 B = the
  known k0 partial-walk class, NOT exact-span).
- ASCII SHAPE (all four): a filled DISC/CIRCLE centred on the record anchor
  (bbox (-59,-59,58,59) = centre-anchored, which is why the sprite lands
  centred on the lane's projected stub point). So the vendor's lane object is
  a ROUNDED MARKER AT THE LINE END, not a lane-shaped picture — matching the
  user's "there's nothing at the end of the lines for me to click on".
- PALETTE CLASSES BY FRAME (frame = bit0 + 2*bit1 of lane+0x23 per producer
  0x1d612..0x1d627): rec0 no-flags = BLUE family (pal204 999, pal194 480,
  pal105 322, no pure red); rec1 bit0 = BROWN/RED family (pal65 (97,36,24)
  2131, pal64, pal114 (121,0,0) 926, pal80/81) and NO pal218; rec2 bit1 =
  the rec0 blue family PLUS 796 px of pal218 (255,0,0) PURE RED; rec3 both =
  the rec1 brown/red family PLUS the SAME 796 px of pal218. So the 796-px
  pure-red overlay marks bit1 (the same bit the cosmos-map RED-LINK ramp keys
  on per F4/F5) and bit0 swaps the base family blue->brown. NOTE the honest
  limit: WHICH semantic (ship-in-lane vs red-link) rides WHICH bit is F4's
  reading (bit0 set at 0x247f7 by the ship-in-lane fn 0x2446c); the bit1
  writer F4 cited (0x4cbfd/0x4cc0e) is in a routine that walks a 4-byte-stride
  list (esi += 4 at 0x4c99f), so it is NOT proven to be a lane record — the
  bit1 writer is REOPENED as seam G4, and the port must not invent a bit1
  source.
- THE SPRITE ARM (renderer 0x1a4f8, disasm 6500..6700): 0x1a5a3 skip when
  WORD[item+5]==0xffff; 0x1a5b3 `cmp BYTE[item],8; jne 0x1a6d8` = kind 8 is
  the ONLY kind with no sprite (kind 8 = the three leader lines 0x1a63b/
  0x1a674/0x1a6ad, colours 0x6a/0x6a/0x6d); 0x1a6d8 pushes frame=[item+7],
  y=WORD[item+0x27]>>16, x=WORD[item+0x25]>>16, shape=0x1fc34(0x9f10c,
  DX=WORD[item+5]) -> 0x5d5a1. For a kind-3 lane item +0x25/+0x27 hold THE
  PROJECTED STUB (F14: the updater writes the projected cached-triple point
  there at 0x1c571/0x1c57c), so THE SPRITE SITS AT THE TOP END OF THE
  DROPLINE — the same point the dropline starts from.
- ITEM SCALE FOR THE SPRITE: 0x1c743..0x1c77d (already banked as the
  tSYS2PLANETART F5 scale law) writes DWORD[item+0xf] = clamp(round(16384 *
  zoom / z), floor, 131072) and the sprite arm pushes THAT dword as BOTH
  scale args (0x1a6dc/0x1a6dd `mov ecx,[esi+0xf]; push ecx` twice) — the lane
  sprite uses the SAME per-item scale as the planet sprites, so the port's
  sysFieldSpriteScale(zoom) applies unchanged.
- THE HIT RECT (0x1a3b8 RECT arm 0x1a44c..0x1a4e3, re-read for the lane kind):
  scale = float(int WORD[item+5]) * [0x3a9] — NOTE it reads item+5 (the shape
  SLOT) reinterpreted as the scale float's high word pattern, i.e. THE SAME
  dword the sprite arm uses at 0x1a6dc for scale (item+5 WORD is the low half
  of item+0xf's dword? NO — 0x1a44c reads DWORD[item+0xf], see the corrected
  reading below), then tests the four INCLUSIVE inequalities
  scale*bbox.left + WORD[item+0x27] <= mouse.x <= scale*bbox.right + ...,
  same for y with +0x29, iterating BACKWARD (0x1a3da) so the LAST-DRAWN item
  wins. => THE LANE'S HIT AREA IS ITS OWN SPRITE BBOX (118x119 at scale
  0.25 = 30x30 px, centre-anchored on the stub), NOT an invented band.
  CORRECTION TO MY OWN FIRST READING above: 0x1a44c is
  `mov eax,DWORD PTR [ecx+0xf]` — the SCALE dword, the same field the sprite
  blit pushes; the shape slot is WORD+5. The scale float is
  (double)(int)item+0xf * [0x3a9] exactly as the tSYS2PLANETART F2/F5 note
  records for planets, so lane and planet hit-rects use ONE law.
- THE CLICK: the BatModeWnd mouse handler 0x1b91c re-hit-tests the painted
  list (0x1bdb4 -> 0x1a3b8, stored to [win+0xaf]) and on a click dispatches BY
  ITEM KIND: kind 2 (ship) 0x1b9f6, kind 1 (planet) 0x1ba45, kind 3 (LANE)
  0x1bad3 `cmp dl,3; je 0x1baea` -> 0x1baea sends msg 0x326 with
  ecx=4 and push [item+1] = THE LANE RECORD, to the parent (0x56ca4 with
  [win+0xab]+0x41). So clicking a lane marker sends (msg 0x326, param1 = the
  lane record, kind 4). WHAT 0x326 DOES IS THIS TASK'S NEXT STEP (not yet
  read) — banked, not guessed.

## F19 (MEASURED 2026-12-08 tSYS2LANES-2, scripts/tSYS2LANES2_witness{,2,3,4,5}.py
## on work/r1/dbg-t338-20261107-224027/10_state16_screen.png) — THE DISC AT THE
## DROPLINE TOP IS **NOT** A lanes.shp SPRITE: F18's "the lane item paints a
## 118x119 ring at the stub" HYPOTHESIS IS REFUTED BY PIXEL EVIDENCE.
##
## WITNESS BASE. The t338 capture is a TRUE PALETTISED FRAME: it has 203
## distinct RGB colours and ALL 203 are EXACTLY present in
## extracted/ascend01/data/game.pal under the (v<<2)|(v>>4) scale (L1 distance
## 0 for 203/203, measured). So palette-INDEX provenance is a hard test: a
## vendor blit copies indices out of its shape record, therefore whatever
## painted a region must supply every index that region shows (plus the
## background it leaves showing). witness5 asserts this and prints the 1.
##
## WHAT IS ACTUALLY AT THE STREAK TOP. probe5's solved streak top is (141,170)
## (docs/re/_wip_tSYS2LANES.md F15). witness2's class map shows a DISC of
## lanes-family palette pixels spanning x 126..153 (28 px) x y ~144..172
## (29 px) whose BOTTOM EDGE is the first visible pal-144 dropline row.
## witness5 measures its content: 27 distinct foreground palette indices over a
## pal-0 background, top indices 204x53, 105x38, 203x24, 194x24, 144x18, 36x14,
## 206x10, 96x7, 97x6, 193x5 — i.e. a MULTI-COLOUR, high-entropy blob (27
## colours), not a 2-3 colour traffic-light marker.
##
## THE EXCLUSION (witness5, hard negative). For each batfx table the system view
## can pull from (batfx.txt lines 5..8 = idx0 planets.shp, 1 suns.shp,
## 2 lanes.shp, 3 nebulae.shp), the number of records whose palette-index set
## COVERS all 27 disc indices:
##     lanes.shp    3 decodable recs -> COVERING: NONE (best rec2: 26/27)
##     suns.shp    12 decodable recs -> COVERING: NONE (best rec10/rec4: 14/27)
##     nebulae.shp  8 decodable recs -> COVERING: NONE (best rec1: 24/27)
##     planets.shp 54 decodable recs -> COVERING: NONE (best rec44/rec41: 26/27)
## And the necessary-condition scan for H1 specifically: lanes.shp rec2 at the
## measured field scale 0.250 (30x30 px, matching the disc's size) reaches only
## **21.6% exact-index agreement** at its best position over 686 painted pixels
## (rec1 2.1%, rec3 0.5%). A sprite blit would be ~100% on its own painted
## pixels. So NO record of ANY of the four system-view sprite libraries painted
## that disc, and the size coincidence (118x119 @0.25 = 29.75 px) is just that:
## a coincidence.
##
## CONSEQUENCE FOR F18. F18's placement claim ("the lane sprite is a 118x119
## ring centred on the projected stub, so the clickable thing sits at the line's
## top end") is NOT supported by the capture and must be treated as REFUTED for
## the t338 frame. What survives from F18, because it is disassembly and not
## inference:
##   - the renderer kind-3 arm DOES have a shape blit at 0x1a6d8 gated on
##     WORD[item+5] != 0xffff, shape slot item+7, scale dword item+0xf;
##   - lanes.shp IS batfx table index 2 and has 4 records (rec0 58x58 canvas /
##     recs1-3 118x119 content by the bbox-difference dims law, exact-span RLE
##     walk 11151/11151, 9149/9149, 9951/9951);
##   - the hit-rect law at 0x1a3b8/0x1a44c is scale*bbox + WORD[item+0x27/0x29]
##     with backward iteration so the last-drawn item wins;
##   - clicking a kind-3 item sends msg 0x326 with ecx=4 and push [item+1]
##     (the lane record) at 0x1baea -> 0x56ca4 with [win+0xab]+0x41.
## What does NOT survive: that the sprite is *visible at the dropline's far end*
## in a normal system view.
##
## NEW DISASM LEAD (0x1d39c..0x1d482, read this iteration, NOT yet followed up).
## The item-array initialiser walks the LANE array with stride 0x35 (lane record
## size 0x35, matching lane+0x23/lane+0x33 offsets already banked): 0x1d3ae
## `imul eax,eax,0x35` / 0x1d3b1 `mov edx,[edi+0x1d2a]` (lane array base) /
## 0x1d3b8 `mov BYTE [edx+eax*1+0x33],0x0` clears lane+0x33 for every lane
## (count [edi+0x1d2e]) — so lane+0x33 is a PER-FRAME visibility/occupancy flag
## recomputed each pass, NOT persistent state. Then 0x1d3d8 `mov BYTE [esi],0x6`
## (kind 6, not 3) with 0x1d3e1 `mov WORD [esi+0x5],0xffff` — the FIRST item
## gets kind 6 and its shape slot forced to 0xffff, i.e. DELIBERATELY spriteless
## — and 0x1d41a `mov eax,ds:0x43504` / 0x1d422 `mov cx,[eax]` seeds [esi+1]
## before calling the item builder 0x1ce1c. THE SHAPE-SLOT-FORCED-0xffff DETAIL
## IS THE MOST LIKELY EXPLANATION OF THE PIXEL NEGATIVE: at least one item in
## this array is built spriteless on purpose. Whether kind 3 (lane) items are
## built with a shape slot at all, or only when a ship occupies the lane, is the
## NEXT probe (read the 0x1d434/0x1d460 call sites' item-kind and the 0x1ce1c
## shape-slot assignment for the lane kind).
##
## ALSO MEASURED, WORTH KEEPING: witness4's footprint metric is NOT a usable
## discriminator (lanes.shp 0.80-0.86 AND nebulae.shp 0.75 both pass because a
## near-black background makes a sparse mask agree with anything) — do not
## re-run footprint matching to discriminate sprites; use palette-index
## provenance (witness5) instead. And witness3/witness5 record the SHP dims law
## again: content dims = bbox difference at rec+8, header 0x18 for k>=1,
## 0x8 for k==0; the u32 pair at rec+0x10 is the R/B corner, NOT the dims
## (reading it as dims overruns the RLE walk — my own first witness3 attempt did
## exactly that and reported a false 45% NO-MATCH, now corrected).
