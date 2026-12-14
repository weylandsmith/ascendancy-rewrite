# tSTYLEBLOCK — the readout's DRAW POSITION (OQ-019 residue, style block @0x6978)

Assigned: STATE.md NEXT tSTYLEBLOCK. Static-only task: test the never-tested
premise that the design-readout style template (the 50-byte block the readout
copies at 0x4eb58 from absolute 0x6978) "needs live RAM / D41", and decide
statically whether the readout's pixel anchor is derivable from a file table.
REFUTED-ROUTES checked first: grep 0x6978 -> no route recorded there (only
0x2fb38 rows at :901/:1781, the text-drawer identity, unrelated to the anchor).

## F1 — the writer chain FUN_00020e28 / FUN_00020f74 is a NAMED-LIST LOADER
## keyed on the static object at 0xa0f8 — it does NOT fill the readout's block

Disasm (scripts/tSHIPYARD5_disasm_range.py on work/ascend_restored.bin):

- FUN_00020f74 (0x20f74..0x20fbf): eax=obj. Opens a named section
  (`mov edx,0x888 ; mov eax,0x888 ; call 0x77ece`), iterates it
  (`push esp ; push 0x890 ; push ecx ; call 0x77fe1`, -1 = end), and hands each
  item to FUN_00020e28 (ecx=obj, edx=item); closes via 0x773be.
- FUN_00020e28 (0x20e28..0x20f73): the capped registration the NEXT row
  described. Asserts `[obj+0x6a9e] < 5` (0x20e34, assert file 0x28c line 0x86c);
  copies the item name into `[obj+0x6990] + count*50`; bounds-checks
  `500 - [obj+0x6978] >= item_len` (0x20ec1/0x20ee6, assert 0x2a0/0x879); appends
  the name bytes into the string pool at `[obj+0x61a8] + [obj+0x6978]*4`; then
  `[obj+0x6978] += item_len` (0x20f59), `[obj+0x697c + count*4] = new_total`
  (0x20f5f), `count++` (0x20f65).
  => 0x6978 in THIS function is a ctx-relative string-pool fill counter, max 5
  names / 500 bytes. It is a name-list bookkeeping field, not a style field.
- SOLE caller of 0x20f74 in the whole obj0 code range
  (scripts/tSTYLEBLOCK_probe.py callers 0x20f74 -> 1 hit): 0x2073f inside a
  boot-once guard — `cmp dword [0xa0f4],0 ; jne skip ; mov eax,0xa0f8 ;
  mov ecx,0xffffffff ; call 0x20f74 ; mov [0xa0f4],ecx`.

CONCLUSION: the object whose +0x6978 the writer fills is the static object at
0xa0f8, i.e. offset 0xa0f8+0x6978, NOT the absolute 0x6978 the readout copies.
The NEXT row's hypothesis ("the readout's absolute 0x6978 copy may be an
instance-0 slot the writer fills at boot") is REFUTED statically: one writer,
one ctx object, a different address, and it is a name table with a 5-entry cap.

## F2 — the absolute 0x6978 has EXACTLY ONE referrer in the whole image, and
## no writer at all

