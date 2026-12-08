# tSYS2-HOVER — D44 system item 4: hover popup text for every system-screen object

STATUS: IN PROGRESS (started 2026-12-08).
Sitting check BEFORE starting: live-timeline.jsonl tail 60 MB = 2531 obs rows,
ALL turn 1086, wall-clock autosaves only (09:31..09:44), zero USER: lines,
zero turn transitions since 19:46:33 (t1086 began yesterday evening). NO NEW
SITTING — r1_t85g_sitting.py re-run not owed; assignment stood.

USER WITNESSES (scratchpad/t575-build-notes.txt "System screen" item 2,
numbered item 4 in the STATE queue):
  "Planet Highbeam IV" + "Owned by Minions"  (owned planet: two lines)
  "Sun Highbeam"                             (sun: name only)
  "Planet Highbeam II"                       (unowned planet: NO owner line)
  "Star Lane" / "Red Link"                   (lane objects carry text; red
                                              variant = lane+0x23 bit0)

Prior art (do NOT re-derive):
- Field painter = display-list renderer fn 0x1a4f8 (docs/re/_wip_tSYS2PLANETART.md F2).
  kind arms: 0 sun?, 1 lane LINE, 3 lane-line producer 0x1d60c, kind 8 leader
  lines, shape arm 0x1a6d8..0x1a707.
- name-ink law 0x14c9c..0x14cbf (0xf ship / 0x13+4*T18[owner] planet) tSYSSCR-9L.
- lane colour law 0x29bb0..0x29c95 + red flag (lane+0x23)&1 writer 0x247f7.
- field sprite law planets.shp rec 5*TYPE+SIZE scale 0.25 (tSYS2-PLANETART).
- OrbitDot projected positions exist in the port (ui.cpp) for hit-testing.

## F1 — THE HOVER TEXT IS static.txt ids 3..10 (batmode.cpp), NOT new strings
`grep` of work/ascend_restored.bin finds ZERO literal hits for 'Star Lane'/
'Red Link'/'Owned by' — the vendor text is FILE-DRIVEN via the static.txt
string getter (aicode.md S2h CLOSED law: getter(n) == nth quoted string of
extracted/ascend00/static.txt, table DATA img 0x10ba8, count ds:0x12e0c=191,
init FUN_000218b4 opens pool-rel 0xa1f = file 0x835cf 'static.txt').
The user's five witness strings are static.txt entries (file line refs):
  //3  "Sun %s"            (static.txt:22)
  //4  "Planet %s"         (static.txt:25)
  //5  "\nOwned by %s"     (static.txt:28)  <- the second LINE
  //6  "\\nMoving to Star Lane" (static.txt:31)
  //7  "\\nMoving to Planet"    (static.txt:34)
  //8  "Star Lane"         (static.txt:37)
  //9  "Red Link"          (static.txt:40)
  //10 " to "              (static.txt:43)
So the D44 item-4 text law is ALREADY CLOSED as a string law (aicode.md S2h
PANEL-STATUS DISPATCHER); what was never measured is WHO calls it from the
system screen and WHERE the string is drawn. That is this iteration's work.

## F2 — THE PRODUCER/CONSUMER CHAIN (measured this session, restored image)
String builder fn = 0x1d7dc (head 0x1d7dc `push ebx/ecx/esi` after the
0x1d7d8 ret of the previous fn; 20 rel32 callers: 0x15fd9, 0x172c9, 0x174f1,
0x1765d, 0x1b189, 0x1b21a, 0x1b271, 0x1b2d4, 0x1b39d, 0x1b3f8, 0x1b43b,
0x1b56a, 0x1b597, 0x1b612, 0x1b63a, 0x1b65d, 0x1b72a, 0x1bb1a, 0x1bf90,
0x1d38d — all inside the system-window fn family 0x15xxx..0x1dxxx).
Dispatcher head 0x1d85a: EAX=window obj -> ebp; then
  0x1d878 mov al,[ebp+0x4f2e]; 0x1d883 call 0x5e940(ebp+4, al)
  0x1d893 call 0x1a4f8 (ebp+0x2d3e)   <- the display-list renderer (F2 of
        _wip_tSYS2PLANETART) — the status text is staged INTO that renderer's
        display list, i.e. the popup is a display-list item, not a window
  0x1d89a call 0x1e698 ; 0x1d8a7 call 0x1a4f8 (ebp+0x253a)
  0x1d8bd/0x1d8e5/0x1d91b call 0x1a924 / 0x1a954 / 0x1a9cc (sibling list fns)
  0x1d903 call 0x1df1c   (gated [ebp+0x503a]!=0 && !([ebp+0x4f2f]&1))
  0x1d92d call 0x1a4f8 (ebp+0x1d36, ebx=3, ecx=0)   <- the LIST renderer
  0x1d934 mov cl,[0x7458e] (player race); lea eax,[ebp+4]; call 0x53dd8
        (the emblem blit fn, tSYSSCR-10)
  0x1d944 mov eax, [[0x6a50]*4*3 + 0x7a360] guard -> 0x1d989 kind arms
  KIND TABLE 0x1d840 (u32 table, entries 0x1d989/0x1db4f/0x1dc1b/0x1dcfd/
  0x1d9ab/0x1d9ab = kind0 sun / kind1 planet / kind2 star / kind3 lane /
  kind4=kind5 shared tail) — aicode.md S2h law CONFIRMED verbatim this
  session by direct disasm (scratchpad/tSYS2HOVER_disasm.txt):
    kind0 0x1d989 sprintf(getter(3) 'Sun %s', [obj+1]->name+0x1c)
    kind1 0x1db4f sprintf(getter(4) 'Planet %s', [planetRec+0x24]);
          0x1db76 cmp BYTE[planetRec+0x57],0xff -> JE tail = NO owner line
          (THE UNOWNED-PLANET WITNESS, static.txt:25 vs :28);
          else owner name from stride-57 race table 0x74590 via
          BYTE[0x12e17 + 57*idx] then sprintf(getter(5) '\nOwned by %s')
          appended by the 2-byte-step strcat idiom at 0x1dbdc,
          THEN ink = (BYTE[0x12e18 + 57*idx] & 0xff)*4 + 0x13 (0x1dc04..
          0x1dc13) = the tSYSSCR-9L name-ink law, returned in EDX.
    kind3 0x1dcfd getter(8) 'Star Lane'; ([lane+0x23]&1) -> getter(9)
          'Red Link' (aicode.md S2h; disasm 0x1dd09/0x1dd45 calls).
  TAIL 0x1d9ab stages the DRAW: push 0; ecx=&buf; edi=0x7d3aa staging slot;
  esi=0x4850c (20-byte staged copy); edx = y-0x1e; eax = x-0xc8; then
  call 0x2fb38 = the Watcom staging helper -> the text item enters the
  display list with x-0xc8 / y-0x1e offsets RELATIVE to the window rect.


