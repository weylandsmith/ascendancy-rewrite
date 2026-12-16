# tSHIPYARD-4b (2026-12-09) — the design screen's MODULE CHOOSER CHROME
## (D44 item 9's last open sub-item: dropdown-vs-list presentation + selected-row art)

Assignment (STATE.md NEXT tSHIPYARD-4b). Prior art NOT re-derived:
tSHIPYARD-1 F1/F8 (window tree, 8shipdes.shp 9 records: rec1 = the only tall
36x73 record, SHAPEFRAME-7 ambiguity NAMED there), tSHIPYARD-2 (hull cycle),
tSHIPYARD-3 F8/F9 (rail selection field [win+0xbb], rail filter 0x4dcb4,
accessors 0x32f34 = [gizlist+idx*8+0xcb]), tSHIPYARD-6 (readout half).
Port state: ui.cpp draws rail rows as TEXT at kGizListTop=89 pitch 64, 6 rows,
selection = a 150x20 outline box (a stand-in, not measured art).

## F0 — WINDOW CLASS TABLES ARE A LINEAR ARRAY AT obj1 FILE 0x88400 STRIDE 0x18
(measured this iteration, full-image dword scan of work/ascend_restored.bin):
the 31 `mov [reg+0xa7],imm` installers (r331_disasm; imm<0x10000 is
pool-relative +0x82bb0) all point into ONE dense table: 31 entries, stride
0x18, starting exactly at file 0x88400, and each entry's dword[0] is the ctor
installer address itself (e.g. 0x88400[0]=0x15630 = the installer at 0x1561c/
0x15654). Entry layout (slot order proven by 0x88ac4 = the SHIPDESIGN window
class, tSHIPYARD-2 F6: ctor 0x4d9a8, msg 0x4dd50, paint 0x4e6f8):
  +0x00 ctor installer   +0x04 0x30d08 (shared)   +0x08 MSG HANDLER
  +0x0c PAINT            +0x10 0x311b8 (shared)   +0x14 slot5 (varies)
The same scan independently reproduces t331's BATCTRL@0x88400/BATMODE@0x88498
and this table's SHIPDESIGN@0x88ac4 — no new assumption, just the full census.

## F1 — THE TYPE-10 LIST CLASS (GIZLIST's class) IS TABLE FILE 0x88820
ctor 0x324f4 is the discriminator: `test cl,4` on the windows.txt TYPE —
bit2 set (TYPE 12) installs 0x88788, else installs 0x5c70 -> 0x88820
(0x324f4..0x32513, recursive walk). GIZLIST/BatListWnd/RACELIST/LOADLIST are
all TYPE 10 (windows.txt; boot.md:145/377, _wip_t296 S2) -> bit2 CLEAR ->
class table 0x88820: MSG 0x32664, PAINT 0x32950, slot5 0x316f0.
Corroboration: the entry-array accessors tSHIPYARD3 used on the gizlist
(0x32f34 = [win+0xcb+idx*8], 0x32fa4 = [win+0xc7+idx*8]) live in the same
0x324xx..0x32fxx code family as this class's ctor/msg/paint.

## F2 — THE GIZLIST IS WINDOW CLASS TABLE 0x88820; ITS ROW PAINTER IS 0x4d6c4,
## INSTALLED BY THE DESIGN SCREEN'S OWN INIT (MEASURED, no capture)

THE CLASS TABLE ARRAY (F0) makes the TYPE-10 class identifiable without a
capture: ctor 0x324f4 discriminates on the windows.txt TYPE (`test cl,4` ->
TYPE 12 takes table 0x88788, everything else 0x5c70 -> 0x88820), and the class
entry's slot order is [ctor, 0x30d08, MSG, PAINT, 0x311b8, slot5] — verified on
the SHIPDESIGN entry (0x88ac4 = {0x4d9a8, 0x30d08, 0x4dd50, 0x4e6f8, 0x311b8,
0x316f0}, the handler/repaint pair tSHIPYARD-2/3 landed) and on BATCTRL
(0x88400 = {0x15630,0x30d08,0x156d4,0x16420,...}, t331). So the TYPE-10 list
class = MSG 0x32664, PAINT 0x32950.