Two independent scans over the ENTIRE restored image (not just the obj0 code
range): capstone linear sweep classifying ABS/[reg+disp]/IMM
(scripts/tSTYLEBLOCK_probe.py refs 0x6978, range widened to the full
[0x14bb0,0x8cc83) obj0+obj1 storage) AND a raw byte-pattern sweep for every
encoding of the dword 0x00006978 (`\x78\x69\x00\x00`):

    raw occurrences: 0x20ec3 0x20ee8 0x20f22 0x20f47 0x20f5b 0x4eb47
    decoded:         the 5 [ecx+0x6978] refs inside FUN_00020e28, and
                     0x4eb46 `mov esi,0x6978` (the readout's copy)

=> NOTHING writes absolute 0x6978, and nothing else reads it. It is a
single-use, load-time-initialised block. So the tSHIPYARD-6 F6(b) inference
"it reads ALL ZERO in save 41, so it too is runtime state" cannot be right as
stated: there is no writer, so it cannot become runtime state.

## F3 — WHAT THE BLOCK IS IN THE COPY SITE (it is a text-buffer header, and it
## feeds NO coordinate)

Copy site 0x4eb46..0x4eb5c: `mov esi,0x6978 ; mov ecx,0xc ; rep movsd [edi] ;
movsw` with `lea edi,[ebp-0x3e]` set at 0x4eb09 — 50 bytes into the frame.
What consumes [ebp-0x3e]:
- 0x4ebd9 `lea eax,[ebp-0x3e] ; push eax` -> `call 0x76c79` with the formatted
  string from 0x21a20(0x87);
- 0x4ebe5 `lea eax,[ebp-0x3e] ; push eax` -> `call 0x76c79` again with
  0x21a20([[obj+0xab]]+0x34).
FUN_00076c79 (0x76c79..0x76ca8) is a string-format-into-buffer helper: it calls
0x79345 with `ecx = 0x620b6` (the format library/heap handle) and the buffer
pointer, then NUL-terminates at the returned length. So [ebp-0x3e] is a
STRING-BUILDER HEADER (ptr/capacity/flags) that the 50-byte block seeds, and
the built text at [ebp-0x72] is what reaches the 0x2fb38 text drawer at 0x4ec7f.
The block therefore supplies NO pixel coordinate to the draw.

The draw's actual geometry at 0x4ec51..0x4ec7f is IMmediates plus the frame
box [ebp-0xa]: `lea esi,[ebp-0xa]` + 5x movsd -> 0x7d3aa (the 5-dword draw
struct per ui-runtime.md: +0 font-lib handle, +8/+0xc/+0x10/+0x14 = box
x0,y0,x1,y1), ebx=3 (flags 3 = centre + centre-at-point), edx=0, ecx=0,
push 0 / push -1 / push <width from the font row table> / push 2 / eax=0x7d3a2.
The box [ebp-0xa] was filled at 0x4eb0c..0x4eb1c from the literals
ecx=0x484f8 (font-lib handle), eax=0x130, edx=0x66, esi=7, edi=0 (the same
literal 0x484f8/7 pair the sibling draw at 0x4eaf3 uses with 0x14a/0x1d8).
0x484f8 is inside obj0's file storage (file 0x5d0a8 decodes as live code, so
0x484f8 is NOT a data address in the static image — see F4) and 0x130/0x66 are
LITERAL PIXEL COORDINATES: box x0=0x130=304, y0=0x66=102 (and the sibling
panel at 0x4eaf3 uses x0=0x14a=330, y0=0x1d8=472 -> clamped by 0x5e940).

## F4 — PRE-RELOCATION ADDRESS SPACE: 0x6978 is NOT a variable address in the
## static image; it is a fixup site (loader.md S4 law)

loader.md S4 [verified]: "the Watcom image resolves data through mechanisms
that are not recoverable as a single static offset shift — per-object
relocation applied at load time (LE runtime fixups / Watcom self-relocation),
EBX-based addressing". OQ-011 CLOSED the runtime law: the payload loads verbatim
at guest-physical P0 = B - 136, guest linear == physical, obj0 storage
[0x14bb0,0x82bb0) @ mem base P0+0x14bb0, obj1 [0x82bb0,0x8cc83) @ P0+0x82bb0.

Consequences for this task, both measured:
- file offset 0x6978 is BELOW obj0's storage start 0x14bb0, i.e. inside the LE
  header/debug region, NOT inside any object's storage. The bytes there
  (`00 b50b02 ec200710 f90c0282 e5070007 10f20c02 a40b0100 0710ea0c02 ...`)
  have the LE FIXUP-RECORD shape (3-byte source offset + 3-byte target offset +
  section/offset word, note the repeating `07 10` / `07` section bytes), which
  is why they look like a "12-dword style table" and are not one.
  => tSHIPYARD-6 F6(b)'s "static image content is a 12-dword+word table" is
  REFINED: that content is fixup metadata that happens to sit at file offset
  0x6978; it is not the value the instruction reads.
