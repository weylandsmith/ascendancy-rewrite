# tALTCHORD-G — Alt-G (sc 0x22): name the effect through its reader, then port only if named

Task: docs/STATE.md NEXT tALTCHORD-G. Leg (a) of OQ-ALTCHORD. Static only
(playcap frozen at turn 1086; no capture). Tooling: scripts/tALTCHORDX_dis.py
(payload-notation disasm over save runtime bytes; save 51.sav H=0x88
P0=0x1bf450, DS runtime 0x242000 == payload 0x82bb0).

## F0 NOTATION (re-confirmed, do not re-hit)
The ledger names the Alt-G callees "0x20080/0x35ea8/0x1f898" — those are
PAYLOAD offsets of runtime 0x1df4d0 / 0x1f52f8 / 0x1dece8. The arm therefore
makes THREE calls, not two (the STATE wording "then the two further callees"
undercounts: 0x20080 is itself a call).

## F1 THE Alt-G ARM END TO END (payload 0x54e69, runtime 0x2142b9) — TRIGGER
    054e69  lea ebx,[ecx+0x24db0]      ; ebx = &core[0x24db0]
    054e6f  mov eax,ebx
    054e71  call 0x1df4d0              ; payload 0x20080  (call 1)
    054e76  mov edx,[ecx+0x27c98]
    054e7c  mov eax,[ecx+0x27c94]
    054e82  call 0x1f52f8              ; payload 0x35ea8  (call 2)
    054e87  mov eax,ebx
    054e89  call 0x1dece8              ; payload 0x1f898  (call 3)
    054e8e  xor eax,eax  ... ret       ; claimed epilogue (0x55016 family)
ecx = the core object (DS+0x24db0-relative, same base the ascend.cfg dwords and
the corner index use). NO predicate inside the arm (no nougat.lf gate, no
screen gate) — Alt-G is live on every screen, same as Alt-M/Alt-N/Alt-X.

## F2 CALL 2 payload 0x35ea8 (runtime 0x1f52f8) IS A SCREEN-TO-GIF DUMP — NAMED EFFECT
Args from the arm: eax=[core+0x27c94], edx=[core+0x27c98]. Body (payload
0x35ea8..0x360e8) builds a GIF IN MEMORY and writes it:
  PREDICATE 0x35eb6 `cmp edx,0x9a6e8 / jl 0x1f552a` (-> epilogue 0x360da) — the
    dump only runs when [core+0x27c98] >= 0x9a6e8 (632552).
  0x35ed0..0x35ef9 sets a 5-word descriptor block DS+0x2b21b0..0x2b21c0 =
    {surface=[core+0x27c94]+0x4b000, 0, 639, 479, 0} and calls [DS+0x248a94]
    (video-API import thunk) -> result [0x2b21ac] = a 640x480 palette-indexed
    buffer (loop 0..0xff converts its palette with `imul 0xff / idiv 0x3f` =
    the x63 GIF palette scale, 0x35fe3..0x3600d).
  0x35fb7..0x36038 writes the GIF bytes: "GIF87a" (DS+0x1b88), word 0x280=640,
    word 0x1e0=480, byte 0x87 (packed: global colour map, 2^(7&7+1)=256),
    0xff bg, 0 reserved, then image separator 0x2c + two 0 words (left/top) +
    0x280/0x1e0 + byte 7, then LZW via [call 0x236ba2(0x262=610, 0x1c0=448)]
    and the file-write/close pair 0x236fb6 / 0x236e31.
  FILENAME: `push 0x243b8f` @0x36059 = DS+0x1b8f == "scr%03d.gif" (measured
    bytes DS+0x1b80: `.cpp\0 %s\0 GIF87a\0 scr%03d.gif\0`), formatted by call
    0x2360c9, and a COUNTER [DS+0x2b21e0] is incremented at 0x360cd after each
    write — so successive presses produce scr000.gif, scr001.gif, ...
  ROLES: TRIGGER Alt-G arm -> PREDICATE [core+0x27c98]>=0x9a6e8 -> RESOLVER
    writes scr%03d.gif next to the game. This is a debug SCREENSHOT facility.

