# tP10-OTHERITEMS — the Other^Items (btn 805) mode-4 LIST PAINTER, measured

Assignment: STATE.md NEXT tP10-OTHERITEMS (2026-12-27). All disassembly is
decoded from the SAVE's RUNTIME code bytes via scripts/tP10PANECTRL_span.py /
scripts/tP10OI_b9census.py (tNOTATION-1 law), saves 42..60.sav, H=0x88,
P0=0x1bf450. Companion doc: docs/re/_wip_tP10PANECTRLS.md (F8b named this seam).

## F1 THE ARM IS A MODE SWITCH, NOT A PAINTER (confirms F8b).
0x158f3 (msg 0x325 = btn 805 Other^Items), verbatim runtime bytes:
```
0x158f3 cmp byte [ebp+0xb9],4 ; je 0x15917      ; already mode 4 -> no-op
0x158fc eax=ebp ; [ebp+0xb9] := 4
0x15905 call 0x16cf0                            ; child shape redraw (NOT a painter)
0x1590a eax=ebp ; ebx=[eax+0xa7] ; edx=0 ; call [ebx+0xc]   ; generic window repaint
0x15917 eax=-1 ; ret
```
The My^Items arm 0x158c0 is byte-for-byte the same shape with mode 1. So the
LIST content difference lives entirely in whatever reads [win+0xb9] when the
list is (re)built.

## F2 fn 0x16cf0 IS NOT THE LIST PAINTER (the assignment's premise, corrected).
0x16cf0..0x16de4 walks the window's CHILD SHAPE ARRAY ([win+0x67] ptr array,
[win+0x6b] count), tests each shape against the shape-string table DS 0x13e
via 0x76ce0, and sets/clears [child+0x35]/[child+0x39] = the child's
enable/hit-test words. That is BUTTON ENABLE/DISABLE for the pane's child
controls, not row drawing. Its [win+0xb9] test (0x16d47) is only `mode==2 ||
mode==3` -> a different enable pattern for the two DETAIL modes; mode 1 and
mode 4 share the default enable pattern (both fall through to 0x16d63).
7 callers: 0x15889, 0x158d2 (MyItems), 0x15905 (OtherItems), 0x15b27, 0x15e85,
0x15f45, 0x16135 — i.e. every mode-switch arm. So MODE 1 AND MODE 4 ENABLE THE
SAME CHILD BUTTONS (measured: no mode-4-specific enable leg).

## F3 THE LIST PAINTER IS fn 0x16754, AND MODE 4 IS ITS JUMP-TABLE ENTRY 4.
fn 0x16754 head (runtime bytes):
```
0x16760 esi=eax(win) ; eax=[win+0xb5] ; call 0x32fdc        ; list begin-paint
0x1676d al = [esi+0xb9] ; dec al ; cmp al,3 ; ja 0x168a8     ; mode must be 1..4
0x16782 jmp dword [eax*4 + 0x1d5b94]                        ; 4-way table
```
Table at guest-linear 0x1d5b94 (= code offset 0x16744, read from SAVE runtime
bytes): mode1 -> 0x1678a, mode2 -> 0x168c6, mode3 -> 0x16aba, mode4 -> 0x16c17.
(mode5/6 slots are the following instructions, i.e. out of range — the `ja`
guard makes them unreachable.) 0x16754 has 6 callers: 0x15938, 0x1595e,
0x15984 (the S/I/Z filter setters), 0x16298 (the W setter), 0x16432, 0x16e3a.
Mode 1's arm 0x1678a is the ALREADY-PORTED F46 LOOP A/B painter
(sysview.h:1420 ROW-LIST POPULATION LAW).

