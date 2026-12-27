# tP10-PANECTRLS — the four dead system-pane control buttons (807 Pass / 808 Auto / 809 Repeat / 805 OtherItems)

Assignment: STATE.md NEXT tP10-PANECTRLS (2026-12-27). All disassembly below
is decoded from the SAVE's RUNTIME code bytes via
scripts/tP10PANECTRL_span.py (tNOTATION-1 law), save ring 46..60.sav,
H=0x88, P0=0x1bf450.

## F1 THE REAL DISPATCH TREE OF fn 0x156d4 (BatControlWnd msg handler) —
## CORRECTS t339 S7("807..813 have NO branch") which was WRONG.
t339's claim came from reading the restored image; the runtime bytes decode
clean. Tree at 0x156ec (VERBATIM runtime bytes):

```
0x156ec cmp dx,0x327 ; jb 0x162ac ; jbe 0x15998        ; 0x327 -> 0x15998
0x156fd cmp dx,0x32b ; jb 0x16275 ; jbe 0x15926        ; 0x328,0x329 -> 0x16275
0x1570e cmp dx,0x32d ; jb 0x1594c ; jbe 0x15972        ; 0x32c,0x32d -> arms
0x1571f cmp dx,0x1c01; jb 0x1573b ; jbe 0x15ebf        ; 0x1c01 -> gate block
0x15730 cmp dx,0x1c02; je 0x1625c
0x1573b default -> tail-call fn 0x336b4 (generic button handler)
sub-tree 0x16275: cmp dx,0x329 ; jb 0x15a0a ; jbe 0x15a8f ; else 0x16286 (W tab)
sub-tree 0x162ac (t331 verified): 0x320->0x15b5a, 0x324->0x158c0 (My^Items),
  0x325->0x158f3 (Other^Items), 0xd->0x158a7, 0x1->0x15758 (ctor-name block)
```
Mapping to windows.txt msg ids (TRIGGERs, windows.txt BatControlWnd children
VERBATIM): Pass=807=0x327 -> arm 0x15998. Auto=808=0x328 -> arm 0x15a0a.
Repeat=809=0x329 -> arm 0x15a8f. W=810=0x32a -> 0x16286 (clear [win+0xba],
repaint 0x16754 — the already-ported filter tab). S/I/Z = 0x32b/0x32c/0x32d ->
0x15926/0x1594c/0x15972 (already ported). So t339's "no branch" line was
WRONG for 807/808/809 — they have dedicated arms; t339's sub-tree 0x162ac
arm list is correct (it just stops at 0x325 because the >=0x327 branch was
above it).

## F2 THE PASS ARM 0x15998 (msg 807) — TRIGGER->PREDICATE->RESOLVER, complete.
```
0x15998 eax=[win+0xbb] (BatModeWnd ptr, ctor-stored)
0x1599e cmp byte [eax+0xb7],4 ; je reject      ; PREDICATE 1: reject in mode 4
0x159ab eax=[DS 0x43504] (game core ptr)
0x159b2 edx = u16 [core+0x14] (bytes +0x14,+0x15)
0x159bd cl  = byte [DS 0x7458e]                ; PREDICATE 2: current actor
0x159c5 eax = 1<<cl ; test edx,eax ; je reject  ; race bit MUST BE SET
0x159d4 cmp dword [win+0x104],0 ; jne reject    ; PREDICATE 3: auto-flag clear
0x159e1 eax=[win+0xd2]; sar eax,0x10; test; jne reject ; PREDICATE 4: hi word 0
0x159f2 edx=-1 ; eax=win ; call 0x16e4c          ; RESOLVER: group-order commit
0x159fe eax=0 ; ret
```
reject = 0x1589b (eax=0, ret). NOTE the Pass arm does NOT touch [win+0xd4]
or [win+0x104] before the call — unlike Auto (F3).

## F3 THE AUTO ARM 0x15a0a (msg 808) — same four predicates, then AUTO FLAGS:
identical gates 1-4 (0x15a10/0x15a3e/0x15a46/0x15a5e), then:
```
0x15a69 mov word [win+0xd4],0xffff
0x15a74 (before call) mov dword [win+0x104],0xffffffff
0x15a7e call 0x16e4c (edx=-1)
```
So Auto = Pass + [win+0x104]:=-1 (auto flag) + [win+0xd4]:=-1. Predicate 3
([win+0x104]==0) means Auto is REJECTED once auto is already on (no toggle
off here — where the flag clears is F5 below). help.txt batauto's "two ways"
(enemies -> auto-attack; none -> continuous Repeat Move) is the CONSUMER
side of this flag, not a branch in the button arm.