## F3 THE OBJECT BASE, MEASURED (this is what makes the arm legible)
The dispatcher's object register is `mov ecx,eax` at payload 0x54d1d, and the
value the whole engine passes as that object is the immediate `0x2bc35c` (299
code hits: `mov eax,0x2bc35c`). So core = guest-linear 0x2bc35c, and the Alt-G
arm's `lea ebx,[ecx+0x24db0]` computes ebx = 0x2e110c — the SAME object the
ship-gizmo accessors take (`mov eax,0x2e110c` 161x, then `call 0x1f8cb/0x1f8a4`).
Consequence: the arm's `[ecx+0x27c94]` / `[ecx+0x27c98]` are obj+0x2ee4 and
obj+0x2ee8, and the `core+0x2eec` of the ledger is obj+0x2eec at guest-linear
0x2e3ff8. MEASURED in save 51.sav (member = linear + H):
    obj+0x2ee4 = 0x39e9b8   (the video surface pointer)
    obj+0x2ee8 = 0xc2f2c0   (its allocation size, 12,776,128)
    obj+0x2eec = 0xffffffff (-1, the shipped default)
    obj+0x2ee0/2ee2 = counts; obj+0x2ede hi word = the entry count the clear loop bounds itself with.

## F4 THE THREE CALLEES, NAMED BY WHAT THEY MUTATE
Call 1 payload 0x20080 (runtime 0x1df4d0) — RESOLVER, list clear: calls 0x20048
which zeroes `count` 4-byte slots at obj+0 AND at obj+0x320 (count = hi word of
obj+0x2ede) then zeroes the count obj+0x2ee2, and then stores 0 to obj+0x2eec.
Call 2 payload 0x35ea8 (runtime 0x1f52f8) — THE EFFECT, see F2: a GIF87a
640x480 screen dump written to `scr%03d.gif` (DS+0x1b8f), counter DS+0x2b21e0
incremented at 0x360cd after each write. Its PREDICATE is
`cmp edx,0x9a6e8 / jl skip` on obj+0x2ee8 (the surface size) — signed, and
0xc2f2c0 >= 0x9a6e8, so with a real surface it PASSES. Sole caller in the whole
code span: 0x54e82, the Alt-G arm.
Call 3 payload 0x1f898 (runtime 0x1dece8) — RESOLVER, one instruction:
`mov dword [eax+0x2eec], 0xffffffff` — restores the flag to -1. Other callers
0x2f311, 0x2f3fa (the ship-gizmo paths).

## F5 THE READER 0x1fc43 IS AN ASSERT — the 0/-1 pair gates NOTHING
Whole-code-span census (scripts/tALTCHORDG_disp.py, three byte candidates
0x1f89a / 0x1fc45 / 0x2008a, all three decode cleanly at instruction boundary):
exactly THREE references to displacement 0x2eec — the two Alt-G stores and ONE
reader at payload 0x1fc43 (runtime 0x1df093). The reader:
    01fc43  cmp dword ptr [eax+0x2eec], 0
    01fc4a  jne 0x1df0ad            -> payload 0x1fc5d, the instruction AFTER the assert
    01fc4c  mov ebx,0xa2 / mov edx,DS+0x2754("..\shipgiz.cpp") / xor eax,eax
    01fc58  call 0x1e9878           ; assert reporter: `test eax,eax / jne ret`,
                                      so eax==0 REPORTS file+line
Both legs converge on 0x1fc5d (`cmp eax,0xc8` bounds-check, then the record read
`mov eax,[esi+eax*2+0x7cd]` = byte obj+0x7d0+80*idx, 200-entry stride-80 array).
So the flag's ONLY reader is a shipgiz.cpp:162 assertion — it selects which
assert fires, it does NOT branch behaviour. THEREFORE the 0/-1 pair names no
player-visible behaviour, exactly the case D46 warns about: there is nothing to
port there, and the flag is a "gizmo list initialised" marker the Alt-G arm
clears and restores around its own work.