## F4 MODE 4 = THE EXACT OWNER-INVERSE OF MODE 1 (MEASURED, not assumed).
Mode 4 arm 0x16c17..0x16ceb, verbatim:
```
0x16c17 eax=[esi+0xb5] ; word [eax+0x8c9] := 0x54      ; same header store as mode 1
0x16c26 edx=0x1d4010 ; eax=[esi+0xb5] ; call 0x33458   ; same list-header call
LOOP A (ships):
0x16c36 edx=&local(esp+0x1ac) ; eax=[[DS 0x43504]] ; edi=0 ; call 0x22304
0x16c49 ebp = eax                                       ; candidate count
0x16c55 edx = local[eax*4+0x1ac]                        ; candidate ship record
0x16c5c cmp byte [edx+0x58],4 ; jne next                ; kind must == 4 (ship)
0x16c64 eax = [edx+0x54] ; bl = [DS 0x7458e] ; sar eax,0x10
0x16c70 cmp eax,ebx ; JE next                           ; *** SKIP if owner == actor
0x16c74 ebx=-1 ; eax=[esi+0xb5] ; ecx=0 ; call 0x32d1c  ; INSERT row
0x16c88 ebx=sx(di) ; dx=ax ; call 0x32ee0               ; row mode word = index (>=0)
LOOP B (colonized planets of the viewed star):
0x16ca0 eax=[[DS 0x43504]] ; cmp di, word [eax+0x5a] ; jge 0x1688d (tail)
0x16caf edx = [eax+di*4+0x46] ; bh = [DS 0x7458e]
0x16cbc cmp bh, byte [edx+0x57] ; JE next               ; *** SKIP if owner == actor
0x16cc1 ebx=-1 ; call 0x32d1c ; ebx = 0x80000000|di ; call 0x32ee0
0x16c9b->0x1688d tail: 0x33468 / 0x33470 (list end-paint pair), then 0x168a8
```
DIFF vs mode 1 (0x1678a..0x168a3, the ported F46 law), line-for-line:
  LOOP A  mode 1: `cmp [ship+0x54]>>16, [DS 0x7458e]; jne next` (KEEP own)
          mode 4: the same compare with `je next`         (KEEP other-empire)
          mode 1 additionally has 0x167e2 `if owner>=7 call 0x2a428(DS 0xf8)`
          (a name-string call for owner>=7 = the non-player/barbarian ids);
          mode 4 has NO such leg.
  LOOP B  mode 1: `cmp [planet+0x57], [DS 0x7458e]; jne next` (KEEP own)
          mode 4: the same compare with `je next`          (KEEP other-empire)
  INSERTS mode-identical: 0x32d1c(insert, ebx=-1) then 0x32ee0(mode word) with
          ebx = ship index (sign CLEAR -> ship row) or 0x80000000|planet_idx
          (sign SET -> planet row). Row order is ships-then-planets in BOTH
          modes. Both loops iterate the SAME sources: fn 0x22304 (state-4
          ships whose [ship+0x59] == the viewed star record, sysview.h:1087)
          and the viewed star's colonized-planet array [[core]+0x46 +
          4*i], count [core+0x5a].
SO: OTHER^ITEMS = the same two-loop row list with BOTH owner predicates
INVERTED. It is not a gizmo/item list despite the button name — the "items"
are the other empires' SHIPS and COLONIZED PLANETS in the viewed system.
[verified: runtime bytes above]

## F5 WHAT MODE 4 DOES *NOT* CHANGE (measured, so the port doesn't over-build).
- The child-button enable pattern (0x16cf0, F2): mode 1 and mode 4 identical.
- The row mode word encoding (0x32ee0 args, F4): identical, so the ported
  sysRowIsShip() sign law holds unchanged for mode 4 rows.
- The header store word [list+0x8c9] := 0x54 and the 0x33458/0x33468/0x33470
  begin/end calls: identical to mode 1.
- The row-click arm 0x15ebf is NOT mode-gated by [win+0xb9] on its way to
  setting mode 2/3 (0x15f25 sets 3 for a planet row, 0x15f35 sets 2 for a ship
  row) — see F6 for what the click arm does with a NON-OWN row.
