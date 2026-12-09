# F21 (MEASURED 2026-12-08 tSYS2LANES-3) — THE LANE SPRITE GATE IS OPEN:
# NOTHING IN THE SYSTEM-VIEW PRODUCER/UPDATER SETS THE TWO BITS THAT SKIP IT.
# CONSEQUENCE: F19'S PIXEL NEGATIVE IS AN ANOMALY, NOT A DESIGN.
Companion to _wip_tSYS2LANES-F20.md (the builder/slot law). Same address space
(work/ascend_restored.bin, imagebase 0).

## 1. The renderer's sprite gate is THREE tests, in order (0x1a575..0x1a6d8)
    0x1a575 mov al,[esi+0x33]; and al,8; jnz 0x1a70a     ; bit3 -> NO sprite
    0x1a585 mov al,[esi+0x33]; and al,4; jz  0x1a5a1     ; bit2 clear -> continue
    0x1a597 call 0x18590 ; jmp 0x1a70a                   ; bit2 set -> OTHER path
    0x1a5a3 mov dx,[esi+5]; cmp dx,0xffff; jz 0x1a70a     ; slot 0xffff -> NO sprite
    0x1a5b3 cmp byte [esi],8; jnz 0x1a6d8                ; kind!=8 -> THE BLIT
    0x1a6d8..0x1a6fb blit: push [esi+0xf] (scale) twice, push 0x48c44,
      push WORD[esi+0x27]>>16, push WORD[esi+0x25]>>16, push [esi+7] (record),
      eax=0x9f10c, call 0x1fc34 (slot -> shape-cache record).
So a kind-3 lane item is skipped ONLY IF item+0x33 bit3 is set, or bit2 is set,
or its shape-library slot is 0xffff.

