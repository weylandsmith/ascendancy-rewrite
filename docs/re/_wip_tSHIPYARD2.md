# tSHIPYARD-2 — the HULL selector (iteration 2 of the ship-builder series)

Assignment (STATE.md NEXT tSHIPYARD-2): find what the HULL press DOES to the
design object; name the hull field + the available hull CLASSES; port with a
pin or bank an honest negative. Reads docs/re/_wip_tSHIPYARD1.md F9/F10/F11
first (not re-derived here).

## F0 — METHOD WARNING (measured the hard way): LINEAR objdump DESYNCS here

`objdump -D -b binary --start-address=0x27d00` lands mid-instruction and its
linear decode of 0x27d2a..0x27d99 is WRONG (it showed `jbe 0x27b02` covering
msgs 50..56 and no gate on the toggle chain — an artifact). The RECURSIVE
walk scripts/tSHIPYARD2_disasm.py (capstone, follow real edges, region
0x26000..0x29a00) confirms F10's ORIGINAL reading: the dispatch at 0x26b5b
sends 0x1b<=dx<=0x3b to 0x27d2a, msgs 50..55 (dx 0x32..0x36) fall through
`cmp dx,0x32 / jb 0x26b8f` at 0x27d6f into the GATE, and the toggle chain
0x27d90..0x279eb is reached only through it. Always use the recursive walker
for this handler; a banked finding based on a raw linear dump of it is suspect.

## F1 — THE HULL GATE, CORRECTED-AGAIN (MEASURED, recursive walk)

Dispatch tree from 0x26b34 (dx = msg id; verified via scripts/tSHIPYARD2_disasm.py):

```
  0x26b4b  dx < 0x1a            -> 0x27dca
  0x26b55  dx <= 0x1a           -> 0x271da
  0x26b5b  0x1b <= dx <= 0x3b   -> 0x27d2a        (the 50..57 arm)
  0x26b65  dx == 0x3c           -> 0x27a18        (post-toggle recompute)
  0x26b6b  dx == 0x3d           -> 0x27cce
  0x26b75  dx == 0x3e           -> 0x27824        ([win+0xd8] bit toggle)
  0x26b7b  dx == 0x3f/0x40/0x41-> 0x27ad2        ([win+0xc0] &= ~ebx, 0x56730)
  0x26b85  dx == 0x42           -> 0x27b87
```

Inside the 0x27d2a arm (MEASURED, objdump verbatim):
```
  0x27d2a  cmp dx,0x38 ; jbe 0x27b02          ; msgs 50..56 -> 0x27b02 FIRST
  0x27d36  cmp dx,0x39 ; jbe 0x27b58          ; msg 57 -> toggle [win+0xc4] 0/1
  0x27d40                             ; msgs 58,59:
           cmp [esi+0xc8],-1 ; sete al ; dec eax ; [esi+0xc8]=eax ; repaint slot c
  0x27d6f  cmp dx,0x32 ; jb 0x26b8f            ; default tail
  0x27d79  cmp [esi+0x39],-1 ; je 0x27d90      ; *** THE GATE ***
  0x27d7f  ebx=0x2ec; edx=0xef0; call 0x2a428  ; error w/ pool string 0xef0
  0x27d90  edx=[esp+0x36]>>16                  ; msg id arrives TWICE (dx and
                                               ; high half of the stack arg)
  0x27d99  cmp edx,0x32 ; jne 0x27887          ; msg 50 HULL arm
  0x27887  cmp edx,0x33 ; jne 0x278cb          ; msg 51 WEAPONS
  0x278cb  cmp edx,0x34 ; jne 0x27916          ; msg 52 DEFENSES
  0x27916  cmp edx,0x35 ; jne 0x2795c          ; msg 53 SENSORS
  0x2795c  cmp edx,0x36 ; jne 0x279a5          ; msg 54 ENGINES
  0x279a5  cmp edx,0x37 ; jne 0x279eb          ; msg 55 ENERGY
  0x279eb  cmp [esp+0x10],4 ; jne 0x27a0c ; -> 0x5669c(ctx 0x7a35c, [win+0x41],
                                               ;  ebx=1, ecx=0x3f, push eax)
```
HULL(50) 0x27da2 / WEAPONS(51) 0x27893 toggle pair {bit0,bit1}; DEFENSES(52)
0x278d7 / SENSORS(53) 0x27922 pair {bit2,bit3}; ENGINES(54) 0x27968 / ENERGY(55)
0x279b1 pair {bit4,bit5} — all in BYTE [win+0xc0] (F10's pairing CONFIRMED
instruction-for-instruction, and the three-way mutual exclusion is confirmed by
the set-both/clear-other shapes: e.g. 0x278bb `or ah,3` then stores, 0x278ae
`or dh,2`, 0x278a3 `and bl,0xfe`).