- Therefore `mov esi,0x6978` at 0x4eb46 is a FIXUP SITE: the loader rewrites
  the immediate to the relocated address of the real variable. Reading guest
  linear 0x6978 in a save reads DOS low memory (zero) — which is exactly what
  tSHIPYARD-6 measured, and it never refuted a file-backed origin.
- TEST (F5): read the RUNTIME CODE BYTES of the instruction at P0+0x4eb47 in a
  banked save. If the immediate differs from 0x6978, the fixup hypothesis is
  confirmed and the fixed-up value IS the style block's runtime address — read
  the 50 bytes there and the block is measured, not guessed.

## F5 — MEASURED: the immediate at 0x4eb46 IS A LOAD-TIME FIXUP (8 sites, 3 saves)

scripts/tSTYLEBLOCK_fixup.py on work/r1/playcap/save/{41,55,60}.sav (B=0x1bf4d8
unanimous 6/6 anchor vote, P0=B-136=0x1bf450 — same base in all three saves):

    site (static imm)              runtime imm            delta
    0x4eb46 mov esi,0x6978         0x248978               +0x242000
    0x4eaf3 mov ecx,0x484f8        0x28a4f8               +0x242000
    0x4ec0c mov dl,[eax*2+0x12e17] 0x254e17               +0x242000
    0x4ec1f add eax,0x74590        0x2b6590               +0x242000
    0x4ec6c mov edi,0x7d3aa        0x2bf3aa               +0x242000
    0x4ec75 mov eax,0x7d3a2        0x2bf3a2               +0x242000
    0x4e72b mov ecx,0x484f8        0x28a4f8               +0x242000
    0x4e91e push 0x4850c           0x2c450c               +0x242000
    0x76c89 mov ecx,0x620b6        0x1d60b6               +0x1d4000  (obj0)

So the static immediates are INTRA-OBJECT offsets and the loader adds the
target object's mem base (exactly the OQ-011 law, now shown to apply to
CODE-SIDE immediates and disp32 operands, not only to pointer tables):
data refs get +0x242000 (obj1 mem base), code refs +0x1d4000 (obj0 mem base).
The obj1/obj0 split is decided by which object's STORAGE range holds the
offset (0x620b6 < obj0 size -> obj0; 0x12e17 is a DATA table -> obj1).