## 2. MEASURED: the code that BUILDS/UPDATES system-view items never sets bit2
## or bit3. SCOPE HONESTLY STATED: the scan covers the producer + updater range
## 0x1a000..0x1e000; a full-image scan finds 23 further `or BYTE [reg+0x33],N`
## sites at 0x178c7..0x19f1f (values 0x4/0x8/0x10/0x12) which by t429's banked
## attribution belong to the 1734-byte batmode.cpp battle-control window member
## handlers — a DIFFERENT window class at the same +0x33 offset. Whether that
## family ever touches a SYSTEM-VIEW item is NOT measured (note 0x1a597, the
## renderer's own bit2 branch, calls 0x18590 which sits in that same family, so
## the two layouts may share code) — do not treat "bit2/bit3 never set" as a
## whole-image law, only as a law of the system-view producer/updater.
Writes to `[reg+0x33]` inside 0x1a000..0x1e000 (work/r331_disasm.txt, regex over
every `or/and/mov BYTE PTR [reg+0x33]`; full-image count 38 sites):
    0x1d3b8  mov  BYTE [edx+eax*1+0x33],0x0   producer: clears ALL of +0x33 for
                                              every item slot each pass (item
                                              array base [edi+0x1d2a], stride
                                              0x35, count [edi+0x1d2e])
    0x1d662  or   BYTE [esi+0x33],0x1         producer: sets BIT 0 only (lane+0
                                              == current system -> use the
                                              lane's +8 triple; F14)
    0x1d52f  and  BYTE [esi+0x33],0xfe        producer: clears bit 0
    0x1d7b5/0x1d7bd  mov dl,[ecx+esi*1+0x33] / mov [ecx+esi*1+0x33],dl  copy
    reads only elsewhere: 0x1c37a, 0x1c607, 0x1c7a4 (all `mov al,[esi+0x33]`).
Plus the producer's function tail clears bit2: 0x1d39c tail
`byte[item+0x33] &= 0xfb` (decompiled: `&= 0xfb`).
=> item+0x33 for a system-view lane item is 0x0 or 0x1. bit2 = 0, bit3 = 0, and
   by F20 the slot = TABLE[2] = lanes.shp (never 0xffff). NOTHING IN THIS
   SUBSYSTEM CAN SKIP THE LANE SPRITE BLIT.
(The `or BYTE [eax+0x33],0x8` sites at 0x17966/0x17ef8/0x18a17 are the
batmode/battle-control window object per t429, a DIFFERENT structure at the same
offset — out of this range and out of this subsystem.)

## 3. SCALE IS NOT THE EXCUSE EITHER (the scale law is shared, not kind-specific)
Only two writers of item+0xf (the blit scale) exist in 0x1a000..0x1e000:
    0x1c349  mov DWORD [esi+0xf],0x10000          ; 1.0 in 16.16 (the arm that
                                                   skips the distance scale)
    0x1c743..0x1c77d  clamp [esp+0x148] to <= float[0x8305e] else 32768.0
                      (0x1c5f7 arm: else-branch constant 0x46800000 = 32768.0,
                      guard vs float[0x4a2] at 0x1c5e1/0x1c5f1), then
                      0x1c767 fmul [esi+0xb] (the 1.0f 0x1a270 stores),
                      0x1c76a call 0x76e08 (round), 0x1c76f fistp qword,
                      0x1c77d mov [esi+0xf],eax
The kind-3 updater arm is 0x1c607 (F14: reads item+0x33 bit0, picks the lane's
+8/+0x14 cached triple, jumps to the shared projection 0x1c3c5). The projection
block runs forward through 0x1c5e1/0x1c743 to the scale write at 0x1c77d, so
kind 3 takes the DISTANCE-DERIVED scale, the same law tSYS2PLANETART F5 banked
for planets. There is no lane-specific scale suppression.

## 4. WHAT THIS DOES TO THE D44 ITEM-5 CONCLUSION
F19's pixel measurement STANDS as a measurement (no record of lanes/suns/
nebulae/planets.shp matches the 27 fg palette indices of the 28x29 disc at the
solved streak top, lanes.shp rec2 best 21.6% at scale 0.250). What F20+F21
remove is F19's INTERPRETATION ("the lane item is spriteless by design, so the
clickable area is the hit rect alone"). The vendor builds every lane item with a
lanes.shp sprite and nothing in the subsystem suppresses it, so one of these must
be true and each is a named, cheap next probe:
  (P1) THE RECORD. F19 tested lanes.shp recs 1-3 (the three 118x119 records).
       The selector is lane+0x23 & 3 (F20), so rec0 — the 58x58 canvas F18
       measured but F19 did NOT test — is a live possibility. If the lanes in
       the t338 save have lane+0x23 & 3 == 0, the drawn sprite is rec0.
  (P2) THE SCALE. F19 assumed scale 0.25 ("size-matched"). The real scale is
       clamp(dist)*1.0 in 16.16 fixed point (section 3) — a DISTANCE-DEPENDENT
       value, so the drawn sprite need not be 28x29 at all. A witness that only
       tries 0.25 can miss the true match. Re-run the palette-index witness over
       a SCALE SWEEP and over rec0, and derive the expected scale from the stub
       distance (F15: |T| 2022.8..2371.9) instead of guessing it.
  (P3) THE POSITION. The blit is anchored at WORD[item+0x25]>>16 / WORD[item+
       0x27]>>16 = the PROJECTED STUB POINT (F14's dropline source point), NOT
       the far end of the drawn line. If F19 probed the streak's top end and the
       stub projects to the streak's BOTTOM end (the camera-plane foot), it
       probed the wrong end of its own measured line.
DO NOT re-run footprint matching (F19/witness4: useless on a near-black
background). Palette-index provenance remains the right test.

## 5. READ (B) RESULT: msg 0x326 IS A VIRTUAL DISPATCH — NO STATIC HANDLER.
Full detail in _wip_tSYS2LANES-F20.md section 7. Summary with citations:
the kind-3 click leg 0x1bad3..0x1bb1a sends msg 0x326 with ecx=4 and push
[item+1] (the lane record) via dispatcher 0x56ca4, which resolves the target as
[0x7a35c + edx*12 + 4] (edx = the caller's [[win+0xab]+0x41], NOT ecx) and calls
**vtable slot 2** ([target+0xa7] + 8). The target table is RUNTIME-POPULATED, so no handler address exists in the
image: 0x3aaf9..0x3ab1f loads EDI=0x7a35c and loops 5 times (esi += 4 over 0x14)
calling 0x56ce4 with eax=table, edx=template-dword from 0x66e8,
ebx=([ebp-6]>>16), ecx=[ebp-0x14] — a REGISTRATION loop, not a table copy (the
5 template dwords at 0x66e8 read 0x47d60207/0x00070007/0x20680207/0x07a41007/
0x02ba1801, which are packed call arguments, not pointers). 0x56ce4 walks up to
0x400 table entries (`cmp si,[edi+0x3000]` bound, entry = [edi+i*12+4], skips
nulls, calls [entry+0x20] with ebx=10 = a name-compare helper at 0x7892a) and
writes the found index back. So the msg->target binding is built at runtime by
name. There is also NO static msg-id -> handler table: the 4-byte literal 0x326
occurs at exactly 7 sites (0x15aee, 0x1972b, 0x1b128, 0x1b9c8, 0x1ba72, 0x1baf0,
0x2874f) with ZERO dense 4-byte-stride runs = no jump table.
The dispatch contract IS portable: clear click-mode [win+0xb7]=0, send the lane
record with msg 0x326 arity 4, then rebuild items (0x1d39c) and repaint (0x1d7dc).
The EFFECT of 0x326 needs a live-RAM read of the target vtable — a capture, not
a disassembly. Do NOT guess a behaviour (no "lane click selects the lane" claim).
NOTE the sibling planet leg 0x1ba71 sends THE SAME msg 0x326 with arity 2, so
0x326 is a generic map-object message discriminated by arity, not a lane message.