THE CORRECTION: msgs 50..57 jump to 0x27b02 / 0x27b58 at 0x27d2a/0x27d36 and
return; they NEVER fall through 0x27d3a to the 0x27d79 gate. Only msgs 58 and
59 (dx in {0x3a,0x3b}, no buttons in the manifest) reach `[win+0x39] != -1 ->
error 0x2a428(code 0x2ec, string pool 0xef0)`. So "HULL is gated by
[win+0x39]" from F10 was a mis-attribution of the gate to the wrong arm. The
HULL press in this handler does exactly one thing: toggle bits 0/1 of
[win+0xc0], then `eax=1` and fall into 0x279eb.

0x27b02 (the msgs 50..56 prelude that runs BEFORE the toggle chain):
```
  call 0x26a9c(win) ; call 0x284bc(win) ; call [class_table+0xc](win,0) ; ret
```
msg 57 (0x27b58) toggles DWORD [win+0xc4] between 0 and 1 (`==-1 ? ... : dec`
shape: sete/dec => -1->0? measured: al=([c4]==-1), eax=al-1, store => if -1
then 0 else -1) and repaints slot c. So [win+0xc4] is a second toggle (the
SPECIAL button), NOT a bit in [win+0xc0] — F10's "SPECIAL is separate" holds.

## F2 — the post-toggle consumer chain (0x27a18 = msg 0x3c)

msg 0x3c (0x27a18) reads the three pairs and feeds the recompute:
```
  pair A: both-set -> arg -2 ; bit0-only -> +2 ; fild -> call 0x283e4(win, edx=-1, float)
  pair B: both-set -> +2 ; bit2-only -> -2 ; fild -> call 0x283e4(win, edx=0, float)
  pair C: both-set -> edx=1 ; bit4-only -> edx=-1 ; call 0x28428(win, edx)
  0x27aa8 if ([win+0xc0] & 0x15)==0 -> 0x271d1 (return path)
  else call 0x284bc(win) ; call [class+0xc](win,0)   ; repaint self + parent slot c
```
So 0x283e4 takes a SIGNED FLOAT (+-2) + edx selector, 0x28428 takes edx=+-1.
(0x283e4 / 0x28428 / 0x284bc bodies = F3 below.)

## F3 — [win+0xab] is the STATIC design object at ds:0x784d4 (MEASURED)

Whole-image scan of `mov DWORD PTR [reg+0xab], src` over work/r331_disasm.txt:
31 writers, 29 store 0 and 5 store -1 (a different +0xab owner class); the ONLY
non-null pointer store is 0x4df1e `mov DWORD PTR [ebp+0xab],0x784d4` guarded by
`cmp DWORD PTR [ebp+0xab],0x0 / jne 0x4df2a` (i.e. init-if-null, static object,
not a heap alloc). 0x4df2c otherwise calls 0x4d9fc (free/reset path). So the
design object the screen hangs off [win+0xab] is the STATIC object at guest
linear 0x784d4 (payload file offset 0x784d4-0x1d4000+... — pointer law: linear
0x784d4 is in the obj0 DATA mapping; it is ds-referenced directly as `ds:0x784d4`
elsewhere, i.e. a fixed design-record base, NOT heap).
Corroborating consumers (F9 re-read verbatim):
  0x3c993  eax=[[esi+0xab]]; eax+=0x34; ds:0x74520=eax   ; DESIGN PTR +0x34
           (if [win+0xab]==0 falls back to [win+0xc9])
  0x51f92  eax=[[edi+0xab]]; ax=[[eax+0x8cd]]; [edi+0xaf]=ax  ; design +0x8cd
           -> WORD copied into the window