## F6 THE FILE-IO LEG OF THE GIF WRITER (so the effect claim is fully cited)
Inside fn 0x35ea8 the byte stream is handed to `call 0x236ba2` (payload 0x77752,
a thin wrapper over 0x236bc6) and terminated by `call 0x236fb6` (payload
0x77b66) whose body carries `mov ah,0x42 / int 0x21` (DOS LSEEK) and whose
sibling 0x236c16 carries `mov ah,0x3e / int 0x21` (DOS CLOSE) — the same
int-21 file family the ascend.cfg save uses (tALTCHORD-M F1-F6 proved
AH=0x3f=READ / AH=0x40=WRITE direction by transfer syscalls; 0x3e=CLOSE,
0x42=SEEK are the same DOS API family). So the writer is a real on-disk file
write of `scr%03d.gif`, not a memory-only buffer. 0x1f51e8 (the GIF-header
writer called at 0x36043) has ZERO E8 callers — it is reached only from
0x35ea8, i.e. the Alt-G chain is its ONLY route.

## F7 VERDICT — LEG (a) NAMED: Alt-G IS A SCREENSHOT KEY
TRIGGER: Gate B 0x54939 (ALT held, upstream of the whole tree, live on every
screen) -> dispatcher 0x54d18 -> second-level 0x54f90 `cmp ax,0x22 / je
0x2142b9` (sc 0x22 = 'G'). PREDICATE: NONE inside the arm (like Alt-M/X).
RESOLVER: fn 0x35ea8 writes `scr%03d.gif` (name template DS+0x1b8f measured
byte-for-byte; counter DS+0x2b21e0 incremented at 0x360cd after the write, so
presses produce scr000.gif, scr001.gif, ...) — a 640x480 GIF87a dump of the
video surface at [obj+0x2ee4] with its palette scaled `imul 0xff / idiv 0x3f`
(the x63 GIF quantisation), gated by PREDICATE `cmp [obj+0x2ee8], 0x9a6e8 / jl
skip` (surface size >= 626,152 bytes = a real mode's frame buffer; measured
[obj+0x2ee8] = 0xc2f2c0 in save 51.sav, passes). The two sibling calls
(0x20080 clear, 0x1f898 restore) only bracket the obj+0x2eec assert-suppression
flag (F5) — they are NOT the effect.
SOLE-CALLER PROOF: fn 0x35ea8 has exactly ONE caller in the entire code span
(0x54e82, the Alt-G arm; scripts/tALTCHORDX_dis.py callers) and 0x1f51e8 has
zero — Alt-G is the vendor's ONLY screenshot facility.

## F8 THE VENDOR's GIF BYTE LAYOUT (measured, payload 0x35ea8 0x35fb7..0x36043)
  "GIF87a" 6 bytes  (memcpy from DS+0x1b88 at 0x35fa1..0x35fb0, ecx=6 -> movsd+2x movsb)
  u16 0x280 = 640      u16 0x1e0 = 480
  u8  0x87  packed (GCT present, colour-table-size field 7 = 256 entries)
  u8  0xff  background colour index
  u8  0x00  colour resolution / reserved
  768-byte global colour table: loop esi 0..0x2ff reading the SURFACE palette at
        [0x2b21ac] and scaling each byte `imul 0xff / idiv 0x3f` (VGA 0..63 DAC
        -> 0..255) at 0x35fe3..0x3600d
  u8  0x2c  image separator, u16 left=0, u16 top=0, u16 640, u16 480, u8 7 (no LCT)
  then call 0x1f51e8 writes u8 LZW min-code-size 8 and the LZW data; the file is
  opened/written/closed by 0x236fb6 / 0x236e31 (DOS int 21 AH=0x42 seek at
  0x236ff, AH=0x3e close at 0x236c16 — same DOS file API family as the
  ascend.cfg save proved in tALTCHORD-M).

