# tGIZMO-TARGETMODE — THE TARGET-MODE PRESENTATION LAWS (reticle + leader line)

Task: STATE.md NEXT tGIZMO-TARGETMODE. The TRIGGER->PREDICATE half is already
landed (rail row click arms map mode 1: 0x16147 posts msg 0x51 -> map arm
0x1b7dd `[win+0xb7]=1`; the click resolves it via msg 0x322 -> validator ->
msg 0x326 commit; docs/re/_wip_tP10SHIPL6.md F1/F2/F3, _wip_tP10SHIPL6TARGETS.md
F10/F11/F16). THIS iteration measures the two PRESENTATION laws the D48a
witness describes and ports them: the CURSOR SWAP and the WHITE/DARK LEADER
LINE. Both are PRESENTATION-role legs that READ the already-ported predicate —
no new trigger, no second resolver (D46 compliant).

Method: static decode of the BatModeWnd mouse-motion handler from SAVE runtime
bytes (scripts/tP10SHIPL2_decode.py, save 54/56.sav H=0x88 P0=0x1bf450 — the
restored image is corrupted across 0x16000..0x17000, tNOTATION-1) cross-read
against work/r331_disasm.txt (identical bytes at 0x1b2d9..0x1b384 and 0x1be10,
so the disasm is trustworthy on THIS page; the runtime decode is the citation).

## F1 (MEASURED) — THE CURSOR-SHAPE SELECTOR: id = base + mode-offset + hover.
fn 0x1be10 (runtime-verified bytes, r331_disasm 8412..8435):
```
0x1be13  edx = ds:0x7d35e ; cmp edx,[eax+0x41] ; jne 0x1be59   ; ACTIVE window only
0x1be1e  bl  = [eax+0xb7]        ; the MAP MODE byte (0 idle / 1 TARGET / 2 ship / 3 z-drag)
0x1be24  edx = [eax+0xb8]        ; the window's CURSORSHAPE base (windows.txt)
0x1be2a  bl==1            -> edx += 8      ; TARGET MODE
0x1be34  bl==2 or bl==3   -> edx += 6      ; ship-select / z-drag
0x1be41  [eax+0xaf] != 0  -> edx += 1      ; A CLIP IS UNDER THE CURSOR
0x1be4b  eax = 0x7a35c ; ecx = 0 ; ebx = 0 ; call 0x5a1e4
```
0x5a1e4 (t344 S1.3, already banked) forwards to 0x30a60(lib=[gsystem+0x733],
id=edx) which selects MOUSE.SHP record `id` (fn 0x64ea9 geometry query, call
site 0x30aa7). So in the system view (windows.txt L1186 `CURSORSHAPE 2` on
BatModeWnd, the ONLY two windows carrying the key — cosmos L216 is the other):
  idle      + no clip -> MOUSE.SHP k2   ; idle      + clip -> k3
  TARGET-1  + no clip -> MOUSE.SHP k10  ; TARGET-1  + clip -> k11
  mode 2/3  + no clip -> k8             ; mode 2/3  + clip -> k9