0x4df31 (same init function) also: [ebp+0xc1]=-1 ; [ebp+0x22f]=0 ; looks up
window 0x27aa (pool string) -> [ebp+0xc5], errors 0x2a428(code 0x153, string
0x27b2) if missing, then zeroes [that+0xab] and calls 0x33458 with edx=0x4d6c4
(a pool-relative string imm 0x4d6c4-0x82bb0 = 0x-354ec — NOT pool-relative;
0x4d6c4 is a RAW data address into obj1 data, i.e. a different string pool).
NOTE: this init function is the design-object WIRING site (which window gets
which design object), a lead on the OPEN site F11 left unmapped.

## F4 — THE HULL BUTTON'S ACTUAL LAW FOUND: hull-cycle 0->1->2->3->0 with the
##     race gate and the capacity check (MEASURED, recursive walk)

METHOD: capstone recursive-descent walker scripts/tSHIPYARD2_disasm.py (F0).

THE HULL-CYCLE FUNCTION 0x4e63c (sole caller 0x4de29 inside message handler
0x4dd50's msg-50 arm). edi = the window (eax on entry):
```
  0x4e644  ebx = [[edi+0xab]+0xa7] >> 0x18   ; CURRENT hull class = byte3 of
                                             ; the design record's +0xa7 word
                                             ; (SAME field as ships.md S18's
                                             ; byte3-[rec+0xa7] hull class)
  0x4e64a  if [edi+0xc9] != 0 -> return 0    ; (0xc9 = the fallback design ptr
                                             ;  F9 saw at 0x3c9ba; !=0 blocks)
  loop (esi=retry guard, ebx=hull):
    ebx++                                   ; NEXT hull class
    if ebx >= 4: ebx = 0                    ; *** HULL DOMAIN = 0..3 CYCLE ***
                                             ; (matches hull names Small/
                                             ;  Medium/Large/Enormous, ships.md)
    if ebx==2 and !(BIT[edi_owner] in ds:0x74d1c>>0x18): skip (continue)
    if ebx==3 and !(BIT[edi_owner] in ds:0x750a0>>0x18): skip (continue)
    ; owner index = BYTE ds:0x7458e (the player-race byte ships.md S18 uses)
    if ebx == current hull: esi=-1; continue ; never land on the same class
    ebx -> edx; CALL 0x497a8 (REDESIGN, ships.md S18 verbatim: refuse iff
           new_cap < filled[rec+0x15e], sweep-readd, re-init 0x49534, copy
           hull name from DAT 0x78484+hull*0x14 stride-2)
    if redesign FAILED: esi=-1, ebp=-1, [edi+0xbd]=-1 ; continue scanning
    else loop exits with the NEW hull applied
  return ebp (0 = success, -1 = no acceptable hull)
```
GATES MEASURED: hull 2 (Large) requires bit [ds:0x7458e] set in
(ds:0x74d1c >> 0x18); hull 3 (Enormous) requires the same bit in
(ds:0x750a0 >> 0x18). Hulls 0,1 always available. These two dwords are the
scenario race-ability dwords ships.md S18 already names (0x74d1c/0x750a0 =
the race-class datums at the build caller 0x40358) — SAME gate data, now with
its UI-side consumer found.

THE CALLER: message handler 0x4dd50 (class table FILE 0x88ac4: slot0 0x4d9a8,
slot1 0x30d08, slot2 0x4dd50; installed by the installer at 0x4d8e4
`mov [edx+0xa7],0x5f14` (pool-relative imm = 0x88ac4-0x82bb0) and at 0x4d956
`mov [esi+0xa7],0x88ac4` — TWO installers, same class table). Handler 0x4dd50
dispatch (dx = msg): 0x32..0x35 -> 0x4de1a (THE HULL ARM: guard
[ebp+0x233]==-1 -> no-op; call 0x4e63c; on success [ebp+0xbd]=-1; repaint via
[class+0xc]); 0x36/0x37 -> 0x4de56/0x4de6b/0x4de80 call 0x4e5e4 with edx=2/5
(the other category buttons land here — 0x4e5e4 = the category selector,
tSHIPYARD-4's seam); 0x38/0x39 -> 0x4de95/0x4dea3 (edx=5 path + more);
0x1c01/0x1c02 arms at 0x4ddaf/0x4dde5.
THE WINDOW IDENTITY: this class's init block at 0x4df15..0x4df7f (walked from
0x4de29's function) does: `if ([ebp+0xab]==0) [ebp+0xab]=0x784d4` (THE STATIC
DESIGN OBJECT — the same pointer F9's consumer 0x3c993 dereferences as the
design object at +0x34); sets [ebp+0xc1]=-1, [ebp+0x22f]=0; then
lookup-by-name 0x56d1c("GIZLIST") (pool imm 0x27aa = file 0x8535a 'GIZLIST'
VERIFIED in bytes) -> [ebp+0xc5], and if missing error 0x2a428(code 0x153,
"..\\shipwin.cpp" 0x27b2->file 0x85362 VERIFIED); then zeroes the GIZLIST
window's [0xab] and calls 0x33458(edx=0x4d6c4 = a RAW obj1-data string addr,
not pool-relative). So the window class 0x88ac4 is THE SHIP-DESIGN WINDOW
(shipwin.cpp), it OWNS the design object [win+0xab] (static base 0x784d4) and
the GIZLIST child pointer [win+0xc5]. The 0x26b34 handler class (0x885fc) and
this one are DIFFERENT window classes — see F5.