## F9 PORT DECISION (D46-legal)
TRIGGER (Gate B ALT-held 0x54939 -> dispatcher 0x54d18 -> 0x54f90 `cmp ax,0x22 /
je 0x2142b9`) -> PREDICATE (surface allocated: `cmp [obj+0x2ee8],0x9a6e8 / jl
skip`; always true in a graphics mode, measured 0xc2f2c0) -> RESOLVER 0x35ea8
writes `scr%03d.gif`. Chain terminates in a file write, so the behaviour is
portable. WHAT IS NOT PORTED (named deltas): (i) the obj+0x2eec clear/restore
bracket — its only reader is the shipgiz.cpp:162 assert (F5), the port has no
such assert; (ii) the GCT source — the vendor scales its VGA DAC 0..63 by
255/63, the port composites truecolor ARGB so it has no DAC; the port builds the
256-entry GCT from the captured frame itself and says so at the call site.
Naming/counter law ported verbatim: template `scr%03d.gif` (DS+0x1b8f measured
byte-for-byte), counter starts 0 and is read BEFORE the increment, incremented
AFTER the write (0x36048 reads DS+0x2b21e0, 0x360cd `inc esi` then stores it
back) — so the first press writes scr000.gif.

## F10 WHY THE 3-REFERENCE CENSUS IS EXHAUSTIVE (not a sampling claim)
0x2eec > 0x7fff, so the displacement CANNOT be encoded as disp8 or disp16 (both
sign-extend, so a 16-bit 0x2eec would read as -0xd114). Every instruction that
addresses this field therefore MUST contain the literal 4-byte little-endian
sequence ec 2e 00 00. A whole-code-span byte scan (code span = payload
0x14bb0..0x82bb0 of the SAVE's runtime bytes, P0 from the vtable anchor, H from
the BDA scan; self-test DS+0x1ca1 == "abres%02d" passes) finds EXACTLY THREE
such sequences, and each decodes at an instruction boundary with the disp as a
MEMORY operand:
    0x1f898  mov dword ptr [eax+0x2eec], 0xffffffff   (call 3, the restore)
    0x1fc43  cmp dword ptr [eax+0x2eec], 0            (THE ONLY READER)
    0x20088  mov dword ptr [edx+0x2eec], 0            (call 1, the clear)
A FOURTH match appears at 0x1fc44 (`mov eax,0x2eec`) and is a PHANTOM: it is the
same four bytes re-decoded one byte late, starting inside the cmp at 0x1fc43.
The DS-absolute form (0x2e5ffc) has ZERO hits, so the field is only ever reached
through the object base 0x2e110c. CONCLUSION: the 0/-1 pair has exactly one
MEM-reader in the entire image and that reader is an assertion, so no
player-visible behaviour depends on the flag itself. The Alt-G EFFECT is the
file write in the arm's middle callee (F2/F6/F7), which the flag merely brackets.
CROSS-CHECK that the same scan gives the SENSED fields (run the same script on
0x2ee4 / 0x2ee8): +0x2ee4 has 10 MEM refs — 0x1f8f7 stores the allocator's
result, 0x1f8b2/0x1f870 clear it, 0x1f968 and 0x1fa6e test it before using it,
0x1feac/0x1ff5d read it — and +0x2ee8 has 7 (0x1f927 stores the size, 0x1fcf5
`cmp ecx,[esi+0x2ee8]` bounds-checks against it, 0x5b0be/0x5b12c read it for a
format call at 0x5b0ce). That is the profile of an ALLOCATION-BACKED BUFFER
pointer plus its size, which is exactly what the Alt-G arm hands the GIF writer,
and it is why reading +0x2ee4 as "the drawing surface" is evidence and not
guesswork. The flag +0x2eec sits BETWEEN them and has one assert reader.
TOOL TRAP FOUND BUILDING THIS (cost two false "zero references" readings): the
capstone Python binding in /home/hrethric/tools/revenv uses operand type
2 = IMM and 3 = MEM, and `op.mem.disp` aliases the imm union slot — so reading
`.mem.disp` on an immediate operand LOOKS right while the type test silently
drops every real memory hit. scripts/tALTCHORDG_disp.py now prints EVERY decode
that carries the disp with its role (MEM/IMM) and its start address, so a
phantom is visible as a start address that is not an instruction boundary.