## F2 — THE PRODUCER CHAIN IS MEASURED (restored image, this session)
Scratch disasms: scratchpad/tSYS2HOVER_disasm.txt (0x1d6e0..0x1df20),
tSYS2HOVER_hittest.txt (0x1b860..0x1be60), tSYS2HOVER_1be10.txt
(0x1be10..0x1d6e0), tSYS2HOVER_56ca4.txt.

HOVER TEXT IS NOT A WINDOW. windows.txt state 16 (STATENUMBER 16, lines
1141..1756) lists every system-screen window: BatControlWnd (type 19,
0,0,0,0), BatListWnd (type 10, 474,142,632,394), BatModeWnd (type 4,
7,7,465,472, CURSORSHAPE 2, HELPINDEX batmode), TOGGRID, BATROTLEFT/RIGHT,
BATZOOMIN/OUT, RECENTER, TOGELEV, ABANDON, My^Items. NO tooltip/popup class
exists. The hover text is drawn INSIDE BatModeWnd by the status builder
fn 0x1d7dc (20 rel32 callers: 0x15fd9,0x172c9,0x174f1,0x1765d,0x1b189,
0x1b21a,0x1b271,0x1b2d4,0x1b39d,0x1b3f8,0x1b43b,0x1b56a,0x1b597,0x1b612,
0x1b63a,0x1b65d,0x1b72a,0x1bb1a,0x1bf90,0x1d38d — all in the system-window
fn family), which stages ONE text item through the Watcom GUI-server thunk
0x2fb38 (aicode.md S2i: the 5x-movsd 20-byte code-stub staging idiom).

THE HOVER/SELECTION STATE MACHINE = fn 0x1b91c (head 0x1b91c
`push esi/edi/ebp; mov esi,eax` after the 0x1b919 ret):
  [esi+0xaf] = HOVERED OBJECT SLOT (ptr to a 5-byte item record: byte kind
      at +0, object ptr at +1). Assert-if-null msg 0x3d7 + 0x82ffe at
      0x1b92a (so it is NEVER null when a hover message arrives).
  [esi+0xb7] = cursor/hover MODE byte (0 none, 1 = hovering an object,
      2/3 = the drag/lock modes; 0x1b9fb/0x1ba54/0x1bae1 branch on it).
  [esi+0xb3] = the PREVIOUS hovered object (saved at 0x1b9e/0x1bacb).
  arg ECX==0 (no object under cursor) -> call 0x1ca38 (clear) and exit.
  MODE 1 (0x1b953..0x1b984): al = 3 if item kind==2, 2 if kind==mode, 4 if
      kind==3 -> 0x56ca4(win, ebx=0x322, ecx=al, edx=[win+0xab]->+0x41,
      stack item->+1). 0x56ca4 (banked ships.md S3) = GUI child-window
      hit-test dispatch: gate sar16([win+0x4226])>=0, slot child =
      [win + winid*4 + 4], call [child+0xa7]->vtable[+8].
      -1 result (no hit) -> 0x1b9b4: mode:=0, [esi+0xb3]:=0 via 0x56ca4
        msg 0x326, exit.
      hit -> 0x1ba45/0x1bad3 kind arms; kind 1 (planet) + mode 2/3 + item ==
        [esi+0xb3] -> 0x1baa7 writes ds:0x43508 = item->+1 and clears
        [esi+0xaf] := -1 then calls 0x56ad4 (the hover->select commit).
  EXIT 0x1bb1f: if ebp==-1 -> 0x56ca4 msg 0x320 with kind-mapped ecx
      (3=kind2, 2=kind1); then ALWAYS 0x1bb65 `call 0x1be10` = the CURSOR
      setter: [eax+0xb7] 1 -> cursor id [win+0xb8]+8, 2/3 -> +6, plus
      +([win+0xaf]!=0); calls GUI 0x5a1e4(handle 0x7a35c, id, 0, 0).
  THEN 0x1bb1a `call 0x1d7dc` = the status/hover TEXT builder.
So: HOVER = GUI hit-test on BatModeWnd -> [win+0xaf] item -> text builder
0x1d7dc + cursor-shape bump. No tooltip window, no timer, no second surface.