- fn 0x16cf0's mode test covers only 2/3; the mode-4 arm does NOT disable the
  Pass/Auto/Repeat buttons (those gate on [win+0xbb]+0xb7 == 4, a DIFFERENT
  window's byte — see _wip_tP10PANECTRLS F2 predicate 1).

## F6 THE ROW-CLICK ARM IS SHARED: mode 1 AND mode 4 SHARE ONE ARM (measured).
Row-click arm 0x15ebf (msg 0x1c01), verbatim head:
```
0x15ebf eax=[[win+0xbb]] ; cmp byte [eax+0xb7],4 ; je 0x1589b (reject)
0x15ed2 al = [win+0xb9] ; dec al ; [win+0xbf] := 0 (clear selected object)
0x15ee4 cmp al,3 ; ja 0x15b39
0x15ef1 jmp dword [eax*4 + 0x1d4b04]
```
Jump table 0x1d4b04 (code offset 0x156b4, read from SAVE runtime bytes):
mode1 -> 0x15ef9, mode2 -> 0x15fed, mode3 -> 0x16181, **mode4 -> 0x15ef9**,
mode5 -> 0x1624d. SO THE ROW-CLICK ARM FOR MODE 4 IS BYTE-IDENTICAL TO MODE 1:
`cmp esi,4` -> 0x32f34 row lookup -> sign of the mode word picks planet
([win+0xab]:=2, [win+0xb9]:=3) vs ship ([win+0xab]:=3, [win+0xb9]:=2), then
0x16cf0 child-enable + msg 0x53. Consequence for the port: clicking a
FOREIGN row in Other^Items mode opens the SAME detail pane a own row opens —
no mode-4-specific click handling exists. (Whether the DETAIL painter 0x168c6
/ 0x16aba shows different content for a foreign object is a separate seam,
NOT part of this task.)

## F7 THE ROW PAINTER BRANCHES ON OWNER — FOREIGN ROWS PAINT DIFFERENTLY.
fn 0x14bc0 (the row painter both loops call) SHIP ARM 0x14d07.., verbatim:
```
0x14d4e [esp+0x50] := 0                          ; the PAINT-STYLE sentinel
0x14d52 cmp [rec+0x54]>>16, [DS 0x7458e]         ; owner vs actor
0x14d54 je 0x14d63                               ; OWN -> sentinel -1
0x14d56 call 0x4aa84(ship, actor)                ; foreign: transport-probe
0x14d5f test eax,eax ; jle 0x14d6b               ; <=0 -> sentinel stays 0
0x14d63 [esp+0x50] := -1
...  0x14d87 0x2fed0 centre (recidx = [rec+0xa7]>>24 = hull class, unchanged)
0x14db2 cmp [esp+0x50], -1 ; jne 0x14f07
      == -1 : TEAM-BLOCK blit 0x5cf77([DS 0x48c33]+0x1600/0x800/0x300) +
              0x5cf96 (the colour-translating blit; the tSYSSCR-9i blocks)
      != -1 : 0x14f28 PLAIN blit 0x5caac  (NO team colour translation)
0x14f2d/0x14f30 COMMON: flag blit 0x53dd8(rec, ecx=owner>>16, ebx=4, edx=2)
0x14f51 COMMON: name 0x2fb38(rec+0x34) in ink 0xf WHITE, unconditional
0x14fa9 cmp [esp+0x50], -1 ; je 0x14fe4          ; PIPS ONLY WHEN -1
0x14fe4 0x4a96c pip count -> 0x14fba loop (0x53e58, shipicon rec)
```
SO A FOREIGN SHIP ROW IS: art blitted WITHOUT the team colour block, race flag
DRAWN (same helper, same args), name WHITE (same as own rows), and NO pips.
The `0x4aa84(ship, actor) > 0` clause upgrades a foreign row to the own-row
paint: 0x4aa84 (0x4aaa6 kind-4 gate -> 0x22304 same-system scan -> 0x4ab06
owner==actor filter -> per-slot walk of the ACTOR ship's gizmos at rec+0xab
stride 7, category byte [gz+0x32]==3, range*32 >= distance to the arg ship,
summing [gz+0x62]; then `sum > 2*[arg+0x24]`, then a random call 0x49768(0x29,1)
picks return 1 vs 2). Its MEANING is undecoded (a category-3 gizmo range/capacity
probe) — NAMED SEAM: the port draws every foreign row on the plain path; the
upgrade clause is not ported and is not guessed.
PLANET ARM 0x14bfe: name ink is the RAMP `0x13 + 4*byte[race*494 + 0x12e18]`
(0x14c9c..0x14cbf) and the flag is gated `[pl+0x57] != 0xff` (has an owner).
Mode 1's LOOP B only ever yields own planets (T18[0]=0 -> 0x13 green, which is
what the port already draws); MODE 4 IS THE FIRST MODE THAT PAINTS A FOREIGN
PLANET ROW, so the ramp must be applied with the row's real owner.

