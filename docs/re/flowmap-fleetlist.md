# flowmap-fleetlist — the FLEET surface, one row per player action (tFLEETMAP)

Task: STATE.md NEXT ACTION tFLEETMAP (2026-12-18). The D46 porting unit for the
FLEET list: input event -> handler fn -> predicate chain -> effect fn ->
presentation, every cell an address or explicitly UNKNOWN.

METHOD: capstone linear sweep over work/ascend_restored.bin (file offset ==
address; scripts/tFLEETMAP_scan.py, scripts/tFLEETMAP_probe3.py). No capture
was needed — every cell below resolved offline. Builds on
_wip_tFLEETROWCLICK.md (msg taxonomy, the kind dispatch, fn_0x33320 geometry)
and _wip_tMSG45GESTURE.md F1..F7 (msg 4 = LEFT HELD repeating, msg 5 = RIGHT
PRESS EDGE, msg 0xc = LEFT+SHIFT).

## F0 — CENSUS METHOD TRAP (recorded so nobody re-derives it)

A raw byte-pattern sweep for a disp32 finds the bytes but the surrounding
bytes often disassemble as garbage, so the operand never resolves: the
byte scan for 0x9f100 returned 2 hits, one reported as
`add byte ptr [ebx+0x9f1003d],al`. The LINEAR SWEEP (disassemble from
CODE_LO=0x14bb0, advance by ins.size, resync +1 when capstone yields nothing)
resolves it: disp32 0x9f100 has EXACTLY ONE referrer in the whole code region
(0x33356). Use the sweep for any "who touches this global" census.

## F1 — THE HEADLINE CORRECTION: [w+0x8cd]>>16 IS THE HOVER ROW, NOT A
## PERSISTENT SELECTION (corrects _wip_tFLEETROWCLICK F3/F5 wording and the
## tMSG45GESTURE port note)

The dword at window-record +0x8cd is TWO words with different owners
(disp32-0x8cd/0x8cf sweep, whole code region):

  LOW WORD  [w+0x8cd]           written ONLY by
    0x325cc, 0x33033            := 0            (init/reset)
    0x32f98  fn_0x32f6c         := dx           (THE SETTER; guards
                                 dx <= [w+0x8cb] and dx < [w+0x8c7], and
                                 CLEARS the hover word 0x32f8f [w+0x8cf]:=-1)
    0x3280a / 0x328a9            +/- 1           (the msg-0x191/0x192 pager
                                 roads, bounded by the scrollbar slot the
                                 roads read/write via fn_0x5649c/fn_0x564d8)
  HIGH WORD [w+0x8cf]           written ONLY by
    0x3326a  (msg-8 road)       := di            (the row under the cursor)
    0x33132  (msg-8 road)       := 0xffff        (cursor outside the row band)
    0x325d5 / 0x326fa / 0x32f8f := 0xffff        (init / msg-6 / the setter)

