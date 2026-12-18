# _wip_tFLEETLISTR9 — the fleet-list KEYBOARD pager road (flow map R10)

Task: STATE.md NEXT ACTION tFLEETLIST-R9 (2026-12-18). Questions: (a) which
key(s) post msg 0x191/0x192 to STATSHIPLST, (b) does the key road arm the
hold-repeat timer fn_0x56374, (c) what does the port route today.
METHOD: capstone linear sweep over work/ascend_restored.bin (base-0, code
[0x14bb0,0x82bb0)) per flowmap-fleetlist.md F0 — scripts/tFLEETLISTR9_keys.py,
_probe2..probe5.py. No capture needed.

## F1 — THE COMPLETE 0x191/0x192/0x193 IMMEDIATE CENSUS (sweep, 140,149 insns)

Only 15 sites in the whole code region carry those immediates; after removing
the stack-offset noise (0x25bb8/0x25c44/0x2627a/0x26670/0x26689 `add eax,0x192`
are `esp+0x192` frame offsets, 0x240b9..0x247b3 are `ecx+0x190` struct offsets —
NOT msg ids), the msg-id sites are EXACTLY:

  0x3267f/0x32690/0x3269b  cmp dx, 0x191/0x192/0x193   (STATSHIPLST handler
                             fn_0x32664 CONSUMER dispatch — flowmap R7)
  0x32786                  mov ebx,0x193               (repeat teardown arm)
  0x3316a                  mov ebx,0x193               (trough-leave teardown)
  0x333de/0x333fb          mov edx,0x191 / 0x192       (the MOUSE gutter press
                             self-send, flowmap R7 — the ONLY poster)
  0x333f4/0x33411          mov ebx,0x191 / 0x192       (the repeat-timer slot
                             id for the same mouse road)
  0x3343b                  mov ecx,0x193

THERE IS NO OTHER POSTER IN THE ENTIRE CODE IMAGE. The key road does not post
0x191/0x192. (Cross-checked with the full caller census of both window-post
primitives — see F2 — 65 sites, none with a 0x191/0x192 id.)

## F2 — CALLING CONVENTION CORRECTION (matters for every future msg census)

The two window-post primitives take DIFFERENT msg-id registers:
  fn_0x56b5c (BROADCAST to all windows): msg id in EDX (0x56b64 `mov word
    [esp+8],dx`; ebx/ecx = args). Poster ids measured: 1 (0x57003), 2 (0x56f0f),
    3 (0x54976), 4 (0x54ab2), 5 (0x54b36), 0xd (0x53fa3, 0x55f82), 0xe (0x5548c),
    0xf (0x5531e).
  fn_0x56ca4 (TARGETED to one window): msg id in EBX (0x56ca8 `mov edi,ebx`,
    0x56cd7 `movsx ebx,di` before the handler call), target window slot in EDX,
    handler at [window+0xa7]+8. Poster ids measured: 1,2,6,7,8,0xd,0xe,0x32,
    0x34,0x51,0x53,0x320,0x322,0x326,0x1c02 (0x3339c) + computed ones.
The earlier probe that scanned edx-only for 56ca4 sites missed these — any
future msg census MUST read ebx for targeted posts.

## F3 — THE VENDOR KEY ROAD, END TO END (msg 3 is the key message)

TRIGGER: input pump fn_0x53d46 0x54823 reads [0x484a0] (key-available flag,
writer INT 16h AH=1/AH=0 reader at 0x2a6e3..0x2a737: [0x484c6]=char,
[0x484c4]=SCANCECODE low byte). PREDICATE 0x54832 `[core+0x48a6]==-1` (no
recorded macro) AND 0x54939 `[0x484a4]==-1`; gate 0x5494a exempts scancode 1
(ESC) and routes it to the dispatcher unconditionally.
DISPATCH: fn_0x54d18 (0x54d1f reads [0x484c4]) is THE GAME-LEVEL KEY
DISPATCHER — a scancode range tree, EVERY BRANCH AN GAME ACTION, NONE A
WINDOW MSG:
  sc 1 ESC -> 0x54e96 (close-top-window fn_0x57020 / macro-stop)
  sc 0x11 -> 0x54df2 ; sc 0x12 -> 0x54dd7 ; sc 0x13 -> 0x54ee7 (macro
    record/play: fn_0x5987c arm / fn_0x598a8 teardown / fn_0x598fc load at
    0x54f23, [core+0x48a6]/[+0x48aa] are the macro-state flags)
  sc 0x19 -> 0x54f41 (macro play road; also consumed by the pump itself at
    0x548a7 BEFORE the dispatcher — the 0x548b0..0x5492f block is the
    macro/recorded-input file path, NOT scrolling)
  sc 0x1f -> 0x54d74 ; sc 0x20..0x26 -> 0x54d5c/0x54d9c/0x54dc7/0x54e32/
    0x54e69/0x54e96 ; sc 0x2d -> 0x54dc7 ; sc 0x31/0x32 -> 0x54e24/0x54e16
  (debug toggles: `not [0x7884b]`, `not [0x78863]`, `not [0xa2048]`, all
   gated on the debug flag [0x10ba0]==-1 — t191 debugflags law)
  sc 0x1f 0x54d74 and 0x26 0x54d9c CALL fn_0x56e10 (= fn_0x56e13 head) which
  broadcasts MSG 2 (0x56f0f `mov edx,2; call fn_0x56b5c`) — a window-tree
  tick/refresh, carrying NO scancode.
