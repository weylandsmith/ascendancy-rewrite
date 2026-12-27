# tT377-MAGNETRON-POLARITY — the orderType-2 range gate is MAX-RANGE, proven
# by re-dumped bytes + executed x87; the port's useMagnetron carried the
# INVERSE. Decoded 2026-12-27 from SAVE runtime code bytes (scripts/
# tT377POL_decode.py, save 54.sav H=0x88 P0=0x1bf450) and by compiling the
# vendor's exact x87 leg (scripts/tT377POL_decode.py fpu).
# Parent evidence: docs/re/_wip_tP10SHIPL6TARGETS.md F16/F17; the superseded
# reading lives in docs/re/_wip_t377.md S2 C1 (kept as history, corrected below).

## F1 (MEASURED, BYTES) — THE GATE BODY, 0x4cb76..0x4cb99, verbatim.
  4cb76  mov eax, [ebp+0x3a]        ; design range word
  4cb79  fstp [esp+0x48]            ; dist (from 0x4cb06..0x4cb71:
                                     |aim triple - ship[+0x9e]|, fsqrt 0x76da0)
  4cb7d  test eax, eax
  4cb7f  je 0x4cb99                 ; RANGE 0 -> SKIP -> accumulator keeps -1 = TRUE
  4cb81  shl eax, 5                 ; budget = range << 5
  4cb88  fild dword [esp+0x40]      ; ST0 := budget   (INTEGER, pushed first)
  4cb8c  fcomp dword [esp+0x48]     ; compare ST0 - ST1 = budget - dist, pop
  4cb90  fnstsw ax
  4cb92  sahf
  4cb93  jae 0x4cb99                ; PASS leg = TAKEN (jumps OVER the fail store)
  4cb95  mov [esp+0x58], ebx        ; FAIL leg: ebx==0 (xor ebx,ebx at 0x4cb01)
  4cb99  cmp [esp+0x54], 0          ; ACCEPT-AND: afford-acc
  4cba0  cmp [esp+0x58], 0          ;             range-acc
  4cba7  mov ax, [ebp+0x33] ; and al,2   ; TARGETLANE flag conjunct
ACCUMULATOR BOOKKEEPING IS THE PART THAT DECIDES (and is why t377 mis-read
this): [esp+0x58] is INITIALISED -1 (TRUE) at 0x4ca79 with ebx=0xffffffff, and
the fail leg at 0x4cb95 writes ebx AFTER `xor ebx,ebx` at 0x4cb01 -> 0. So the
jae-TAKEN path leaves TRUE and the fall-through writes FALSE.

## F2 (MEASURED, EXECUTED x87) — THE PREDICATE, instrument scripts/
## tT377POL_decode.py fpu (the five instructions transcribed verbatim; native
## 64-bit compile — fild m32 / fcomp m32 / fnstsw / sahf / jae are all valid in
## long mode, only popf is not, so the flag semantics are the vendor's).
  budget=1600 dist=4700.00 -> PASS=0  (beyond max range)
  budget=1600 dist=800.00  -> PASS=1
  budget=1600 dist=1600.00 -> PASS=1  (EQUAL PASSES)
  budget=1600 dist=1600.01 -> PASS=0
  budget=1600 dist=257.20  -> PASS=1  (the M1 magnetron witness distance)
  budget=1600 dist=4517.20 -> PASS=0  (the far mouth — would REFUSE)
PREDICATE: pass iff dist <= range<<5. MAX-RANGE, equal passes, range 0 =
unlimited. Independent of F1 by construction (bytes vs execution).

## F3 (MEASURED, BYTES) — THE GUN GATE 0x4ba90..0x4bad2 AGREES.
  4ba9d fld dist ; 4baa4 fcomp limit ; 4baab fnstsw ; 4baad sahf ; 4baae jbe pass
  (`xor ecx,ecx` on the fall-through = the FALSE leg.) Here the OPERAND ORDER
  is reversed (dist on the ST0 side, so `jbe`), which is exactly the shape the
  port's gun path already implements (`dist > limit -> false`, shipsim.cpp
  gunEngageFlag). TWO gates in the same handler family, one each polarity of
  instruction, both meaning `dist <= budget`. The magnetron leg is not special.

