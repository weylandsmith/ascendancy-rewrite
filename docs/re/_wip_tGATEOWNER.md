# _wip_tGATEOWNER — the FLEETWND gate byte's OWNER is NAMED: it is the SHIP KIND byte of a fleet-list row item

Task: STATE.md NEXT ACTION tGATEOWNER (2026-12-17). Re-derive the owner of
"gate byte 0x600058" that fn 0x51cc4's msg-0x1c01 path reads at 0x52059, after
tFIXUPAUDIT F5 flagged the t315 chain as broken. Method: disasm of
work/ascend_restored.bin (file==addr, obj0 code) via scripts/t399_disasm.py +
save census scripts/tGATEOWNER_chain.py at the tFIXUPAUDIT addressing laws
(member = B+0x82bb0+X static; member = ptr+0x88 for pointer values; ZIP
zipfile.read("Memory")).

HEADLINE: there was never an object at 0x600058. The gate is byte +0x58 of the
SHIP RECORD named by the STATSHIPLST window's row array — the SHIP KIND byte
already banked in ships.md S76 — and its live values in banked saves are 3, 4,
5 (never 0). "Gate byte == 0 in 212/212 saves" was t315 reading a garbage
address: it dereferenced [STATSHIPLST_rec+0xc7] WITHOUT the +0x88 member
correction, got 0x600000, and probed 0x600000+0x58.

## F1 — THE CHAIN, VERBATIM (disasm, work/ascend_restored.bin)