## F4 THE REPEAT ARM 0x15a8f (msg 809) — a self-posted order commit:
```
0x15a95 cmp byte [[win+0xbb]+0xb7],4 ; je reject        ; PRED 1 same
0x15aa2 edx=[win+0xbf] ; test ; je reject               ; PRED 2: object sel'd
0x15ab0 cmp byte [edx+0x58],4 ; je reject               ; PRED 3: kind==4 ship
0x15ac6 cmp ebx([DS 0x43504] core), [eax+0x59] ; je reject ; PRED 4 owner==actor
0x15acf [win+0xab]:=3 ; [win+0xb0]:=0 ; [win+0xb1]:=0
0x15af2 [win+0xac]:=[win+0xbf] (the ship record)
0x15aed edx:=0x326 ; call [vtable win+0xa7 +8]          ; POST msg 0x326 self
```
msg 0x326 = the order-commit message whose tail 0x15e23 tP10-SHIPL6-FIRE F10
already mapped (ship-store tail 0x15d8f). [win+0xab]=3 = order kind 3
(move-to-current-target semantics? — the SHIPL6 F11 note says mode/al==3
only exists with ... see _wip_tP10SHIPL6.md F3/F10/F11). Repeat therefore
re-issues the MOVE order for the SELECTED ship via the same commit path the
weapon-order commit uses, with [win+0xb0]=0/[win+0xb1]=0 (no gizmo).

## F5 PREDICATE 2 = the round-actor mask (role: PREDICATE).
[DS 0x7458e] = current actor race byte (same field the ctor arm 0x1582f uses
to seed [win+0xb9] 1-vs-4 object-list mode: ctor sets b9=1 if
(core+0x14 mask bit actor) else 4 — see 0x1582f..0x1584b runtime bytes).
[core+0x14] u16 = per-race bit mask; WHICH mask (present-in-system vs
has-not-passed) is F6 (below, open). The ctor use site shows it is read at
WINDOW OPEN as "am I one of the races in this system" (ctor sets the
object-list mode from it) — same reading used by the Pass/Auto gate: you can
only Pass if you are IN this system.

## F6 OPEN (F6): exact semantics of [core+0x14] mask — needs one live probe:
read [DS 0x43504] -> core, dump u16 @core+0x14 vs the set of races with ships
in the current system, from a save where 2+ races share a system.