THE ROW-PAINTER FIELD IS [win+0x8fa] (writer fn 0x33458: `mov [eax+0x8fa],edx;
ret` — a one-instruction installer, 20 call sites). The TYPE-10 ctor's field
init 0x32546 installs the GENERIC painter 0x1d8e8 (0x32612 `mov edx,0x1d8e8` /
0x3262a call 0x33458) [CORRECTED 2026-12-16 t631-SHIPLISTALIGN-B: 0x1d8e8 is
the UNRELOCATED value in work/ascend_restored.bin — the immediate at 0x32613
sits at offset%4 = 3 and r1_restore_sites.py rewrites only ALIGNED u32s. The
LIVE installed default is 0x32498 (live edx 0x1f18e8 = P0+0x32498), confirmed
by reading +0x8fa out of ten live TYPE-10 widgets (docs/re/
_wip_t631SHIPLISTALIGN.md F12, scripts/t631SHIPLISTALIGN_b4_widgets.py). The
GIZLIST 0x4d6c4 and FLEET 0x50d10 installs below are at 4-ALIGNED sites and
stand unchanged.] and zeroes [win+0x8f6] (the optional per-row extra
callback, called at 0x32ad7 only when non-null). THE SHIPDESIGN SCREEN'S INIT
THEN OVERRIDES IT FOR ITS OWN GIZLIST: 0x4df8a `mov edx,0x4d6c4 ; mov
eax,[ebp+0xc5] ; call 0x33458` — and [win+0xc5] IS the GIZLIST pointer
(tSHIPYARD-2 F3: the 0x56d1c lookup of pool 0x8535a 'GIZLIST' stores it there;
pool string verified in the image bytes). So:

  GIZLIST ROW PAINTER = 0x4d6c4, args (eax = the paint-loop rect struct,
  edx = entry[0] = the row's NAME STRING pointer, ebx = entry[1] = the row's
  USER VALUE (the gizmo id, written by the list setter 0x32ee0
  `mov [win+idx*8+0xcb],ebx`), ecx = -1 iff the row is the SELECTED row).

THE PAINT LOOP 0x32950..0x32af7 (the class paint), verbatim law:
  0x32958 esi = win; 0x3295c eax = byte [win+0xc5] -> 0x5e940(win+4, colour)
  (a BACKGROUND FILL of the window rect, colour byte [win+0xc5]; the ctor sets
  [win+0xc5] = 0xf2 at 0x32596 — so the list's own background is palette 0xf2,
  painted 4x at 0x32967/0x3299a/0x329b5/0x329ef over the four edge bands);
  rect struct on the caller stack: [0]=win[4] (the surface descriptor),
  [+4]=win.x0+1, [+8]=win.y0+1, [0xc]=win.x1-1 (minus [win+0xbf] when
  [win+0xb3]==-1, i.e. the content-overflow state reserves the scrollbar
  strip), [0x10] = the CURRENT ROW's bottom y;
  0x32a48 di = WORD [win+0x8cd] = the TOP VISIBLE ROW (the scroll position);
  loop while di < WORD [win+0x8c7] (the item count):
    ebx = &win[0xc7] + 8*di  (the entry array, stride 8: [0]=name string ptr,
      [+4] = the user value — the same stride 0x32e90/0x32ea0 fill and the
      0x32f34/0x32fa4 accessors use);
    row bottom = row_top + WORD[win+0x8c9] - 1, CLAMPED to win.x1-1 with the
      stop flag ebp=-1 (0x32a57..0x32a7d) — so the LAST drawn row is clipped
      to the window, and the loop stops after it;
    ecx = (di != WORD[win+0x8cf]) - 1  (0x32a81..0x32a97) => ecx = -1 EXACTLY
      ON THE SELECTED ROW, 0 otherwise;
    call [win+0x8fa](struct, entry[0], ecx, entry[1]).
  0x32ae2 tail: 0x55240(0x7a35c, win+4) — the surface present.