fn 0x51cc4 = FLEETWND class-grid slot-3 handler (t313), edi = window record:
  0x51cf5  cmp dx,0x1c01 / je 0x51f3b                     ; msg gate
  0x51f3d  mov eax,[eax+0xab]        ; FLEETWND_rec+0xab = STATSHIPLST record
  0x51f43  mov dx,word[esp+0x1b0]    ; idx = low word of the msg arg (ebx half)
  0x51f4b  call 0x32fa4              ; ACCESSOR: 0x32fd1 mov eax,[esi+eax*8+0xc7]
                                     ;   -> returns the ENTRY CONTENT at
                                     ;   STATSHIPLST_rec + idx*8 + 0xc7 (bound
                                     ;   0..0xff at 0x32fb4, else
                                     ;   fn_0x2a428(0x68d,"..\gwindow.cpp"))
  0x51f54  cmp ecx,5 / jne 0x52059
  0x51f5d  (ecx==5 leg: find-by-name "SHIPDESSCREEN" 0x51f62 imm 0x2b6b ->
            payload 0x8571b pool-relative (measured this iteration),
            fn_0x4da1c(item), ring state 8, [FLEETWND+0xaf]:=[rec+0x8cd])
  PREDICATE 0x52059  mov al,[item+0x58]; dec al; cmp al,4; ja ret0  ; value 1..5
  0x52067  jmp dword cs:[eax*4+0x3d100]
  RESOLVERS (jump-table targets, static template MEASURED at file 0x51cb0..
  0x51cc4 = dwords {0x51fb5,0x51fb5,0x51fb5,0x51ff6,0x52037} (UNRELOCATED,
  the code's inline template); the runtime instance is a relocated copy —
  signature scan of save 41.sav finds exactly one hit at member 0x211188 =
  guest 0x211100 holding {P0+0x51fb5 x3, P0+0x51ff6, P0+0x52037} with
  P0 = 0x1bf450 = B-0x88 (t313's instance 0x211188 = the member offset):
    kind 1/2/3 -> 0x51fb5: DAT_00043508 := [item+0x59]; ring state 0x11 (17)
    kind 4     -> 0x51ff6: DAT_00043504 := [item+0x59]; ring state 0x10 (16)
    kind 5     -> 0x52037: ring state 3, no datum
    all three then [FLEETWND_rec+0xaf] := [STATSHIPLST_rec+0x8cd] (selected
    row) and return 0xffffffff.

THE OWNER OF [rec+0xab]: fn_0x51cc4's OWN msg-1 lazy-init 0x51d29..0x51d43:
`if ([edi+0xab]==0) [edi+0xab] = fn_0x56d1c(registry 0x7a35c, "STATSHIPLST")`
— imm 0x2b16 -> payload 0x856c6 = "STATSHIPLST" (pool-relative law OQ-004,
strings measured in work/ascend_payload.bin this iteration). fn_0x56d1c
(0x56d1c..0x56d89) is the by-name registry walk (stride 12, name at
[entry_ptr+0x20] via fn_0x7892a, count word [obj+0x3000], bound 0x400) — the
same registry tFIXUPAUDIT F3 read (slot 95 FLEETWND, slot 96 STATSHIPLST).
So tFIXUPAUDIT F5's flag is RESOLVED: rec+0xab pointing at the STATSHIPLST
record is BY DESIGN, not a mislabel — FLEETWND borrows STATSHIPLST's row
array to answer fleet-list row clicks.

## F2 — MEASURED OWNER + LIVE GATE VALUES (scripts/tGATEOWNER_chain.py +
## tGATEOWNER_rows.py; 789 saves: all work/r1/t299-leg-*/save + save-bank-20261213)

Registry slot 95 = FLEETWND in 789/789 (corroborates tFIXUPAUDIT F3).
[FLEETWND_rec+0xab] == the STATSHIPLST registry record (guest 0xfe7ac0, magic
0x12345678 + NAME at +0x20) in 398/789 saves; 0 in the other 391 (the msg-1
lazy-init had not run in those sessions — 371 per tFIXUPAUDIT F5 + bank
saves).
Row array: inline at STATSHIPLST_rec+0xc7, stride 8 = (item ptr, ordinal),
count word rec+0x8c7 = 14 rows in 398/398 saves.
GATE BYTE [item+0x58] histogram over all 5572 readable rows:
    kind 3: 1592 rows   kind 4: 679 rows   kind 5: 3301 rows   (never 0, 1, 2)
DATUM [item+0x59] is the ship's PARENT RECORD, content-verified: kind-3 rows'
datums hold planet names at datum+0x18 ("Pulveran II" 0x26f00d, "Atropos I"
0x26d339 in save 41); kind-4 rows' datums are star/system records per ships.md
S76 W1.3 (0x22127 kind:=4 + [+0x59]:=star); kind-5 datum is the order
destination (fn_0x221c4 0x2228f sets [+0x59]:=arg, see F4).

THE 0x600058 ARTIFACT, REPRODUCED EXACTLY (save 41.sav): reading member
0xfe7ac0+0xc7 (t315's spelling, no +0x88 correction) yields 0x600000; the
CORRECT read member 0xfe7ac0+0x88+0xc7 yields 0x27d979 = row-0's ship-record
pointer (measured both in one run). t315 then probed 0x600000+0x58 — a heap
hole, zero in every save, which is exactly what t315 reported. The gate byte
was never zero; the address was never an object.

## F3 — THE DATUMS ARE THE ALREADY-PORTED SELECTION GLOBALS

DAT_00043508 / DAT_00043504 read in banked saves (member B+0x82bb0+X):
0x26fe77 / 0x256825 — heap record pointers (planet-record / star-record shape),
ring state word [obj+0x422c] = 3, ring count [obj+0x44ac] = 0 at save time.
These are the tSTARCLICK globals the port ALREADY implements
(rewrite/src/ui/statuslist.h:249-258 + ui.cpp:1907-1930: kinds 1/2/3 -> planet
view state 17, kind 4 -> system view state 16, via MEASURED sun-bbox geometry
because the per-item hit rects were thought runtime-only). This iteration
closes the missing half of that law: the KIND-TYPING SOURCE is [ship+0x58],
readable and census-able, so the port's geometry proxy can be replaced by the
vendor's kind byte.

## F4 — WRITERS OF THE GATE BYTE (the kind byte) — ships.md S76 W1.5 CENSUS WAS
## INCOMPLETE: kinds 1, 2 and 5 stores exist
## (method: grep 'mov BYTE PTR [reg+0x58], imm' over work/t91_code_disasm.txt +
## direct capstone reads of each enclosing fn via scripts/t399_disasm.py; the
## functions below were read verbatim, callers from the E8-call census)

Byte stores `mov BYTE [reg+0x58], imm` in work/t91_code_disasm.txt:
  kind 3: 0x39859 (landing, S76), 0x49cd6 (build completion, S76)
  kind 4: 0x2202f (placement tail), 0x22127 (leave-orbit), 0x398f5 (no-slot
          scatter), 0x4989c (move-no-landing), 0x49db9 (init-at-star) — S76 W1.5
  kind 5: 0x22243 (in fn 0x221c4: calls leave-orbit fn_0x220a8 first, then
          [ship+0x58]:=5, [ship+0x59]:=destination arg, then fn_0x21f58 whose
          kind==5 leg runs the transit placement math and fn_0x49aa8 copies 12
          bytes to ship+0x9e = the transit path vector; sole caller 0x28f8f is
          inside the order-execution iterator)  [INFERRED label: IN TRANSIT]
 0x2228f (fn 0x2225c, same shape as 0x221c4; NO direct E8 caller in
 the payload — slot/vtable target), 0x49a74 (fn 0x49a34, sole caller
 0x4a33d; kind-3 ships re-target: datum re-derived from
 [parent+0xa]>>16 star base 0x13bc5 like leave-orbit 0x22112)
  kind 1: 0x3fb3e, 0x40e9c   kind 2: 0x3ca60   kind 0: 0x24a00
          (construction/transient states — S76 W1.1 notes fn_0x49c1a/0x49c20
          assert kind in {1,2} BEFORE build completion stamps kind:=3; kinds
          1/2/0 were NEVER observed in 5572 saved rows, consistent with
          transient construction states)
So the gate domain 1..5 == the ship-kind domain, and S76's "two-state law is
exhaustive" understates it: the full live domain in saved play is {3,4,5} =
{orbiting, in-system, in-transit/ordered}, and the gate dispatches all three
differently (planet screen / system screen / ring-state-3 no-op).

## F5 — EVIDENCE-ROLE LEDGER FOR THE 0x1c01 FLOW (per D46)

TRIGGER   fn_0x33320 (STATSHIPLST msg-0xc in-rect click branch; sole E8 caller
          0x32778 inside STATSHIPLST slot-2 fn 0x32664 — t316 static) ->
          fn_0x56ca4 registry dispatch (edx=[w+0x63]=95=FLEETWND, ecx=selected
          row [w+0x8cd]>>16, ebx=0x1c01, 0x33374..0x3339c). LIVE DELIVERY STILL
          UNWITNESSED (t317 measured gutter clicks arriving as msg 8, not 0xc;
          the in-rect msg-0xc leg remains static-only).
PREDICATE 0x52059 kind byte [ship+0x58] in 1..5, jump table file 0x51cb0.
          MEASURED LIVE VALUES 3/4/5 (F2).
RESOLVERS 0x51fb5 / 0x51ff6 / 0x52037 (F1) — DAT_43508/DAT_43504 + ring
          states 17/16/3; the port's planet/system screen split already
          mirrors these two resolvers via measured geometry (F3).
The OWNER (F1/F2) and the kind-byte WRITERS (F4) are both NAMED, so per D46
the resolvers are portable; the remaining BLOCKED part of OQ-019 is only the
live delivery witness of the msg-0xc intake, which needs a capture with an
in-rect row click (t631-SHIPLISTALIGN's capture request covers the same
window-open requirement — one live leg can serve both).

## F6 — CORRECTIONS TO BANKED CLAIMS

1. t315 "gate byte 0x600058 == 0 and datum 0x600059..c == 0 in 212/212 saves"
   — REFUTED as an owner claim: 0x600000 was an uncorrected-pointer read
   (reproduced exactly, F2); the real gate (ship kind byte) reads 3/4/5 in
   every readable row of the 398 saves where the chain is live.
2. tFIXUPAUDIT F5 clause "gate zero-claim STANDS (zero under both spellings)"
   — SUPERSEDED: both spellings probed a non-object; "zero" measured nothing.
   F5's own self-correction ("gate=3 was mis-reading STATSHIPLST's own +0x58")
   had it backwards — reading STATSHIPLST's row item IS reading the gate.
3. tFIXUPAUDIT F5 flag "re-derive the gate's owner from fn 0x51cc4's disasm
   before spending a live leg" — DONE, this file F1/F2. The watchpoint-on-
   0x600058 live-leg design (t316's t316(4)) is DEAD: the address is not an
   object. A live leg that would still earn its keep watches DAT_00043508/
   DAT_00043504 + the msg-0xc intake at fn_0x33320, not 0x600058.
4. ships.md S76 W1.5 "no other writer — the two-state law is exhaustive" —
   INCOMPLETE: kind-5 stores 0x22243/0x2228f/0x49a74 and kind-1/2 stores
   0x3fb3e/0x40e9c/0x3ca60 exist (F4); saved play shows {3,4,5}.

## F7 — WHAT THIS DOES NOT CLOSE

OQ-019 STAYS OPEN (strict-close): the destination-fire residue still lacks the
live msg-0xc delivery witness (t317 stands), and the per-ship select residue's
msg-arg semantics (the ecx==5 SHIPDESSCREEN leg at 0x51f5d — ecx arrives from
fn_0x33320 as the selected-row dword, yet 0x51f43 takes the accessor idx from
the ebx half; which sender sets the subcode 5 is not yet named) remain open.
No port change ships this iteration: the port's existing split (F3) is already
consistent with the resolvers; the kind-byte-as-selector upgrade is a named,
cheap follow-up (the census script is scripts/tGATEOWNER_chain.py).