## F5 — TWO window classes, two msg-50 handlers: which is SHIPDESSCREEN?

Both handlers contain SHIPDESSCREEN-string arms:
  - class 0x885fc slot2 0x26b34: msg 50..55 toggle [win+0xc0] bit PAIRS
    (tSHIPYARD-1 F10, re-confirmed by recursive walk — the earlier linear
    objdump "correction" in this file's first F1 draft was an ARTIFACT of
    linear desync, WITHDRAWN; the recursive walk reproduces F10 exactly:
    0x27d6f `cmp dx,0x32/jb default`, gate `cmp [esi+0x39],-1` else error
    0x2a428(0x2ec, "..\coswnd.cpp" at pool 0xef0/file 0x83aa0 VERIFIED), then
    the pair-toggle chain 0x27d90..0x279eb, then 0x279eb tail);
  - class 0x88ac4 slot2 0x4dd50: msg 50..55 = the hull-cycle + category arms
    above; source file ..\shipwin.cpp.
coswnd.cpp vs shipwin.cpp = two DIFFERENT source files = two window classes.
The msg-50 arm of 0x4dd50 (hull cycle) is the one that MATCHES the help text
("Use this button to select a different hull size") and the 4-class hull
domain; 0x26b34's pair-toggle is a DIFFERENT window (its own 0x2a428 error
string is coswnd.cpp). tSHIPYARD-1's claim "class 0x885fc owns SHIPDESSCREEN"
was inferred from "the only u32 pointing into [0x26b00,0x27e80)" — still true
of 0x885fc, but it does NOT exclude 0x88ac4 owning the window too (the
SHIPDESSCREEN string arms exist in BOTH classes). WHO INSTANTIATES WHICH:
0x4d8cc (installer writing class 0x88ac4) has exactly ONE caller 0x59585, in
the window-manager manifest loop (winmgr.cpp strings 0x3397 '%s %s', 0x33a3
'NONE', 0x33a8 '..\winmgr.cpp' at 0x5958a..0x595f1 — the manifest CREATE loop
reading PARENT/NONE). [inferred, not yet pinned] class 0x88ac4 = SHIPDESSCREEN
(the manifest loop passes the class by TYPE mapping; pin = find the TYPE->class
table the loop uses). NAMED SEAM.

