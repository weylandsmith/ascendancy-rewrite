# tSHIPYARD-6b — THE STAT-BAR X ORIGIN IS STATIC (the caller-locals theory REFUTED); the full bar-strip draw law MEASURED

Task: tSHIPYARD-6b (queue row 1, first half) — the design readout's five stat
bars, blocked since tSHIPYARD-6 on "the bar-row X origin [ebp+0xe] is a
caller-locals value with no writer inside repaint 0x4e6f8".

## F1 — THE FRAME MATH IN tSHIPYARD-6 F6(a) WAS WRONG BY THE PROLOGUE PUSHES (the blocker dissolves)

tSHIPYARD-6 F6(a) computed "[ebp+0xe] == caller's entry-esp MINUS 0x74" from the
prologue `push ebx/ecx/esi/edi/ebp; mov ebp,esp; sub esp,0xf4; sub ebp,0x82`
at 0x4e6f8..0x4e705 — but that arithmetic DROPPED the call's return address and
the five push bytes. Correct arithmetic (E = caller esp at the call):
after call E-4; after 5 pushes E-0x18; ebp = E-0x18-0x82 = E-0x9a;
[ebp+0xe] = E-0x8c, and the callee's locals span [E-0x118, E-0x18) — E-0x8c is
INSIDE THE CALLEE'S OWN FRAME, at local slot esp+0x2c. The
"caller-locals" reading was a signed-offset slip; no caller walk is needed.
Corroboration: a modrm-correct census (scripts/tSHIPYARD6b_paintcallers.py —
the naive `ff 0c` scan MISSES every `ff 53 0c` mod=01 form; correct scan finds
224 slot-0xc sites) shows EVERY paint dispatch is `xor edx,edx / mov eax,win /
call [class+0xc]` with ZERO stack args — a caller-locals read would be garbage
in every window, and the other windows' paints work.

## F2 — THE WRITER IS THE RECT COPY AT 0x4ece9..0x4ecf3; [ebp+0xe] IS THE CLIP-RECT d1 AND ITS VALUE IS THE CONSTANT 7

The repaint's readout block (0x4eae3, gated `[win+0xbd]!=0`, cleared at
0x4ed7f — a ONE-SHOT repaint after a design change) builds a 5-dword rect
struct at [ebp-0xa..+0x6] from IMMEDIATES ONLY (0x4eaf3..0x4eb1f):

    d0 = 0x484f8      the design-screen draw-target descriptor (runtime-filled;
                      the blit reads surface ptr/[w]/[h] at d0/+4/+8, 0x5cabc..0x5cabe)
    d1 = 7            x0        d2 = 7   y0
    d3 = 0x130        x1        d4 = 0x66 (102) y1

0x5e940 clips d3/d4 against the surface's w/h (its own locals only — it does
NOT write the rect), 0x55240 intersects d1..d4 with the surface window rect
(0x55208 reads [0x7a35c+0x3006/+0x300a]). Then 0x4ecd8/0x4ece6
`lea edi,[ebp+0xa] / lea esi,[ebp-0xa]` + five movsd (0x4ecef..0x4ecf3) copy
d0..d4 into [ebp+0xa],[ebp+0xe],[ebp+0x12],[ebp+0x16],[ebp+0x1a].
So [ebp+0xe] = d1 = 7 (constant clip-x0) and [ebp+0x16] = d3 is the slot the
bar loop overwrites each iteration with the CLIP x1 (0x4ed2a/0x4ed4d — the same
[ebp+0x16] the blit reads as rect.d3). Nothing between 0x4eb1f and 0x4ece9
writes the struct (the 0x53dd8 style copy at 0x4eb4b writes a DIFFERENT struct
at [ebp-0x3e]; the 0x2fb38 text args copy at 0x4ec51 reads from it).
tSHIPYARD-5 F5's "runtime scratch" and F6(a)'s "caller-supplied runtime value"
are BOTH REFUTED: the bar-row X origin is a compile-time constant.

## F3 — THE FULL BAR-STRIP DRAW LAW (0x4ecf7..0x4ed78, all inputs static)