The PAINT loop reads both: 0x32a48 `di = word [w+0x8cd]` is the FIRST VISIBLE
ROW (the loop runs di .. [w+0x8c7]-1), and 0x32a81..0x32a9c computes the
painter's highlight flag as `ecx = (di == word [w+0x8cf]) ? -1 : 0` before
`call [w+0x8fa]`. The painter (the FLEET-installed 0x50d10) reads that flag as
its third argument: 0x50d7e `test edi,edi; je 0x50d91; mov [esp+0x154],0xf3` —
WHITE ink (t434's 0xf3 law). SO THE WHITE ROW IS THE ROW UNDER THE MOUSE.
The FLEET LIST HAS NO PERSISTENT SELECTION HIGHLIGHT: the low word is the
scroll offset, the high word is the hover.

AND THE CLICK ROADS FORWARD THE HIGH WORD: fn_0x33320 0x3337c
`mov ecx,[esi+0x8cd]; sar ecx,0x10` (with the 0x3334d `cmp ecx,-1; je`
gate), and FLEETWND re-resolves the record from it at 0x51f43 via fn_0x32fa4.
So every click-driven action on the FLEET list acts on the row UNDER THE
CURSOR, and the 0x3334d gate means "cursor not over a row -> post nothing" —
NOT "nothing is selected". In practice a click implies a hover over the same
row (msg 8 moves arrive from the pump before the click, F2), which is why the
port's clicked-row behaviour matched the vendor in playtests; it diverges for
a RIGHT press over a DIFFERENT row than the last left click (row F4 below).

## F2 — MSG 8 IS THE MOUSE-MOVE (HOVER) MESSAGE, TARGETED, NOT BROADCAST
## (answers the assignment's "who posts msg 8 — no fn_0x56b5c poster exists")

POSTER: fn_0x56890 (0x56890..0x569a3), and it posts via fn_0x56ca4
(TARGETED to one window), never via the fn_0x56b5c broadcast — which is
exactly why the broadcast census found no msg-8 poster.

    0x56899  esi=core; edi=[ds:0x484ec] X; ebp=[ds:0x484f0] Y
    0x568a1  edx = [core+0x3002]   ; the MOUSE-CAPTURED window index
    0x568ad  cmp edx,-1 ; je 0x569d9          (no capture -> other road)
    0x568b6..0x568e4  hit-test the captured window's child rect
    0x568ea..0x56949  walk the captured window's children ([ecx+0x6b] count);
                      cursor inside a child -> 0x5694b:
                        ebx=8, ecx=X, push Y, edx=[core+0x3002]
                        0x5695b call fn_0x56ca4      *** MSG 8 -> captured win
                      then 0x56962 msg 6 and 0x5697c msg 7 to the parent, and
                      0x56994 [core+0x3002] := the child (re-capture)
    0x569a4  cursor OUTSIDE the captured child rect: msg 8 (0x569b4), msg 6
             (0x569c2), then 0x569cf [core+0x3002] := -1 (release capture)

THE CAPTURE IS ACQUIRED by the sibling fn_0x569e0 (0x569ff walks the window
table [core+0x3068] stride 2, 0x1f slots, hit-testing the cursor; 0x56aba
`mov [core+0x3002],eax` + 0x56ab1 posts msg 7 to the newly-captured window).
So the trio is the classic mouse protocol: msg 7 = ENTER the captured window,
msg 6 = LEAVE it, msg 8 = MOVE inside it. The sibling mask loop
0x567c0..0x56888 additionally posts each window's OWN configured move-message
id ([w+0x4616]>>16) to windows whose mask [w+0x4614] matches the changed-flag
word (1 always | 2 right-changed | 4 MOUSE-MOVED, from [ds:0x484e8] at
0x567d9 — the X/Y changed flag named in _wip_tMSG45GESTURE F1).

CALLERS of fn_0x56890: exactly two — 0x547f3 (inside the input pump
fn_0x54650, reached when [ds:0x484e8] == -1 i.e. the mouse MOVED this pass)
and 0x57014 (right after the msg-1 system broadcast at 0x57003, with the
capture reset to -1 first).

STATSHIPLST's msg-8 arm: fn_0x32664 0x3266f `cmp dx,8; jb 0x328da; jbe
0x32720` -> 0x32720 `mov edx,ebp; call 0x33058`. THE msg-8 ROAD IS THE HOVER
+ SCROLLBAR-DRAG ROAD, NOT A SELECTION ROAD (F1). msg 6 arm 0x326d6 clears
the hover ([w+0x8cf]:=-1) and the drag latch ([w+0x8e5]:=0) and releases the
capture (fn_0x56730/fn_0x56434 with ebx=-1); msg 7 arm 0x328f4 re-runs
fn_0x33058 with the CURRENT cursor coords (0x3290f/0x32915 read
ds:0x484ec/0x484f0 directly).

## F3 — THE [w+0x8fa] "ROW CALLBACK" IS A PAINTER, AND THE OFFSETS IN THE
## ASSIGNMENT WERE TRANSPOSED

The setter family (measured disassembly 0x33458..0x3346e — the STATE.md note
had +0x8f6/+0x8fa swapped):
    0x33458  mov [eax+0x8fa],edx ; ret      <- the ROW PAINTER slot
    0x33460  mov [eax+0x8f6],edx ; ret      <- an optional row-WIDTH callback
    0x33468  mov [eax+0x8fe],edx ; ret      <- the row SORT comparator
20 sites install [w+0x8fa] (one per list window). The FLEET install is
0x51d86 inside the FLEETWND msg-1/lazy-init arm: 0x51d72
`mov word [w+0x8c9],0x6a` (row pitch tag 0x6a = 106 — the port's
kFleetRowPitch, t434b) then `edx=0x50d10; call 0x33458`. THE INSTALLED
CALLBACK 0x50d10 IS THE FLEET ROW PAINTER ALREADY DOCUMENTED AS "fn 0x50d12"
by t434/tFLEETROW-1 (ship-lib blit + name text + the 0xf3 white flag) — no
click semantics in it at all.
[w+0x8f6] (the width callback) is called at 0x331f3/0x33206 inside the msg-8
road to size the hover rect; when unset the pitch tag [w+0x8c9] is used
(0x33213). [w+0x8fe] is called ONCE from fn_0x33470 (0x33490..0x334ae,
fn_0x76ec6 = sort the row array with the comparator; the FLEET comparator is
0x155c4 = compare [a+4] vs [b+4], i.e. sort rows by the record's +4 key).

## F4 — THE FLOW MAP (every cell an address or UNKNOWN)

Window records: STATSHIPLST = the list child (created lazily by FLEETWND's
msg-1 arm 0x51d29..0x51da1, found by name via fn_0x56d1c imm 0x2b16);
FLEETWND = the outer window, handler fn_0x51cc4, slot [w+0x63]=95.
Row item pair: [w + row*8 + 0xc7] = the ship record, +0xcb = its twin
(tGATEOWNER F1). Row count [w+0x8c7], visible count [w+0x8cb], pitch tag
[w+0x8c9], hover row [w+0x8cf], scroll offset [w+0x8cd] low (F1).

| # | player action (TRIGGER) | handler -> predicate chain | effect (RESOLVER) | presentation |
|---|---|---|---|---|
| R1 | MOUSE MOVE inside the list (pump 0x547f3 gated on [ds:0x484e8]==-1 -> fn_0x56890 -> fn_0x56ca4 msg 8 -> fn_0x32664 0x32720) | fn_0x33058: 0x33066 gate hover!=-1; 0x33078..0x33093 cursor-vs-row-rect + [w+0xbb]==-1 gate | 0x3326a [w+0x8cf]:=row (or 0x33132 :=0xffff outside the band); 0x3326a..0x332a0 repaint via [w+0x8fa]+fn_0x55240 | the row under the cursor paints WHITE (0x32a81 flag -> painter 0x50d7e 0xf3) |
| R2 | MOUSE LEAVE the captured window (msg 6 -> fn_0x326d6) | none | [w+0x8cf]:=-1, [w+0x8e5]:=0, capture released (fn_0x56730/0x56434 ebx=-1), refresh [w+0xa7]+0xc | no row highlighted |
| R3 | MOUSE ENTER (msg 7 -> 0x328f4) | none | re-runs fn_0x33058 with ds:0x484ec/0x484f0 | hover repaint |
| R4 | LEFT PRESS on a ROW BODY, cursor over a row (msg 4, _wip_tMSG45GESTURE F3: pump 0x54ab0, repeats per pass) | fn_0x32664 0x328e0 joint 4/5 arm -> in-rect 0x32730..0x3274e -> 0x32754 (msg!=0xc) -> fn_0x33320: 0x33340 X < [w+0x10]-[w+0xbf] (=604), 0x3334d hover != -1, 0x33356 [0x9f100]==0 | fn_0x56ca4 posts 0x1c01 to FLEETWND ([w+0x63]) carrying ecx = THE HOVER ROW (0x3337c sar 0x10) + pushed msg id 4; then 0x333aa re-runs the hover road | FLEETWND fn_0x51cc4 0x51cf5 -> 0x51f3b resolves the record (fn_0x32fa4) and KIND-DISPATCHES 0x52059 (kind1/2/3 -> 0x51fb5 planet view SET-STATE 17; kind4 -> 0x51ff6 system view SET-STATE 16; kind5 -> 0x52037 RING CODE 3 = POP-STATE) — tFLEETROWCLICK F1/F3 |
| R5 | RIGHT PRESS on a ROW BODY, cursor over a row (msg 5, press-edge, pump 0x54b21) | same chain as R4 up to fn_0x56ca4 with pushed msg id 5 | same 0x1c01 post, hover row | PREDICATE 0x51f54 `cmp ecx,5` BEFORE the kind dispatch -> 0x51f5d open SHIPDESSCREEN bound to THE HOVERED ROW's record + SET-STATE 8 + [win+0xaf]:=row (0x51f9f) |
| R6 | any msg 4/5 press with the cursor NOT over a row (still inside the row-band gate) | fn_0x33320 0x3334d `cmp ecx,-1; je 0x3344f` | POSTS NOTHING | nothing (the gate is the hover word, F1 — not a selection) |
| R7 | LEFT/RIGHT PRESS in the PAGER GUTTER X >= 604 (msg 4/5, same joint arm; msg-family independent) | fn_0x33320 0x333b4 gate [w+0xb3]==-1 (no scrollbar object bound — MEASURED -1 on the live STATSHIPLST, ships.md S43, so the arm is LIVE); 0x333d5 vertical-midpoint split 46+(472-46)/2 = 259 | **CORRECTED tFLEETLIST-R8 — the row's old "repeat rate differs by button" claim is REFUTED (see _wip_tFLEETLISTR8.md F1/F8):** the repeat period is the SAME `push 0x1e` at 0x333f2/0x3340f on BOTH button paths; the `cmp eax,5 / mov ebx,2` at 0x3342f..0x33434 is the ebx ARGUMENT TO THE OTHER CALL (fn_0x5669c at 0x3344a, the msg-0x193 input-change SUBSCRIPTION — ebx -> [entry+0x4614], tested by pump fn_0x56798 0x56826 against the button-change flags), i.e. it picks WHICH RELEASE CANCELS, not the rate. Self-send 0x191 (upper half) / 0x192 (lower half) via [w+0xa7]+8 + fn_0x56374(core,[w+0x41],0x1e) REPEATING timer + the 0x193 subscription | list scrolls ONE ROW per fire: the 0x191 arm 0x327b3 / 0x192 arm 0x32827 read the scrollbar timer slot (fn_0x5649c), SHORTEN it to max(floor(2p/3)-1,0) (0x327ca..0x327f5 -> fn_0x564d8) and step [w+0x8cd] LOW -1/+1 (0x3280a / 0x328a9) + refresh; the pump re-arms by ADDING the CURRENT period (0x5663b), so the HOLD RAMP is 30,19,11,6,3,1,0,0… ticks (94.7 t/s banked = ~317,201,116,63,32,11 ms then every pass); period 0 never stops (0x5666c `jb skip` never taken) — only the 0x193 release arm 0x32786 (fn_0x56730 + fn_0x56434 cx=-1) or mouse-leave 0x326d6 tears it down |
| R8 | MOUSE MOVE in the scrollbar TRACK (between the arrows) — **NOT a page jump; the old "page-jump" label is REFUTED (_wip_tFLEETLISTR8.md F4/F9)** | msg 8 road fn_0x33058 0x3313b (cursor right of the row band: 0x3314f `cmp [w+0x10](-[w+0xbf] when [w+0xb3]==-1), X; jbe 0x332ad`) with the latch [w+0x8e5]: 0 idle, 1 dragging, 2 upper half, 3 lower half (0x332d9..0x3330b, split at the track midpoint 0x332c9) | fn_0x32af8 (scrollbar draw) ONLY — 0x332ad..0x33312 posts NOTHING (no 0x56ca4, no 0x56374, no 0x5669c); the latch's only consumer is that painter at 0x32b94..0x32bb5 (latch 2 pulls the thumb's BOTTOM edge to the trough midpoint 0x32baa, latch 3 its TOP edge 0x32bb2), and re-latching is edge-triggered (same half -> `ret` without repaint, 0x332f3/0x33305) | trough-half SHADING while the cursor sits in the trough. The 0x193 self-send at 0x33178 happens on the LEAVING pass (latch >1 and cursor back left of the track, 0x33152/0x33163) and its arm 0x32786 is the REPEAT TEARDOWN (fn_0x56730 + fn_0x56434 ebx=-1), not a drag release. Scrolling comes ONLY from R7's one-row steps and the key road R10 — THERE IS NO PAGE JUMP IN THE VENDOR FLEET LIST |
| R9 | msg 0xc (LEFT HELD + SHIFT, pump 0x54aa9) inside the list rect | fn_0x32664 0x328be -> 0x32730 in-rect -> 0x32754 `cmp edx,0xc` -> 0x3275c `[w+0x4f]==0x30` gate | if [w+0x4f]==0x30 the SAME emit road as R4; otherwise fn_0x336b4 (the generic button handler, no DAT stores per t321 F1) | UNKNOWN (t317 S8: [w+0x4f] has one direct store in the payload, to 0, at 0x30bdb — so the 0x30 state is never reached; the shift road is DEAD for this window) |
| R10 | KEYS while any window has focus — **CLOSED tFLEETLIST-R9: NO KEY REACHES THE PAGER. The 0x191/0x192 ids do NOT double as key ids.** | Pump fn_0x53d46 0x54823 reads the BIOS key state [0x484a0] (INT 16h AH=1/AH=0 reader 0x2a6e3..0x2a737 stores [0x484c4]=scancode, [0x484c6]=char); unclaimed keys fall through the game key dispatcher fn_0x54d18 (a scancode range tree 0x54d25..0x55015 — ESC, macro record/play 0x13/0x19, debug toggles gated on [0x10ba0], window-close sc 0x1f/0x26 via fn_0x56e10->msg 2) and the pump broadcasts **MSG 3** (0x5495b..0x54976: edx=3, ecx=char, ebx=scancode, fn_0x56b5c). The FULL 0x191/0x192 immediate census (sweep, scripts/tFLEETLISTR9_keys.py): the ONLY poster is the mouse gutter self-send 0x333de/0x333fb — no key road posts them. STATSHIPLST's msg-3 arm: fn_0x32664 0x328da `cmp dx,4/jb 0x3292b` -> 0x3292b `cmp dx,1/je` else fn_0x336b4 -> 0x30f55 -> 0x30fa9 `xor eax,eax; ret` — msg 3 DROPPED (no scancode compare anywhere in fn_0x336b4). FLEETWND fn_0x51cc4 drops it the same way. | NONE for the pager | nothing — the fleet list has NO keyboard scroll in the vendor (docs/re/_wip_tFLEETLISTR9.md F3/F4; key repeat is BIOS typematic, no fn_0x56374 arm on any key road) |
| R11 | FLEETWND open / refresh (msg 1 -> 0x51d29 lazy-init arm) | `[w+0xab]==0` first time | find-by-name the list (fn_0x56d1c 0x2b16), install painter 0x50d10 (0x51d86) + comparator 0x155c4 (0x51d96), pitch tag 0x6a, [w+0xc5]:=0; rebuild rows (fn_0x32fdc 0x51e4b + the 0x51e80 loop fn_0x32d1c/fn_0x32ee0 over fn_0x40ec0's count); sort via fn_0x33470; fn_0x32f6c SETS the scroll offset to the msg's row arg ([esp+0x1b0]) and CLEARS the hover | list built, sorted by record +4, scroll positioned, no row highlighted |
| R12 | press OUTSIDE the STATSHIPLST rect but inside FLEETWND (msg 4/5) | fn_0x32664's in-rect test fails -> 0x32947; FLEETWND's own non-0x1c01 arm 0x51d00 -> fn_0x336b4 (51 call sites; the generic button tree 0x30dbb..0x30fa9 by msg id) | the generic button handler (msg 4/5 share one arm 0x30f61/0x30f67 -> 0x30e0e) | FLEET-window buttons press normally on either button; the port's left-click buttons already cover the visible effect (tMSG45GESTURE F6 item 3 residue, unchanged) |

## F5 — THE msg-0x1c02 SIBLING: THE SELECTOR [0x9f100] HAS NO WRITER (named,
## not closed)

fn_0x33320 picks 0x1c01 (0x33374) when `[0x9f100]==0`, else 0x1c02 (0x3338b).
The linear sweep (F0 method) finds EXACTLY ONE referrer to disp32 0x9f100 in
the whole code region — 0x33356, the test itself. NO STORE EXISTS anywhere in
[0x14bb0,0x82bb0). Under the pointer law 0x9f100 is a data-segment global; the
restored image ends at 0x8cc83 so its initial value is not in the image, and
the save-scan route for projected state is blanket-refuted (R-tSYSVIEWBANK1).
So: the 0x1c02 branch is UNREACHABLE from any state the code can produce by
itself; naming what could write 0x9f100 needs a live memory witness (added to
the standing capture wish list). FLEETWND's handler has NO 0x1c02 branch at
all (0x51cf5 tests only 0x1c01; everything else falls to the generic
fn_0x336b4 at 0x51d1a), so even if 0x1c02 were posted, FLEETWND would treat
it as a generic button message. THE 0x1c02 LEG IS THEREFORE NOT PORTABLE AND
NEEDS NO PORT.

## F6 — WHAT THE PORT ALREADY COVERS vs WHAT THIS MAP CHANGES

Covered (ported + pinned, prior iterations):
  R4 row-body kind dispatch (tFLEETROWCLICK, fleetRowKindAction, ui.cpp).
  R5 right-press -> design screen (tMSG45GESTURE, fleetRightPressAction).
  R7 gutter pager on both buttons (fleetlist.h kFleetArrowUp/Down).
  The 0xf3 hover/selected ink law (t434 fleetRowPalIndex).
CHANGED BY THIS MAP (ported this iteration, pinned
tests/test_fleethover_tfleetmap.cpp):
  (a) the white row follows the MOUSE (F1): the port painted a persistent
      selection; the vendor's flag is (row == hover word), cleared on mouse
      leave (R2). ui.cpp gains fleetHover (SDL_MOUSEMOTION over the row rect,
      -1 outside) and the paint uses it.
  (b) R5 binds the HOVERED row, not the last-clicked row: fn_0x33320 0x3337c
      forwards [w+0x8cd]>>16 (the hover word) and FLEETWND resolves the record
      from it. Divergence case: left-click row A, right-click row B -> vendor
      opens B's design; the pre-tFLEETMAP port opened A's.
  (c) the R6 gate means "cursor not over a row", so the right-press inert arm
      keys on hover == -1, not on a selection.
NOT PORTED (named residues, each with its missing cell):
  R8 scrollbar TRACK trough-half SHADING (the latch [w+0x8e5] paint effect at
     0x32b94..0x32bb5) — the page-jump it was once thought to arm is REFUTED
     (tFLEETLIST-R8) and the step/repeat road IS ported; only the while-drag
     half-shading visual is unported.
  R9 the shift road: DEAD in the payload ([w+0x4f] never 0x30).
  R10 CLOSED tFLEETLIST-R9 as MOUSE-ONLY: no key posts 0x191/0x192 and the
     msg-3 key broadcast reaches no pager arm (see the R10 row above) —
     nothing left to port; a full msg-3 CONSUMER census across all window
     handlers is the only key-road residue and it is outside this surface.
  R12 the generic button tree for the right button (unchanged residue).
  F5 the 0x1c02 leg (no writer for its selector; no FLEETWND handler).
