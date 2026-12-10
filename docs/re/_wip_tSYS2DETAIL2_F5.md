## F5 — CORRECTION TO F3 ITEM 3: 0x21a20 IS THE GLOBAL STRING TABLE, NOT A
## DIM/INK MAPPER (measured this session; work/ascend_restored.bin + save
## 60.sav runtime RAM).

F3 as first written claimed the grey leg's ink was "0x13 + 0x21a20(4*T18)" and
called 0x21a20 "the grey/dim mapper". WRONG. Disasm of 0x21a20 (RANGE
0x21a20..0x21ad0):

  21a23 mov ecx,eax                  ; INDEX = eax (NOT edx)
  21a25 cmp dword [0x12e08],0 ; jne 21a33 ; call 0x218b4 (lazy init)
  21a33 test ecx,ecx ; jl 21a3f
  21a37 cmp ecx,[0x12e0c] ; jl 0x21a50    ; bound = table count
  21a3f mov ebx,0x1ea ; mov edx,0xa53 ; xor eax,eax ; call 0x2a428   ; assert
  21a50 mov eax,[ecx*4 + 0x10ba8]    ; RETURN table[index]
  21a5a ret

edx is used ONLY as the assert's file-id argument (0x2a428 with line 0x1ea),
so the `shl edx,2` the grey caller does before the call is assert metadata,
NOT an index. Cross-checked against the other 118 callers of 0x21a20 (e8
rel32 scan over the whole code segment): e.g. 0x1db9f `add eax,0x74590; push
eax; mov eax,5; call 0x21a20; push eax` and 0x1db56 `mov eax,4; call 0x21a20`
— always index-in-eax, return-pushed. It is a STRING TABLE ACCESSOR.

THE TABLE, READ FROM RUNTIME RAM (save 60.sav, base B=0x1bf4d8 found by
scripts/r1_sav_scan.find_base; image-bss delta 0x254e18-0x12e18 measured from
the fixup pair at file 0x1551c runtime 0x254e18, class image-bss in
work/fixup_sites.tsv; table pointer slot 0x10ba8+delta = 0x252ba8):
  [0] "(depleted)"      [1] "(insufficient power)"   [2] "Unknown"
  [3] "Sun %s"          [4] "Planet %s"              [5] "\nOwned by %s"
  [6] "\nMoving to Star Lane"  [7] "\nMoving to Planet"  [8] "Star Lane"
  [9] "Red Link"        [10] " to "   [11] "%d of %d Species Known"
  [12] "Extinct"        [13] ""        [14] "s"       [15] "Your score is %d%..."
=> THE GREY LEG OF THE DETAIL ROW DRAWS STRING TABLE INDEX 0 = "(depleted)".

GREY LEG, RE-READ VERBATIM (0x15559..0x155b5, RANGE 0x154d8..0x155c0):
  15559 cmp dword [esp+0x58],1 ; jne 0x155ba     ; row MODE == 1 (grey) only
  15560..15573 al = byte[0x12e18 + 494*race]      ; T18[race] (byte stride 49,
             ; lea chain esi*32-esi then *8-esi = *247 then *2 = *494 BYTES)
  1557c mov ebx,0xc                              ; x-offset arg (see below)
  15581 mov edx,eax ; xor eax,eax ; shl edx,2
  15588 call 0x21a20                              ; eax=0 -> "(depleted)"
  15594 add edx,0x13 ; movsx edx,dx               ; INK = 0x13 + 4*T18[race]
  155a1 push edx (ink) ; mov ecx,eax (the STRING) ; eax=0x7d382 text struct
  155ab mov edx,5 ; 5x movsd (rect copy from ebp) ; 155b5 call 0x2fb38
So the GREY row's text ink is 0x13+4*T18[race] — THE SAME INK AS THE NORMAL
LEG (0x15530 `add eax,0x13` on the same 4*T18 value). THERE IS NO DIMMED-TEXT
PATH. What the grey leg ADDS is the string "(depleted)", and what it CHANGES
is the sprite blit (F3 item 2: tinted blit 0x5cf96 with tint dword [0x48c33]
+ 0x700, pushed through 0x5cf77) and it SKIPS the selection bar (0x15462 tests
mode==0 before the 0x5e940 solid-0x96 fill).

0x2fb38 ARGUMENT MAPPING (measured from its prologue 0x2fb38..0x2fb52 + the
alignment block 0x2fc33..0x2fcb5, RANGE 0x2fb30..0x2fd00): eax = text struct
(0x7d382, rect copied in at +8 by 5 movsd), ecx = THE STRING POINTER (passed
to 0x788ab for strlen at 0x2fbbf, then walked byte-by-byte at 0x2fbd4 with
per-glyph advance 0x2f784; byte 0x0a = newline advances the line at 0x2fbf8),
ebx = LEFT-ALIGNED BASE X-OFFSET relative to the rect (default arm 0x2fcb1
`mov eax,[esp+0x10]`; 0x2fc60 right-align = ebx - total_width; 0x2fc6b centred
= (rect.x1-rect.x0 - (width+1))/2 — flags are in the LAST-PUSHED stack arg
[esp+0x44] & 0x10/0x1/0x4, and BOTH detail legs push 0 there => left-aligned,
normal leg x = rect.x0+2, grey leg x = rect.x0+0xc), edx = 5 (both legs),
stack args (last-pushed first) = [0, ink, 0xff, 0]; ink lands at
text_struct+0xf3 (0x2fb99) and the 0xff second-colour byte at +0xf4, with the
0x2fb83 arm overriding the second byte to 0xf3 when the ink arg's HIGH WORD is
-1 (neither detail leg hits that arm). NOTE aidx: the 0x2fb38 identity banked
in docs/re/aicode.md:749 as an "R12 adjust helper" is the same function — it is
the TEXT DRAW ROUTINE (its callers there stage a string then call it, which is
consistent).

UNWITNESSED RESIDUE (named seam, do not call it measured): no grey row exists
in the 60-save bank or the t338/tSYSSCR9 captures, so the grey row's RENDERED
appearance (does "(depleted)" land on the name's line at +10 px, or on a second
line — 0x2f784's cursor advance inside the 0x7d382 struct is unread) and the
tinted-sprite palette result are CODE-LEVEL ONLY. The tint dword read from save
RAM is [0x48c33] = 0xf000ca60 in 20/20 sampled saves (+0x700 -> 0xf000d160), a
game-allocator pointer, not a palette index — the tint structure's contents are
NOT decoded.