THE GLYPH CONTENT CORROBORATES THE USER WITNESS (D48a "plain circle over
non-targets, reticule = light-blue ring + red cross over targetables").
mouse.shp decoded with the t61/t197 codec (scripts/r1_shp_unifiedlaw.py
parse + the C++ ShapeLibrary dims law: bbox quad at rec+0x08, stream at
rec+0x18, dims = bbox DIFF; game.pal 6-bit scaled v*255//63), 12 records,
k2/k3/k8..k11 ALL 17x17 with bbox (-8,-8)-(8,8) = centred hotspot
(hotspot = (-left,-top) = (8,8)). Re-measured 2026-12-27 with the validated
parse (an ad-hoc u32-pair read at 0x18 gives a bogus 8x8 — do NOT re-derive
dims that way): k10 renders as a filled light-blue disc/ring and k11 as the
same disc with a RED CROSS over it (red column x=8 rows 2..15 + red row
y=8, indices 81/82/83).
  k2  indices {146..151, 193, 240}  = a GREEN ramp      (16,165,36 .. 12,36,48)
  k3  indices {96..101, 144,145}    = a BLUE ramp + yellow (0,48,93 .. 105,218,255; 210,255,8)
  k8  indices {0,15}                = black/white 16x16 (mode-2/3 base)
  k9  indices {0,15}                = black/white 16x16
  k10 indices {105..107,109..111,151} = LIGHT-BLUE ramp only (24,48,109 /
      48,80,137 / 68,109,161 / 105,153,202 / 125,186,230 / 149,214,255)
  k11 indices {81,82,83} + k10's set = THE SAME LIGHT-BLUE RAMP **PLUS REDS**
      (81=133,32,64  82=186,36,56  83=222,60,52)
=> k11 is literally "light-blue ring + red cross" (the user's words) and k10
   is the same ring WITHOUT the red. THE WITNESS IS EXPLAINED BY DATA, not
   inferred. The "+1 = clip under cursor" term IS the reticle swap.
NOTE t344 S5 banked live witnesses of ids 4 and 5 (the 78x47 screen-corner
variants produced by the OTHER producer, fn 0x54650's corner-mode chain, mode
+4) — a different producer, no conflict: 0x1be10 adds 6/8, 0x54650 adds 4.

## F2 (MEASURED) — THE LEADER LINE: drawn on the HOVER pass, colour IS the
## validator's verdict. THE WHITE/DARK RULE IS THE RANGE/FLAG GATE MADE
## VISIBLE (help.txt batlw page 2 corroborates: "The line pointing at the
## target you have selected will be WHITE if you are IN RANGE, or DARK if you
## are OUT of range").
Map mouse-motion arm (runtime 0x1b232..0x1b384; disasm 7505..7620):
```
0x1b232  cmp [ebp+0xb7],4 ; je exit                       ; not the z-commit mode
0x1b23f..0x1b257  bounds test (x in [ebp+8..+0x10], y in [ebp+0xc..+0x14])
0x1b25b  OUT OF BOUNDS -> [win+0xaf]=0 (no hovered clip),
         [win+0x1d0e]=0x49742400 (the z-sentinel), repaint 0x1d7dc, RET
0x1b27f  cmp [win+0x4f2f],0 ; jne exit                    ; modal guard
0x1b28c  edi-=esi, ecx-=ebx (click delta) ; call 0x1bdb4(ebp, dx=x, ecx=y,
         ebx=dx, edi=dy) = THE CLIP HIT-TEST -> writes [win+0xaf]
0x1b2a6  [win+0xaf]==0 -> mode 2 -> 0x1bb70, mode 3 -> 0x1bd80 (z-drag legs)
0x1b2d0  repaint 0x1d7dc(0)
0x1b2d9  cmp [ebp+0xb7],1 ; jne 0x1af7c      *** TARGET MODE ONLY ***
0x1b2e6  edx=[win+0xaf] ; test ; je exit     *** AND a clip is hovered ***
0x1b2f4  bl = [clip+0] = CLIP KIND
0x1b2f6..0x1b311  ACTION MAP: kind 2 (SHIP)->al=3, kind 3 (LANE)->al=4,
                  kind 1 (PLANET)->al=2, other -> al=0   (SAME map as the
                  click arm 0x1b96a..0x1b984, byte-identical table)
0x1b311..0x1b336  post msg 0x322: eax=0x7a35c, ebx=0x322, ecx=al,
                  push [clip+1] (the hovered OBJECT record),
                  edx = [[win+0xab]+0x41] (destination window)
0x1b33b  cmp eax,-1
0x1b340    ACCEPTED -> edi = 0xf3     *** THE COLOUR INDEX ***
0x1b345    (else)   -> edi stays 0x6b
0x1b345..0x1b374  call 0x5bf71( clip-rect = ebp+4,
                  x0 = [[win+0xb3]+0x27]>>16, y0 = [[win+0xb3]+0x25]>>16,   ; ARMED clip
                  x1 = [[win+0xaf]+0x27]>>16, y1 = [[win+0.af]+0x25]>>16,   ; HOVERED clip
                  mode = 0, colour = edi )
0x1b37c  xor eax,eax ; ret
```
fn 0x5bf71 IS A BRESENHAM LINE DRAWER (prologue `push ebp/mov ebp,esp/add
esp,-0x58`; args [ebp+8]=clip-rect ptr (its +4/+8 are W-1/H-1, +0/+0xc/+0x10
the origin triple — 0x5bf81..0x5bfe9 clips), [ebp+0xc]/+0x10 = x0/y0,
+0x14/+0x18 = x1/y1, +0x1c = MODE (0 = solid, 1/2 = the 0x5c4b1 branch legs),
+0x20 = the PALETTE INDEX written byte-for-pixel `mov BYTE PTR [edi],al`
0x5c4b8). Callers at 0x2fe6e..0x2febe (a 4-segment RECT helper) confirm the
arg shape.
COLOUR MEASUREMENT (extracted/ascend01/data/game.pal, 6-bit scaled v*255//63):
  0xf3 = (63,63,63) -> (255,255,255) WHITE
  0x6b = (17,27,40) -> (68,109,161) dark slate blue  *** "DARK" ***
So the two-line law is:
  LINE = armed-clip centre -> hovered-clip centre; WHITE iff the 0x322
  validator ACCEPTS (in range + target-flag), DARK otherwise.
ROLE DISCIPLINE (D46): this leg is PRESENTATION + PREDICATE-QUERY. It posts
the SAME msg 0x322 the click arm posts, but it DISCARDS everything except the
accept bit — no 0x326 commit is posted from here (the commit posts at 0x1b9c7
in the click arm only). So hovering the cursor asks the validator "would this
be accepted?" and paints the answer. Porting it must NOT add a second order
path: it calls the EXISTING requestAttack/requestAttackPlanet/requestAttackLane
predicates in QUERY form.
THE LINE'S ENDPOINTS ARE CLIP RECORDS, not world positions: [win+0xb3] = the
ARMED clip (the selected ship's clip), [win+0xaf] = the HOVERED clip; +0x25/+0x27
are the clip's SCREEN y/x in 16.16 (sar 16 at both reads). The port already
keeps screen positions for the ship marker and the hover targets (systemOrbits
dots / lane hover / shipObjs), so the port's line = ship screen centre ->
hovered target screen centre.

## F3 (MEASURED) — WHERE THE ARMED CLIP COMES FROM, AND THE NULL GUARD GAP.
[win+0xb3] (the map's ARMED clip) writers on this page: 0x1b1fc `mov
[ebp+0xb3],ebx` (the click arm's disarm path, which then posts msg 0x320 and
clears [win+0xb7]=0) and 0x1b9df (the click arm after an ACCEPTED 0x322 ->
`[win+0xb3]=0`). The leader-line leg 0x1b35c dereferences [win+0xb3] with NO
null test — the vendor relies on mode 1 only ever being armed while an armed
clip exists. THE PORT MUST GUARD (its armed state is the rail row click, which
does not create a clip), and the guard's behaviour is a NAMED SEAM, not a law:
if no ship marker is on screen, draw no line.

## F4 (MEASURED) — THE MODE-1 EXIT AND THE HOVER-OFF CASE.
0x1b25b (out-of-bounds hover) clears [win+0xaf] -> the 0x1b2e6 `je` skips the
line: NO LINE when the cursor leaves the field or hovers nothing. It also
does NOT clear the mode, so the arm survives (matches F2 of the L6 doc: a
refused/empty click keeps the crosshair armed). The port's sysPointValid
already mirrors [win+0x1d0e] (the z-sentinel) — reuse it for the out-of-field
case.

## PORT (what ships this iteration)
1. `SysCursorMode`/`sysCursorShape` + `sysTargetLineColor` + `SysTargetHover`
   in sysview.h = F1's id law (base 2 + {0,8,6,6} + hover) and F2's colour
   law, as TESTED pure functions.
2. campaign.h: each request* validator split into a CONST predicate
   (`attackShipPredicate`/`attackPlanetPredicate`/`attackLanePredicate`) +
   the commit tail that calls it. ONE predicate body shared by the hover
   line and the click — they cannot diverge, and the hover cannot commit
   (pinned: `gizmotarget_lanePredicateAloneNeverClosesALane` etc.).
3. ui.cpp hover leg: while armed (sysArmedGiz >= 0) every motion resolves
   the hovered clip with the click chain's OWN hit helpers (hitOrbitDot +
   sysDotVectorIndex + sysShipHit + sysHoverHit + sysFieldPickPrefersDot —
   one hit law), queries the const predicates, stores SysTargetHover.
4. ui.cpp paint leg: leader line armed-ship screen pos -> hovered-clip
   screen pos (ship pos / planet pos / LANE STUB), colour
   sysTargetLineColor(accepted) via chromePaletteArgb, drawn after the
   bodies, before the hover text. No hovered clip -> no line (F4). No ship
   marker -> no line (F3 guard, the vendor derefs unguarded).
5. ui.cpp cursor: makeShapeCursor() decodes a mouse.shp record to an
   SDL_CreateColorCursor (double-decode sentinel marks the transparent
   skip-runs; hotspot = (-left,-top) = the 17x17 glyph centre), installed
   on id change via sysCursorShape(kTarget, anyClipHovered), restored to
   the arrow OUTSIDE the system-view paint branch every frame (the 0x1be13
   active-window gate).
6. PINNED: rewrite/tests/test_gizmotarget_tp10tm.cpp (6 tests — cursor id
   law, colour law, predicate-agrees-and-never-mutates x3, no-hover-no-
   line). Suite 1175/1175.
7. PIXEL WITNESS scripts/tGTM_witness.sh (p13 boot chain on the repro
   save, --dbg-attack-demo): after arming via the gizmo row, WARPING onto
   the enemy draws 15 WHITE (255,255,255) pixels in column x=236 between
   the ships (236,220)-(236,239) that are absent in the warp-off shot
   (0 removed pixels — the line adds, never erases), and the hover
   COMMITTED NOTHING ("ui sysview attack" never appears until a click).
   The warp-on/warp-off/warp-on cycle (cursor id flip 10<->11) runs the
   SDL_CreateColorCursor/SetCursor path live without a crash; cursor
   GLYPH pixels are Xvfb-invisible (X overlay), so glyph correctness rests
   on the measured decode above, not on the screenshot.
   NAMED RESIDUE: the DARK (refused) line colour is pinned at unit level
   (sysTargetLineColor(false)==0x6b + predicate agreement) but has no
   pixel witness yet — the demo state has no out-of-range hoverable
   target. A refused-hover screenshot needs a save with an out-of-range
   enemy or an unflagged-planet hover.

## HONEST LIMITS
- The cursor GLYPH swap is proven by (a) the measured k10/k11 glyph
  content, (b) the id law pins, (c) a live SetCursor run without crash —
  NOT by a pixel screenshot of the cursor (Xvfb limitation, named above).
- The leader line endpoints are the clips' PROJECTED screen anchors
  (ship pos / planet pos / lane stub), the port analog of the vendor's
  clip +0x25/+0x27 sar-16 reads (F2); the vendor's exact anchor for the
  lane stub clip is [inferred] to be the same stub point the dropline
  starts from.
- The +1 cursor term is ANY clip (0x1af60 sets [win+0xaf] for ANY hovered
  clip; the 0x1b2d9 validator leg only runs for kinds 2/3/4), so hovering
  the SUN in target mode shows the red-cross cursor with NO line — the
  sun has no validator and no line target. That asymmetry is the
  vendor's measured behaviour, not a port gap.
