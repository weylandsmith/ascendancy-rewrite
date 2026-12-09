# F20 (MEASURED 2026-12-08 tSYS2LANES-3, Ghidra ascend_restored.bin) —
# THE KIND-3 LANE ITEM IS **NOT** SPRITELESS. ITS SHAPE LIBRARY IS lanes.shp
# (TABLE CLASS 2) AND ITS RECORD INDEX IS lane+0x23 & 3. THE 0xffff READ AT
# F19 BELONGS TO A DIFFERENT ITEM AND IS OVERWRITTEN BY THE BUILDER.
All addresses are static addresses in work/ascend_restored.bin (imagebase 0,
pointer law OQ-011: runtime = P0 + file offset).

## 1. The builder 0x1ce1c is a two-argument ACCESSOR, not a constructor
    0x1ce1f mov edi,eax          ; EDI = the window/system object
    0x1ce21 mov ebp,edx          ; EBP = the ITEM pointer (stride 0x35)
    0x1ce23 mov esi,ebx          ; ESI = CLASS INDEX  <-- the shape-library selector
    0x1ce25/27 xor edx,edx; mov dx,bx
    0x1ce2a cmp edx,[eax+0x1a8e] ; bounds: class < table count (assert 0x62b/0x83081)
    0x1ce43/45 xor edx,edx; xor ebx,ebx
    0x1ce47 mov dx,si            ; EDX = CLASS
    0x1ce4a mov bx,cx            ; BX  = RECORD INDEX (caller's CX, zero-extended)
    0x1ce4d mov dx,[edi+edx*2+0x19c6]   ; DX = TABLE[class] = shape-cache SLOT
    0x1ce5b mov eax,ebp; call 0x1a270   ; tail-call with EDX=slot, BX=record
So the caller supplies (class in EBX, record in CX); the table turns the class
into a runtime shape-library slot.

## 2. 0x1a270 writes the item fields (this is where item+5/item+7 come from)
    0x1a277 esi=item; 0x1a279 mov [esp+0x10],edx   ; stash TABLE[class]
    0x1a27d mov edi,ebx                            ; stash record index
    0x1a281 mov dword [esi+0xb],0x3f800000         ; item+0x0b = 1.0f scale
    0x1a288 mov dx,[esp+0x10]; 0x1a28d mov eax,0x9f10c; 0x1a292 call 0x1fc34
    0x1a29a call 0x61193                           ; record COUNT of that library
    0x1a2a7 cmp edx,eax                            ; assert record < count
    0x1a2cc call 0x5e14d(slot,record,0,0,0,&out4)  ; the record's bbox
    0x1a318 mov word [esi+5],ax   with ax = [esp+0x10] = TABLE[class]
    0x1a321 mov dword [esi+7],eax with ax = DI = the RECORD INDEX
=> **item+5 = shape-library slot, item+7 = record index within it.** The renderer
gate `WORD[item+5] != 0xffff` (0x1a5a7) therefore tests the SLOT (library), not
the record. 0x1fc34 bounds the slot at < 0xc8 (200) and returns
[0x9f10c + slot*16 + 0x7cd] = the per-library cache record (stride 16).

## 3. The table: class index -> shape library (loader 0x1ad96..0x1ae5f)
    0x1ad96 mov eax,0x3bd; 0x1ad9a call 0x206c0    ; open batfx.txt (t429 law)
    0x1add0 push 0x3d6 (982) -> 0x7739d sscanf     ; count line
    0x1ade9 mov [ebp+0x1a8e],eax                   ; COUNT (assert < 0x64)
    0x1ae24 push 0x3e8 (1000) -> 0x7739d sscanf    ; per-entry NAME string
    0x1ae42 mov eax,0x9f10c; 0x1ae47 call 0x1fe20  ; name -> shape-cache slot
    0x1ae4c mov word [esi+0x19c6],ax               ; TABLE[i], esi += 2
So TABLE[i] = the runtime slot of the i-th NAMED LIBRARY in batfx.txt, and the
class index passed in EBX IS THAT LINE INDEX. extracted/ascend00/batfx.txt line
order (count line "81"): 0 data\planets.shp, 1 data\suns.shp, 2 data\lanes.shp,
3 data\nebulae.shp, ...  (F18 independently established lanes.shp = table idx 2;
this loader is the mechanism that makes it so.)
REFINEMENT OF F12: F12 recorded "config key 982 list". Correct split: 982 parses
the COUNT, 1000 parses each NAME. Same loader, same table.

## 4. Call-site census inside FUN_0001d39c (the system-view item producer)
ITEM ARRAY BASE = [edi+0x1d2a], stride 0x35, count [edi+0x1d2e]. (NOT the lane
array — see correction in section 6.)
  - item[0] kind 6 (THE genuinely spriteless one): 0x1d3d8 `mov byte [esi],6`,
    0x1d3e1 `mov word [esi+5],0xffff`, and NO builder call for THIS item — its
    slot stays 0xffff, so the renderer gate 0x1a5a7 skips its sprite. F19 read
    this 0xffff as if it applied to the LANE item; it does not (see the index
    walk below).
  - item[1] 0x1d3fb `mov byte [esi],0xff` = a terminator/marker slot.
  - item[2] kind 0 THE STAR: 0x1d417 `mov byte [esi],0`, 0x1d41f
    [esi+1]=DWORD[ds:0x43504] (current system), 0x1d422 `mov cx,[eax]`
    CX = WORD[system+0] = STAR TYPE, 0x1d425 `mov ebx,1`, builder call 0x1d434
    with edx=esi=item[2] => CLASS 1 = suns.shp, RECORD = star type.
    INDEX WALK (verified 0x1d3c8..0x1d434 instruction by instruction): esi starts
    at the array base (0x1d3c8), `+= 0x35` at 0x1d3f0 (->item[1]) and again at
    0x1d406 (->item[2]); the 0x1d434 builder call therefore acts on item[2], NOT
    on the 0xffff item[0]. The kind-6 item really is spriteless; the LANE item is
    not, because it goes through the builder with class 2.
  - kind 1 PLANETS: 0x1d4c9 `mov byte [esi],1`, 0x1d4c5 eax =
    [system+0x46 + idx*4] (planet ptr), 0x1d4cf/0x1d4d4
    `cx = 5*WORD[planet+0x16] + WORD[planet+0x14]` (bound-checked < 0x37 at
    0x1d4db), 0x1d45a `mov ebx,ebp` with EBP pinned to 0 for this whole loop
    (0x1d450 `xor ebp,ebp`; the loop counter is WORD [esp+0x1c4] at
    0x1d472/0x1d487, NOT EBP) => CLASS 0 = planets.shp, RECORD = 5*TYPE+SIZE.
    *** THIS INDEPENDENTLY CONFIRMS THE CLOSED tSYS2-PLANETART LAW (field planet
    art = planets.shp rec 5*TYPE+SIZE) FROM THE BUILDER SIDE, and with it the
    class->library mapping in section 3. ***
  - kind 3 LANES: 0x1d60c `mov byte [esi],3`; 0x1d60f [esi+1] =
    DWORD[DWORD[ds:0x43504]+0x2c + (idx>>16)*4] (the lane record ptr from the
    lane pointer table); 0x1d612..0x1d627 build CX from **lane+0x23 bit0 -> +1,
    bit1 -> +2** (so CX = lane+0x23 & 3, range 0..3); 0x1d62a `mov ebx,2`;
    call 0x1ce1c at 0x1d638.
    => **LANE ITEM: slot = TABLE[2] = lanes.shp, record = lane+0x23 & 3.**
    lanes.shp has EXACTLY 4 records (F18: rec0 58x58 canvas, recs1-3 118x119
    content) and the selector range is exactly 0..3 — the record count and the
    selector domain agree, which is the structural confirmation that lane+0x23&3
    is the record selector and not a coincidence.
  - kind 2: built by a DIRECT 0x1a270 call (0x1d... in the [esp+0x1bc] loop for
    objects with BYTE[obj+0x58]==4), so it bypasses the class table — different
    arg convention, NOT measured here.
  - kind 4: 8 items from DAT_0004348d + idx*0xd via 0x1ce1c (class not read).

## 5. CONSEQUENCE FOR THE D44 DEFECT (the lane sprite route is NOT closed)
The lane item carries a real sprite: library lanes.shp, record lane+0x23&3,
blitted at 0x1a6d8..0x1a6fb with position WORD[item+0x25]>>16 / WORD[item+0x27]
>>16 (the item's first projected endpoint = the dropline's stub end per F13) and
scale DWORD[item+0x0f]. The gate before the blit is a THREE-WAY test, not one
test: 0x1a575 `if (BYTE[item+0x33] & 8) goto 0x1a70a` (skip the whole body),
0x1a585 `if (BYTE[item+0x33] & 4) { call 0x18590; goto 0x1a70a }`, then 0x1a5a7
`if (WORD[item+5] == 0xffff) goto 0x1a70a`, then 0x1a5b3 `kind==8` else 0x1a6d8
(the sprite blit). So a lane sprite is SKIPPED when item+0x33 bit3 or bit2 is
set, even though its slot is valid.
F19's pixel negative ("no record of lanes/suns/nebulae/planets.shp covers the 27
fg palette indices of the disc at the dropline top") therefore does NOT prove
"no lane sprite". Two untested holes remain, and they are the next probe:
  (H1) F19 tested lanes.shp's THREE 118x119 records; rec0 (the 58x58 canvas) was
       NOT in the tested set. If the visible lanes have lane+0x23 & 3 == 0, the
       drawn record is rec0 — an untested record.
  (H2) item+0x33 bit2/bit3 for the lanes visible in the t338 frame is unmeasured;
       if set, the sprite is skipped and F19's negative is fully explained with
       the sprite route still alive for other lane states.

## 6. CORRECTION TO F19 (banked wrong last iteration)
F19 read 0x1d3b8 `mov byte [edx+eax*1+0x33],0x0` (edx = [edi+0x1d2a], eax =
i*0x35) as clearing **lane**+0x33 for every lane. [edi+0x1d2a] is the ITEM ARRAY
(the same base 0x1d3d8 writes kind 6 into, same 0x35 stride, count [edi+0x1d2e]),
so 0x1d3b8 clears **item**+0x33 for every item slot each pass, and the function
tail (`&= 0xfb`) clears item+0x33 bit2. lane+0x23 (read at 0x1d612 with EBP = the
lane record ptr) is the lane flag word; item+0x33 is a DIFFERENT field of a
DIFFERENT structure that happens to share the 0x35 offset. Do not conflate them.


## 7. READ (B) — WHAT MSG 0x326 DOES: THE DISPATCHER IS VIRTUAL, SO THE EFFECT
## IS NOT STATICALLY NAMED. HONEST NEGATIVE, WITH THE DISPATCH LAW MEASURED.
Click path (the item click handler, region 0x1b9a0..0x1bb1f; ESI = the
system-view window object):
    0x1bad3 cmp dl,3 / 0x1bad6 jne 0x1bb1f        ; only KIND 3 items reach here
    0x1bad8 mov bh,[esi+0xb7]                     ; window CLICK-MODE field
    0x1bade mov eax,[eax+1]                       ; eax = item+1 = lane record
    0x1bae1 cmp bh,2 / 0x1bae6 cmp bh,dl(=3)      ; SEND ONLY IF mode==2 or ==3
    0x1baea mov ecx,4 ; 0x1baef mov ebx,0x326
    0x1baf4 push eax                              ; arg = the LANE RECORD
    0x1baf5 mov edx,[esi+0xab] ; 0x1bb07 mov edx,[edx+0x41]   ; the TARGET
    0x1bafb mov byte [esi+0xb7],0                 ; mode cleared BEFORE the send
    0x1bb02 mov eax,0x7a35c                       ; the message-target table
    0x1bb0a call 0x56ca4                          ; dispatch msg 0x326
    0x1bb11 mov eax,esi; call 0x1d39c             ; REBUILD the item array (sec 4)
    0x1bb1a mov eax,esi; call 0x1d7dc             ; repaint
So the observable contract of a lane click is: clear click-mode, send msg 0x326
with the lane record, then rebuild + repaint the system view. The sibling
planet path 0x1ba71..0x1ba87 sends THE SAME msg 0x326 with ecx=2 and
push [item+1] (a planet record) — so 0x326 is a generic "you selected/entered
this map object" message whose arity discriminates lane (4) from planet (2).
THE DISPATCHER 0x56ca4 (read in full, 61 bytes):
    0x56ca6 esi=eax(=0x7a35c table); 0x56ca8 edi=ebx(msg id); 0x56caa ebx=ecx;
    0x56cac ecx=[esp+0xc]  (the pushed arg)
    0x56cb0 mov eax,[eax+0x4226]; sar eax,0x10; test; js -> return 0
            ; gate: hiword of [table+0x4226] must be >= 0
    0x56cc4 lea eax,[edx*4]; 0x56ccd mov eax,[esi+eax*4+4]
            ; NOTE EDX IS THE CALLER'S, NOT SET HERE: index = edx*3*4 = edx*12,
            ; so the target is  [0x7a35c + edx*12 + 4]  where edx is the value
            ; the caller loaded from [[win+0xab]+0x41]. ecx (2 or 4) is ARG
            ; ARITY, not the index — an earlier reading of this as an arity
            ; index is WRONG and is corrected here.
    0x56cd1 esi = [eax+0xa7]      ; the target's vtable
    0x56cda call dword [esi+8]    ; VTABLE SLOT 2 handles msg 0x326
    0x56cdf ret 4
WHY THIS IS AN HONEST NEGATIVE: the handler is vtable slot 2 of whichever object
the window's +0xab/+0x41 chain names at RUNTIME. The static image cannot resolve
it: 0x7a35c is inside the code segment of the restored image (Ghidra attributes
0x7a35c to FUN_0007a1f7, body 0x7a1f7..0x7a417) and the 12-byte-stride target
table there is runtime-filled — 299 references to 0x7a35c exist but only ONE
non-`mov eax,0x7a35c` write reference in the whole image (0x3aaf9 `mov edi,
0x7a35c`, an iteration over the table), i.e. no static initialiser to read.
Grepping the image for the 4-byte literal 0x326 finds 7 sites (0x15aee, 0x1972b,
0x1b128, 0x1b9c8, 0x1ba72, 0x1baf0, 0x2874f) and NO jump table (zero dense
4-stride runs) — so there is no static msg-id->handler table to recover. The
handler needs a LIVE-RAM read of [0x7a35c + idx*12 + 4] for the system-view
window, which is a capture, not a disassembly.
PORT CONSEQUENCE (what CAN be ported today, and what cannot): the lane-click
HIT TARGET is fully portable from F13/F20 (dropline stub + the hit-rect law at
0x1a3b8/0x1a44c), and the click CONTRACT "send lane record, clear click mode,
rebuild + repaint" is portable. The EFFECT of 0x326 (does it select the lane,
open a menu, order a fleet down it?) is NOT portable until the vtable slot is
read live. Do not guess it.