## F8 F6 CLOSED (the ctor's mode-seed mask) — MEASURED scripts/tP10OI_maskprobe.py
## + scripts/tP10OI_maskhi.py, 4 saves of the live ring (55/56/57/58/60.sav).
The ctor's mask is the VIEWED STAR's colonised-owner word, not a round mask:
```
0x15827 xor eax,eax ; 0x1581f xor edx,edx
0x15829 dl = [[DS 0x43504]+0x15]      ; star record +0x15 HIGH byte
0x1582c al = [[DS 0x43504]+0x14]      ; star record +0x14 LOW byte
0x1582f cl = [DS 0x7458e] (actor) ; or eax,edx ; edx = 1<<cl ; test
0x15840 set [win+0xb9] = 1 if the actor's bit is SET else 4
```
MEASURED (tP10OI_maskprobe, 4 saves x 18 stars = 72 star-reads): the LOW 7
BITS equal OR(1<<owner) over the star's COLONISED PLANETS on 72/72 — the same
quantity t248 established for [star+0x14]&0x7f, so the ctor seed is
"DO I HAVE A COLONY IN THIS SYSTEM". The high byte ([star+0x15]) only
addresses race ids 8..15, which the default scenario's 4 races never reach
(measured byte values 0x00/0x01 across the ring; 0x01 appears on exactly the
one star that is the player's home — semantics UNVERIFIED and UNREACHABLE for
races 0..7, so it does not affect the ctor seed for any playable race).
REFUTED: F6's "has-not-passed round mask" reading. The actor's own bit in
that word is the COLONY bit, which is why the Pass button's predicate 2
(F2/0x159bd, the same `1<<[DS 0x7458e]` test against [core+0x14]) means "you
have a colony here", not "you have not passed". Pass/Auto stay BLOCKED on the
round-actor TRIGGER (F14) — this closes the PREDICATE's meaning only.
PORT CONSEQUENCE (measured, so the port's pane seed is not invented): opening
the system view seeds mode 1 (My^Items) when the viewer owns a colonised
planet in the viewed system, else mode 4 (Other^Items).

## F9 THE LOOP-B SOURCE ARRAY IS THE STAR'S *FULL* PLANET ARRAY, NOT A COLONY
## LIST — MEASURED (scripts/tP10OI_maskprobe.py owner dump, save 59.sav, live
## ring). This is the content difference that makes Other^Items a real feature.
`[[DS 0x43504]+0x46 + 4*i]`, count `[core+0x5a]`, iterated by BOTH mode-1 and
mode-4 LOOP B, holds EVERY planet record of the viewed star (count == the star's
planet count: Terpsichore 1, Icarus 4, Cambria 5, Fomalhaut 5) and the owner byte
[pl+0x57] is 0xFF for UNCOLONISED worlds. Measured per star (actor = race 0):
````
Terpsichore 1 rec owner[0]                      mode1=1 mode4=0
Icarus      4 rec owners[0,0,0,0]               mode1=4 mode4=0
Amoroso     2 rec owners[1,2]                   mode1=0 mode4=2
Highbeam    5 rec owners[FF,FF,FF,2,FF]         mode1=0 mode4=5
Cambria     5 rec owners[FF,2,FF,2,FF]          mode1=0 mode4=5
Fomalhaut   5 rec owners[0,FF,0,0,0]            mode1=4 mode4=1
Sentril     4 rec owners[FF,FF,FF,FF]           mode1=0 mode4=4
Gridsor     1 rec owner[1]                      mode1=0 mode4=1
Stavern     1 rec owner[FF]                     mode1=0 mode4=1
````
Ring totals (4 saves, 18 stars each, identical across saves): mode-1 rows 25,
mode-4 rows 26. SO: mode 1's LOOP B yields only COLONISED own worlds (an owner
byte of 0xFF never equals the actor), while mode 4's inverted predicate
`je next` on `owner == actor` KEEPS UNCOLONISED WORLDS — the vendor's
Other^Items list shows bare planets of an uncolonised system, not just other
empires' colonies. No foreign-empire colonised world appears in this ring
except Amoroso/Cambria/Highbeam/Gridsor slots owned by races 1/2 (the AI
colonies in this save ring: race 1 and race 2 owners do occur).
WHY IT MATTERS FOR THE PORT: the port models ONE colonised world per star
(t406 `colonisedOrbit`), so a naive "other = colonies I don't own" list would be
EMPTY for the whole live ring, while the vendor shows 26 rows. The port's mode-4
LOOP B must therefore enumerate the star's PLANETS and exclude only the player's
colony orbit — i.e. uncolonised worlds are rows, matching the 0xFF owners above.