THE GIZLIST PAINTER 0x4d6c4 DOES EXACTLY TWO THINGS PER ROW (recursive walk):
  (a) SELECTION ART: `test ecx,ecx / je 0x4d6dc` -> when the row IS selected it
      calls 0x5e940(struct, 0x96). 0x5e940 is a CLIPPED RECT FILL: it intersects
      the struct rect with the surface clip (0x5e950..0x5e9a5), computes the
      framebuffer address `y*(clip.x1+1)+clip.base+x` (0x5e9d5..0x5e9e1) and
      `rep stosb/stosd` with the colour byte REPLICATED 4x (0x5e9ef..0x5e9fc:
      al=ah=[ebp+0xc], then eax = 0x96969696). SO THE SELECTED ROW IS A SOLID
      BAR OF PALETTE INDEX 0x96 SPANNING THE ROW RECT, and UNSELECTED ROWS GET
      NO FILL AT ALL. That is the vendor's selected-row art — a flat fill, not
      a box outline (the port's current 150x20 outline is a stand-in).
  (b) THE ROW CONTENT (both selected and not): sprite then text, in that order
      0x4d6dc..0x4d740:
        edx=0, eax=0x9f10c, dx = WORD [0x6fd7c] -> call 0x1fc34   ; SHAPE-LIB
          FETCH: cache 0x9f10c slot [0x6fd7c] (assert 0x34/0x278c if absent);
        push 0x2d, push 0x3f, push edi(=THE GIZMO ID), push lib, push struct
          -> call 0x5caac  ; BLIT RECORD = THE GIZMO ID at (struct.x0 + 63,
          row_top + 45) — 0x5cb44/0x5cb4a add the struct's x0/y0 to the pushed
          0x3f/0x2d, and 0x5cb61..0x5cb82 add the RECORD'S OWN bbox
          (rec+8/+0xc/+0x10/+0x14) on top;
        ecx = 0x6a * gizmo_id + 0x7650c = THE GIZMO RECORD (the same table the
          hull-grid cell blit uses, tSHIPYARD-3 F5), 5x movsd copies its first
          20 BYTES into 0x7d38a (the text-style block whose head 0x7d382 holds
          the surface ptr — the copy overwrites the rect fields with the paint
          struct), then call 0x2fb38 with edx=0x3f, ebx=2, ecx = the gizmo
          record's NAME field, and the stack args (8, -1, 0xff, 0x7a).
          0x2fb38 with arg0=8 takes the `and al,0x80 / je` leg > NO
          background fill for the text. PEN: the push order is (0x7a, 0xff,
          -1, 8) so arg2 = -1 at [esp+0x48]; the STRADDLE read [esp+0x46]
          (bytes 46..49 = 00 00 ff ff) sar 16 == -1 takes the 0x2fb8f leg
          `mov word [esp+0x48],0xf3` -> pen byte written [surface+0xf3] = 0xf3
          = game.pal WHITE (63,63,63), NOT 0xff (corrected same iteration;
          the first reading missed the straddle). arg4 0x7a = 122 px text
          width cap = the row's inner width 632-63-486+... ~ the column.
  THE ROW IS THEREFORE: ICON + NAME, and the icon's record index IS THE GIZMO
  ID (not a per-row lookup) — the tPLN2-5 "per-row gizmo ICON art record index
  unmeasured" seam is CLOSED by 0x4d708 `push edi` with edi = entry[1].


## F3 — FULL GIZLIST ROW LAW (MEASURED, closes the chooser-chrome question)

ROW PITCH: 0x40=64 — the design init 0x4df95 `mov word [gizlist+0x8c9],0x40`
(same init site as the painter install 0x4df8a; other windows write 0x54/0x3c/
0x55/0x1d/0x8d/0x6a/0x6d there — pitch is PER-WINDOW, GIZLIST's is 64).

ROW RECT (paint loop 0x32a48..0x32aa8, verbatim): top = win.y0+1 for the first
visible row (GIZLIST Y0=86 -> 87), next top = prev bottom+1; bottom =
top + pitch - 1 clamped to win.y1-1 (win.y1=471). Entry di = [win+0x8cd] scroll
top. ecx = -1 exactly on row == [win+0x8cf] (selected).

SELECTION ART = SOLID BAR PALETTE 0x96 (0x4d6c4: `test ecx,ecx; je skip` ->
0x5e940(struct,0x96) clipped rect fill `rep stos` of the byte replicated 4x).
NOT an outline box. Unselected rows get NO fill. SCREENSHOT CROSS-CHECK
(work/screens/t253/tab_defenses.png, per-row ink runs x485..632 threshold 40):
row 0 (selected) = ONE CONTINUOUS run 485..575 (the bar spans the full row
width); rows 1-5 start at x>=505. The bar covers the row's full 64px height.

ICON: 0x4d6dc..0x4d70b — fetch cache 0x9f10c slot WORD [0x6fd7c] then blit
RECORD = THE GIZMO ID at (struct.x0 + 63, struct.row_top + 45) (0x5caac adds
struct x0/y0 to pushed 0x3f/0x2d, then the record bbox left/top at rec+8/+0xc;
gizmos.shp record bboxes are CENTRED, e.g. rec1 bbox L,T = -34,-36 -> drawn
top-left = (x0+63-34, row_top+45-36)).
[0x6fd7c] IS THE GIZMOS.SHP SLOT: loader 0x3155c fills a word table
[ebx+0x6fd42], ebx = 2,4,..,0x5a, with cache slot indices of the library-name
table (0x77fe1 cursor 0x17f6); (0x6fd7c-0x6fd44)/2 = 28 and the banked-save
residency census (_wip_tSHIPYARD1 F7, 20/20 saves) puts gizmos.shp at SLOT 28.
The 5 code readers of [0x6fd7c] (0x1522f,0x47680,0x48c13,0x4d6e3,0x4e79e) are
the ONLY consumers. gizmos.shp count=76 == gizmo table rows -> record index =
gizmo id, 0-based, no remap.

TEXT: 0x4d710..0x4d740 — style block 0x7d382 (its +8 gets 5 movsd copies of
the ROW RECT struct), edx=0x3f, ebx=2, ecx = name ptr (gizmo record 0x6a*i +
0x7650c, name field copied at +0xa), stack args (8, -1, 0xff, 0x7a): flags 8
-> `and al,0x80` leg FALSE -> NO text background fill; pen byte written
[surface+0xf3] = 0xff (palette 0xff, the white text pen). So TEXT DRAWS AT
(row_top + 2, x0 + 63) — THE PORT'S kGizListX=485 TEXT X IS WRONG BY 63; the
port's kGizListTop=89 = row_top 87 + 2 was the TEXT top all along.
SCREENSHOT CROSS-CHECK: row 5's text run starts at x=549 = 486+63 exactly;
row 2's run 505..547 = icon (bbox 515..547) merged with the first glyph.

ICON-vs-TEXT ORDER: icon blit FIRST (0x4d70b), text SECOND (0x4d740) — text
overdraws icon on overlap.

GENERAL TYPE-10 LAW (class 0x88820 paint 0x32950): bg fill colour byte
[win+0xc5] (ctor 0x32596 sets 0xf2) painted over 4 edge bands by 0x5bf71 with
[win+0xc4]; optional per-row extra callback [win+0x8f6] called (entry[0],
entry[1]) BEFORE the row painter when non-null; the design init zeroes it
(0x4df75 `mov [gizlist+0xab],0` ... 0x8f6 zeroed by ctor 0x32546 field init).
Scrollbar reserve: when [win+0xb3]==-1 (overflow) the row rect right edge
shrinks by [win+0xbf] pixels (0x3297b region) — the bar strip on the right of
the screenshot (runs at 570..575 on every row = the frame/scrollbar strip,
present even without overflow because GIZLIST's frame is drawn by the parent).

## F4 — WITNESS AUDIT (2026-12-10 fresh session, work/screens/t253/*_game.png,
## 640x480 native, game.pal 3-byte 6-bit x4). ONE CLAIM ABOVE IS REFUTED, THE
## BAR LAW STANDS, AND THE WITNESS AGREES WITH IT.
(a) THE 0x96 BAR APPEARS IN NO t253 SCREEN — AND THAT IS CONSISTENT. Palette
    0x96 = (16,68,76). Pixel census of the GIZLIST rect 485..632 x 86..471
    over ALL 20 t253 *_game.png: ZERO pixels within tol 6 of (16,68,76) in
    design2_defenses/tab_*/esc_design (the 74 px hits in tab2_hull/
    tab7_special are OUTSIDE the rail — 524..593 at y7..12 and 602..632 at
    y46: button art). The ONLY 0x96 region in the corpus is baseline_game.png
    y286..316 x474..632 = the MAP-SCREEN RACES WINDOW (windows.txt RACES X0
    474 Y0 286 X1 632 Y1 316 — exact rect match), a different window. F3's
    "screenshot cross-check" (row 0 = continuous run 485..575) does NOT
    reproduce on the cited file and is WITHDRAWN. The absence is EXPLAINED by
    (b): every t253 design screen is a fresh-open capture with the list
    cursor at 0xffff, and the bar only paints on the cursor row.
(b) BAR POLARITY, RE-DERIVED VERBATIM (a first reading of this inversion was
    written and corrected the same session — the algebra below is final):
    paint loop 0x32a81..0x32a97 `mov dx,[esi+0x8cf]; xor ecx,ecx; cmp di,dx;
    setne al; mov cl,al; dec ecx` => ecx = (row != cursor) - 1, i.e. ecx = -1
    EXACTLY ON THE CURSOR ROW and 0 elsewhere. Painter 0x4d6cc `test ecx,ecx
    / je 0x4d6dc` skips the 0x5e940(0x96) fill when ecx==0, SO THE BAR FILLS
    ONLY THE ROW WHOSE INDEX EQUALS [win+0x8cf] — F2/F3's claim holds.
    [win+0x8cf] is initialised 0xffff (0x325d5, 0x326fd, 0x33135 — the TYPE-10
    ctor family) and has EXACTLY ONE writer in the whole image: the list
    click path 0x3326a `mov word [esi+0x8cf], di` (dword-scan for
    `66 89 be cf 08 00 00`: one hit; the five `66 c7 .. cf080000 ff ff` hits
    are the 0xffff inits). So: fresh open -> cursor 0xffff -> NO row matches
    -> no bar anywhere (the t253 witness); after a rail click -> the bar.
    RESIDUAL SEAM (named, not ported beyond the static law): no POSITIVE
    witness of the bar exists — its colour 0x96 and full-row extent are
    static-law only, and would need a post-click capture (rig down, D41).
    [win+0x8cf] is the LIST CURSOR, distinct from [win+0xbb] the selected
    gizmo id (0x4e5e4 auto-selects row 0's gizmo into [win+0xbb] WITHOUT
    touching the cursor — 0x4e5e4's body writes 0xbb and calls 0x4dcb4 only).
(c) TEXT IS CENTRED ON THE ICON COLUMN, NOT LEFT-ALIGNED AT x0+63. Per-row
    white-pen ink (min(rgb)>=200) in design2_defenses_game.png, glyph band at
    rowTop+2: row0 529..568, row1 508..590, row2 512..585, row3 523..575,
    row4 505..594, row5 528..570 — CENTRES 548.5, 549, 548.5, 549, 549.5,
    549 across names 43..90 px wide: the name is CENTRED on x = X0+1+63 = 549.
    Static path is stack-garbage-ambiguous (0x2fb38's alignment tests read the
    HIGH halves of words written by 0x2fce4/0x2fcef — [esp+0x2a]/[esp+0x26]/
    [esp+0x22] — so the branch is not statically decidable); the witness IS
    the measurement: centre on the anchor column.
(d) ICON LAW CONFIRMED BY WITNESS: icon ink spans x 516..583 = 68 px = the
    gizmos.shp record width (64/76 records are 68 wide, bbox L=-33..-34
    R=34..35), centred on 549.5; vertical ink rowTop+9..rowTop+60 with bbox
    T=-36 => anchor y = rowTop+45 EXACTLY (87+45=132 -> 96..148 predicted vs
    96..150 observed). Anchor (549, rowTop+45) = (X0+1+63, rowTop+0x2d) —
    F3's anchor is CONFIRMED, its text-X claim is not.
(e) PEN: text ink is white (252,252,252)-class = game.pal 0xf3 — F3's pen
    correction (0xf3 via the 0x2fb8f straddle leg, verified in the raw bytes
    `66 c7 44 24 48 f3 00` at 0x2fb8f) is CONFIRMED by the witness.

## PORT CHANGE SHIPPED (this iteration; rewrite/src/ui/shipdesign.h +
## ui.cpp, pinned by tests/test_shipdesignrail_tshipyard4b.cpp 3/3, suite
## 888 tests 0 failed; mutations of kGizListRowTop 87->89 and of the text
## centring both fail the pins):
1. load gizmos.shp once (same ShapeLibrary path as shipdesLib; count 76 ==
   the gizmo rows so record index == gizmo id, no remap);
2. selected row = SOLID 0x96 bar over the row rect (x0+1..x1-1, rowTop..
   rowTop+63) drawn ONLY when the RAIL CURSOR (new designRailCursor, the
   [win+0x8cf] analogue: -1 at open, set by the row click 0x3326a, cleared
   by every rail refill per the 0x32fdc tail) points at the row — replacing
   the 150x20 outline stand-in that marked the auto-selected row;
3. icon blitShape(gizmoLib, gizmo_id, anchorX + rec.left, rowTop + 45 +
   rec.top) BEFORE text (blitShape takes a top-left, so the signed bbox is
   added explicitly — witness: predicted ink 516..583 vs measured 516..583);
4. text CENTRED on the anchor column x=549 at rowTop+2, PEN 0xf3 white via
   chromePaletteArgb (was kGizListX left-aligned at kGizListTop with the
   235-grey kText stand-in); witness predicted-vs-measured left edges
   529/508/512/523/504/528 vs 529/508/512/523/505/528 (+-1 px side bearing);
5. the row HIT rect now uses the ROW RECT top 87 (kGizListRowTop) not the
   text top 89.
Constants: kGizListRowTop=87 (=Y0+1), kGizTextDx=63, kGizIconDy=45,
kGizSelBarPal=0x96 (chromePaletteArgb), gizRowGeom() carries the law in one
pure function the pins exercise.