## F6 — THE HULL SELECTOR LAW, CLOSED AT MEASUREMENT (recursive walk, 0x4dd50)

CORRECTION TO tSHIPYARD-1 F10 (MEASURED, binding): window class 0x885fc
(handler 0x26b34) is **COSMOSWnd, NOT the ship-design screen**. Proof: its
error path 0x27d7f raises 0x2a428 with pool string 0xef0 = file 0x83aa0
"..\\coswnd.cpp" (VERIFIED bytes), and its msg map matches COSMOSWnd's
windows.txt children EXACTLY: ROTLEFT 50 / ROTRIGHT 51 / ROTUP 52 / ROTDOWN 53
/ ZOOMIN 54 / ZOOMOUT 55 / CENTERHOLO 56 / TOGLANES 57 / TOGSHIPS 58
(windows.txt:223-390). So the [win+0xc0] bit-PAIR toggle F10 measured is the
COSMOS ROTATE/ZOOM velocity state, not a design-mode field: msg 0x3c (0x27a18)
converts the pairs to floats +-2 -> 0x283e4 (rotate vector [win+0x172], scale
const ds:0x9f108) and +-1 -> 0x28428 (ZOOM: float [win+0x57a] clamped between
ds:0xfb0 and ds:0xfb4, 0x203b8 clamp(1.0,100000.0)); CENTERHOLO 56 -> 0x26a9c
RESETS [win+0x57a] = 34.0f (0x420c0000) and zeroes the view vectors at
[win+0xda]/+0x10e/+0x14e; TOGLANES 57 toggles [win+0xc4] 0/-1; msg 58/59
toggle [win+0xc8] and are the ONLY arms behind the `cmp [win+0x39],-1` gate
(the "cannot now" guard F10 attributed to HULL). tSHIPYARD-1's "class table
0x885fc owns SHIPDESSCREEN" inference came from "the only u32 pointing into
[0x26b00,0x27e80)" — true but not exclusive.

THE SHIP-DESIGN WINDOW IS CLASS 0x88ac4 (source ..\shipwin.cpp, VERIFIED at
pool 0x27b2 -> file 0x85362), message handler slot2 = 0x4dd50, ctor installer
0x4d8e4 `mov [edx+0xa7],0x5f14` (0x5f14+0x82bb0 = 0x88ac4) and 0x4d956
`mov [esi+0xa7],0x88ac4`; sole ctor caller 0x59585 sits in the winmgr.cpp
manifest-create loop (strings '%s %s'/'NONE'/'..\\winmgr.cpp' at 0x85f47/53/58).
Class table 0x88ac4: slot0 0x4d9a8, slot1 0x30d08, slot2 0x4dd50, slot3 0x4e6f8.
ITS WINDOW FIELDS (init block 0x4d8e4/0x4d956 + the arms):
  +0xab design-object pointer (init-if-null to STATIC 0x784d4 at 0x4df1e; the
      same handle consumers 0x3c993 (+0x34) and 0x51f92 (+0x8cd) dereference)
  +0xbb selected gizmo index (ctor 0xff = none; 0x4e5e4 resets to 0xff, then
      copies 0x32f34(gizlist,0) if the gizlist has a selection)
  +0xbc selected gizmo CATEGORY 0..5 (ctor 0; 0x4e5e4 range-checks dl<6)
  +0xbd dirty stamp (ctor -1; set -1 by a SUCCESSFUL hull cycle)
  +0xc1 ctor -1; set -1 on hull change
  +0xc5 the GIZLIST window pointer (0x56d1c lookup of pool 0x27aa = 'GIZLIST'
      VERIFIED file 0x8535a; missing -> error 0x2a428 code 0x153 "..\\shipwin.cpp")
  +0x22f ctor 0 ; +0x233 the hull-cycle guard (0x4de21: ==-1 -> HULL is a NO-OP)