## F7 fn 0x16e4c (RESOLVER shared by Pass 807 and Auto 808) — DECODED.
Verbatim runtime bytes (0x16e4c..0x16f16, all four arms' shared tail):
```
0x16e54 ecx=win eax; ebp=edx param (Pass/Auto pass -1); esi=[DS 0x43504] core
0x16e5e inc word [win+0xd4]                      ; ORDER CURSOR++
0x16e65 eax = hi([win+0xd2]) ; edx = [win+0xd6] (ship count)
0x16e74 cmp eax,edx ; jl 0x16e89                 ; cursor < count -> issue
0x16e7c call 0x16f18                             ; else REFILL (F8)
0x16e83 test eax,eax ; je 0x16f0e                ; 0 = nothing left -> DONE
0x16e89 byte[esp] = 0                            ; out block: kind byte
0x16e97 eax = hi([win+0xd8 + hi([win+0xd2])*2])  ; ship index
0x16ea1 imul eax, 0x1ee                          ; SHIP RECORD STRIDE 0x1ee
0x16eab add eax, 0x254e16                        ; = DS 0x12e16 SHIP TABLE base
0x16eb0 call 0x41260                             ; THE ORDER ISSUER (core,
                                                 ;   &ship, ebx=&out block)
0x16ebe [win+0xe8 + cursor*4] = eax              ; bank the per-ship result
0x16ec5 cmp byte[esp],0 ; je 0x16e5e             ; kind 0 = no order -> next ship
0x16ecb movsd+movsb [win+0xab] <- out block      ; 5 bytes: kind + arg
0x16ed5 kind==3 -> 0x16ee1 call 0x49f28(eax=out[1], edx=0)   ; COMBAT KICK
0x16ee8 else     -> 0x16eee call 0x39c10(eax=out[1], edx=0)  ; the other kind
0x16ef3 cmp ebp,-1
        je  0x16efe call 0x17224(win)            ; Pass/Auto tail (F9)
        else 0x16f09 call 0x16de8(win, ebp)      ; the known spend+deselect fn
0x16f0e ret
```
So fn 0x16e4c is NOT "end the round" — it is THE ORDER PUMP: walk the
system's ship list ([win+0xd8] hi-word ship indices, count [win+0xd6]) one
ship per call, ask the issuer fn 0x41260 for that ship's pending order, and
if one exists commit it (kind 3 -> the combat kick 0x49f28, else 0x39c10) and
RETURN. kind 0 = that ship has no order, so the loop advances. This is the
SAME issuer the AI uses per tP10-SHIPL6-FIRE (0x41260 inside the per-race
routine 0x249b4) — so Pass/Auto drive PLAYER ships through the AI's own
order-issuing door.
SHIP TABLE BASE: DS 0x12e16 (runtime 0x254e16 with P0=0x1bf450, H=0x88)
stride 0x1ee — cross-check: the turn counter is guest-phys 0x254e10 (t249b),
so the ship table starts 6 bytes after it in the same DS block.

## F8 fn 0x16f18 (the refill/advance the pump calls when the cursor is spent):
```
0x16f27 edx = [win+0x104] (the AUTO FLAG)
0x16f2f if edx == -1: scan [win+0xe8 + i*4] for i < [win+0xd6]; edi = -1 if
        ANY slot holds -1, else edi = 0        ; "is there more work?"
0x16f52 (else edi = 0)
0x16f5a [win+0x104] = edi                       ; auto flag := more-work
0x16f60 eax = call 0x222a4(core)                ; ship count for this window
0x16f65 word [win+0xd4] = 0                     ; cursor reset
0x16f70 [win+0xd6] = eax
0x16f78 loop: [win+0xd8 + i*2] ... (rebuilds the ship-index array)
```
So [win+0x104] == -1 means "the pump keeps running" and it SELF-EXPIRES to 0
as soon as a refill finds no slot with -1. Auto's arm sets it to -1 BEFORE
calling the pump; Pass leaves it 0, so Pass pumps exactly one order and stops.
That is the measured mechanical difference between Pass and Auto — help.txt's
"continuous Repeat Move" is this flag, not a separate code path.

## F9 fn 0x17224 (the Pass/Auto tail, eax = [win+0xbb] = BatModeWnd):
```
0x17227 byte [w+0x4f37] = 0xff      ; the field tP10-SHIPL6-FIRE named at
                                    ; 0x1764d's switch (spend-success arm)
0x1722e dword [w+0xb3] = 0
0x17238 word [w+0x5034] = 0
0x17243 byte [w+0xb7] = 4           ; PANE MODE 4 = the transient/auto mode
0x1724a ebx = 0x52 ; edx = [w+0x41] ; ecx=0 ; eax=0x2bc35c
0x1725b call 0x56374                ; POST/ARM MESSAGE 0x52 (the pump tick)
```
So Pass/Auto end by putting the system view into MODE 4 (which is exactly the
mode the Pass/Auto/Repeat arms REFUSE to run in — predicate 1 at 0x1599e/
0x15a10/0x15a95: `cmp byte [[win+0xbb]+0xb7],4 ; je reject`) and arming msg
0x52. That is the round pump: mode 4 = "the machine is acting, buttons are
inert", msg 0x52 = the tick that drives it.

## F10 THE ACTOR BYTE (predicate 2 of Pass and Auto) — setter found.
[DS 0x7458e] has exactly TWO runtime-byte writers (instrument
scripts/tP10PANECTRL_abs.py, 140,190 instructions decoded from save 53 runtime
bytes; the linear single-pass decode silently stops at the first data-in-code
gap — 36,724 insns — so the resync loop is mandatory, now documented in the
instrument's header):
```
0x21aa0 mov byte [DS 0x7458e], dh   ; fn 0x21a82: set_actor(al):
        al==0xff -> dh=0, dl=0xff   ;   no-actor: byte=0, mask=0xff
        else     -> dh=al, dl=1<<al ;   actor r: byte=r, [DS 0x6774]=1<<r
0x52cc6 mov byte [DS 0x7458e], dl   ; (second writer, FLEETWND region — unread)
```
275 read sites. The Pass/Auto predicate reads the CACHED BIT [DS 0x6774]
indirectly: it recomputes 1<<[DS 0x7458e] and ANDs the u16 at [core+0x14].
Same expression the ctor arm 0x1582f..0x1584b uses to pick object-list mode
1 vs 4. SEMANTICS OF THE MASK [core+0x14] STILL OPEN (F6): "races present in
this system" is the reading the ctor use supports; "races that have not yet
passed" is NOT supported by any read site yet. Do not port a Pass gate on an
unmeasured mask.

## F8b OtherItems 805 = 0x158f3 (already known from t331 S7): b9:=4 + child
shape-redraw fn 0x16cf0 (string-id 0x13e) + self-post msg 0. It is the
object-list MODE switch (1=MyItems, 4=other-empire items), NOT an order.
Port = pane-mode switch mirroring the ported MyItems arm; the LIST CONTENT
difference (objects you do not own — help.txt batotitem) rides the list
painter [win+0xb9]==4 leg (NOT yet read).

## F11 THE msg 0x52 CONSUMER (the Pass/Auto tail's pump tick) — 0x172a8,
## reached from BatModeWnd's dispatcher arm 0x1b66e (dispatch tree 0x1af0a:
## `cmp dx,0x52; jb 0x1b7cd; jbe 0x1b66e`). fn 0x172a8 head VERBATIM:
```
0x172ad ah = [w+0x4f37]            ; the STEP CODE fn 0x17224 just set to 0xff
0x172b5 cmp ah,0xff ; jne 0x174a0  ; not armed -> the other leg (unread)
0x172c0 call 0x1d39c ; 0x172c9 call 0x1d7dc   ; (repaint pair, 0x1d7dc is the
                                   ;  window repaint used across BatModeWnd)
0x172ce edx = [w+0xab]             ; the 5-byte order block fn 0x16e4c stored
0x172d4 [w+0x4f38] = 0
0x172dc bl = byte [[edx]+0xab]     ; the ORDER KIND the pump committed
0x172e8 kind==3 (weapon request) -> read [[edx]+0x62+1] = the gizmo rec,
        branch on gizmo class byte: 0x34->step 3, 0x37->4, 0x20->5,
        0x38/0x4a->6, 0x3a->7, 0x2e->8, 0x3c->9, 0x3b/0x44->0xa, 0x2d->0xb,
        0x28/0x27->0xc, 0x24->0xd, 0x48->0xe, 0x26->0xf,
        else 0x173ed: step = gizmo-table[gizmo*0x6a].flags bit 0x40 ? 2 : ...
        (the ANIMATION/RESOLUTION step id per weapon class)
0x172fe armed-but-no-request -> [w+0x4f37] := 0 (disarm), jmp tail
0x17433 tail: uses the step id to index [w+0x1a90]/[w+0x1a92]/[w+0x1bcc]/
        [w+0x1bce] shape/sound tables -> 0x1fc34 / 0x500e0 (presentation)
```
ROLE: PRESENTATION+RESOLUTION STEP SELECTOR, not the round scheduler. So the
Pass/Auto tail's msg 0x52 = "animate/resolve the order the pump just
committed" (the weapon-class animation step), and 0x17224's
[w+0xb7]:=4 = the TRANSIENT pane mode that makes every control button refuse
(predicate 1 of Pass/Auto/Repeat AND 0x1b8a6/0x1b8d2: msg 2/5 in mode 4 calls
0x16de8 = the spend+deselect fn, i.e. clicking in mode 4 CANCELS the order).
The round-actor advance is NOT in this chain: [DS 0x7458e]'s only meaningful
writer 0x21a82 has ZERO direct call edges (fn-address only; its callers are
through a table or a far thunk — UNRESOLVED), so THE ROUND-ACTOR ADVANCE
TRIGGER IS UNKNOWN. D46: Pass's "other species get a chance to act" leg is
therefore BLOCKED, not ported.

## F13b THE REPLAY PAIR IS MEASURED END-TO-END (the writer of the slots the
## Repeat arm replays). Writer = the msg-0x326 commit tail on the path where
## the kick's bit is CLEAR (runtime bytes 0x15d36..0x15e21):
```
0x15df0 call 0x49f28(ship, edx=0)          ; the kick (tP10-SHIPL6-FIRE)
0x15dfb test byte [ship+0x84], 8
0x15e02 jne 0x15e7c                        ; bit8 SET -> skip the store
0x15e08 [win+0xbf] = eax        ; THE SHIP just committed
0x15e0e [win+0xc4] = ecx        ; THE TARGET record of that commit
0x15e14 al = [esp+0x88]
0x15e1b [win+0xc3] = al         ; THE ACTION byte (byte 3 of dword [win+0xc0])
```
Reader = the Repeat arm 0x15a8f: posts msg 0x326 to itself with
ecx=[win+0xc4] (the target record) and ebx=[win+0xc0]>>24 = [win+0xc3] (the
action), after [win+0xab]:=3 (kind ship), [win+0xb0]:=0 (no system row -> the
dh==0 MOVEMENT-order path at 0x16378, not the 0x15e23 skip), [win+0xb1]:=0
(no gizmo). The 0x326 arm then dispatches on that stored action: 5 -> point
order ([ship+0x5d]:=7 + triple), 2 -> planet ([ship+0x5d]:=3, +0x5e=target),
4 -> lane ([ship+0x5d]:=1 + star resolution), 3 -> falls through with
[ship+0x5d]=0. help.txt batrep corroborates: "If you have just ordered a ship
to move to a location, pressing this button will cause it to continue its
movement." REPEAT IS A REPLAY OF THE LAST COMMITTED ORDER, not a new order.

## F13c PORT MAP FOR REPEAT (next iteration's assignment, fully sourced):
the port's accepted-commit sites (ui.cpp requestAttack / requestAttackPlanet /
requestAttackLane accept arms — the ports of the 0x15d8f tail) must record
{ship, action, target} = the vendor's [win+0xbf]/[win+0xc3]/[win+0xc4], and
Repeat re-runs the SAME commit with those stored values under the three
measured predicates (mode!=4 vacuous in the port; selected object kind==4
([ship+0x58]==4 analog = the port's in-system ship); owner==actor).

## F14 WHAT THE PUMP (fn 0x16e4c) IS, IN PORT TERMS — F7/F8/F11 synthesis:
## Pass/Auto walk the SYSTEM'S SHIP LIST (window-local list [win+0xd8], count
## [win+0xd6], rebuilt by fn 0x16f18 via fn 0x222a4), ask the issuer fn 0x41260
## for each ship's pending order, commit the FIRST one found (kind 3 -> kick
## 0x49f28), then fn 0x17224 arms mode-4 transient + msg 0x52. THE PORT HAS NO
## PER-SYSTEM ROUND and no deferred order queue (orders commit at click time),
## so the pump has no port analog; and the round-actor advance ([DS 0x7458e],
## sole meaningful writer fn 0x21a82 — ZERO direct call edges, fn-address
## only, table/thunk caller UNRESOLVED) means TRIGGER: UNKNOWN on the round
## leg. Pass and Auto stay BLOCKED per D46 — the resolver is fully measured
## (F7/F8/F9/F11) but its trigger chain does not terminate in the port's
## model. Do NOT fill the seam with the resolver's own semantics.

## PORT STATE (this iteration): no game code ships. The four buttons stay
## seam-printf (honest: D46 blocks Pass/Auto's round leg; Repeat needs the
## F13 last-commit memory, sized for the next iteration; OtherItems needs the
## mode-4 list painter, unread). The auditor blind spot IS fixed (below) so
## DEAD AFFORDANCES now counts these four.

## AUDITOR BLIND SPOT FIX
scripts/input_surface_audit.py only flags kPb*/kBtn* constants with label+zero
USE lines; table-dispatched kSysCtl names with a catch-all default arm count
as covered. Fixed: a kSysCtl name whose only ui.cpp appearances are the table
row + the default arm is now reported DEAD.
