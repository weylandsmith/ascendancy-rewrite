# t631-PRODBOXPOPUP — the planet production-box popup (user report Planet-1)

User report (scratchpad/t631-build-notes.txt:20, verbatim):
"In the popup from clicking one of the production boxes at the top, the OK
button is missing, and clicking that empty space, while it does correctly close
the popup, selects something on the planet screen under the popup. The popop is
also not centered on the screen as it should be, but appears to be drawn
relative to the production box that was clicked."

Three defects: (a) missing OK button, (b) click selects THROUGH the modal,
(c) popup anchored to the clicked box instead of a fixed screen position.

All addresses are base-0 `work/ascend_restored.bin`. Each carries its D46 role.
Probe scripts: `scripts/tPRODBOX_{rect1,caller1,ptr1,addrbase1,btn1,btn2,class1}.py`.

## W1 THE POPUP IS NOT A WINDOW — IT IS THE PLSQUARE CLASS'S PAINT SLOT [verified]
`0x3db80` (the "msg-50 popup builder" every earlier doc cites) has **zero call
sites and zero pointer references** anywhere in the image (probe caller1/ptr1:
rel32 scan over the whole 563 KB image = 0 hits; u32 scan = 0 hits). The reason:
the real function prologue is `push ebx/ecx/esi/edi` at **0x3db7c**, and
`0x3db7c` is a **PAINT SLOT** in a window-class descriptor at file **0x88a00**:

```
  0x88a00  0x3d25c   0x30d08   0x3d2fc   0x3db7c   0x311b8   0x316f0
                          ^msg handler  ^paint
```

Same descriptor layout as ABILITYWIN (0x88934: msg 0x37b6c, paint 0x37cf8) and
the TYPE-10 listbox (0x88820: msg 0x32664, paint 0x32950) — tABILS1/tEVENTBTN
slot layout. So: **msg handler = 0x3d2fc, paint = 0x3db7c, one class.** The
earlier "builder has no caller, so it must be reached somehow" puzzle in
docs/re/_wip_tPLB2.md P4 / _wip_tPF5A.md is resolved: it is a vtable slot, and
it is a PAINT pass, not a builder called from the click arm.

Corroboration that the class is PLSQUARE (not PLANETALLOC): its msg handler
reads `[win+0xab]` as a SURFACE CELL index into the planet cell array
(`0x3d319 mov ax,[win+0xab]` -> `0x3d339 [planet+0x10]` cell array -> item byte
at `[idx*4+1]`), and passes that same `[win+0xab]` as the cell arg to the build
command `0x38840` (`0x3d876/0x3d882`) — the cell-owning window is PLSQUARE
(windows.txt ln1519: TYPE 14, rect 152,120..487,375, the surface grid;
tPL-B1b already established PLSQUARE owns the build-cell selection).

## W2 POPUP RECT LAW — FIXED TO PLSQUARE, NOT TO THE CLICKED PANEL [verified]
Paint slot head `0x3db8f..0x3dc34` (eax = the window being painted; proven by
the msg handler calling its own paint through `[win+0xa7]+0xc` with eax = the
same record at `0x3d7f5..0x3d7fd`):

```
 0x3db8f  mov  [ebp+0x76], eax          ; the window record (PLSQUARE)
 0x3dbcc  mov  dx,[0x6fd8e]             ; frame shape lib id (help.shp per tPF2c C7)
 0x3dbe0..0x3dbe4  movsd x5             ; rect struct ebp+0x2e = win+8..win+0x18
 0x3dbe5/0x3dbeb   [ebp+0x32] = [win+8]  + 0xa      ; y0 = Y0 + 10
 0x3dc0a/0x3dc18   [ebp+0x3a] = [win+8]  + 0x145    ; x1 = X0 + 325
 0x3dc24/0x3dc34   [ebp+0x3e] = [win+0xc]+ 0xcf     ; y1 = Y0 + 207
 0x3dc2f  mov  edi, 0x7d3aa             ; the popup display object
```
(`[win+8]`=X0, `[win+0xc]`=Y0 per tPF5A.) So the rect is
**(X0, Y0+10) .. (X0+0x145, Y0+0xcf)** taken from **PLSQUARE's own record**
(152,120) -> **(152,130)..(477,337)** — a FIXED screen rectangle. It does not
read the clicked panel's record at all, so it cannot move with the panel that
was clicked.