## F3 — THE TEXT BUILDER 0x1d7dc: KIND TABLE 0x1d840 (VERIFIED THIS SESSION)
Head 0x1d85a. [ebp+0xaf] = hovered item (0 -> tail 0x1d9ab with an EMPTY
buffer, i.e. hover off paints nothing). Kind dispatch is the STATIC table
at image 0x1d840 = {0x1d989,0x1db4f,0x1dc1b,0x1dcfd,0x1d9ab,0x1d9ab}
(u32s read at 0x1d840/44/48/4c/50/54 this session; the `jmp dword
cs:[ebx*4+0x8c90]` at 0x1de4f is the OTHER table — the act-enum one,
aicode.md S2g-correction: cs base = code-obj start 0x14bb0, so cs:0x8c90 ==
F 0x1d840 — SAME table, one and the same kind dispatch).
  kind0 SUN   0x1d989 sprintf(getter(3) 'Sun %s', [item+1]->+0x1c)
  kind1 PLANET 0x1db4f sprintf(getter(4) 'Planet %s', [planetRec+0x24]);
      0x1db70 mov al,[planetRec+0x57]; 0x1db76 cmp al,0xff -> JE tail
      = NO OWNER LINE for an uncolonised planet (THE WITNESS: static.txt
      :25 vs :28); else owner = race name from the stride-57 race table
      0x74590 at BYTE[0x12e17 + 57*idx], sprintf(getter(5) '\nOwned by %s')
      appended by the 2-byte-step strcat idiom 0x1dbdc..0x1dbf2, and the
      INK = (BYTE[0x12e18 + 57*idx] & 0xff)*4 + 0x13 (0x1dbf5..0x1dc13)
      = the tSYSSCR-9L name-ink law, returned in EDX to the draw stage.
  kind2 STAR  0x1dc1b '%s %s' (pool 0x613) with the star name [rec+0x34];
      then if the star is the viewer's own (ds:0x7458e) and act!=0:
      act==1 -> getter(6) '\nMoving to Star Lane' else getter(7)
      '\nMoving to Planet'; else getter(5) '\nOwned by %s'.
  kind3 LANE  0x1dcfd getter(8) 'Star Lane' (0x1dd09); 0x1dd33
      `test byte [lane+0x23], 1` -> JE skip, else getter(9) 'Red Link'
      (0x1dd45) OVERWRITES the buffer (so a red lane reads 'Red Link', not
      'Star Lane' + suffix). Then the OWNER GATE 0x1dd66..0x1dd9a:
      bl = BYTE[[item+1]+0x33] & 1 -> pick lane endpoint A ([e+4]) when set
      else endpoint B ([e+0]); esi = 1 << ds:0x7458e (viewer race bit);
      `test BYTE[endpoint+0x17], esi` -> JE tail = NO TEXT AT ALL for a lane
      whose chosen endpoint you cannot see; else append getter(10) ' to '
      (0x1dda0) + [endpoint+0x1c] star name (0x1ddd5..0x1ddf0).
      => THE USER'S WITNESS 'Star Lane' / 'Red Link' WITHOUT a ' to X'
         suffix means the chosen endpoint WAS visible and its name
         appended — the witness text in the note is the user's paraphrase;
         the vendor string is 'Star Lane to <Star>' / 'Red Link to <Star>'.
         (HONEST READING: the append is unconditional once the visibility
         gate passes; there is no measured branch that yields a bare
         'Star Lane' except a lane whose endpoint name is empty.)
  kind4/5 SHARED TAIL 0x1d9ab; kind>=6 -> 0x1de06 getter(2) 'Unknown'.
  TAIL 0x1d9ab IS THE DRAW: stages the buffer through 0x2fb38 with
      x = [win+0x10] - 0xc8, y = [win+0x14] - 0x1e, style stub copied from
      0x4850c (20 bytes -> 0x7d3aa), sentinels push 0 / 0xff / 0.
      The SHIP-info arm 0x1da0d..0x1daf4 uses the sibling style stub
      0x7d382/0x7d38a at fixed x=0xfa (250) — that one is the SELECTED-SHIP
      panel (name + 'POWER %d MOVES %d INTEGRITY %d' pool 0x831c9), NOT the
      hover popup.

## F4 — THE DRAW: NO POPUP BOX; TEXT AT (win.x1-200, win.y1-30), INK LAW
The tail 0x1d9ab stages the built buffer through the GUI text-draw helper
0x2fb38 (Watcom multi-line text drawer: splits at 0x0a newline 0x2fbf8,
word-wraps at spaces 0x2fc2b, flag bits &1/&4 = centre-x/centre-y 0x2fc71/
0x2fc95; stub template 0x4850c copied 20B -> 0x7d3aa; ink byte written at
[[stub+4]+0xf3] 0x2fb96..0x2fb9d). TAIL ARGS (verified 0x1d9ab..0x1d9e3):
  eax = stub 0x7d3a2, EDX = [win+0x10] - 0xc8 = x1-200, EBX = [win+0x14]-0x1e
  = y1-30 (window RECT fields +8/+0xc/+0x10/+0x14 = x0,y0,x1,y1 per
  ability-fire-tres23.md:197), stack p4=0 flags (NO centring), p3 = INK byte,
  p2 = 0xff default ink when p3 == -1 (0x2fb87..0x2fb9d), p1 = 0.
  BatModeWnd rect = (7,7,465,472) (windows.txt STATENUMBER 16) => THE HOVER
  TEXT DRAWS AT (265, 442) BOTTOM-CENTRE OF THE SYSTEM MAP, LEFT-ALIGNED,
  '\n' CONTINUES DOWNWARD. NO FRAME/BOX IS STAGED ANYWHERE IN THE PATH —
  the user's 'popup text' = plain text on the field, not a framed tooltip.
  SHIP-INFO ARM (kind2 only, 0x1da0d..0x1daf4, gated [esp+0x174]!=0 set ONLY
  by the kind2 arm 0x1dc22 + [0x10ba0]==-1): SECOND text at x=0xfa(250),
  y=0xa INK 10 = '<name> POWER %d MOVES %d INTEGRITY %d' (pool 0x831c9,
  fields [ship+0x88]/[+0x94]/[+0x8c]) — the selected-ship status line,
  separate surface, NOT the hover popup.