MSG MAP (0x4dd50 dispatch, MEASURED 0x4dd66..0x4e574 — matches windows.txt's
SHIPDESSCREEN children EXACTLY, and gizmos.txt's Cat enum Weapon0 Shield1
Drive2 Scanner3 Generator4 Special5 EXACTLY):
  msg 50 HULL     -> 0x4de1a  THE HULL CYCLE (below)
  msg 51 WEAPONS  -> 0x4de52  0x4e5e4(edx=0)  Weapon
  msg 52 DEFENSES -> 0x4de64  0x4e5e4(edx=1)  Shield
  msg 53 SENSORS  -> 0x4e560  0x4e5e4(edx=3)  Scanner
  msg 54 ENGINES  -> 0x4de79  0x4e5e4(edx=2)  Drive
  msg 55 ENERGY   -> 0x4de8e  0x4e5e4(edx=4)  Generator
  msg 56          -> default 0x4e5bf (no button in the manifest — matches
                     tSHIPYARD-1 F2's live finding)
  msg 57 SPECIAL  -> 0x4dea3  0x4e5e4(edx=5)  Special
  (msg<0x32 arms: 0x1 -> 0x4df15 init, 0x2/0x3 -> 0x4e019, 0x4 -> 0x4e3bb,
   0x5 -> 0x4e485, 0x6 -> 0x4e34b, 0x7 -> 0x4e2f1 (repaint-all gate
   [ebp+0x39]&[0x35]&[0x3d]==-1 -> class slot 0x10), 0x8 -> 0x4deb8.)
THE CATEGORY SELECTOR 0x4e5e4 (MEASURED): reject dl<0 or dl>=6; no-op if
dl == [win+0xbc]; else [win+0xbc]=dl, call 0x4dcb4(win), [win+0xbb]=0xff, and
if WORD [[win+0xc5]+0x8c7] != 0 then [win+0xbb]=0x32f34([win+0xc5],0), then
repaint via class slot [ +0xc]. THIS CLOSES tSHIPYARD-4's named seam
"[win+0xc0] pair -> gizmo-list mapping": there is no pair — the category is a
BYTE [win+0xbc] written directly by the button arm.

THE HULL CYCLE 0x4e63c (sole caller 0x4de29, the msg-50 arm) — THE ANSWER TO
tSHIPYARD-2, MEASURED INSTRUCTION-BY-INSTRUCTION:
```
  edi = win ; ebx = [[edi+0xab]+0xa7] >> 0x18   ; CURRENT hull class
  if [edi+0xc9] != 0: return 0                  ; blocked state
  loop:
    ebx++                                        ; NEXT class
    if ebx >= 4: ebx = 0                          ; DOMAIN = 0..3 (wraps)
    if ebx == 2 and not ((ds:0x74d1c >> 0x18) >> race & 1): continue
    if ebx == 3 and not ((ds:0x750a0 >> 0x18) >> race & 1): continue
       (race byte = ds:0x7458e, the player-race index ships.md S18 uses)
    if ebx == current class: esi=-1; continue     ; never re-pick the same
    edx = ebx ; call 0x497a8 REDESIGN(design, new_hull)   ; ships.md S18's
       ; REDESIGN: refuse iff table[new_hull]>>16 < filled[rec+0x15e], else
       ; sweep remove+re-add compacting, re-init 0x49534 (which WRITES
       ; BYTE[rec+0xaa] = new hull at 0x4953a), copy hull NAME from
       ; DAT 0x78484 + hull*0x14 stride-2, recalc 0x49acc
    if failed: esi=-1; ebp=-1; [edi+0xbd]=-1; continue   ; try the NEXT class
    else: exit loop, hull changed
  return ebp (0 ok / -1 no acceptable hull)
  caller 0x4de29: if eax != 0 -> [win+0xbd] = -1 ; repaint class slot +0xc
```
HULL FIELD: BYTE at design-record +0xaa == byte3 of the dword at +0xa7 — the
SAME field ships.md S18 calls "byte3 dword[rec+0xa7] hull class" and tSYSSCR-9k
proved is the system-view ship-row art index. Writer: 0x4953a inside the
re-init 0x49534 (called only from the redesign path + build init). So the hull
selector does NOT write a window field — it mutates the DESIGN RECORD via
0x497a8, and the hull domain is 0..3 gated by two scenario race-ability dwords.

## F7 — RUNTIME WITNESS OF THE HULL GATE (scripts/tSHIPYARD2_hullgate.py RC=0,
##     + tSHIPYARD2_hullgate2.py RC=0, 2026-12-09)

The two gate datums are RESTREE RUNTIME ROWS, not opaque scenario words:
0x74d1c - 0x7478b = 0x591 = 75*19 and 0x750a0 - 0x7478b = 0x915 = 75*31, and
the RESTREE live-table law (OQ-013 CLOSED: row base 0x7478b + 0x4b*k, byte +3
= per-race OWNERSHIP mask, bit = race index ds:0x7458e) makes them
  hull 2 (Large)    <- restree row 19 'Advanced^Exploration' owned
  hull 3 (Enormous) <- restree row 31 'Large^Scale^Construction' owned
(restree.txt row order, rows 0-based from line 3). tSYSSCR-23 W3 independently
noted the build-side caller 0x4047d "maps research rows 1/19/31
(0x7478b+0x4b*k byte+3) to class 0..3" — SAME datums, so the build-side class
gate and the UI HULL-button gate share one research gate. ASYMMETRY MEASURED:
the UI CYCLE gates only classes 2 and 3 (0x4e675 tests ebx==2, 0x4e694 tests
ebx==3); class 1 (Medium) is NEVER gated in the cycle.

MEASURED (tSHIPYARD2_hullgate.py over the whole save corpus): 4141 saves
readable, gate bits readable in all, OBSERVED hull-class histogram of ALL
owned rows {1: 64912, 2: 46, 3: 5852} — ZERO rows outside the 0..3 domain the
cycle walks, and class 0 (Small) never appears in owned rows at all.
tSHIPYARD2_hullgate2.py (400-save sample, PLAYER-owned rows only, gate bits
tested at the row+3 ownership byte with the race bit): 397 saves / 2809
player-owned rows; bucket (large=0,enormous=0) -> {1: 4} (no class 2 or 3 as
the law requires); bucket (large=1,enormous=1) -> {1: 2259, 2: 4, 3: 542}.
GATE VIOLATIONS = 0. The corpus never exercised a half-unlocked gate (no
save has (1,0) or (0,1)), so the two gates are corroborated as a PAIR, not
independently — honest residue.

## F8 — THE CYCLE HAS NO ITERATION BOUND: A LATENT VENDOR SPIN (simulation
## over the full 4*2*2*40 = 640 state domain: scripts/tSHIPYARD2_hulllaw.py,
## RC=0 — hang-law 0 mismatches over 640 states, port-vs-vendor 0 mismatches
## over the 152 legal states; 0x4e63c..0x4e6f5 replayed instruction by
## instruction, 2026-12-09).
## The loop's ONLY exits are (a) candidate == current class (0x4e6c6 sets
## esi=-1, ebp=0: stop, no change) and (b) redesign success (0x4e6db: stop,
## changed). Gate-skips and capacity-refusals do NOT set esi — they just
## `jmp 0x4e665` and spin. Therefore the loop fails to terminate exactly when
## BOTH exits are unreachable:
##     HANG  <=>  the CURRENT class is itself gated off (cur==2 with gate2
##                clear, or cur==3 with gate3 clear)
##           AND  filled > max{cap[k] : k admissible under the gates}.
## Measured: 96 of 640 states hang; the hang-law predicate matches all 640
## with ZERO mismatches. All 96 violate a state invariant the game itself
## maintains — a design can never carry more gizmos than its OWN hull's cap
## (filled <= cap[current]), and the current class is always admissible for
## its own owner (the F7 witness: 2809 player-owned rows, zero gate
## violations) — so the spin is unreachable in play. It is the kind of hole a
## designer leaves when gates are added after the cycle is written.
## THE PORT bounds the scan to one full turn (4 steps) and returns
## `current` unchanged instead of reproducing the spin; it agrees with the
## verbatim vendor loop on ALL 152 legal states (0 mismatches).
## Pinned by rewrite/tests/test_hullcycle_tshipyard2.cpp
## (hull_cycle_port_bounds_the_vendor_spin_tshipyard2).

## F9 — TEST-SIDE MEASUREMENT: restree.txt row k is FILE LINE 3+k (line 1 is
## the count "66", line 2 is blank; row 19 'Advanced^Exploration' is line 22,
## row 31 'Large^Scale^Construction' is line 34 — grep -n verified). An
## off-by-two here bit the pin test on first run; pin it, do not re-derive it.

## PORT LANDED (2026-12-09): ui::hullCycleNext in rewrite/src/ui/shipdesign.h
## / .cpp (verbatim cycle incl. gate-skip, same-class stop, capacity refuse);
## ui.cpp msg-50 arm runs the cycle + designShipStar hull mutation instead of
## re-pointing designTabMsg; campaign mutator for the design record. Suite:
## 872 tests, 0 failed, 0 skipped (test_hullcycle_tshipyard2.cpp, 7 tests).

## F10 — PORT LANDED (rewrite, this iteration)

rewrite/src/ui/shipdesign.{h,cpp}: `hullCycleNext(current, largeUnlocked,
enormousUnlocked, filled=0)` implements 0x4e63c — domain 0..3 wrapping
(0x4e66e/0x4e673), class 2 gated on the row-19 bit, class 3 on the row-31 bit
(class 1 never gated), candidate == current stops WITHOUT changing
(0x4e6c2/0x4e6c6), and the redesign capacity refuse keeps cycling (cap[new] <
filled; cap table u16@0x6842+2*hull = [5,10,15,25], ships.md S18, 1234/1234
runtime). Constants kHullClassCount/kHullCapTable/kHullGateRowLarge/
kHullGateRowEnormous. The scan is bounded to one turn of the domain — see F8
for why that bound is a PORT decision and not the vendor's.

ui.cpp msg-50 arm: the HULL press now runs the cycle instead of selecting a
category tab (correcting the t264 reading "pressing HULL left the GIZLIST
unchanged => it is a tab with no category" — it is not a category tab at all,
0x4e5e4 is never called from 0x4de1a, so the gizmo list and selected category
are left EXACTLY as they were). Gates are read from the player's research
rows 19/31 via techRowOwnedFor; the record mutated is the bound star's orbiter
hullClass through the new narrow Campaign::setOrbiterHullClass. `filled` is 0
because the port has no gizmo inventory (OQ-019 owns it), so the refuse edge
cannot fire in the port yet — the parameter keeps it expressible and pinned.
NOT ported (named seams): the redesign's record-side effects (re-init at the
new class, hull-name re-copy, [win+0xbd]/[win+0xc1] dirty stamps) and the
HULL-tile class readout — no measurement of the tile's text/paint for the
class exists yet, so nothing was invented.
Pins: rewrite/tests/test_hullcycle_tshipyard2.cpp (7 tests, every expectation
generated from the F8 simulation, not by hand). Suite 872 tests / 0 failed /
0 skipped.