Two independent cross-checks:
  * The button band constants in the same handler are ABSOLUTE
    `0x151`=337 / `0x16f`=367 (`0x3d623/0x3d62c`, and `0x3d6c9..0x3d6e4`), i.e.
    the button strip starts exactly at this rect's bottom edge (337) and its
    x-range 160..479 sits inside the rect's 152..477. A popup anchored to a
    top-row panel (y 7..106) would put its buttons 230 px away from its own
    bottom edge — geometrically impossible. (tPF-2d D5 already measured the
    band's pixels at y 335 / 371..373 spanning x 153..481 — PLSQUARE's own x
    span 152..487.)
  * Horizontally 152..477 centres at 314.5 on a 640-wide screen (centre 320);
    vertically 130..337 centres at 233.5 on 480 (centre 240). The vendor popup
    IS effectively screen-centred, which is what the user expected; the rewrite
    anchoring it to the clicked panel is the deviation.

**DEFECT (c) VERDICT: the user is right and the windows.txt "fixed top-of-panel
rects" premise in the assignment is a red herring.** The TYPE-29 panels
(PLRES/PLIND/PLPRO/PLPOP at y 7..106) are the CLICKED widgets, but the popup
rect is never derived from them — it is PLSQUARE's rect. The rewrite's
`indicatorPopupRect(<clicked panel origin>)` is the bug.

## W3 DEFECT (a) — THE INDICATOR POPUP ALWAYS HAS ONE FULL-WIDTH OK [verified]
msg-1 leg `0x3d397` (PREDICATE: which buttons exist) branches on the stored
indicator key `ds:0x74528` (`0x3d3a1 mov esi,[0x74528]; 0x3d3ae cmp esi,3;
0x3d3b1 jne 0x3d6c1`):

  * key == 3 (the SQUARE/cell popup) -> the id-array legs `0x3d3b7..0x3d58e`
    (Build 54 / Abandon 53 / Automate 58 / ship legs 52,55,56,57) + always-append
    51 at `0x3d591`, consumed by the spread loop `0x3d5c7..0x3d67e`
    (x cursor 0xa0, w=(0x1df-x)/n, y 337..367, label `0x744a0[id]`), and the
    n==1 special label path `0x3d684 -> getter(0x1e)` = "OK". [tPF-2c C6 /
    tPF-2d D3 — unchanged.]
  * **key != 3 (the indicator popups: PLRES 0, PLIND 1, PLPRO 2, PLPOP 4) ->
    `0x3d6c1`, which builds EXACTLY ONE BUTTON, unconditionally:**