INK LAW: default 0xf3 (white) set at 0x1de3b (`mov edx,0xf3` before the kind
jmp); kind1 PLANET OVERRIDES edx = (BYTE[0x12e18 + 57*planetIdx] & 0xff)*4 +
0x13 (0x1dbf5..0x1dc13) = THE tSYSSCR-9L TEAM-COLOUR RAMP; kind0 sun, kind2
ship, kind3 lane KEEP 0xf3. (The tSYSSCR-9L law said ship ink 0xf — that was
the LIST-ROW painter; the hover law says the ship's hover line rides the
default 0xf3. Both stand: different painters.)
KIND NUMBERING OF THE HOVER ITEM RECORD ([win+0xaf] = 5-byte item: byte kind
at +0, object ptr at +1 — read 0x1b968/0x1b994/0x1de39): 0 = SUN/star (name
rec+0x1c), 1 = PLANET (name rec+0x24, owner byte +0x57, 0xff = unowned ->
NO owner line), 2 = SHIP (name rec+0x34, owner hi16 of +0x54, act +0x5d),
3 = LANE (red flag +0x23 bit0, endpoint pick +0x33 bit0 ? [lane+4] : [lane+0],
endpoint visibility BYTE[endpoint+0x17] & (1<<ds:0x7458e), star name +0x1c).
NOTE the HOVER kind numbering (0 sun/1 planet/2 ship/3 lane) DIFFERS from the
display-list item kinds in _wip_tSYS2PLANETART F2 (0 sun/1 lane/3 lane-line) —
different record, do not conflate.
LANE TEXT FULL LAW: 'Star Lane' -> if +0x23 bit0 OVERWRITE 'Red Link' ->
if chosen endpoint NOT visible: NO TEXT AT ALL (je tail 0x1dd9a); else append
' to ' (getter 10) + endpoint star name. The user's witness 'Star Lane' /
'Red Link' with no suffix is consistent with an EMPTY endpoint name or the
user paraphrasing; the code path always appends ' to <star>' when visible.

## F5 — THE HOVER HIT-TEST LAW (fn 0x1bdb4 + 0x1a3b8) MEASURED
CALLER CHAIN: BatModeWnd message handler 0x1b91c (reachable only through a
window-class dispatch — zero rel32/u32 refs, like every window handler) ->
0x1bdb4 HOVER HIT-TEST:
  args EAX=win, EDX/EBX = MOUSE RELATIVE TO THE WINDOW ORIGIN
  (0x1bb79/0x1bb99: dx = edx - sar16[win+0x4f20], dy = ebx - sar16[win+0x4f22]);
  tries THREE display lists IN ORDER, first hit wins:
    0x1bdc3 [win+0x1d36] -> [win+0xaf]   (the list the renderer 0x1a4f8 paints)
    if null: 0x1bde0 [win+0x253a] -> [win+0xaf]
    if null: 0x1be00 [win+0x2d3e] -> [win+0xaf]
  (the SAME three lists 0x1d893/0x1d8a7/0x1d92d paint — hover and paint share
  one item list, so WHAT IS DRAWN IS WHAT IS HOVERABLE, no separate table).
HIT-TEST 0x1a3b8 (EAX=list, EDX=mouse x, EBX=mouse y), items stride 0x35 at
[list+0x800] count, ITERATED BACKWARDS (0x1a3da `dec edi; sub esi,4` — the
LAST DRAWN item is tested FIRST = topmost wins):
  kind = BYTE[item+0]; kind >= 9 asserts (0x1a400 msg 0xa2/0x396).
  point P = (sar16[item+0x25], sar16[item+0x27]) = the item's PROJECTED
     SCREEN POINT (16.16 fixed; written by the item builder 0x1a270 from the
     0x5e14d projection).
  kind 5 -> CIRCLE: (P.x-mx)^2 + (P.y-my)^2 <= 0x50 (80 px^2, radius 8.94 px)
     0x1a433..0x1a43e. THE PORT'S hitOrbitDot DEFAULT RADIUS 9 IS THE VENDOR
     LAW (sqrt(80)=8.94) — corroboration, not invention.
  kind 4 -> NEVER HOVERABLE (0x1a447 `cmp bl,4; je next`) — kind 4 is the
     item 0x1d745 builds from table 0x4348d stride 13 (the background-star /
     decoration class).
  other kinds -> RECT: x0 = scale*[item+0x13](i16) + [item+0x27](i16),
     y0 = scale*[item+0x15] + [item+0x29], x1 = scale*[item+0x17] + [item+0x27],
     y1 = scale*[item+0x19] + [item+0x29]; hit iff x0<=mx<=x1 AND y0<=my<=y1
     (0x1a44c..0x1a4dd). scale = u32[item+0xf] read as 16.16 fixed converted
     via `fild qword` * float[const] (the /65536 idiom) — THE CONSTANT LIVES
     AT IMAGE OFFSET 0x3a5, BELOW THE RESTORED CODE OBJECT (obj0 =
     [0x14bb0,0x82bb0)), so its value is NOT readable from
     work/ascend_restored.bin: NAMED SEAM H1 (a 16.16->float conversion
     constant; 1/65536 is the only value consistent with the idiom, NOT
     measured). Item bbox +0x13..+0x19 are the int16 extents the item builder
     0x1a270 stores from the 0x5e14d projection (0x1a2f8..0x1a310) with
     float 1.0 stored at item+0xb (0x1a281).