## F11 WHAT THE PORT MUST DO (spec for tALTCHORD-G-PORT — evidence complete)
Trigger: Alt+G on every screen (Gate B is upstream of the chord tree; the port's
KMOD_ALT else-if chain in ui.cpp already sits behind `!abilityOpen`, the same
named delta tALTCHORD-X kept for Alt-X). Effect: write the current frame to
`scrNNN.gif` in the working directory, counter starting at 0 and incremented
after each write. Byte layout per F8. The ONE open design decision, which the
vendor gives no basis for and which must NOT be filled with a guess: the vendor
dumps its Mode-X INDEX PLANE plus the VGA DAC scaled 255/63, while the port's
renderer is ARGB8888 with no index plane — so the port must choose a
frame->256-colour quantisation, which is an INVENTION, not a lifted constant.
Recommendation for the next session: encode with a deterministic uniform
6x6x6+greyscale cube palette (documented as a named delta, like the F9 DAC
delta), verify by round-tripping through the port's OWN decoder
rewrite/src/formats/gif.cpp (test_gif_t390.cpp is the existing decoder test to
extend), and pin the header bytes + counter law rather than the pixel bytes.

## F12 THE OBJECT-BASE CROSS-CHECK (load-bearing, so it is stated as arithmetic)
The arm's `lea ebx,[ecx+0x24db0]` needs ecx resolved before any field claim
means anything. Independent anchor: `mov eax,0x2bc35c` occurs 161x in the code
span (scripts/tALTCHORDG_obj.py) and is the argument the SHIP-GIZMO accessors
take (0x1f8cb / 0x1f8a4, the alloc/release pair that mutates [eax+0x2ee4] /
[eax+0x2ee8]). Taking core = 0x2bc35c:
    ebx = 0x2bc35c + 0x24db0 = 0x2e110c   (the SAME immediate the gizmo
                                           accessors' own object is at)
    [ecx+0x27c94] = 0x2bc35c+0x27c94 = 0x2e3ff0 = ebx+0x2ee4  EXACTLY
    [ecx+0x27c98] = 0x2bc35c+0x27c98 = 0x2e3ff4 = ebx+0x2ee8  EXACTLY
    the assert flag             = 0x2e3ff8 = ebx+0x2eec  EXACTLY
So the arm hands the GIF writer the SAME two fields (ebx+0x2ee4 surface pointer,
ebx+0x2ee8 allocation size) that the gizmo allocator writes at ebx+0x2ee4 /
ebx+0x2ee8 (0x1f8f7 / 0x1f927), and the assert flag sits between them. The
arithmetic closes with no free parameter, which is what licenses reading
ebx+0x2ee4 as "the drawing surface" — the field the allocator FILLS with its
allocation result (`call 0x1e993c; mov [ecx+0x2ee4],eax`) and the release
clears (`mov [ebx+0x2ee4],0` at 0x1f8b2).
MEASURED in save 51.sav (member = guest-linear + H, H=0x88): ebx+0x2ee4 =
0x39e9b8 (a heap address, above the image end 0x242000+data — a surface
allocation, not image memory), ebx+0x2ee8 = 0xc2f2c0 = 12,776,128 bytes, so the
dump predicate `cmp edx,0x9a6e8 / jl skip` PASSES in a live game, and
ebx+0x2eec = 0xffffffff = the shipped default the Alt-G arm restores.
Re-measured INDEPENDENTLY by scripts/tALTCHORDG_PORT_probe.py (this iteration,
same save 51.sav, POINTER-LAW read linear+H, self-test DS+0x1ca1 == "abres%02d"
PASS): DS+0x1b88 = `47 49 46 38 37 61 00` = "GIF87a\0", DS+0x1b8f =
`73 63 72 25 30 33 64 2e 67 69 66` = "scr%03d.gif", predicate const 0x9a6e8 =
632552, obj+0x2ee8 = 12776128 >= 632552 TRUE, counter word = 0 (so the first
press of a fresh session writes scr000.gif).

## F13 THE VENDOR'S OWN LZW WRITER, READ OFF THE CODE (tALTCHORDG-PORT)
The writer is fn 0x1f51e8 (payload 0x35d98), called at 0x36043 immediately after
the header bytes; it is reached ONLY from the Alt-G chain (F7). Its three
helpers are all inside it: 0x1f5014 (payload 0x35bc4, the LSB-first BIT PACKER),
0x1f4f80 (0x35b30, table lookup), 0x1f5114 (0x35cc4, ADD-ENTRY-AND-EMIT).
State block DS+0x2b21c8 (byte cursor), +0x2b21d0 (prefix-chain array), +0x2b21cc
(table, stride 4 = u16 prefix + u8 suffix), +0x2b21d4 (NEXT-CODE COUNTER,
RELATIVE: absolute code = counter + 0x102), +0x2b21d6 (CODE-WIDTH LIMIT,
initialised 0x200 at 0x35d9e), +0x2b21d8 (CODE WIDTH, initialised 9 at 0x35d9c),
+0x2b21d9 (bit position), +0x2b21dc (sub-block start).
THE LAW, read off 0x35d0e..0x35d96 (payload):
  add-entry: store (prefix,suffix) at slot `next`, emit the PREFIX code through
    0x1f5014 at the CURRENT width (0x35d09), THEN `inc` the counter (0x35d15),
    THEN `add eax,0x102` (0x35d24) and compare against the limit
    (`cmp eax,edx / jle ret` 0x35d30/0x35d32). So the width grows when
    ABS-NEXT-CODE > LIMIT, i.e. ONE CODE LATER than the textbook
    "grow when next == (1<<width)" rule.
  grow path 0x1f51ca (0x35d7a): `add ebx,edx` (limit DOUBLES 0x200->0x400->
    0x800->0x1000) and `inc ah` (width 9->10->11->12).
  clear path 0x35d3b: when abs-next > 0x1000 it emits code 0x100 (CLEAR) at the
    CURRENT width, then resets width=9, limit=0x200, counter=0 and memsets the
    table to 0xff (0x35d51..0x35d71, `call 0x236280` with edx=0xff).
  sub-blocks: 0x1f5014 writes the reserved length byte 0xff when the pending
    block reaches 0x100 bytes (0x35c02 `cmp ebx,0x100 / mov byte[ebx],0xff`), so
    sub-blocks are 255 bytes — the GIF standard maximum.
  flush 0x1f5279 (0x35e29): emit the pending prefix, emit 0x101 (EOI, 0x35e2e),
    flush the residual bits, write the block length, then a 0x00 BLOCK
    TERMINATOR at 0x35e6b; the CALLER then writes the 0x3b trailer at 0x3605e.
WHY THIS IS THE LOAD-BEARING FINDING FOR THE PORT: the port's decoder
(rewrite/src/formats/gif.cpp:172) pins `grow when next >= (1<<width)` — the PIL
convention, measured against the vendor's own 0opening.gif plane (t390). The
vendor ENCODER's `abs-next > limit` law is the SAME LAW, because the encoder
adds its table entry AFTER emitting each code and the decoder adds it one code
LATER: encoder bumps after emitting c_n when 258+n > 512 (n >= 255), decoder
bumps after reading c_n when 257+n >= 512 (n >= 255) — identical, and identical
at every width step (2049/4097 too). A TEXTBOOK giflib-style encoder (grow at
`next >= (1<<width)` on the ENCODER side) is one code EARLY and would desync
this decoder at emitted code #255. So the port's writer must implement the
VENDOR's `next > (1<<width)` form, not the textbook form. The round-trip test
in tests/test_gif_t390.cpp is the proof, not this argument.
Also pinned from this read: min code size 8 is written at 0x35db6 (`mov byte
[ebx],8`), the bit packer is LSB-first (`shl edx,cl / or dh,dl` at
0x35bda/0x35bdf), and the counter law F2/F9 is re-confirmed verbatim in the
caller: `mov esi,[0x2b21e0]` at 0x36048 (READ) -> `push esi` 0x3604e -> snprintf
"scr%03d.gif" (push 0x243b8f at 0x36059) -> write 0x236ba2 at 0x3608b -> close
0x236e31 at 0x360a4 -> `inc esi` 0x360cd -> `mov [0x2b21e0],esi` 0x360d4. The
increment is AFTER the write, so a failed write burns no number.

---

# tALTCHORDG-PORT (2026-12-29, the CODE half) — Alt-G SHIPPED as the screenshot key

Everything above (F0-F13) is the measurement. This section is what shipped, and
the two things the measurement could NOT give the port.

## P1 WHAT SHIPPED
- `rewrite/src/formats/gif.cpp gifEncodeFrame/gifCubePalette/gifQuantiseArgb/
  gifEncodeFile` — a GIF87a writer in the vendor's byte order (gif.h carries the
  byte-by-byte citations: "GIF87a" memcpy 0x35fa1, u16 0x280/0x1e0 at
  0x35fba/0x35fc3, packed 0x87 at 0x35fcc, bg 0xff at 0x35fd1, reserved 0 at
  0x35fd8, 768-byte GCT loop 0x35fe3..0x3600d, separator + descriptor
  0x3600f..0x36038, min-code-size 8 at 0x35db6, 255-byte sub-blocks (0x35c02
  `cmp ebx,0x100` -> `mov byte[ebx],0xff`), block terminator 0x35e6b, trailer
  0x3605e).