## F4 (CORRECTION OF _wip_t377.md S2 C1) — WHY THE OLD READING WAS WRONG.
_wip_t377 S2 C1 wrote "fail leg writes -1 ONLY when dist < Range*32 ... the
gate rejects targets that are TOO CLOSE". Both halves are inverted: the fail
leg writes 0 (not -1), and it is taken when budget < dist. Its corroboration
by witness M1 was also mis-computed — it used the SHIP-TO-STAR distance
(~4700) and argued 4700 >= 1600 passes. The gate does not measure the star:
the aim triple is written at 0x4caed from the LANE RECORD ([lane+0x14], or
[lane+8] under the 0x4cad1 end-select — F17 of the parent doc), so M1's
measured gate distance is 257.2. Under the old reading 257.2 < 1600 would have
REFUSED a witnessed COMMIT; under F2 it passes. The witness corroborates
MAX-RANGE, it never corroborated too-close.

## F5 (THE PORT DEFECT AND ITS FIX) — shipsim.cpp useMagnetron.
`rangeOK = !(dist < double(d.range) * 32.0)` (shipsim.cpp ~855) = `dist >=
budget`: it ACCEPTS beyond-range jumps and REFUSES within-range ones — the
inverse of F2 on every input except the equal boundary (where both agree).
On the M1 witness numbers (gate distance 257.2, budget 50<<5 = 1600) the port
REFUSES a use the vendor COMMITTED. Fixed to `dist <= double(d.range) * 32.0`
with range 0 = unlimited (the 0x4cb7f je-skip leg). NO OTHER SITE IS AFFECTED: gunEngageFlag (shipsim.cpp
576/585, `dist > limit -> false`) and the tP10-SHIPL6-TARGETS ports
(campaign.h 1105 / 1174 / 1245) already use the max-range polarity — F3 is the
cross-check.
SEAM NOTE (carried, not new): the vendor measures to the AIM triple stored at
[ship+0x78] from the LANE RECORD; the sim has no lane record on ShipSim, so
`Ship::targetPos` stands in for the aim and `targetStar` stays the placement
target. M1 is the proof they are different points: gate distance 257.2 (mouth)
vs placement star (1280,-1560,1344) 4700 away from the ship. A test fixture
that sets targetPos := star position is therefore OUT OF RANGE for a 50-range
magnetron — which is how the inverted gate survived its own pins.

## F6 (MEASURED, BYTES — free by-product of the F1 dump; feeds the queued
## tP10-SHIPL6-TARGETS seam "[lane+0x23] blocked-marker spend legs").
The spend tail after the ACCEPT-AND, dumped 0x4cbfd..0x4cc40 (save 54.sav):
  0x4cbe9  cmp byte [ebp+0x32], 0     ; design spend-kind byte
  0x4cbed  jne 0x4cd51                ; !=0 -> the tail case tree (visibility
                                       ; legs + the magnetron leg) — NO lane
                                       ; marker
  0x4cbf3  cmp dword [ebp+0x52], 1    ; spend sub-kind
  0x4cbf7  jle 0x4cd51                ; <=1 -> no lane marker
  0x4cbfd  and byte [esi+0x23], 0xfd  ; spend-kind==0 && sub-kind>1: CLEAR bit1
  0x4cc0e  or  byte [esi+0x23], 0x2   ; (the sibling leg above the tree) SET
  0x4cc1f  mov eax,[esi]              ; parent-or leg: pick the lane END the
           cmp eax,[edi+0x59]         ; ship is NOT standing at (same end-
           jne +3 / mov eax,[esi+4]   ; select as the 0x4cad1 aim rule), then
           mov dl,1 / mov cl,[edi+0x56] / shl dl,cl
           or byte [eax+0x17], dl     ; set bit [ship+0x56] in the STAR's +0x17
                                       ; visibility/or bitset
esi = the lane record ([ship+0x68], 0x4caa0); edi = the ship. So the lane
"blocked" marker is bit1 of [lane+0x23], written ONLY when design[+0x32]==0
AND design[+0x52] > 1 — i.e. it is a MINING/LANE-DENIAL gizmo property, never
effect. The parent-or leg is the same end-selection rule as the aim point,
reused for the star's bitset.

WHY THIS MATTERS FOR THE PORT (feeds the queued tP10-SHIPL6-TARGETS seam
"(d) [lane+0x23] blocked-marker spend legs"): the bit these legs write is
EXACTLY the bit the port already models as SimLane.closed — shipsim.h:68
`bool closed = false; // transit DENIED (byte[lane+0x23] & 0x2)` — and the
transit gate reads it (shipsim.h:705, starArrivalComplete `if (!l || l->closed)
return false`). So the vendor law for that field is now MEASURED end to end:
SET by firing cidx 0x20 Lane Blocker at the lane (0x4cd7c -> 0x4cc0e), CLEARED
by firing a cat-0 weapon with design[+0x52] > 1 at the lane (0x4cbe9/0x4cbf3 ->
0x4cbfd, 8 such weapon rows in the live table), plus the 0x4cc1f parent-or leg
sets bit [ship+0x56] on the far star record's +0x17. The port has NO writer for
`closed` today (grep: the field is only read) — i.e. nothing in the rewrite can
ever close a lane, so the transit DENY path is dead code until those two spend
legs are ported. That is the seam, and it is now fully specified.