ITEM KIND MAP (builders in fn 0x1d3d0..0x1d714, `add esi,0x35; mov byte[esi],K`):
  K=0 0x1d417 SUN (from [ds:0x43504] star table); K=1 0x1d4c9 PLANET
  ([esi+1] = [0x43504+idx*4+0x46], record art idx = 5*WORD[rec+0x16]+WORD[rec+0x14]
  bounds-checked < 55 = the tSYS2-PLANETART F4 law, same builder); K=2 0x1d6e6
  SHIP (ships where BYTE[ship+0x58]==4, art rec = WORD[0x6fd60+2*owner]);
  K=3 0x1d60c LANE ([esi+1] = [0x43504+idx*4+0x2c], red flag +0x23 bit0/1 read
  into cx for the drawer); K=4 0x1d745 decoration (NOT hoverable);
  K=6/0xFF 0x1d3d8/0x1d3fb padding sentinels.
HOVER STATE MACHINE 0x1b91c (win fields): [win+0xaf] = hovered item ptr (5-byte
record: kind byte +0, object ptr +1; asserted non-null msg 0x3d7/0x82ffe);
[win+0xb7] = hover MODE (0 none, 1 hover, 2/3 lock/drag); [win+0xb3] = the
PREVIOUS hovered item. On hover-change it posts GUI msgs 0x322/0x326/0x320 and
re-runs the cursor setter 0x1be10 (cursor id = [win+0xb8] + (mode==1?8: mode
in 2/3 ? 6 : 0) + ([win+0xaf]!=0)) THEN ALWAYS calls the text builder 0x1d7dc.
=> THE HOVER TEXT IS REDRAWN ON EVERY HOVER EVENT, anchored, not cursor-following.

## F6 — TEXT LAW FINAL (the tail ALWAYS DRAWS; gates only skip SUFFIXES)
CORRECTION to F3's lane reading, verified by re-read of 0x1dcfd..0x1de01:
the visibility gate 0x1dd9a `je 0x1d9ab` jumps to the DRAW tail with
'Star Lane'/'Red Link' ALREADY IN THE BUFFER — the gate only skips the
' to <star>' APPENDAGE. FULL LAW (all four arms verified this session):
  SUN    : 'Sun ' + starName                          ink 0xf3
  PLANET : 'Planet ' + name; owner byte 0xff -> DRAW AS-IS (no second
           line, the WITNESS 'Planet Highbeam II'); else append
           '\nOwned by ' + raceName[byte[0x12e17+494*planetIdx]]
           (owner byte = 0x1db8f `mov dl,[eax*2+0x12e17]` with
           eax=idx*247; race-name table stride 20 at 0x74590 —
           `lea eax,[edx*4]; add eax,edx; shl eax,2` = 20*r);
           INK = 0x13 + 4*(BYTE[0x12e18+494*idx] & 0xff) 0x1dbf5..0x1dc13
           (the tSYSSCR-9L T18 ramp; port default T18[player]=0 -> 0x13).
  LANE   : 'Star Lane'; if (lane+0x23)&1 OVERWRITE 'Red Link'; then if
           BYTE[chosen endpoint star +0x17] & (1<<ds:0x7458e) -> append
           ' to ' + starName[endpoint]; endpoint = [lane+4] when
           (lane+0x33)&1 else [lane+0] (0x1dd66..0x1dd84; +0x33 bit0 =
           "lane+0 == current star" slot law, tSYS2LANES F: cached triple
           +8/+0x14 negation pair) => the NAMED endpoint is the FAR star.
           User witness 'Star Lane'/'Red Link' BARE = the no-suffix arm
           (endpoint not visible) — law CONFIRMS the witness exactly.
  SHIP   : the kind-2 arm builds the SHIP STATUS LINE, staged SEPARATELY at
           0x1da83..0x1daf4 with x=0xfa(250) y=0xa (TOP of the field) =
           '<name> POWER %d MOVES %d INTEGRITY %d' (pool 0x831c9,
           [ship+0x88]/[+0x94]/[+0x8c]); gated [0x10ba0]==-1. The kind-2
           HOVER LINE itself ('%s %s' star+ship name + act suffixes
           getter 6/7/5) is the 0x1dc1b arm. Port: ShipInTransit carries
           NO name datum (OQ-019 gap 16) -> ship hover = NAMED SEAM H2.
  kind>=6: getter(2) 'Unknown' (0x1de06).
