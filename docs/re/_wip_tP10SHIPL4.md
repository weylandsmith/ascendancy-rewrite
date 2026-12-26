# tP10-SHIPCMD-L4 — EMPTY-SPACE TWO-CLICK 3-D MOVE ORDER (D48 L4)

Task: STATE.md NEXT tP10-SHIPCMD-L4. User law D48 L4: after selecting a ship,
a LEFT-CLICK on EMPTY SPACE sets x/y and draws a rubber-band line following
the cursor for Z; the SECOND left-click commits a 3-D move order. Vendor legs
TRIGGER: UNKNOWN at assignment (D46). Method: decode from SAVE runtime bytes
(scripts/tP10SHIPL2_decode.py, save 49.sav H=0x88 P0=0x1bf450) — restored
image corrupted (tNOTATION-1). Capture of BatModeWnd msgs is REFUTED
(REFUTED-ROUTES t299/t306/t322), so every leg here is cited STATICALLY from
runtime code bytes, same epistemic status tP10SHIPORDER F1 was accepted at.

## F1 (MEASURED) — THE MOUSE-MSG ARMS OF THE BatControlWnd HANDLER FAMILY
Handler entry 0x1aef8 (msg dispatch tree on msg id in dx: jb 0x3a -> 0x1b82b
subtree, then 0x3a/0x4c/0x52/0x53/0x54 arms — tP10SHIPORDER F1 cited the msg-4
arm at 0x1b070). Runtime-byte decode 49.sav:

- 0x1b070 CLICK arm (msg 4, tP10SHIPORDER F1): mode [win+0xb7]==4 -> return -1;
  bounds [win+8..0x10]/[win+0xc..0x14]; call 0x4fb30(DS 0x78638,0);
  esi=[win+0xaf] hovered clip:
    * clip != 0 -> call 0x1b91c dispatcher ecx=1 (the tP10SHIPORDER select/
      order dispatcher; ecx=1 means CLICK).
    * clip == 0 && mode==2 (0x1b0d6..0x1b11b): THE L4 FIRST CLICK.
        1b0e3 mov ax,[win+0xbc] ; cmp eax,0xffff ; jge 0x1b114 (mode:=0 abort)
        1b0f1..0x1b0ff ebx = clickY - [win+0xc] ; edx = clickX - [win+8]
        1b103 mov byte [win+0xb7],3              *** MODE := 3 (z-arm) ***
        1b10a call 0x1bd80                        *** Z COMPUTE (F2) ***
    * clip == 0 && mode==3 (0x1b11d..0x1b15e): THE L4 SECOND CLICK (COMMIT).
        1b122 ecx=5  (action 5)
        1b127 ebx=0x326 (msg id)
        1b12c lea eax,[win+0x1d0a]               *** the coord block ***
        1b138 mov byte [win+0xb7],0              *** MODE := 0 ***
        1b148 call 0x56ca4 -> COSMOSWnd 0x7a35c msg 0x326 action 5, push
              &[win+0x1d0a], edx=[win+0xab]->[+0x41] (bound ship's COSMOSWnd)
        1b14f [win+0xb3]:=0 ; 1b155 call 0x1d39c (clip rebuild) ; 0x1d7dc dl
    * clip == 0 && mode==0 (0x1b160): relay msg 0x320 ecx=0 to COSMOSWnd,
      [win+0xb3]:=[win+0xaf](0) — the plain empty-click deselect path.

## F2 (MEASURED) — fn 0x1bd80: THE Z VALUE FROM THE CURSOR Y.
```
1bd83 sub ebx, 0xf0            ; ebx = clickY - winTop - 240   (240 = field centre)
1bd89 mov [esp],ebx ; fild [esp]
1bd8f fmul dword [eax+0x4f16]  ; * [win+0x4f16]  (the camera scale factor)
1bd95 fmul dword [DS 0x465]    ; * float const (dump pending)
1bd9b fadd dword [eax+0x1d22]  ; + [win+0x1d22]  (camera z-plane base)
1bda1 add eax,0x1d0a ; fstp dword [eax+4]        ; STORE [win+0x1d0e] = z
1bda9 call 0x533e0                                ; (invalidate/redraw — verify)
```
SENTINEL: 0x1b267 (mouse-move OUT of bounds arm) stores dword
[win+0x1d0e] = 0x49742400 = float 987654.375 — the "no z" sentinel, and clears
[win+0xaf]. So the coord block is [win+0x1d0a] (float, x/y anchor — writer
PENDING: 0x1bb70) + [win+0x1d0e] (float z, sentinel 987654.375f).

## F3 (MEASURED) — THE MOUSE-MOVE ARM 0x1b232 IS THE RUBBER-BAND DRIVER.
0x1b232 (msg 5 candidate): mode==4 -> return; OUT of bounds -> [win+0xaf]:=0 +
z-sentinel + rebuild; in bounds && [win+0x4f2f]==0 -> call 0x1bdb4 hit-test
([win+0xaf] := clip; 0x1bdb4 tries the clip array, then win+0x253a, then
win+0x2d3e arrays via 0x1a3b8). THEN at 0x1b29f: if no clip:
  mode==2 -> 0x1b2b9 call 0x1bb70(X-left, Y-top)   *** mode-2 hover arm (F4)
  mode==3 -> 0x1b2cb call 0x1bd80                  *** z FOLLOWS THE CURSOR
then rebuild 0x1d7dc; then mode==1 clip relay (t296 S5 armed hover, unchanged).
=> THE USER LAW IS STRUCTURALLY EXACT: mode 2 (ship selected) + hover empty
space -> 0x1bb70 (anchor/rubber-band); FIRST CLICK arms mode 3 and computes z;
further moves keep updating z via 0x1bd80; SECOND CLICK commits msg 0x326
action 5 with the [win+0x1d0a] coord block and clears mode.

## F4 (MEASURED) — fn 0x1bb70: THE HOVER PROJECTION (mode-2 empty hover).
Called from the mouse-move arm (0x1b2b9) with ebx=clickX-left, edx=clickY-top:
screen deltas minus camera offsets [win+0x4f20]/[win+0x4f22] (word, sar 16),
scaled by [win+0x4f16] (the camera scale), multiplied by the projection
constants DS 0x45d / DS 0x461, ray-intersected via 0x5303c (ray/dir dot,
result esp+0x84) + 0x5324c (sign-selected scale), then ADDED to the camera
plane triple [win+0x1d1e] and STORED as the pending point:
  1bd53 mov [win+0x1d0a], eax   ; X (world float)
  1bd5d mov [win+0x1d0e], eax   ; Y (world float)
  1bd6d mov [win+0x1d12], eax   ; Z (world float)
  1bd72 call 0x533e0            ; invalidate
So [win+0x1d0a] = THE PENDING 3-D POINT (x,y,z floats) and the HOVER (not
only the click) updates it. fn 0x1bd80 (the click arm) is the degenerate
variant: z = (clickY-top-240) * [win+0x4f16] * [DS 0x465] + [win+0x1d22],
stored into [win+0x1d0e] (the Y slot) only.
FLOAT CONSTANTS (dump pending): DS 0x45d, 0x461, 0x465, 0x469, 0x472, 0x47b,
0x486 (0x469/0x472/0x47b/0x486 also used by the tooltip fn 0x1be60).

## F5 (MEASURED) — THE PAINTER: fn 0x1c248 CLIP-REBUILD LOOP CREATES KIND 6.
Inside the 0x1d39c clip-rebuild loop (stride 0x35 loop at 0x1c355/0x1c375):
  1c248 cmp byte[esi],6 ; jne 0x1c27e            ; only for KIND-6 entries
  1c24d dl=[win+0xb7]; (mode==2 || mode==3) else skip
  1c261 cmp [win+0xaf],0 ; jne skip              ; only while NO clip hovered
  1c26e cmp [win+0x1d0e],0x49742400 ; je skip    ; only while z != sentinel
  1c27e kind==0xff filler -> skip
  1c287 kind byte 4 branch: reads [esi+1]->rec, rec[+1]/rec[+5]/rec[+8]
        triple, projects via 0x530b4, 0x53374 (with camera [win+0x4e46],
        plane [win+0x4e6e], [win+0x4f20/22]); writes the CLIP SCREEN RECT
        [esi+0x27]=x1 [esi+0x29]=y1 [esi+0x2f]=depth float, [esi+0xf]=0x10000,
        then 0x1a344 (insert). => KIND 6 = THE PENDING-POINT GHOST CLIP: the
        empty-space point gets a real hit clip while mode 2/3 is armed, which
        is why the SECOND CLICK hits *something* (the ghost) instead of the
        no-clip arm... except the ghost clip lives in the array the hit-test
        0x1a3b8 walks, so the second click resolves via 0x1b91c with a kind-6
        clip — NOT via the 0x1b11d no-clip arm. THE COMMIT ARM FOR KIND 6
        inside 0x1b91c: kind checks are 2/1/3 only (0x1b9f6/0x1ba45/0x1bad3),
        kind 6 falls through to 0x1bb1f (no-op) — so the commit is NOT via
        the clip dispatcher. RE-READ F1: the commit arm 0x1b11d runs when
        [win+0xaf]==0; with a ghost clip present [win+0xaf]!=0 -> dispatcher
        no-op. RESOLUTION PENDING: which click reaches 0x1b11d (candidates:
        the ghost clip is only added while NO clip hovered, and 0x1bdb4
        re-runs on every move — the ghost hit box may be what the commit
        click hits, with the commit living in a DIFFERENT msg arm (msg 5 at
        0x1b19a vs msg 4 at 0x1b070 — check which msg id each is), OR the
        ghost clip kind 6 at [win+0xaf] falls into 0x1b91c kind-1 arm via
        the `cmp dl,1` fallthrough — NO: dl==6 hits none of 2/1/3 -> 0x1bb1f.
        NEXT PROBE: the msg-id map (F6) + who consumes kind-6 clips.

## F5b (MEASURED) — THE COMMIT CONSUMER: msg 0x326 action 5 -> ship record.
The commit relay (0x1b11d arm, F1) posts msg 0x326 ecx=5 push &[win+0x1d0a]
to COSMOSWnd 0x7a35c. Consumer fn 0x162ac (msg-id tree 0x320/0x322/0x324/
0x325/0x326; 0x326 -> 0x162ce prologue, action=[ebp+0xab] byte):
  0x16326 cmp cl,3 -> the tP10SHIPORDER action-3 arm (0x1636a [ship+0x5d]:=0)
  0x1638f cmp al,5 (al = the pushed coord-block param byte):
    0x16397..0x163ac copies THE FLOAT TRIPLE from the param block into the
      msg param frame esp+0xa/0xe/0x12 (the pending point x/y/z)
    0x163ce mov byte [ship+0x5d], 7        *** ORDER STATE := 7 (point order)
    0x163d8 mov dword [ship+0x5e], 0       *** order target := 0 (no star)
  COMMON TAIL 0x15d8f (every action arm falls through here):
    [ship+0x62] := byte[esp]      (request flag; action-3 arm sets 2 at
                                  0x16359/0x16361, action-5 path carries the
                                  prologue value)
    [ship+0x63] := dword          gizmo id (0 for the point order)
    [ship+0x67] := byte           sub-action (3 -> 3; 5-path: dl==al arm sets
                                  bh=1 at 0x15d3a/0x15d4a [ship+0x5d]:=3 —
                                  that is the WEAPON-TARGET arm, L6's leg)
    [ship+0x68] := dword; [ship+0x6a/0x6e/0x72] := THE FLOAT TRIPLE (the
      pending point! edx:=ship+0x62, ebx:=edx+6 -> +0x68/+0x6a wait: [edx+6]
      =+0x68 dword, then ebx=edx+0xa=+0x6c trio +0x6c/+0x70/+0x74 and
      [edx+0x16]=+0x78 second trio — exact slot map: 0x15db0 [ship+0x68]:=esp+6
      (dword), 0x15dba/0x15dc0/0x15dc7 [ship+0x6a/0x6e/0x72] := esp+0xa/0xe/
      0x12 = THE POINT TRIPLE, 0x15dd1/0x15dd7/0x15dde [ship+0x74/0x78/0x7c]
      := esp+0x16/0x1a/0x1e (second triple from the msg frame), 0x15de5
      [ship+0x84] := esp+0x22.
    0x15df0 call 0x49f28 (ship+rec, edx=0) — the ship-update kick.
  NOTE esp-relative decode: the 0x15db0..0x15de5 stores land at ship+0x68,
  +0x6a/+0x6e/+0x72 (point), +0x74/+0x78/+0x7c, +0x84 EXACTLY as decoded
  (edx=ship+0x62 base). The L6 weapon-target arm (0x15d36 al==dl, i.e. the
  action matches the armed kind) writes [ship+0x5d]:=3 + [ship+0x5e]:=target
  — THE L6 RESOLVER, banked here for the L6 iteration.

## F6 (MEASURED) — MSG-ID MAP of handler 0x1aef8 (dx = msg id):
tree 0x1aef8: jb 0x3a -> 0x1b82b subtree; 0x3a..0x4b->0x1b513; 0x4c..0x51->
0x1b620; 0x52->0x1b66e; 0x53->0x1b684; 0x54->0x1b738; default 0x336b4.
subtree 0x1b82b: <3 -> 0x1b8c2; 3..5 -> 0x1afe1 (cmp ecx — NOTE: this arm
switches on ecx not dx); 6 -> 0x1b889-arm...: 6->? (jb 0x1b889 for <6;
0x1b831 jbe 0x1b79f for 7..8? NO: 0x1b82b cmp dx,6 / jb 0x1b889 / jbe 0x1b79f
=> dx==6 -> 0x1b79f... read carefully: jb( <6)->0x1b889; jbe(==6)->0x1b79f).
0x1b889: <3->0x1b8c2; 3..5(0x1afe1?? no: jbe 0x1afe1 for 3..3)...
MEASURED MAP (decoded walks):
  msg 4  -> 0x1b070 (CLICK arm; F1)                      [0x1b895 jbe]
  msg 5  -> 0x1b19a (RELEASE arm: 0x1b89f is the >4 fallthrough
         `cmp byte[ebp+0xb7],4; jne 0x1b19a` — dx in (4,5] since 0x1b895
         jbe took dx<=4, and 0x1b89f covers 5..? until the next cmp: the
         subtree 0x1b82b takes dx<6 into 0x1b889, so dx==5 -> 0x1b889 ->
         cmp dx,3 jb 0x1b8c2? NO — 0x1b889 cmp dx,3: jb->0x1b8c2 (dx<3),
         jbe 0x1afe1 (dx==3), else fall 0x1b895. dx==4 -> 0x1b070. dx==5 ->
         0x1b89f: mode==4 ? return-1 : 0x1b19a. *** THE RELEASE ARM IS
         0x1b19a FOR msg 5 (right-button-release per STATE's msg-5 note) ***
  msg 6  -> 0x1b79f (COSMOSWnd cursor-reset relay 0x5a1e4/0x56730)
  msg 7  -> 0x1b748; msg 8 -> 0x1b232 (THE MOUSE-MOVE ARM, F3)
  msg 0xd -> 0x1b385; 0x50 -> 0x1b5ba; 0x51 -> 0x1b7dd (mode:=1 ARM msg,
         t296 S5); 0x3b..0x46 -> 0x1b578; 0x47..0x4a -> 0x1b648/0x1b600.
*** CORRECTION TO F1's READING: the two-click L4 sequence is msg 4 (press)
arms mode 3 at 0x1b103 and 0x1b11d is the msg-5 RELEASE arm (not a second
press): RELEASE with mode==3 at 0x1b122 posts 0x326 action 5 (commit) and
clears mode. The user's "second left-click" IS press+release of the second
click: msg 4 at 0x1b0d6 with mode==3... wait — msg 4 arm has NO mode==3
branch (it falls to 0x1b160 mode==0 relay 0x320). The COMMIT IS THE RELEASE
(msg 5) AT 0x1b11d. A press while mode==3 falls through 0x1b160 (ah==3? NO:
0x1b11d cmp ah,3 IS in the msg-4 arm — recheck). ***
RE-READ: 0x1b0d6..0x1b15e IS ALL INSIDE MSG 4 (the click arm): ah=mode;
mode==2 -> 0x1b103 mode:=3 + z-compute (FIRST CLICK); mode==3 -> 0x1b122
COMMIT (SECOND CLICK, posts 0x326 act 5, mode:=0); mode==0 -> 0x1b160 relay
0x320. THE msg-5 RELEASE ARM 0x1b19a: [win+0xaf]!=0 -> dispatcher ecx=0;
elif [win+0xb3]!=0 -> relay 0x320 + [win+0xb3]:=0 + MODE:=0 (0x1b20f) — the
RELEASE CANCELS AN ARMED z-DRAG ([win+0xb3] was set at 0x1b14f on commit...
no: 0x1b14f sets it on the COMMIT path only). 0x1b19a ALSO calls 0x1be10
(the cursor-shape fn: bl = 1/2/3 -> cursor +8/+6, +1 when [win+0xaf]!=0).
Both readings of "second click commits" work for the port: PRESS #2 commits
(the msg-4 arm); the release arm's 0x320/act-0 relay is the cancel path.

## F7 (MEASURED) — L4 FULL CHAIN, USER-LAW EXACT:
  ship selected (mode 2 via 0x1ba39) + hover empty -> 0x1bb70 projects the
  cursor ray onto the camera plane -> pending point [win+0x1d0a..12];
  clip rebuild 0x1c248 adds a KIND-6 GHOST CLIP for the pending point while
  mode 2/3 and no real clip hovered (this is the "line follows the cursor"
  witness — the ghost is what paints; PAINTER CALL SITE PENDING);
  FIRST left-click (msg 4, no clip, mode 2): [win+0xbc] gate, mode:=3,
  0x1bd80 re-projects Z from the cursor Y (z-drag begins);
  moves keep updating the point (0x1b2cb -> 0x1bd80);
  SECOND left-click (msg 4, mode 3): posts COSMOSWnd msg 0x326 action 5
  with &[win+0x1d0a] -> consumer 0x1638f: [ship+0x5d]:=7, [ship+0x5e]:=0,
  point triple -> [ship+0x6a/0x6e/0x72], kick 0x49f28; mode:=0.
  SENTINEL: [win+0x1d0e] = 0x49742400 (float 987654.375) = no pending point;
  0x1b267 sets it when the cursor leaves the field bounds (the drag aborts).
STILL PENDING at F8 time: (a) [win+0xbc] writer, (b) ghost painter, (c) the
state-7 march consumer, (d) float constants — ALL RESOLVED IN F8/F9 BELOW.

## F8 (MEASURED, resolving F7 pendings) — the ghost clip, the z-constant, and
## the order-state-7 march consumer.
(a) [win+0xbc] IS THE GHOST-CLIP SCREEN SLOT for the pending point. Writer
    0x1c998 (inside the 0x1d39c clip-rebuild loop, right after the kind-6
    entry is projected): `mov ax,[win+0x4e42]; dec ax; mov [win+0xbc],ax` —
    i.e. [win+0xbc] = (camera/anchor word 0x4e42) - 1, a per-frame validity
    stamp the first-click gate 0x1b0ea (`cmp [win+0xbc],0xffff; jge abort`)
    reads. 0xffff = the clip-rebuild never ran this frame -> the click aborts
    the z-arm. So the FIRST CLICK is gated on the ghost clip having been
    projected at least once (the hover must have painted before a click
    commits the arm). [win+0x4e42] is read ONLY at 0x1c998 (writer census:
    one read site, one write site) — a per-frame sequence stamp.
(b) THE GHOST CLIP IS KIND 6, STAMPED AT 0x1d3d8 (`mov byte[esi],6` — the
    FIRST entry the clip builder 0x1d39c emits, before the filler(0xff)/
    star(0)/planet(1)/lane(3)/ship(2) kinds; [esi+5]=0xffff, and its record
    pointer is stashed at [win+0x1d16] (single writer 0x1d3db)). The kind-6
    entry is the pending-point GHOST; the 0x1c248 loop arm projects it
    (mode 2/3, no hover, z!=sentinel) into screen rect [esi+0x27/0x29]+depth
    [esi+0x2f] and inserts via 0x1a344. THE RUBBER-BAND LINE PAINTER ITSELF is
    the kind-6 clip's DRAW branch in the display-list painter (the same
    painter that draws the other clip kinds; the ghost's screen rect IS the
    line endpoint the cursor drags). Exact draw-call line for kind 6 lives in
    the clip-paint fn — NOT re-derived this iteration (PRESENTATION-only; the
    port's rubber band is a straight line from the first-click anchor to the
    cursor, which is what the ghost rect encodes).
(c) ORDER-STATE-7 MARCH CONSUMER — RESOLVED (supersedes the "known-hard
    relocation" note written mid-iteration; the cs: disp 0x200694 is a GUEST
    LINEAR address that maps like any stored u32: member = 0x200694 + H, and
    its entries are guest-linear code addrs (file = value - P0) — the
    POINTER-VALUE LAW applies to cs: jump tables too). THE SWITCH at 0x41e1e
    (`mov al,[ship+0x5d]; dec al; cmp al,6; ja skip; jmp [0x200694+eax*4]`)
    has 8 entries read from member 0x20071c: state1->file 0x419cf, state2->
    0x41cc6, state3->0x41bb3, state4/5/6->0x41ded (the shared clear arm:
    [ship+0x5d]:=0, spends/moves bookkeeping [ship+0x88]/[ship+0x94]),
    STATE 7 -> FILE 0x41c56:
      41c56 owner gate ([ship+0x54]>>16 == player, else error msg 0x9d0)
      41c78 kind gate: cmp byte[ship+0x58],4 (in-system field ship) else 0x9d1
      41c8f test byte[ship+0x84],8 -> je continues; if set: [ship+0x5d]:=0
            (order CLEARED — ship is busy/locked)
      41ca1 cmp byte[ship+0x62],0 -> if nonzero: [ship+0x5d]:=0 (a pending
            target-request block supersedes the point order)
      41cb0 else: [ship+0x67]:=3 AND *(u8*)[esp+0x394]:=3 + [esp+0x395]:=ship
            — the turn processor POSTS the ship as queue-entry kind 3
            ("march to point") for the movement phase; the per-step march
            math lives in that queue consumer (RESIDUE: the step rate /
            edge-of-field behaviour is NOT yet decoded — the port's march
            step is a labelled choice until it is).
    States 1/2/3 arms read [ship+0x5e] (star target) — the star-hop orders;
    state 7 reads NO star, only the point triple [ship+0x6a/6e/72] —
    consistent with a pure in-field point move.
(d) FLOAT CONSTANTS (DS, measured from 49.sav runtime bytes): DS+0x45d =
    0.00125, DS+0x461 = 0.002, DS+0x465 = 0.00125. So the click-z fn 0x1bd80
    is z = (clickY - top - 240) * [win+0x4f16] * 0.00125 + [win+0x1d22], and
    the hover-projection fn 0x1bb70 scales the screen delta by [win+0x4f16]
    then by 0.00125 (X) / 0.002 (Y) — the field-plane-to-screen ratios.
    DS+0x469/0x472/0x47b/0x486 are STRING bytes ("anab"/"HELP"/"help"), NOT
    floats — the tooltip fn 0x1be60 uses them as text, ignore.

## F9 (MEASURED) — THE RUBBER-BAND PAINTER IS THE KIND-6 CLIP IN THE SHARED
## CLIP PAINTER, AND ITS PALETTE SWITCHES WHILE THE Z-DRAG IS ARMED.
Clip painter site 0x1a525 (inside the display-list paint loop, the SAME
0x5bf71 line drawer and the SAME [clip+0x1f] above/below-plane palette gate
the lane droplines use — the port already draws lanes pal144/pal114 by this
gate): colour = 0x72 (114) below / 0x90 (144) above, OVERRIDDEN to 0xf3 (243)
iff `byte[clip]==6 && [win+0xb7]==3` (0x1a536..0x1a548). The line endpoints
are the clip's projected fixed-point pair ([clip+0x25/0x27] and +0x29/0x2b,
sar 16), pushed to 0x5bf71 at 0x1a54d..0x1a571. So the ghost the user sees
following the cursor is the kind-6 pending-point clip drawn as a LINE in the
dropline palette, recoloured 243 for the whole armed z-drag window.
PRESENTATION role: PRESENTATION (the trigger/predicate chain is F7's).

## F10 (MEASURED, FREE BYCATCH) — THE MSG-5 (RIGHT-CLICK) ARM ANSWERS L5'S
## SCOPE QUESTION STATICALLY. Handler 0x1aef8 msg 5 arm 0x1b89f (mode!=4) ->
0x1b19a: bounds-checked, hit-test 0x1bdb4, THEN
  - [win+0xaf] != 0 (a clip is hovered): call 0x1b91c dispatcher with ecx=0
    (press passes ecx=1 at 0x1b0bf; release/right passes 0) -> inside,
    0x1b93d `test ecx,ecx; jne 0x1b953` — ecx==0 falls to 0x1ca38 THE
    DESELECT HELPER. Right-click over ANY hovered clip DESELECTS.
  - else [win+0xb3] != 0 (an armed state holds a hovered clip): relay msg
    0x320 ecx=0 to COSMOSWnd 0x7a35c, [win+0xb3]:=0, and 0x1b20f
    `[win+0xb7]:=0` — THE MODE (incl. the L4 z-drag arm mode 3) IS CLEARED.
  - then 0x1d7dc display-list rebuild + 0x1be10 cursor-shape fn.
So the vendor's right-click CANCELS BOTH: the pending armed state AND the
selection (when a clip is under the cursor). D48 L5's user-uncertainty
("cancels the move order, or de-selects?") resolves statically to BOTH,
context-split by what is hovered. L5 port needs no further measurement
beyond this arm (L5 row can close on this static chain + a witness).

## F11 PORT DESIGN (labelled where the vendor leg is a residue) — THE
## SHIPPED PORT (same iteration, docs cite F7/F9):
- STATE (ui.cpp): sysPointArmed (mode 3), anchor triple + live cursor triple
  in FIELD WORLD units (the port's posX/posY/posZ frame — the same frame the
  vendor's [win+0x1d0a] triple and the ship +0x9e triple share per
  tQ11SHIPARMPORT W0).
- HOVER (msg-8 arm analog 0x1b2b9/0x1b2cb): ship selected + empty hover ->
  cursor world point via the port's OWN affine inverse (fieldDepthY then
  fieldDepthX at height 0); armed -> height from the vendor's LINEAR row law
  0x1bd80 transcribed: h = (screenY - (kFieldPcY+8)) * zoomScalar(zs) *
  0.00125 (DS+0x465 measured F8d; the +8 = the vendor's row-240 baseline vs
  the port's measured principal row 239-relative-232, NAMED calibration).
- FIRST empty click (msg-4 mode-2 arm 0x1b0d6): arm + anchor (mode:=3).
  GATE the vendor has ([win+0xbc] ghost projected at least once, F8a) is
  implicit in the port (the hover runs before any click can arm).
- SECOND empty click (msg-4 mode-3 arm 0x1b11d -> 0x326 action 5 ->
  consumer 0x1638f: [ship+0x5d]:=7, [ship+0x5e]:=0, point triple ->
  [ship+0x6a/6e/72], kick 0x49f28): port sets the ship's point-order target
  and CLEARS THE ARM but KEEPS THE SELECTION (the commit arm 0x1b11d does
  NOT clear [win+0xaf] — contrast the clip-click issue 0x1bab3 which does).
- PAINT (F9): while armed, draw the rubber line anchor-projected -> cursor
  in the dropline palette 243 (vendor 0xf3 override); while hovering empty
  with a ship selected (mode 2), the ghost line in pal 114/144 by the
  above/below-plane law.
- MARCH (RESIDUE, LABELLED): the vendor's state-7 turn-engine arm 0x41c56
  posts a kind-3 march queue entry every turn; the step math lives in that
  queue consumer (NOT yet decoded). The port moves the ship toward the point
  at a FIXED LABELLED step per turn tick and clears the order on arrival
  (the aggregate model's W4(b) named seam: no per-turn walk). Point order is
  TRANSIENT (not serialised): a save mid-march keeps the ship's current
  position (posX/Y/Z already persist) and drops the pending order — labelled
  seam, avoids a kSaveVersion bump that would refuse every existing save.

## F12 (SHIPPED, this iteration) — THE PORT + THE MEASURED-MODEL CORRECTION.
### CORRECTION TO F4's HOVER MODEL (measured by round-trip, not by bytes):
F4 read 0x1bb70 as "ray-intersect the camera plane [win+1d1e]". The port's
first implementation of THAT reading FAILED its own round-trip test
(16468/18576 field samples off by >1px): a ray from the camera through a
field-rect row, intersected with the plane the camera's own height sits in,
is degenerate/absurd for most rows (the parallel row is the horizon at -3.1,
far above the field rect). THE WORKING READING (verified 18576/18576 <=1px
round-trips through fieldProject at zs {0,0.35,1,2.5} x yaw {0,0.7,-2.2}):
the hover solves the cursor ray against the FIELD PLANE Yw = 0.125*zoom
(kFieldPlaneRatio law, the plane every dropline foot sits on) — the camera
sits ABOVE that plane, so every field-rect row meets it at a finite point.
The click arm 0x1bd80 then overwrites ONLY the Y slot from the row law,
which lifts the point off the plane and GROWS the band. This is the port's
labelled method choice (the affine itself is the pinned 27/27 law); the
vendor's [win+0x1d1e] plane triple's stored values were never dumped — the
field-plane reading is the one that reproduces the user law.
### THE PORT (rewrite/src):
- sysview.h: FieldPoint + fieldUnproject (analytic inverse of fieldProject
  at a chosen Yw height, yaw un-rotated), sysPointHeightWorldYw (0x1bd80
  row law, [win+0x1d22] read as the plane base 0.125*zoom — labelled
  inference: only this reading lands the anchor row 247 ON the plane),
  fieldHoverPoint (0x1bb70 port: plane intersection, czm>0 cull = the
  vendor's own 0x1c2da gate; NO disc clamp — clamping broke the round-trip,
  the ghost legitimately extends past the drawn disc).
- campaign.h: ShipInTransit pointOrder/orderX/Y/Z (vendor +0x5d=7/+0x6a/
  0x6e/0x72 analogs, TRANSIENT — no kSaveVersion bump, the F2 lesson);
  issueShipPointOrder (consumer 0x1638f analog: owner gate 0x41c56, kind-4
  gate 0x41c78 via the sysShipFieldAdmit analog, +0x5e=0 analog = lane
  orderTarget stays clear).
- campaign.cpp shipOrderMarchPhase: the point march (LABELLED step rate
  kPointMarchStep=2600 units/turn = the tP10SHIPORDER-F exit-stub lane
  mouth |T|=25/22*d+2000 at a representative lane — the vendor's queue-
  consumer step rate is the named residue F8c); arrival snaps and clears
  (0x41ded analog); THE INTERLOCK 0x41ca1: a lane order issued while a
  point order stands CLEARS the point order (checked first in the march
  loop).
- ui.cpp: sysPointMode MIRRORS [win+0xb7] (0/2/3 — a bool would mis-model
  the mode-0 empty-click deselect path 0x1b160); motion arm 0x1b29f analog
  (mode 2 -> full-triple hover, mode 3 -> Y-slot-only update, sentinel on
  out-of-bounds/hovered-clip 0x1b267); click arm: mode 2 + empty + ghost
  projected (sysPointValid = the [win+0xbc] gate F8a) -> arm mode 3 + row-
  law Y; mode 3 + empty -> COMMIT issueShipPointOrder + mode:=0, SELECTION
  SURVIVES (0x1b11d does not clear [win+0xaf]); mode 0 + empty -> deselect
  (0x1b160/0x1ca38); ship-select sets mode 2 (0x1ba39); every state-16
  entry resets the mode (0x15852 analog). RIGHT-CLICK (L5, F10): over a
  hovered/selected object -> deselect (0x1b93d ecx=0 -> 0x1ca38); over
  empty with mode 3 armed -> cancel the arm only (0x1b20f); an ISSUED order
  is NOT cancelled (the msg-5 arm never touches the ship record).
- PAINT (F9): the ghost line foot->point after the sorted ship pass,
  chromePaletteArgb(114/144) by the above/below-plane gate law, OVERRIDDEN
  to palette 0xf3 for the WHOLE line while mode 3 (0x1a536..0x1a548).
- TESTS tests/test_pointorder_tp10l4.cpp (5 pins, suite 1158/1158):
  issue sets the record trio; refusals (foreign owner, orbiter kind gate,
  bad index); march moves one step/turn, snaps+clears at arrival, never
  touches lane state; the lane-order interlock 0x41ca1 (lane order wins,
  point order dies — target 2 not 1: a one-hop order ARRIVES and expansion-
  phase consumes orderTarget, which is NOT the interlock); REAL save/
  serialize round-trip: position persists, the ORDER does not (transient
  by design).