## F7 (MEASURED, LIVE DESIGN ROW + THE CASE-TREE DISPATCH — free by-products;
## feeds the queued tP10-SHIPL6-TARGETS "[lane+0x23] blocked-marker" seam).
LIVE design row 60 = cidx 0x3c (member base = guest 0x2b850c + H, POINTER-VALUE
LAW self-tested in the same run; save 50.sav): cat(+0x32)=5, power[+0x36]=10,
range[+0x3a]=50, level(+0x52)=0, flags[+0x33]=0x0002 (TARGETLANE). Because
cat != 0 the magnetron takes the 0x4cbed `jne 0x4cd51` TAIL CASE TREE and never
touches the lane-blocked marker legs.
THE CASE TREE 0x4cd51 dispatches on cl = the slot cidx byte (loaded 0x4ca61
`mov cl,[ [ship+0x63] ]`, un-clobbered on this path):
  cidx <  0x33 -> 0x4cd79 `cmp cl,0x20; je 0x4cc0e` -> SET [lane+0x23] bit1
             (anything else below 0x33 falls through to the plain return)
  cidx == 0x33 -> 0x4cc40 (the lane-end-distance leg, see below)
  cidx 0x34..0x3b -> plain return (accumulator word only)
  cidx == 0x3c -> 0x4ccfe THE MAGNETRON LEG (`cmp cl,0x3c; jb 0x4cd82` clears
             everything below, so `jbe 0x4ccfe` admits 0x3c ONLY — 0x3d and
             above fall through to the 0x3e test)
  cidx == 0x3e -> 0x4cc1f (the parent-or leg)
  else -> return the accumulator word unchanged
THE NAMES CONFIRM THE DISPATCH (live design index -> gizmos.txt row by a
VALUE-UNIQUE (cat,power,range,level) match — note the live<->file index
alignment is only 29/76 unique on that key, so these two identifications rest
on value-uniqueness, not index order): live 32 = cidx 0x20 = (5,3,40,0) =
**Lane Blocker** (unique) — the gizmo whose case-tree leg SETS the lane's
blocked bit; live 51 = cidx 0x33 = (5,7,40,0) = **Lane Destabilizer** (unique)
— whose leg measures the distance between the lane's two END triples and then
walks 0x6b ship records of stride 0x162 from [DS 0x43489]>>16 rewriting
[rec+0x9e] for every kind-5 (in-transit) record whose [+0x59] == this lane. A
blocker blocks and a destabilizer drags its traffic: the names and the legs
agree. Live 60 = cidx 0x3c = the magnetron by the t377 bank readout (its value
tuple (5,10,50,0) is 4-way AMBIGUOUS in the file, so no name claim here).
THE BIT-1 CLEAR LEG 0x4cbfd (`and byte [esi+0x23],0xfd`) is reached only when
design[+0x32]==0 (a WEAPON) AND design[+0x52] > 1. FIELD NAME: +0x52 is the
cat-0 Level word — the port already banks the per-category level law (shipsim.h
:110 "cat0 weapon +0x52=Level, cat1 shield +0x56=Level, cat2 drive +0x5e, cat3
scanner +0x62, cat4 generator +0x66"), and this leg is consistent: live +0x52
matches the gizmos.txt Level column on 10/10 cat-0 rows (1,2,4,4,1,4,6,4,10,13)
and reads 0 on the cat-1 shield rows (whose Level lives at +0x56). So the gate
is "a weapon whose own Level is above 1", not a global level. The leg's live
census is 8 rows: Fourier Missiles(2), Quantum Singularity
Launcher(4), Molecular Disassociator(4), Plasmatron(4), Ueberlaser(6),
Fergnatz Lens(4), Hypersphere Driver(10), Nanomanipulator(13), all of which
carry TARGETLANE in [+0x33]. So the lane-blocked marker is: SET by firing a
Lane Blocker at the lane, CLEARED by firing a Level>1 lane-capable weapon at
it — a block/minefield-sweep pair, never a magnetron effect.
PARENT-OR LEG 0x4cc1f: picks the lane END the ship is NOT standing at
(`mov eax,[lane+0]; cmp eax,[ship+0x59]; jne+3; mov eax,[lane+4]` — the same
end-select rule as the 0x4cad1 aim choice), then `mov dl,1; mov cl,[ship+0x56];
shl dl,cl; or byte [eax+0x17],dl` — sets bit [ship+0x56] of that STAR record's
+0x17 bitset.