DRAW ANCHOR (the tail 0x1d9ab staging, verified): EDX = [win+0x10]-200,
EBX = [win+0x14]-0x1e via 0x1d9c6..0x1d9d9 (`mov ebx,[ebp+0x14]; sub ebx,
0x1e; mov eax,[ebp+0x10]; sub eax,0xc8; mov edx,eax`); window rect fields
+8/+c/+10/+14 = x0/y0/x1/y1 (ability-fire-tres23.md:197 citation).
BatModeWnd rect 7,7,465,472 (windows.txt STATENUMBER 16) => ANCHOR
(x,y) = (465-200, 472-30) = (265, 442) FIXED — NOT cursor-following. The
'\n' in static.txt:28 continues to a SECOND LINE via the 0x2fb38 line
splitter (0x2fbf8 newline case). NO FRAME/BOX IS STAGED ANYWHERE IN THE
PATH — the vendor 'popup' is bare text on the field, bottom-centre. Font
stub = 28-byte static template (8B header 0x7d3a2/0x7d382 + 20B body copied
from CODE bytes at 0x4850c, 5x movsd); line-advance via 0x2f784(stub);
alignment flags = p1 bits (&1 centre-x, &4 centre-y) — tail passes p1=0
=> LEFT-aligned; the hover tail passes ink default 0xf3 via p2=0xff
(0x2fb87: p2==-1 -> 0xf3; the planet arm passes the T18 ink instead).
CALLER = the BatModeWnd message handler 0x1b91c (u32 refs 0x6d5e9/0x6f663 =
window-class dispatch tables); EVERY hover msg re-hits via 0x1bdb4 then
ALWAYS re-runs the text builder 0x1d7dc (0x1bb1a) — text is recomputed per
event, anchored, not a persistent window.
PORT MAPPING DECISIONS (named seams, not inventions):
  H1 lane hover hit-width: vendor kind-3 item bbox half-width comes from
     slot table [win+0x19c6 + 2*slot] scaled through 0x1a270's projection
     (0x1ce4d) — value NOT measured; port uses a named 4-px half-width on
     the dropline until measured.
  H2 ship hover text: OQ-019 gap (no per-ship name datum).
  H3 sun/planet hit SHAPE: vendor item bbox = projected sprite rect; the
     port's existing hitOrbitDot radius 9 == the vendor kind-5 circle
     radius sqrt(0x50)=8.94 (0x1a43b) — circle kept, rect-bbox = seam.