Bar VALUES (tSHIPYARD-6 F4, unchanged): the five dwords [ebp+0x1e..0x2e] =
rec+0x00 WEAPONS / +0x04 SHIELDS / +0x10 DRIVES (hull-seeded [rec+0x14]) /
+0x20 SENSORS / +0x18 POWER, loaded 0x4eca3..0x4ecf4.

GIZMO-COLUMN IDENTITY OF THE FIVE SUMS (measured this iteration, save census
scripts run this session, 76/76 gizmo rows): rec+0x00 = SUM of gizmo +0x52 =
the file LEVEL column on Cat-0 (weapon) rows (10/10 nonzero rows exact);
rec+0x04 = SUM +0x56 = Level on Cat-1 (shield) rows (6/6 exact); rec+0x10 =
[rec+0x14] + SUM +0x5e = hull base + Level on Cat-2 (drive) rows (5/5 exact);
rec+0x20 = SUM +0x62 = Level on Cat-3 (scanner) rows (6/6 exact); rec+0x18 =
SUM +0x66 = the POWER column on Cat-4 (generator) rows (5/5 exact — matches
OQ-019's closed "generator Power->+0x66"). The +0x5a column is NEVER summed.
HULL DRIVE BASE [rec+0x14]: 0 in 70791/70791 readable ship-table rows
(hull 1 x64939, hull 3 x5806, hull 2 x46 — scripts/tSHIPYARD6b_statcensus.py
run against the row+0x14 mirror; the heap design record itself is not in the
Memory member, so the ship-table mirror is the measurable copy).

THE LOOP (0x4ed04..0x4ed78, read byte-exact this iteration — an earlier draft
of this F3 mis-read the two accumulators; the accumulators are:
  [ebp+0x5e] stat dword index 0,4,8,0xc,0x10 (0x4ed2d indexes [eax+ebp+0x1e]),
  [ebp+0x56] FRAME, +1 PER BAR only (0x4ed0c/0x4ed15/0x4ed1c run ONCE per bar;
             the inner loop's `inc esi` at 0x4ed69 feeds ONLY the 15-count at
             0x4ed75 and is overwritten next bar),
  [ebp+0x76] Y, +14 PER BAR (same inter-bar block; init 20 at 0x4ecfe),
  edi        X, +14 PER CELL (0x4ed6a), RESET to 0x28=40 at 0x4ed34 EVERY bar
             (the `mov edi,0x28` at 0x4ed34 is INSIDE the per-bar block),
  [ebp+0x16] clip x1, recomputed per bar at 0x4ed24/0x4ed4d):

    bar i = 0..4:  FRAME = 7+i,  Y = 20 + 14*i,  clip x1_i = 46 + (stat_i*14)>>2
                   (0x4ed24 [ebp+0xe](=7)+0x27, then += stat*14/4 signed at
                    0x4ed3d..0x4ed4d; stat<=0 leaves x1=46)
      cell j = 0..14 (0x4ed75 `cmp esi,0xf / jge`):
        blit 0x5caac(rect=&[ebp+0xa], librec=[ebp+0x66], frame, X=edi, Y=[ebp+0x76])
        push order 0x4ed58..0x4ed68 = (Y arg5, X arg4, frame arg3, lib arg2,
        rect arg1); the blit adds rect.d1 to arg4 and rect.d2 to arg5
        (0x5cb44/0x5cb4a) and indexes the lib record table at
        [lib + 8*frame + 8] (0x5cb4d..0x5cb5b) — the tSHIPYARD-4b idiom:
        frame IS the .shp RECORD INDEX.
        => X = 40 + 14*j + rect.d1(=7)  = 47 + 14*j   (RESET every bar)
           Y = 20 + 14*i + rect.d2(=7)  = 27 + 14*i   (one row per bar)
      clip rect (built 0x4eaf3..0x4eb1c, d3 overwritten per bar): x0=7, y0=7,
      x1 = 46 + (stat_i*14)>>2, y1 = 102.

    THE SPRITE: slot [0x6fd8a] census over 4141 banked saves = 35 in 4141/4141
    (scripts/tSHIPYARD6b_slotcensus.py, same anchor method as
    tSHIPYARD4b_listwin) = gwshare.txt non-blank line 35 = `data\shipicon.shp`
    — the SAME lib the system-view ship-row pip uses (already loaded by the
    port, ui.cpp shipiconLib). Its records 7..11 are FIVE 12x12 sprites
    (bbox 0,0..11,11; rec6 is 14x12, recs 1..5 are 6x6, rec0 header differs) —
    exactly one cell glyph per stat category. Frames 12..81 (the inner-loop
    frame counter never reaches them per bar — frame advances only per bar, so
    the five bars use EXACTLY records 7,8,9,10,11) — the lib boundary matches
    the five stats exactly.

    VISIBLE LAW: bar i is the row y = 27+14i (rows 27/41/55/69/83, all inside
    the y<=102 clip), cells shipicon record 7+i at x = 47+14j, j=0..14, each
    cell visible iff its left edge passes the bar's clip: 47+14j < 46 +
    (stat_i*14)>>2, i.e. cell j shows (>=1 px) iff stat_i >= 4j+1; full cell
    iff 47+14j+12 <= x1 iff stat_i >= 4j+4. A cell at the boundary paints
    PARTIALLY (the blit clips mid-sprite at x1 — 0x5cba0..0x5cbfd partial-clip
    path). stat_i = 0 paints nothing (x1=46 < 47).

    WITNESS (work/screens/t253/design2_defenses_game.png, 640x480 native,
    measured this iteration by colour-cluster scan): WEAPONS bar red ink x
    47..81 y 26..38 (three cells at pitch 14 from x=47 — cell j spans
    47+14j..58+14j), SHIELDS one blue cell x 47..59 y 40..52, DRIVES yellow
    ink x 52..67 y 56..60 — cell 0 (47..58) plus SEVEN px of cell 1, i.e. the
    clip cut cell 1 at x=67: x1=67 => (stat*14)>>2 = 21 => drives stat = 6,
    a direct witness of the clip law x1 = 46 + (stat*14)>>2 on a boundary
    cell. SENSORS row y 69..83 EMPTY (stat 0 -> x1=46 < 47, nothing paints).
    POWER ink x 47..84 y 82..94 (three cells). THE CLIP ORIGIN IS
    SCREEN-ABSOLUTE: rect d1/d2 = 7,7 land the bars at SCREEN (47+14j,
    27+14i) — NOT panel-relative to kShipDesignPanel{7,114,...}. NOTE the
    right-hand rail in this witness is the gizmo CHOOSER list (defenses tab),
    not the ship's loadout — the witness pins GEOMETRY and the clip law, not
    the stat-sum semantics (those rest on the save census above).

## F4 — CONSEQUENCE

tSHIPYARD-6's "MEASURED BUT DELIBERATELY NOT PORTED: the five stat bars (X
origin unresolved)" is SUPERSEDED: origin resolved (clip d1 = 7 constant), full
draw law above, sprite lib identified from 4141 saves. Ported: pure law
designStatBarCells (rewrite/src/ui/shipdesign.h) + paint in ui.cpp + pin
test_statbars_tshipyard6b. The race-name prefix half of queue row 1 is
unchanged (needs a species-roster model decision, not a measurement).

## METHOD NOTES (for the next walker)
- scripts/tSHIPYARD6b_paintcallers.py: modrm-correct `call [reg+disp]` census.
  The naive `DATA[i]==0xff && DATA[i+1]==0x0c` scan finds 23 sites and MISSES
  every `ff 53 0c` (mod=01 disp8=0x0c) — 224 real slot-0xc sites. Any future
  vtable census MUST decode modrm.
- scripts/tSHIPYARD6b_slotcensus.py: slot [0x6fd8a] -> gwshare line census
  over the save bank (same B-anchor trick as tSHIPYARD4b_listwin).
- The class table at obj1 0x88ac4 = [ctor 0x4d9a8, 0x30d08, msg 0x4dd50,
  paint 0x4e6f8, 0x311b8, 0x316f0]; installed into [win+0xa7] at 0x4d956.
  The paint slot is +0xc. (Slot +0x10 `call [ebx+0x10]` sites exist —
  0x2a3bd,0x30ff9,0x317a5,0x317fd,0x3abf2,0x3d7d2,0x477d5,0x4e33c — but the
  SHIPDESIGN class's slot +0x10 is 0x311b8, not the repaint; the repaint is
  reached ONLY through +0xc.)