- `rewrite/src/ui/ui.h altChordShotName/altChordShotAdvance` — the name and
  counter LAW (`scr%03u.gif` from the DS+0x1b8f template; `%03d` is a MINIMUM
  field width, NOT a modulus: the vendor pushes the raw dword at 0x3604e, so its
  1000th press names scr1000.gif. My first draft used `%1000` and the pin killed
  it — the pin caught an invention of mine, which is what it is for).
- `rewrite/src/ui/ui.cpp` — the Alt-G arm in the existing KMOD_ALT else-if chain
  (an else-if, never `continue`, per the Alt-M/Alt-X comment), and the grab in
  the paint tail. The arm RAISES a one-shot flag and the paint tail services it,
  because SDL documents ReadPixels on the main target as "after rendering and
  before SDL_RenderPresent" (SDL_render.h:1691-1693); reading after the swap is
  undefined for a double-buffered accelerated target and identical in content
  either way, so the documented side of the swap is the correct one.
  The counter advances ONLY on a successful write (vendor: read 0x36048, `inc`
  0x360cd AFTER the write+close pair), witnessed: an unwritable dir prints
  "refused, counter not burned" and the NEXT press names the same number.

## P2 THE CODE-WIDTH LAW IS THE VENDOR'S, AND THE TEXTBOOK FORM IS WRONG HERE
Read off fn 0x1f5114 (F13): the vendor EMITS the prefix code (0x35d09) BEFORE it
bumps next-code (`inc` 0x35d15, `add eax,0x102` 0x35d24) and compares it to the
limit word (`cmp eax,edx / jle ret` 0x35d30; limit initialised 0x200 at 0x35d9e
next to width 9 at 0x35d9c). So the width grows AFTER the code equal to 2^width
has gone out. This project's DECODER pins `next >= (1<<width)` (gif.cpp:172,
measured against the vendor's own 0opening.gif plane at t390) — the same law,
one code later in the stream, because the decoder adds its entry one code later.
A giflib-style "early change" ENCODER is one code EARLY and desyncs our decoder.
PROOF, not argument: tests/test_gifport_taltchordg.cpp carries a hand-written
early-change encoder whose ONLY difference from gifEncodeFrame is that width law
(packing is identical, so the pin cannot pass or fail for a packing reason), and
it is REJECTED by our own decoder: `mutation killed: gif: LZW code beyond
table`. If that mutation ever starts passing, the round-trip pin is vacuous.