```
 0x3d6c1  edx = [[win+0x67]]          ; the window's button record array
 0x3d6c9  [rec+4]  = 0xa0   (160)     ; x0
 0x3d6d0  [rec+8]  = 0x151  (337)     ; y0
 0x3d6da  [rec+0xc]= 0x1df  (479)     ; x1
 0x3d6e4  [rec+0x10]= 0x16f (367)     ; y1
 0x3d6eb  eax = 0x1e ; call 0x21a20   ; getter(30) == "OK"
          -> raw Pascal copy into rec+0x20 (the label)
 0x3d71a  word [rec+0x45] = 0x33      ; SENDMESSAGE id 51
 0x3d721  call 0x56ca4(WM, [rec+0x41]) ; arm the button
 0x3d731  ebx = [win+0xa7] ; call [ebx+0xc]   ; repaint self
```
No predicate guards it: no key test inside `0x3d6c1`, no build-checker call, no
count loop. **RESOLVER: every indicator popup gets one full-width "OK" button
spanning x 160..479, y 337..367, send-id 51.** The rewrite draws NO buttons for
indicator popups (`rewrite/src/ui/ui.cpp:307` comment "indicator popups share
the planetPopup vector but have NO buttons") — that is defect (a), and the
vendor law is now measured.

## W4 THE OK's EFFECT: id 51 -> repost msg 50 with param 10 -> empty popup [verified]
A press posts the button's `+0x45` id (51) to the parent. Handler arm for
`dx == 0x33` is `0x3daae` (dispatch `0x3d343 cmp dx,0x33 / 0x3d34d jbe 0x3daae`):
```
 0x3daae  push 0 ; ecx = 0xa ; ebx = 0x32 ; edx = [win+0x63] ; call 0x56ca4
 0x3daca  eax = 0 ; ret
```
i.e. **post msg 50 with PARAM1 = 10** — and the msg-50 arm `0x3d80b` is
`mov [0x74528], param1` (TRIGGER: stores the key) +
`mov word [win+0xab], param2` (the cell). Key 10 then reaches the paint's key
switch `0x3dc48 mov eax,[0x74528]; 0x3dc50 cmp eax,4; 0x3dc53 ja 0x3e4db`, and
10 > 4 selects NO case body, so the line legs stay gated off (`[ebp+0x72]` and
`[ebp+0x6e]` are zeroed at `0x3dc07/0x3dc0d` before the switch) -> zero queued
lines -> an empty popup. **The dismiss is "set the key to an out-of-range value
so the paint queues nothing."** The same `0x3daae` tail is shared by the Automate
arm (`0x3da8e` runs the order then falls through), so 51 is the generic
"dismiss this popup" id.

## W5 MODALITY: THE POPUP CONSUMES THE MOUSE MESSAGES WHILE IT IS UP [verified, ids pending]
Three arms of the same handler return **-1 (eax = 0xffffffff) = message
consumed**, gated on three window flags being non-zero:
```
 0x3d7b5 (dx 6 or 7) : if ([win+0x39] && [win+0x35] && [win+0x3d]) { call [[win+0xa7]+0x10] } ; return -1
 0x3d7e0 (dx 4 or 5) : if ([win+0x39] && [win+0x35] && [win+0x3d]) { call [[win+0xa7]+0xc]  } ; return -1
 0x3d747 (dx 2)      : call 0x314e8generic ; [win+0x39]=0 ; [win+0x35]=0 ;
                       if (0x7d35e == [win+0x41]) 0x7d35e = -1 ;
                       0x56730(win,-1) ; 0x56434(win,-1) ; return -1
```
`[win+0x35]`/`[win+0x39]` are the invalidate/repaint pair the msg-1 leg sets to
-1 at `0x3d3a1..0x3d3a7` (same pair the generic dialog handler sets at 0x34033 —
tABILCHARGE W3), and msg 2 CLEARS them = the popup-teardown. So while the popup
is live, messages 4/5/6/7 repaint and return -1 — the handler never reaches the
cell-select legs, so nothing under the popup can be selected. **That is defect
(b)'s vendor law: consume, don't forward.** The default fall-through
`0x3d37d` chains to the generic handler `0x336b4` instead (which is what lets a
click through).
OPEN (named, not claimed): the numeric identity of msg ids 4/5/6/7 (mouse
down/up/move?) is NOT yet measured — see W6. The modality claim above is about
"these four ids", whatever they are.

## W7 THE FULL TRIGGER CHAIN, AND WHICH WINDOW THE POPUP IS [verified]
The popup's window IS PLSQUARE. Chain, with roles:
  TRIGGER    the TYPE-29 panel child's windows.txt `SENDMESSAGE 50` +
             `SENDPARAM1 n` (PLRES 0 / PLIND 1 / PLPRO 2 / PLPOP 4,
             PLBUILD 51/1) reaches the PARENT PLANETALLOC handler
             (class descriptor 0x889a0 -> msg slot 0x3aa08, whose head looks up
             'PLANLIST' 0x1e90 and 'PLSQUARE' 0x1e99 at 0x3aa2c/0x3aa42).
             Arm `0x3b8e1 cmp dx,0x32 / je 0x3b540`, then a param1 switch:
             10 -> 0x3b554, 11 -> 0x3b591, 12 -> 0x3b5cb, 4 -> 0x3b614/0x3b68f,
             everything else (0,1,2 = the indicator keys) -> 0x3b619, which
             refuses when the planet is not the player's
             (`0x3b61e..0x3b627 cmp [planet+0x57], [0x7458e]`) and otherwise
             FORWARDS to PLSQUARE:
               0x3b694 ecx = param1 (the KEY)
               0x3b697 ax  = [PLANETALLOC+0xae] (the selected cell) -> pushed
               0x3b6a4 edx = [PLSQUARE+0x41]     (PLSQUARE's window index)
               0x3b6a3 ebx = 0x32 (50) ; 0x3b6ac call 0x56ca4
             then `0x3b6b1 call 0x314e8(dx=6)` and
             `0x3b6c2..0x3b6d3` posts **msg 1 (REFRESH)** to the same PLSQUARE
             window, then repaints the parent (`0x3b6e6 call [[win+0xa7]+0xc]`).
  PREDICATE  PLSQUARE msg-50 arm `0x3d80b`: `mov [0x74528], param1` (the key)
             + `mov [win+0xab], param2` (the cell) + return 0. Then msg 1 ->
             `0x3d397`, whose `cmp esi,3 / jne 0x3d6c1` picks the button set.
  RESOLVER   paint slot 0x3db7c reads the key back at `0x3dc48 mov eax,
             [0x74528]; 0x3dc50 cmp eax,4; 0x3dc53 ja 0x3e4db` and runs the
             case table at 0x3db54..0x3db78 (five entries 0x3de72/0x3df1f/
             0x3de84/0x3dea3/0x3debf then 0x3dc61/0x3dd17/0x3ddc0/0x3de5a/
             0x3e2c8 — the five indicator cases; key > 4 selects none, so the
             line legs stay gated off and the popup renders EMPTY).
  PRESENTATION the rect (W2) + the OK button (W3).
DISMISS CHAIN (the OK button's effect, fully closed): button send-id 51 ->
PLSQUARE arm `0x3daae` reposts **msg 50 with param1 = 10** to
`[win+0x63]` -> PLANETALLOC arm `0x3b554` (`cmp eax,0xa`) posts **msg 2** to
PLSQUARE (`0x3b560 edx=[PLSQUARE+0x41]`, `ebx=2`) -> PLSQUARE msg-2 arm
`0x3d747` clears `[win+0x39]=0`, `[win+0x35]=0`, clears the WM focus slot
`0x7d35e` if it holds this window, calls `0x56730(win,-1)` and `0x56434(win,-1)`
and returns -1. **msg 2 = the popup teardown.** The same 0x3b554 tail also
serves params 11 and 12 (0x3b591/0x3b5cb repost msg 2 then msg 0x33/8), so
10/11/12 are the three "put the popup away" params.

## W8 DEFECT (b) — THE MODALITY LAW [verified]
While the popup is up the three window flags `[win+0x39]`, `[win+0x35]`,
`[win+0x3d]` are all -1 (msg 1 sets +0x39/+0x35 at `0x3d3a1..0x3d3a7`; msg 2
clears them at `0x3d75e/0x3d765`), and then:
  * PLSQUARE's own mouse arms CONSUME: `0x3d7e0` (msg 4 and 5) and `0x3d7b5`
    (msg 6 and 7) both gate on the three flags, repaint through
    `[[win+0xa7]+0xc]` / `+0x10`, and `return -1` (eax=0xffffffff) at
    `0x3d7d5`/`0x3d800`. They NEVER fall through to the cell legs, so a click
    inside the popup cannot reach a build cell.
  * The PARENT also stops acting: PLANETALLOC's msg-8 arm `0x3ac02` tests
    `cmp [ecx+0x35],0 / jne 0x3aba8` and `cmp [eax+0x35],0 / jne 0x3aba8`
    (ecx = the PLANLIST record, eax = the PLSQUARE record, both resolved at the
    handler head 0x3aa2c/0x3aa42) and RETURNS without doing the hover/cell work
    (`0x3ac0e call 0x3a880` + the `[win+0xac]` hover store are skipped).
  * The default fall-through `0x3d37d` chains to the generic handler `0x336b4`
    — that is the NON-modal path, and it is the path the rewrite currently
    always takes.
WHY THE USER SEES "click the empty space and it closes AND selects through":
the vendor's OK button spans the FULL band x 160..479 y 337..367 (W3), i.e. the
entire lower strip of the 336x256 popup frame. The rewrite draws no button
there, so the click is not captured by the popup and falls through to the tile
underneath. One fix covers (a) and (b): draw the button per `0x3d6c1` and let
the popup own its frame rect.

## W9 PORT LAW (what the rewrite must change)
1. RECT: the indicator popup's content rect is PLSQUARE's rect inset —
   `(152+10, 120+10)..(152+0x145, 120+0xcf)` = **(162,130)..(477,327)**, frame =
   PLSQUARE's own rect 152..487 x 120..375 (help.shp k0 336x256, tPF5A P4
   cross-check). NOT the clicked panel's rect. `indicatorPopupRect(panel.rect)`
   is the defect; it must take PLSQUARE's rect.
2. BUTTON: an indicator popup (key != 3) always carries exactly ONE button,
   rect 160..479 x 337..367, label `getter(30)` = "OK", send-id 51 (0x3d6c9..
   0x3d71a). Press = dismiss (W8 chain collapses to "close the popup").
3. MODALITY: while an indicator popup is open, a click inside the popup FRAME
   is consumed by the popup — the OK band closes it, anywhere else in the frame
   is a no-op — and never reaches the tile underneath (0x3d7e0/0x3d7b5
   return -1; parent 0x3ac02 early-returns).

## W10 PIXEL PROOF OF THE RECT (defect c, independent of the disassembly)
Decoded `extracted/ascend01/data/help.shp` record 0 with the project's own
codec law (scripts/r1_shp_decode_law.py `parse`/row walk): k0 is **336x256**
and its row profile is fully opaque EXCEPT one contiguous run of
near-transparent rows — rows **217..247** carry 16 opaque px each (the frame's
left/right border stubs) against 336 elsewhere. That run is the button-band
cut-out tPF-2d D8 recorded. Project it: frame origin y0 + 217 = the band top,
y0 + 247 = the band bottom.
  * PLSQUARE origin y0 = 120 (windows.txt:1524) -> band **337..367**.
  * The button band the vendor writes is y 337..367 (`rec+8 = 0x151`,
    `rec+0x10 = 0x16f` at 0x3d623/0x3d62c, W3) — an EXACT match.
  * The clicked-panel origins the rewrite was using give PLRES y0=7 -> band
    224..254, PLIND 240..270, PLPRO 356..386, PLPOP 372..402: NONE lands on
    337..367, and only PLPOP's even comes close.
So the frame art itself pins the origin to (152, 120) = PLSQUARE, independent
of the disassembly chain in W2/W7. Cross-check against the ref caps: the popup
frame border rows in `scratchpad/original-planet-screen-*.png` span x
152..487-488 (measured at 512x398 scaled to 640x480, rows y 133/334/371), which
is PLSQUARE's x-span 152..487, not any panel's.

## W11 OPEN RESIDUES
  * msg-id identity for 2/4/5/6/7 (TRIGGER side). Need the WM mouse dispatcher
    that calls `0x56ca4` with ebx in 4..7.
  * Which window index `[win+0x63]` is (the msg-51 repost target) — parent or
    self; matters only for repost routing, not for the port.
  * `[win+0x3d]` — third modality flag; writer not yet found.
  * The display-object consumer (0x7d3a2/0x7d3aa, `0x2fb38` queue) hold-tick
    time base — still unrecovered (pre-existing SEAM in ui/indpopups.h).
  * The rect struct's dword0 `[win+8]` (unmodified) and dword2 `[win+0x10]`:
    which one the frame blit uses as x0 (x0 = X0 raw vs X0+10). tPF5A/tPL-B2
    recorded "(wx+10, wy+10)"; this read says x0 = X0 RAW and y0 = Y0+10.