FALLTHROUGH BROADCAST: if fn_0x54d18 returns -1 (unclaimed scancode, every
0x54f85/0x54fa4/0x54fd1/... `mov eax,-1` arm) the pump broadcasts MSG 3
(0x5495b..0x54976: edx=3, ecx=[0x484c6] CHAR, ebx=[0x484c4] SCANCODE,
call fn_0x56b5c). So windows CAN see keys — as msg 3 with the raw scancode in
ebx and the ASCII char in ecx.
REPEAT: key repeat is the DOS BIOS typematic (INT 16h returns repeats); there
is NO fn_0x56374 timer arm anywhere on the key road (fn_0x56374's only
callers in the pager road are the mouse arms 0x333f2/0x3340f — F1 census).

## F4 — STATSHIPLST RECEIVES msg 3 BUT DOES NOTHING WITH IT (R10 CLOSED AS
## MOUSE-ONLY, honest negative)

fn_0x32664 dispatch (0x3266f..0x326a0): dx<8 -> 0x328da; there 0x328da
`cmp dx,4 / jb 0x3292b`, and at 0x3292b `cmp dx,1 / je 0x326b8` else fall to
0x32935 -> fn_0x336b4 (the GENERIC handler). So msg 3 reaches fn_0x336b4:
0x336be `cmp dx,7 / jb 0x30f55`; 0x30f55 `cmp dx,2 / jb 0x30f9f`; 0x30f9f
`cmp dx,1 / je 0x30d37`; OTHERWISE 0x30fa9 `xor eax,eax; ret` — msg 3 is
DROPPED by the generic handler for every window (no scancode compare anywhere
in fn_0x336b4 or fn_0x30f55..0x30faf). FLEETWND's own handler fn_0x51cc4 is
the same shape (0x51ce5 dx<2 -> 0x5206f; dx==2 -> 0x51f0c; 0x1c01 -> 0x51f3b;
everything else -> fn_0x336b4) — msg 3 dropped too.
CONCLUSION: in the vendor, NO key scrolls the FLEET list. The 0x191/0x192
consumer arms at 0x327b3/0x32827 are reachable ONLY from the mouse gutter
self-send (0x333de/0x333fb) and the repeat timer armed there. R10 =
mouse-only. The port shipping NO keyboard fleet scroll is FAITHFUL, not a gap
— the STATE.md premise ("ANY measured key mapping is a real gap-closer") is
refuted by the census. (Any keyboard scroll the port added would be an
invention the input_surface_audit would rightly flag as vendor-divergent.)

## F5 — THE ROW-BAND TOP IS 47, NOT 52 (secondary; settles the discrepancy
## the R8 wip NAMED, via the vendor band walk + the t253 pixel check)

VENDOR (flowmap R1's hover road, fn_0x33058): 0x3319c `mov eax,[esi+0xc]`
(window rect top 46) + 0x331ad `inc eax` + 0x331b0 `mov [w+0x8d9],eax` = row
band TOP 47; per-row bottom [w+0x8e1] = top + height - 1 (0x3321a; height =
the [w+0x8f6] callback if installed, else the pitch tag [w+0x8c9] = 0x6a =
106 — FLEETWND installs the painter and comparator but NOT the width
callback, 0x51d72..0x51d96), clamped to [w+0x14]-1 = 471 (0x33227..0x33242);
the hover test 0x33242/0x3324e compares cursor Y against [w+0x8d9]/[w+0x8e1]
and 0x331c3 advances to the next band. Bands tile contiguously:
[47,152] [153,258] [259,364] [365,470]; y=471 (the last interior row, the
clamp never bites at row 3 since 470 < 471) and y=46 (in the rect gate
0x32742 but above the first band) get NO row.
PIXEL CHECK (work/screens/t253/fleet_open_game.png, x[8,603]): the first
ALL-BLACK content row is y=47 (chrome ink ends at 46), the last is 471 — the
black row field is exactly [47,471], matching the band walk. Row content sits
INSIDE the band: NAME ink tops 52/158/264/370 = band-top+5, art ink tops
71/177/283/389 = band-top+24.
PORT STATE: kFleetRowsTop=52 is the TEXT INK top (t407 pixel measure), and
fleetHitFor used it as the HIT top — a 5-px dead strip (y 47..51 of every row
0-hover, and the vendor hovers row 0 there). The paint origin is NOT the band
top in the vendor either (art anchor is the fixed 0x32+dest[+8]=97+T per
tFLEETROW-1; the port's kFleetArtAnchorDy=45 folded onto rowsTop 52 = the
same 97+T), so the fix is to SEPARATE the two constants, not move the paint:
kFleetRowBandTop=47 for fleetHitFor/fleetHoverRow, kFleetRowsTop=52 stays the
paint/text origin. Shipped this iteration with pins
test_fleetbandtop_tfleetlistr9.cpp.

## F6 — WHAT THE PORT DOES TODAY (question (c)): zero fleet-screen keys

grep SDLK_ rewrite/src/ui/ui.cpp: 4 sites (1307/1372/1375/1386 — ESC and
RETURN/SPACE on boot/design popups), NONE on the fleet screen. Matches the
vendor negative. If a global-key surface is ever ported, the vendor road is
msg 3 (F3/F4): broadcast fn_0x56b5c with ebx=scancode ecx=char at 0x54976 —
a full msg-3 CONSUMER census across all window handlers is a named residue,
out of scope for the fleet surface (the fleet chain drops it).