## P3 THE ROUND-TRIP PIN FOUND A REAL WRITER BUG (this is why it was written)
The first version flushed a sub-block by checking `block.size()==255` AFTER the
byte-draining loop. A 12-bit code emits TWO bytes in one call, so a 254-byte
block reached 256 and then wrote length byte 0x00 for 256 pending bytes — which
is the sub-block TERMINATOR, so the decoder failed "truncated LZW sub-block" on
any image big enough to reach 12-bit codes. Fixed by checking inside the loop
(the vendor's packer patches the length byte the moment the pending block hits
0x100 bytes, 0x35c02). Symptom was silent-corrupt-file-shaped, not crash-shaped.

## P4 WHAT THE VENDOR CANNOT GIVE US, STATED AS A DELTA (not fidelity)
(i) PALETTE CONTENT. The vendor's GCT is its VGA DAC scaled `imul 0xff / idiv
0x3f` (0x35fe3..0x3600d) over a Mode-X INDEX PLANE. The port composites
truecolour ARGB8888 through SDL and has NO index plane and NO DAC, so the
frame->256-colour mapping has no vendor basis at all. The port uses a
deterministic cube (0..215 = 6x6x6, level q*51) + 40-step grey ramp (216..255),
pinned so it cannot drift silently (gifport_palette_is_the_port_cube_and_grey_
ramp), and PIXEL EQUALITY WITH A VENDOR scr*.gif IS UNREACHABLE AND IS NOT
CLAIMED ANYWHERE. Header bytes and the counter law are what is pinned.
(ii) FRAME SIZE. The vendor dumps its surface, which is always 640x480. The port
grabs the letterboxed content rect of whatever the WM gave the window, so a
non-4:3 window yields e.g. 960x720. At the size the port requests (640x480) they
agree exactly — witnessed: both files came out 640x480.

## P5 WITNESS (scripts/tALTCHORDG_witness.sh + tALTCHORDG_verify.py, run 2026-12-29)
Live game under Xvfb, RESUME into the campaign, `xsend keyalt g` twice:
  ui alt-g shot /tmp/taltchordg_shot/scr000.gif (written)
  ui alt-g shot /tmp/taltchordg_shot/scr001.gif (written)
  scr000.gif: 640x480 37601 bytes, 104 distinct indices, 89949 non-index-0 px,
              PIL-decoded OK; scr001.gif identical bytes (same frame, so the
              encoder is deterministic — the pin gifport_roundtrips_the_vendor_
              plane asserts byte-identity of two encodes too)
  unwritable --saves dir: "gif-enc: cannot open /dev/nope_cannot_write/scr000.gif
              (refused, counter not burned)" twice, SAME number both presses
  Escape still ejects to the title afterwards, so the chord does not quit.
The verifier checks the header bytes against the vendor layout AND decodes with
PIL 12.3.0 (the same reference rasterizer the t390 decoder pins came from), so
the evidence is not purely "our reader likes our writer".

## P6 TESTS / NOT PORTED
tests/test_gifport_taltchordg.cpp: header bytes byte-for-byte; round-trip of a
synthetic plane that crosses the 258/512/1024 code boundaries; round-trip of the
VENDOR'S OWN 0opening.gif index plane (skips without vendor data) + byte-
identical re-encode; the early-change mutation pin; the name/counter law; the
palette law. Suite: 1220 tests, 0 failed.
NOT PORTED (named): the obj+0x2eec clear/restore bracket (its only reader in the
whole image is the shipgiz.cpp:162 assert, F5/F10 — the port has no such assert);
the DAC palette (P4i); the vendor's fixed 640x480 grab on a non-4:3 window (P4ii).
