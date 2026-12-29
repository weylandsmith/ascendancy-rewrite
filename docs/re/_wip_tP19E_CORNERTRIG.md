# tP19E-CORNERTRIG — the corner glyph's TRIGGER is measured: it is a cursor-shape SET on the corner-index CHANGE EDGE, in the input pump

Why this file exists: the queued residue row (STATE.md flat queue, and
docs/re/_wip_tP19CORNERPROBE.md) says the vendor's corner effect is a CURSOR
SHAPE (mouse.shp k4..k7) not a painted overlay, and that its "PAINT TRIGGER is
UNKNOWN / D46-BLOCKED — do not re-shape exitpopup.{h,cpp} until measured". This
iteration chased that trigger while sizing the next task and CLOSED the trigger
half of it. All addresses are PAYLOAD (save 51.sav: H=0x88, P0=0x1bf450,
runtime = payload + 0x1aa928; DS segment runtime 0x242000; data immediates read
at member index `DS_OFFSET + H`, self-test DS+0x1ca1 == "abres%02d" PASSING on
the same read). NOTE ON NOTATION: the data addresses below are printed as
RUNTIME DS addresses exactly as capstone prints them (0x28a4f8 = DS+0x484f8,
0x2e4074 = DS+0xa2074) — the older docs in this repo sometimes write the
DS-offset form for the same words.

## F1 THE TRIGGER IS A CHANGE EDGE INSIDE THE INPUT PUMP (0x54788..0x547a6)
This sits in the SAME pump as Gate B / the ALT dispatcher (0x54939 / 0x54d18 —
see OQ-ALTCHORD), i.e. it is evaluated on the keyboard/mouse pump pass, not in
any window's paint virtual.
```
0x54788  cmp eax, dword [esi+0x24da8]   ; eax = the freshly computed corner index
0x5478e  je  0x547ab                    ; UNCHANGED -> skip entirely (no set!)
0x54790  xor edx, edx                   ; edx = 0  (the shape index for index -1)
0x54792  mov  dword [esi+0x24da8], eax  ; store the new corner index
0x54798  cmp  eax, -1                   ; not in a corner?
0x5479b  je   0x547a0                   ;   -> shape index stays 0
0x5479d  lea  edx, [eax+4]              ; in a corner: shape index = corner+4 (k4..k7)
0x547a0  mov  eax, esi                  ; core
0x547a2  xor  ecx, ecx
0x547a4  xor  ebx, ebx
0x547a6  call 0x5a1e4                   ; <- THE EFFECT CALL
```
`[esi+0x24da8]` is the corner index the port already knows (tP19-CORNERPROBE:
exact-pixel equality on X/Y, nonzero only at (0,0)/(639,0)/(0,479)/(639,479) ->
0/1/2/3). What was missing was WHO ACTS ON A CHANGE, and this is it: the set
happens ONLY on the transition edge (`je 0x547ab` on equality), so a cursor
already showing k4 is not re-set every pump pass. That is why hunting a PAINT
site was the wrong hunt — there is no paint.

## F2 THE SUPPRESSOR WORD [core+0x24da4] (name: UNKNOWN — the one real seam left)
```
0x5a1e4  push esi / push edi
0x5a1e6  mov  esi, eax
0x5a1e8  mov  edi, dword [esi+0x24da4]
0x5a1ee  xor  eax, eax
0x5a1f0  test edi, edi
0x5a1f2  je   0x5a1f9                   ; suppressor == 0 -> proceed to set
0x5a1f4  cmp  ecx, -1
0x5a1f7  jne  0x5a203                   ; suppressor != 0 AND ecx != -1 -> RET, no set
0x5a1f9  mov  eax, 0x28a4f8             ; the cursor OBJECT (global)
0x5a1fe  call 0x30a60
0x5a203  pop edi / pop esi / ret
```
So: while `[core+0x24da4]` is nonzero the corner cursor is NOT applied (the one
exception is ecx == -1, and this call site always passes ecx = 0, so on THIS
edge a nonzero suppressor always suppresses). Its meaning is UNMEASURED — that
word, not the trigger, is what still blocks porting the corner cursor. Its
readers/writers are the next thing to census.

## F3 THE EFFECT IS A CURSOR SHAPE SET — fn_0x30a60 -> fn_0x64ea9
```
0x30a60  mov esi, ebx        ; ecx = ebx = 0 from the caller
0x30a66  test ebx, ebx / jne 0x30a70
0x30a6a  mov ecx, dword [eax+0x733]    ; the cursor object's shape-table field
0x30a70  test ecx, ecx / jne 0x30a85   ; null -> ASSERT 0x2c7 "..\gsystem.cpp"
0x30a85  test esi, esi / jge 0x30a9a   ; negative shape index -> ASSERT 0x2c8
0x30aa3  mov edx, esi / mov eax, ecx / call 0x64ea9
```
(both asserts read DS+0x1782 / DS+0x1791, each reading the literal
`..\gsystem.cpp` — re-read this iteration, so the two failure paths are the
library's own "no cursor object" / "negative shape" asserts, not behaviour).
```
0x64ea9  ... mov eax,[0x2e408c] / cmp eax,[ebp-0x18] / jne ...
              mov eax,[0x2e4074] / cmp eax,[ebp-0x14] / je 0x64f66   ; SAME obj AND
                                                                     ; SAME shape -> RET
0x64ed7  call 0x64d01 / call 0x64e76                                  ; (teardown pair)
0x64ee4  mov  [0x2e408c], eax          ; current cursor object
0x64eec  mov  [0x2e4074], eax          ; current SHAPE INDEX (corner+4)
0x64ef8  push eax / push [obj] / call 0x61058                          ; the real set
```
So the vendor keeps a (cursor-object, shape-index) pair in globals 0x2e408c /
0x2e4074 and re-applies ONLY when one of them changes (0x64ec1..0x64ece).
Shape index = corner_index + 4, i.e. mouse.shp k4..k7 — which is exactly what
tP19-CORNERPROBE read off the shape table, and what exitpopup.h:39-49 already
names as the vendor's effect.

## F4 WHAT THIS DOES AND DOES NOT LICENSE
LICENSED now: the trigger (corner-index CHANGE EDGE in the input pump, 0x54788's
`je 0x547ab`), the shape-index law (corner+4), and the fact that the effect is a
cursor-shape set with its own change-guard at 0x64ec1 — NOT a paint. So
`exitpopup.{h,cpp}`'s painted corner overlay is a NAMED FIDELITY DELTA with a
measured vendor counterpart, and the port's per-frame paint could be replaced by
an edge-triggered cursor set.
STILL BLOCKED (do not port the shape swap until this is measured):
`[core+0x24da4]` — the suppressor at 0x5a1e8. Until its writers are known we do
not know WHEN the vendor declines to show the corner cursor, and shipping the
cursor without the predicate would be the D46 error in the other direction
(showing a glyph the vendor suppresses). Census to run: displacement census on
0x24da4 across the code span using scripts/tALTCHORDG_disp.py (NOT a naive byte
grep — that tool exists precisely because a byte grep finds PHANTOMS and the
capstone binding here aliases mem.disp onto the imm union slot).
ALSO UNMEASURED: whether the port even has an OS-cursor facility that can select
a mouse.shp frame — ui.cpp:81 (tGIZMO-TARGETMODE F1) builds an SDL cursor from
a shape, so the mechanism exists; the k4..k7 frame->SDL cursor conversion is
unmeasured.