## F10 FOREIGN PLANET ROW PAINT — INK RAMP AND FLAG GATE (measured runtime
## bytes 0x14c7a..0x14cc3, save 48.sav; T18 table values re-measured 3 saves
## 54/55/56.sav unanimous). The planet arm (0x14bfe):
````
0x14c6b edi := 0xf3                       ; DEFAULT INK = WHITE
0x14c7a cl = [pl+0x57]                    ; planet owner byte
0x14c7d [esp+0x4c] := edi                 ; ink = white by default
0x14c81 cmp ecx,0xff ; je 0x14cc3         ; UNCOLONISED: skip flag AND ramp
0x14c89..0x14c97 flag blit 0x53dd8(ebx=4,edx=2, rec=T17[owner])
0x14c9c eax = owner*247 ; al = byte[eax*2 + 0x254e18]   ; T18[race], stride 494
0x14cb9 ink = 0x13 + 4*T18[owner]
````
T18 (runtime 0x254e18, stride 494; T17 = same stride at 0x12e17, matches the
port's kT17 {19,2,11,0,9,255} — addressing cross-check): owner 0..5 =
0,1,6,2,2,0 -> ink 0x13(pal19 green),0x17,0x2b,0x1b,0x1b,0x13. So:
- OWN planet row (owner==actor==0): ink 0x13 GREEN + flag (what mode 1 draws).
- FOREIGN COLONISED row: flag T17[owner] + ink 0x13+4*T18[owner] (race ramp).
- UNCOLONISED row (owner 0xFF, the F9 bulk): NO flag, ink 0xf3 WHITE.
The vendor never reaches the T18 table with 0xFF (the je at 0x14c81 skips it),
so no out-of-range read exists to model. PORT: sysPlanetNameInk(owner) =
0xf3 for owner<0 (port's uncolonised sentinel), else 0x13+4*T18[owner].

## F11 PORT LANDED (2026-12-27). What shipped, and the one named seam.
- Pane mode state `sysPaneMode` (ui.cpp): seeded at every state-16 entry per
  the F8 ctor law (mode 1 iff the viewer colonises the viewed star, else 4);
  the Other^Items button arm sets 4, My^Items sets 1 (F1 arms).
- `ascend::ui::systemRowListOther(camp, star, viewer)` (sysview.h/.cpp) =
  the mode-4 arm 0x16c17: LOOP A foreign ships, LOOP B every orbit the viewer
  does not own (UNCOLONISED included, F9). PORT MODEL SEAM (named, F9
  agreement table 17/18 on the live ring): the vendor's LOOP-B predicate is
  per-planet [pl+0x57]; the port models ONE colony per star (t406), so the
  port's per-planet owner is starOwner(star) at colonisedOrbit(star), -1
  elsewhere. The 18/18 star (Fomalhaut: player star with a foreign-owned
  orbit) is the single disagreement — the port's star-level ownership cannot
  express a foreign orbit inside a player star; that is the t406 model gap,
  not a mode-4 gap, and it is unreachable in the port (no foreign-colony
  conquest path exists in the port engine today).
- Paint: ship rows keep the F7 law (foreign -> Raw blit, no pips, flag+name
  common); planet rows use F10 (flag only when owner>=0 via sysShipT17, name
  ink sysPlanetNameInk = 0xf3 white for uncolonised, 0x13+4*T18[owner]
  otherwise; art = orbitArtRecord for non-colony orbits).
- Click arm SHARED (F6): the row-click path resolves sysSelRow through the
  CURRENT mode's list; order-issue guards (issueShipOrder/attackShipPredicate
  owner checks) refuse foreign ships, so selecting a foreign row cannot leak
  an order — the vendor's own 0x41c56 owner gate has port analogs.
- input_surface_audit --bump: dead_table 3 -> 2 (Auto/Pass remain, D46).
- Wiring pins updated: test_sysview_t410 (window 5200->5900, reset count +1
  for the new button arm), test_rowplanet_tsysscr8 (selector call now
  owner-branched). Suite: 1181 tests, 0 failed.