## F7 — HIT-TEST GEOMETRY (0x1a3b8) FULLY READ + THE SCALE-CONSTANT SEAM
Rect arm (kinds 0 sun / 1 planet / 3 lane / 2 ship, 0x1a44c..0x1a4e3):
  scale = fild(qword{u32[item+0xf],0}) * float[0x3a5]  — item+0xf = the
  projection scale the builder 0x1a270 stored (float 1.0 at item+0xb is the
  per-item multiplier; item+0xf holds the RAW projection dword, 0x1a314).
  x0 = scale*i16[item+0x13] + i16[item+0x27];  x1 = scale*i16[item+0x17] + i16[item+0x27]
  y0 = scale*i16[item+0x15] + i16[item+0x29];  y1 = scale*i16[item+0x19] + i16[item+0x29]
  INCLUSIVE both ends (skips only ja/jb strict-outs). The float constant at
  IMAGE OFFSET 0x3a5 sits BELOW the restored code object (obj0 =
  [0x14bb0,0x82bb0)); the restored image holds no float there (raw bytes
  01 00 00 00) — SEAM H1: the constant is NOT readable from
  work/ascend_restored.bin; the sibling constants 0x45d/0x461/0x4e0/0x4e4/
  0x4e8/0x5fa (camera law floats, tSYSSCR-2/_BG) live in the same low
  segment, so that segment was never in the restored image. The bbox int16s
  +0x13..+0x19 are written by 0x1a270 from the 0x5e14d projection as PLAIN
  int16 pixel offsets (clamped by 0x76e30 to (-1e9, 1e6] before the store)
  => scale converts the stored dword; with item+0xf = projected-pixel dword
  and the 0x3a5 constant the PRODUCT is the pixel bbox — the port can use
  its OWN drawn sprite rect (the port's projection already yields pixels),
  which is the same law modulo the unmeasured constant (SEAM H1, declared).
CIRCLE arm kind 5 (0x1a433): (x0-mx)^2 + (y0-my)^2 <= 0x50 — radius
sqrt(80) = 8.944 px EXACT. HONEST SCOPE: the SYSTEM-field builder fn 0x1d39c
writes kinds 6/0xff/0/1/3/2/4 ONLY (0x1d3d8/0x1d3fb/0x1d417/0x1d4c9/0x1d60c/
0x1d6e6/0x1d73d) — NO kind-5 item is built there, so the circle arm belongs to
the OTHER two hover lists ([win+0x253a]/[win+0x2d3e], not this iteration's
scope). The port's hitOrbitDot radius-9 circle is therefore NOT the vendor
system-field law (the system-field items are all RECT-arm); it stays as the
degraded no-sprite fallback, declared, not cited.
LIST IDENTITY (resolved this session): the hit list IS the painted list.
0x1bdb4 passes eax = win+0x1d36 (0x1bdc3) and the renderer 0x1a4f8 gets the
SAME base (0x1d893 lea eax,[ebp+0x2d3e] / 0x1d8a7 +0x253a / 0x1d92d +0x1d36);
inside 0x1a3b8 [eax+0x800] = the COUNT at win+0x2536 = base+0x800 (512
pointer slots), items are POINTERS at base+4*i walked backward, and the item
POOL (stride 0x35) hangs off win+0x1d2a with count win+0x1d32 / capacity
win+0x1d2e (builder 0x1d39c 0x1d3b1/0x1d3ce). WHAT IS DRAWN IS WHAT IS
HOVERABLE, one list, no separate table.
ORDER: items tested BACKWARD from the last-drawn (0x1a3d8..0x1a3db
`dec edi; sub esi,4`) = TOPMOST (last painted) wins; kind 4 NEVER hoverable
(0x1a447); kind >= 9 asserts (0x1a400 msg 0xa2 line 0x396).
PORT PAINT ORDER (ui.cpp field painter): lanes, sun, then planet dots+
sprites => port hover priority = sprites > sun > lanes (reverse paint).

## F8 — TEXT+INK+ANCHOR CLOSED (tail staging read arg-by-arg)
TAIL 0x1d9ab STAGING (verified instruction-by-instruction):
  push 0 (flags); push 0xff; push EDX(ink); push 0; EAX=stub 0x7d3a2,
  EDX = [win+0x10]-200 (= 465-200 = 265 for BatModeWnd 7,7,465,472),
  EBX = [win+0x14]-30 (= 442); 5x movsd stub 0x4850c->0x7d3aa; call 0x2fb38.
  0x2fb38 = the Watcom multi-line TEXT DRAWER: splits at '\n' (0x2fbf8),
  word-wraps at spaces (0x2fc2b), per-line drawer 0x2f8a0 writes the INK
  BYTE into stub+0xf3 (0x2f914) with the -1 -> 0xf3 DEFAULT (0x2f904) and
  -2 = leave-ink; alignment flag bits on flags arg: &1 centre-x (0x2fc71),
  &4 centre-y-ish (0x2fc95), &0x80 right-align-at-x (0x2fc53); flags=0 ->
  x = EDX as passed (0x2fda4) = LEFT-ALIGNED AT (265, 442) SCREEN COORDS
  (BatModeWnd X0/Y0/X1/Y1 windows.txt = SCREEN coords, root window).
INK: EDX at the tail = kind1 PLANET override 0x13+4*T18[owner] (0x1dbf5..
0x1dc13, IDENTICAL arithmetic to the tSYSSCR-9L list-row law at 0x14c9c..
0x14cbf); EVERY OTHER KIND leaves EDX = 0xf3 set at 0x1de3b BEFORE the kind
jmp (kind0 sun falls through the sprintf preserving EDX — sprintf 0x76c79
pushes/pops edx/ecx at 0x76c7a/0x76ca5, PRESERVES EDX). ONE ink for the
whole two-line string (single stub write). 0xf3 = white, 0x13 = pal19 green
(port kOwnerRgb / sysHeaderNameInk law already banked).
NO-HOVER CASE: [win+0xaf]==0 -> 0x1d984 `jmp 0x1d9e8` SKIPS the staging
tail ENTIRELY = NO TEXT DRAWN. Hover text exists only while an item is
hovered. (The port's invented '[yours]/[other]/[neutral]' status line at
(13,438) has NO vendor counterpart at this anchor — replace it.)
SECOND STATUS LINE (kind2 SHIP arm only, 0x1da53..0x1da7e): a SECOND 0x2fb38
staging with x=0xfa(250) y=0xa(10) flags 0/-1/0 drawing
'<ship name> POWER %d MOVES %d INTEGRITY %d' (pool 0x831c9, fields
[ship+0x88]/[+0x94]/[+0x8c]) — the TOP status line, gated [0x10ba0]==-1.
SEAM H2 (port has no in-field ship model; OQ-019 name gap).
HIT PRIORITY: all kinds (0 sun 0x1d417, 1 planet 0x1d4c9, 2 ship 0x1d6e6,
3 lane 0x1d60c, 4 decor 0x1d745) are built into the SAME list ([edi+0x1d32]
count, stride 0x35) in ONE pass, and 0x1a3b8 iterates BACKWARD -> hover
priority = REVERSE BUILD ORDER = ships > lanes > planets > sun (decor kind4
never hoverable). Port (no field ships): LANES > PLANETS > SUN.
PORT LAW (to implement, ui/sysview + ui.cpp):
  hover hit-test (screen coords, BatModeWnd bounds): reverse-priority
  lanes (vertical drop segment, +-4 px half-width SEAM H1) > planets
  (sprite bbox * sysFieldSpriteScale rect around d.pos; fallback radius-9
  circle == vendor kind-5 d2<=80 when no sprite) > sun (12-px disc box).
  Text at (kBatModeWnd.x1-200, kBatModeWnd.y1-30) = (265,442), left-aligned,
  line2 = line1 + font line pitch; ink white except owned-planet team ink.
  Strings: 'Sun <star>' / 'Planet <name>' [+ '\nOwned by <race>' when the
  planet is owned] / 'Star Lane'|'Red Link' [+ ' to <far star>' when the
  endpoint is visible to the viewer]. NO text when nothing is hovered.

## F9 — VERDICT + PORT STATUS (iteration end, budget stop)
CLOSED AT MEASUREMENT (the TEXT LAW, D44 item 4): the hover popup text is
static.txt ids 3..10 built by fn 0x1d7dc kind table 0x1d840, drawn by the
0x2fb38 text drawer at FIXED (265,442) = (BatModeWnd.x1-200, y1-30),
left-aligned, ink 0xf3 white except an OWNED PLANET which overrides to
0x13+4*T18[owner]; unowned planet = NO second line (kind1 0x1db76
`cmp al,0xff -> je tail`); lane = 'Star Lane' overwritten by 'Red Link' on
(lane+0x23)&1, plus ' to <star>' ONLY when the chosen endpoint star is
visible to the viewer. All five user witnesses are reproduced by this law.
CLOSED AT MEASUREMENT (the HIT-TEST LAW): fn 0x1bdb4 hit-tests the PAINTED
display list (win+0x1d36 == the list the renderer 0x1a4f8 paints) via
0x1a3b8, BACKWARD (last-drawn/topmost wins), RECT arm inclusive
scale*bbox + projected point, kind 4 never hoverable, and stores the hit in
[win+0xaf]; every hover msg then re-runs the text builder 0x1d7dc — the
popup is redrawn per hover event, anchored, NOT a window (windows.txt state
16 has NO tooltip class).
NOT DONE (next iteration): THE PORT CHANGE. The port has no hover popup at
all; ui.cpp:4862 still draws the invented '[yours]/[other]/[neutral]' line
at (13,438) which has NO vendor counterpart at that anchor (the vendor
anchor is (265,442) and the content is 'Kind Name' + '\nOwned by <race>').
PORT PLAN (all laws cited above, ~8 probes): pure fn in ui/sysview.cpp
`sysHoverText(camp, star, hit) -> {line1, line2, ink}` + `sysHoverHit(dots,
lanes, sun, mouse)`; ui.cpp hover state on SDL_MOUSEMOTION in the system
screen + draw at (kBatModeWnd.x1-200, kBatModeWnd.y1-30) with
kPopupLinePitch=12 for line 2; REPLACE the (13,438) info line. Lane red flag
= lane+0x23 bit0 analog (port Lane has no such field — the port's lane
visibility is laneVisibleTo; the RED state is the ship-in-lane flag, so the
port needs a laneRed analog OR shows 'Star Lane' only = NAMED SEAM H4, do
NOT invent a flag). Ship hover = SEAM H2 (OQ-019 name gap).
SEAMS: H1 the hit-bbox scale constant lives at image offset 0x3a5, BELOW the
restored code object (obj0 starts 0x14bb0) — unreadable from
work/ascend_restored.bin; the port uses its own drawn sprite rect (same law
modulo the constant). H2 ship hover text (no per-ship name datum). H4 lane
red-flag state has no port model field.
NOTHING IN rewrite/ CHANGED THIS ITERATION — measurement only, so no
CHANGELOG line is owed and no pin was written. The row STAYS OPEN.

## F10 — PORTED 2026-12-08 (tSYS2-HOVER-PORT): the popup SHIPS
The port half landed. rewrite/src/ui/sysview.{h,cpp} gained two pure fns +
constants; ui.cpp got the motion leg + the draw leg; suite 848 -> 851, 0
failed, mutation 3/3 CAUGHT (lane-visibility gate, the unowned no-line2 arm,
and the backward/topmost iteration each kill exactly their pin).
  HIT LAW (sysHoverHit): reverse-paint priority planets > sun > lanes (the
vendor iterates the PAINTED list BACKWARD 0x1a3da); planet hit = the DRAWN
sprite bbox (blitShapeScaleF dst law, scale sysFieldSpriteScale(zs),
INCLUSIVE both ends per 0x1a44c..0x1a4e3); no-sprite fallback = the DECLARED
radius-9 circle (kind-5 arm of the OTHER lists, NOT cited for this list —
F7); sun = the drawn 12-px glow disc as a 25x25 box; lane = +-4 px band on
the dropline SEGMENT (SEAM H1, named not measured — the vendor bbox scale
constant sits at image offset 0x3a5, below the restored obj0 base).
  TEXT LAW (sysHoverText): 'Sun <star>' ink 0xf3 / 'Planet <name>' + line2
'Owned by <race>' ONLY when owned (0x1db76 je-tail) ink 0x13 (census race-0
of 0x13+4*T18, t9M) else 0xf3 / 'Star Lane' (+ ' to <far star>' ONLY when
camp.starSelectableBy(far, player) — the 0x1dd9a gate reads the endpoint
star's +0x17 twin = the OQ-026 starSelVis_ map, NOT the lane mask) / no
hover = NO text (0x1d984 jmp). SEAM H4 honoured: 'Red Link' never emitted
(no port lane-red field). SEAM H2 honoured: ships draw nothing.
  WIRING: SDL_MOUSEMOTION in kBatModeWnd re-hits every event (vendor 0x1bb1a
re-runs the builder on EVERY hover msg), change-only printf witness 'ui
sysview hover <kind>'; drawn at kSysHoverTextAnchor = (kBatModeWnd.x1-200,
y1-30) = (265,442), line 2 at +kPopupLinePitch, left-aligned, no frame; the
invented '[yours]/[other]/[neutral]' star line at (x0+6, y1-34) is REMOVED
(F8: no vendor counterpart at that anchor). Reset to None on every entry
into state 16. LaneDrop gained lane/farStar fields for the ' to <star>'
appendage.
  WIRING-PIN COLLATERAL (measured, fixed): two existing substring-window
wiring pins broke on my insertions — starclick_wiring_tstarclick's 700-char
window (else pushed to offset 753; widened to 800 with the reason noted) and
rowclick_wiring_tsys2a's first-occurrence anchor "const auto dots =
systemOrbits(camp, selected," (my motion-leg copy shadowed it; renamed to
hdots). LESSON for wiring pins: a new ui.cpp call site that textually
duplicates a pinned anchor string steals the pin's first match — name the
local differently OR grep the pin anchors before adding call sites.
  NOT DONE / STILL OPEN on this row: H1 (lane band width unmeasured), H2
(ship hover text, OQ-019), H4 (lane red flag). The lane ENDPOINT click
targets + lane DRAWING are queue row tSYS2-LANES (the hover band is
hit-detection only; clicking a lane does nothing yet — that is row 1's job).