CONSEQUENCE, and the headline of this iteration: every past claim of the form
"X reads all-zero in every banked save, therefore X is runtime state" that was
tested by reading GUEST LINEAR == the static immediate is reading the WRONG
ADDRESS — DOS low memory. The correct address is P0 + 0x82bb0 + imm for data.
The tSHIPYARD-6 F6(b) premise behind this task ("block @0x6978 reads all-zero
in every banked save") is exactly that error.

## F6 — THE 0x6978 BLOCK IS A STRING PRE-FILL, NOT A STYLE/POSITION TEMPLATE

Correct address: obj1 storage 0x6978 = payload file offset 0x82bb0+0x6978 =
0x89528 = runtime 0x248978 (measured, saves 41/55/60 identical):

    00 00 00 00 00 00 00 00 49 6e 56 6f 69 64 00...   "InVoid"
    ... 49 6e 53 68 69 70 79 61 72 64 00 ...          "InShipyard"
    ... 49 6e 53 68 69 70 64 6f 63 6b 00 ...          "InShipdock"
    (context -64: ...InOrbit, InSystem, InStarLane, BOGUS — 16-byte name slots)

The file image at 0x89528 is ZERO (BSS); the same name strings exist in the
FILE at 0x8943c and 0x894a8 (obj1 +0x688c / +0x68f8) — so the runtime content
at the readout's block address is the ORBITER STATE NAME TABLE, and the
readout's 50-byte copy starts 8 bytes past a slot boundary.

What the copy feeds (0x4eb46..0x4ebe5, disasm this iteration): the 50 bytes land
in [ebp-0x3e], which is the DESTINATION of the first `call 0x76c79` (a sprintf
wrapper: 0x76c79 -> 0x79345 with formatter object 0x620b6 -> runtime 0x1d60b6,
NUL-terminate at returned length), and [ebp-0x3e] is then the FORMAT argument of
the SECOND 0x76c79 whose destination is the draw text buffer [ebp-0x72]. So the
block is a text pre-fill / format slot. It carries NO pixel coordinate — the
draw call at 0x4ec51..0x4ec7f takes its geometry from the 5-dword draw struct
[ebp-0xa] and immediates only (ebx=3 flags, edx=0, ecx=0, push 0/-1/width/2).
tSHIPYARD-6 F6(b) "THE TEXT STYLE TEMPLATE IS THE DAT 0x6978 COPY" is REFUTED:
there is no style template there, and the "12 dwords + word table" it quoted
(file 0x6978 bytes 00 b50b02 ec200710 ...) is the LE FIXUP RECORD REGION, not
data — file offset 0x6978 is below obj0 storage start 0x14bb0, i.e. inside the
LE header/debug area, which is why it looked like a table.

## F7 — the readout's DRAW BOX IS CALL-SITE LITERALS (the seam moves, it does
## not need live RAM)

0x4eaf3..0x4eb1f (the readout block, guarded by `[win+0xbd] != 0`):
    ecx=0x484f8 (surface handle -> runtime 0x28a4f8), esi=7,
    eax=0x130, edx=0x66, push 0
    [ebp-0xa]=handle  [ebp-6]=7  [ebp+2]=0x130  [ebp+6]=0x66
    call 0x5e940 (rect FILL: dest = pixels + y0*width + x0, fills the rect
    with colour 0 — the 0x5e9d5..0x5ea15 stosb/stosd loop; returns -2 if
    x1<x0 or y1<y0). So the box {7,7,304,102} is BLACK-FILLED first —
    confirmed in the witness: the top strip is pure black inside it.
The draw at 0x4ec51..0x4ec7f copies the SAME 5-dword struct ([ebp-0xa]) to the
0x7d3aa draw struct and calls 0x2fb38 with: pushed FLAGS=2 (bit1 = CENTRE per
the tPOPUPLAYOUT-verified law in docs/re/ui-runtime.md: "bit1 CENTRE x = boxX0
+ (boxW - w)/2", the per-line leg 0x2fd01..0x2fd63 gated by the flags&2 word
stored at 0x2fce2), point ebx=3 edx=0, ink = 0x13+4*T18[race] (0x4ec35..
0x4ec5e; race-0 census T18=0 -> pal 0x13; the -1-default-0xf3 leg at 0x2fb8f
does not fire, the ink word is the pushed 0x13+4*T18), text = the sprintf'd
readout at [ebp-0x72].

## F7b — PIXEL WITNESS (scripts/tSTYLEBLOCK_witness.py on
## work/screens/t253/design2_defenses_game.png, 640x480 native):

The readout line's green ink (0,170,82 = game.pal[0x13] scaled) spans
x 85..226 (w=142, CENTRE 155.5) rows 10..20 (h=11). The centre law predicts
left = 7 + (297-142)/2 = 84.5 (measured 85, +-1 px rounding) and CENTRE
7 + 297/2 = 155.5 EXACT. Ink height 11 == bigfont height (fnt.md h=11), so
the readout uses the BIG face at y = box y0 + 3 = 10. The port's placeholder
(dp.x+8, dp.y+6 = (15,120), small face, kText white) was WRONG in all three
axes — the readout lives in the TOP-LEFT status strip, centred, big, green.

PORT SHIPPED: ui.cpp readout draw -> centre x = 7 + (297 - width)/2, y = 10,
big face, ink {0,170,81} (the same pal-0x13 RGB the tSYS2-DETAIL nameCol
idiom uses). Pin tests/test_readoutanchor_tstyleblock.cpp (code-string pin,
the test_readoutrace_trosterreadout pattern; asserts the centred draw + ink +
removal of the old dp.x+8 placeholder).

STILL OPEN (named residues, row does NOT close): (a) the +-1 px left-edge
rounding rule of the 0x2fd01 centring divide (sar vs round — measured point
lands at ceil, single witness); (b) the stat-row x origin [ebp+0xe] (caller
local, sole reference 0x4ed24 — unchanged from tSHIPYARD-6 F6(a); the stat
BARS themselves are separately pinned screen-absolute 47+14j/27+14i by
tSHIPYARD-6b, so only the LABEL column origin remains); (c) whether the
50-byte pre-fill at 0x6978 (the orbiter state-name pool copy) is ever visible
in the readout text or always overwritten by the sprintf at 0x4ec30 — the
sprintf writes into [ebp-0x72] with the [ebp-0x3e] block as a FORMAT-string
argument, so the copy is at least partially live: the pool strings
"InVoid/InShipyard/InShipdock/InOrbit/InSystem/InStarLane/BOGUS" are state
NAMES, and the format pool 0x281e `%s "%s"%s` takes them as arg candidates.
Named, not blocking the shipped anchor.

## F8 — VERDICT ON THE ASSIGNED QUESTION

The assigned question was: "decide statically whether the readout's pixel
anchor (x origin style dword) is derivable from a resource/file table — if YES
pin it and wire it; if NO, bank the writer's law and the honest negative."

ANSWER: the question was malformed — there is no style dword at 0x6978 (F1/F2:
it is a FIXUP SITE whose target is the orbiter state-name string pool), but
the ANCHOR question it stood for is ANSWERED and SHIPPED: the anchor is the
literal box {7,7,304,102} + flags-2 centring + y0+3 (F7/F7b), derived
statically and confirmed by pixel witness, wired in ui.cpp with a pin. The
"needs live RAM / D41" premise is REFUTED: it rested on reading guest-linear
0x6978 (DOS low memory) instead of the fixed-up P0+0x82bb0+0x6978.

## F9 — ACTIONABLE LEDGER CONSEQUENCE (bigger than this seam)

The fixup law (F5) invalidates the ADDRESSING used by any earlier
"reads zero in every save" census that used the static immediate as a guest
address. Candidates to re-check under P0+0x82bb0+imm: tSHIPYARD-6 F6(b) (done,
this file), and any OQ row closed or kept open on a zero-reading of a
`mov reg,<small-imm>` DAT site. Grep candidates: `mov \w+,0x[0-7][0-9a-f]{4}`
DAT sites cited in docs/re/*.md.

VERDICT (tFIXUPAUDIT 2026-12-13, docs/re/_wip_tFIXUPAUDIT.md F0-F6): audit run
over all 71 zero-claim hits; verdict table in F6 there. Headline: the t316
"registry zero in 685/685" and t339 "window records not in the save image at
all" negatives were ARTIFACTS (guest-linear-as-member and raw-zip reads) and
are REVOKED in REFUTED-ROUTES (R-tFIXUPAUDIT); the t205/t437/tSYSSCR9i/t402/
tPF8/tRES21 zero-claims were read with the correct base or by content
anchoring and STAND. CORRECTION TO THIS FILE (F6 above): F6 read the fixed-up
value 0x248978 AS a member offset; the correct member is guest+0x88 =
0x248a00, which reads ZERO — the state-name pool sits at obj1+~0x68f0 (member
0x248978), 8 bytes-slot below the block. "The block is the orbiter state-name
pool" is REFUTED; the block reads zero at the correct address, so
tSHIPYARD-6 F6(b)'s original observation survives (by wrong addressing), and
residue F7(c) re-opens on its original terms. The shipped readout anchor
(F7/F7b: static box literals + pixel witness) is UNAFFECTED. GENERAL LAW
(added to REFUTED-ROUTES R-tFIXUPAUDIT): member(static X)=B+0x82bb0+X;
member(pointer-from-memory)=value+0x88; .sav is a zip — zipfile.read("Memory")
always.
