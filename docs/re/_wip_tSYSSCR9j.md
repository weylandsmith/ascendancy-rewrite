# tSYSSCR-9J WIP — S3b R3: SHIPCOLUMN PIP COLUMN (x-form + rec 0x11)

## F0 [in-progress] static disasm of the pip column arm (work/ascend_restored.bin, capstone)
0x14f81: ebp = lib[WORD[0x6fd8a]] (shipicon). Gate 0x14fa9: [esp+0x50]==-1
(own-row flag) else skip column. Count = call 0x4a96c(rec=[esp+0x5c], edx=0x12)
stored [esp+0x54], cap esi<10 (0x14fdd cmp esi,0xa). LOOP 0x14fba per pip i:
  edx=ebp(shipicon lib), ecx=edi (X), push eax=[rec+0x54]>>16 (RACE), xor ebx,ebx,
  push 0x11 (REC), eax=[esp+0x80] (surface desc), add edi,5 (PITCH AFTER call),
  call 0x53e58.  NOTE edi is set at 0x14f53 to 0x7d38a for the movsd name-copy
  (5 dwords of the SHIP RECORD -> text desc 0x7d38a = R4 lead: ship name =
  record bytes 0..19), then call 0x2fb38 — edi AT LOOP ENTRY comes from the
  0x2fb38 return (open: does 0x2fb38 return an x in edi?) or another site.
0x53e58 ABI (decoded): eax=surface, edx=lib, ecx=X, ebx=saved-to-stack arg,
  stack arg1=rec, arg2=race<<16-ish ([esp+0x16] sar 16 = race).
  Ramp: c=byte[0x12e18+494*race]; base=4c+0x13; writes ramp buf [0x7d37e]
  positions 19,18,17,16 = base, base-1, base-2, base-3 (4 descending bytes);
  installs via 0x5cf77 (256B -> ds:0x8308) then blits 0x5cf96(surface,lib,rec,
  x=ecx, y=saved-ebx).  Race 0 c=0 -> ramp {19,18,17,16} EXACTLY the observed
  green family {16,17,18,19} in the t9I witness strip (F4(b)) — LAW CONFIRMED.
  RACEFLAG PATH (0x53dd8): ebx=byte[0x12e17+494*race] (T17 table, +1 byte off),
  passes mode ecx=2, arg1=caller ebx (4), arg2=race.
OPEN: 0x5cf96 arg roles (x vs y) and the rec-0x11-vs-12-records question.

## F1 [measured capstone] — 0x5cf96 ARG ABI RESOLVED (the R3 keystone).
0x5cf96(surface_desc, lib, REC_INDEX, dest_x, dest_y) [bytes 0x5cfa3..0x5d06c]:
arg1 desc [esi]=rec-table (w=[+4]+1 h=[+8]+1), clip x0=[+4]/y0=[+8] clamped
>=0, x1=[+0xc]/y1=[+0x10] clamped to w-1/h-1; DEST = (arg4 + clipx0, arg5 +
clipy0) (0x5d02b/0x5d031 ADD the desc clip origin into [ebp+0x14]/[ebp+0x18]),
record = lib handle arg2 + 8 + 8*arg3 -> rec header, dest rect = arg + header
L,T,R,B (+8..+0x14). THE EARLIER t8 F23 READING "0x53e58(surface, rec=0x11,
kind, x...)" MIS-ASSIGNED THE ARG SLOTS.

## F2 [measured capstone, BYTE-VERIFIED push order] — 0x53e58 REAL ABI.
0x53e58(eax=SURFACE desc, edx=LIB, ecx=X, ebx=<saved to stack local>,
 stack arg1 = Y, stack arg2 = RACE dword). Push-order trace (byte-exact):
 callee frame [esp]=retaddr; [esp+0x16] at the ramp read = a MISALIGNED
 straddle of the (arg1,arg2) pair = arg2>>16 when arg1 hi16==0 — the CALLERS
 verify it: ship-column 0x14fc8 pushes eax=[rec+0x54]>>16 (race) THEN 0x11,
 so arg1=0x11, arg2=race dword-with-hi16-0; raceflag 0x53dd8 pushes ecx=race
 THEN edx=4, arg1=4, arg2=race. Ramp law: c = byte[0x12e18 + 494*race]
 (RACE RECORD COLOUR byte, stride 494 = F22 law); base = 4c+19; writes the
 256-B TEMPLATE at [0x7d37e]: buf[19-i] = base-i for i=0..3 (buf[16..19] =
 base-3..base); INSTALLS it via 0x5cf77 (rep movsd 0x40 = 256 B -> ds:0x8308);
 then blits 0x5cf96(surface, lib, REC, x, y) TRANSLATED. Race 0 c=0 ->
 buf[16..19]={16,17,18,19} IDENTITY on that band = EXACTLY the t9I F4(b)
 observed witness pip family {16,17,18,19} — law CONFIRMED against pixels.
 0x53dd8's own bl=[0x12e17+494*race] write is DEAD (0x53e58 overwrites ebx at
 0x53e6e before use; the saved local slot [esp]=ebx was captured BEFORE the
 overwrite at 0x53de2, so the rec index survives as the caller value).
CALLER-SPECIFIC PARAMETERS (both byte-verified):
  RACEFLAG PIP (0x14f30 -> 0x53dd8): lib=raceflag.shp slot [0x6fd84], REC=4,
    X=2, Y=4, ramp=race colour. (t8 F23's "x built inside from ebx=4" was the
    Y arg; X is the CONSTANT 2 = the helper's own esi=edx=2.)
  SHIP-COLUMN PIPS (0x14fba loop -> 0x53e58): lib=shipicon.shp slot [0x6fd8a],
    REC=0 (ebx=0), Y=0x11=17 CONSTANT, X = edi, edi=0x12=18 at loop entry
    (0x14fe8 mov edi,0x12 — set on the count path, preserved through 0x4a96c
    which saves only ebx/edx), add edi,5 AFTER the ecx=edi read => pip i at
    x = 18 + 5*i. COUNT = 0x4a96c(rec, edx=0x12 ignored): clamp((turn
    [0x12e10] - [rec+0x52])/10, 0, 10) (idiv 100? NO: idiv 0x64=100 — SEE F3
    CORRECTION), loop cap 10 (0x14fdd cmp esi,0xa jl is DEAD — 0x14ffe
    cmp esi,[esp+0x54] is the live bound).
  'rec 0x11' FROM t8/t9H WAS NEVER A RECORD ID — 0x11 IS THE Y COORDINATE.
  The lib-internal-id mystery in the R3 ledger wording DISSOLVES: shipicon
  rec 0 (7x6 per shp-tokenize) is the pip sprite.
0x5cf96 ABI (byte-verified 0x5cfa3..0x5d06c): arg1 desc ([desc+0]=dims
{+4=w-1,+8=h-1}, clip x0=[+4] y0=[+8] clamped >=0, x1=[+0xc] y1=[+0x10]
clamped <= dim-1); arg2 lib base; arg3 rec index (recptr = [lib+8+8*idx]+lib);
arg4 X arg5 Y; DEST = (X+clipx0 + rec.L, Y+clipy0 + rec.T) (0x5d02b/0x5d031
add clip into [ebp+0x14]/[ebp+0x18], 0x5d04b/0x5d054 add rec+8/+0xc = signed
bbox L,T). So PIP ABS POS = (18+5i + desc.clipx0 + rec0.L, 17 + desc.clipy0 +
rec0.T); the row desc [F+0x78] clip origin is the remaining runtime unknown
(the ship blit takes X/Y from the 0x2fed0 out-rect [F+0x40]=Y/[F+0x44]=X —
NOTE 0x2fed0 out order: arg4=X=[F+0x40], arg5=Y=[F+0x44], verified from the
0x14de3/0x14de4 push stack).

## F3 [measured capstone, byte-exact] — FULL PIP-COLUMN LAW (0x14f81..0x14ffc).
Prologue 0x14bc9: [F+0x78] = eax = THE SURFACE DESCRIPTOR ARG of fn 0x14bc0
(the same desc the ship blit arg1 and the pip call arg1 use). Loop:
  ebp = lib[WORD[0x6fd8a]] = shipicon.shp (0x14f81..0x14f94)
  gate 0x14fa9 [F+0x50] == -1 (own-row flag from 0x14d63) else skip
  count 0x14fe4: call 0x4a96c(rec, edx=0x12 IGNORED) =
      clamp((turn[ds:0x12e10] - [rec+0x52]) / 100, 0, 10)  (idiv 0x64; the
      t9C F38 AGE law is the count law — SHIP AGE IN DAYS / 100, cap 10)
  loop 0x14fba (esi=0; live bound 0x14ff8 cmp esi,[esp+0x54] jl; the
      0x14fdd cmp esi,10 jl->0x14fe0+jmp 0x14ffe is DEAD re-check):
  per pip i: ecx = edi (X), push race=[rec+0x54]>>16, push 0x11, ebx=0,
      eax=[F+0x78], add edi,5 AFTER the read -> X_i = edi0 + 5*i.
  edi0 = 0x12=18 set at 0x14fe8 on the count path; the 0x2fb38 text call
  PRESERVES edi (pushes edi @0x2fde? — verified edi untouched in 0x2fb38's
  body: edi is callee-saved and restored 0x2fdba.. pop sequence) so pip x0 =
  18 DESCRIPTOR-RELATIVE. 0x53e58 args FINAL: (eax=surface desc, edx=lib,
  ecx=X, ebx=REC INDEX, stack1=Y, stack2=race dword).
  => SHIPCOLUMN PIPS: shipicon.shp REC 0 (7x6, bbox 0,0,6,5), Y = 17 CONST,
     X = 18 + 5*i desc-relative, TRANSLATED blit 0x5cf96 through the 4-byte
     race ramp: template[0x7d37e][16..19] = (4*c+19)-3..(4*c+19) where
     c = byte[0x12e18+494*race]; race 0 c=0 -> map n -> n on {16..19}.
  RACEFLAG PIP (0x53dd8): REC 4 of raceflag.shp, X=2, Y=4 desc-relative,
     SAME ramp law. (t8 F23 '4-px strip, x built inside' corrected: X and Y
     are CONSTANT call args, not computed.)
0x5cf96 DEST LAW (byte-exact 0x5cfa3..0x5d06c): dest = (X + desc.clipx0 +
rec.L, Y + desc.clipy0 + rec.T); clip = desc[+4]/[+8] clamped >=0,
[+0xc]/[+0x10] clamped <= dim-1; recptr = rec_table[lib + 8 + 8*idx] + lib;
rec header L,T at +8/+0xc. THE SHIP BLIT 0x5cf96 args at 0x14dfc:
(surface [F+0x78], lib, rec=[rec+0xa7]>>24, X=[F+0x40], Y=[F+0x44]) where
[F+0x40]/[F+0x44] = the 0x2fed0 centering out-pair — THE PIPS AND THE SHIP
SHARE THE SAME DESCRIPTOR, so pip screen pos = ship_dest + (18 - rec.L_ship
- clipx0_corr...) — IN PRACTICE: pip_abs = (desc.clipx0 + 18 + 5i + 0,
desc.clipy0 + 17 + 0) since rec0.L=T=0; ship dest abs = (clipx0 + X_ship +
rec.L, clipy0 + Y_ship + rec.T).

## F4 [measured witness fit, dbg-tSYSSCR9gA-a1/79_crell_after.png] — PIP
## COLUMN GEOMETRY PINNED. shipicon rec0 (8x7 rect(0,0,7,6), indices
## {16,17,19} ONLY — the sprite IS the green-ramp glyph) matches the witness
## at CONTENT ORIGIN (492,328) 28/29 exact indices (0.824; the miss is the
## 1-px composite edge t9I F4(c) documented). The t9I F4(c) 'pip column
## x599..615' was a TEXT column misattribution (dump x590..625 = repeating
## 8-row text glyphs); THE REAL PIP COLUMN IS x492..499 y328..334.
LAW (F2) vs witness: flag (raceflag rec4, X=desc.clipx0+race, Y=clipy0+2)
and pip i (X=clipx0+18+5i, Y=clipy0+17) share desc [esp+0x78]; invariant
DELTA pip0-flag = (18,15) EXACT. Witness icon (492,328) => desc origin
(474,311) => flag predicted (474,313) (fit check running). SHIP blit uses a
DIFFERENT desc ([esp+0x88], 0x2fed0 centering) — ship content dest (471,320)
=> port-relevant deltas: FLAG at ship_content + (3,-7), PIP i at
ship_content + (21+5i, +8), VALID for the witness state (desc-pair delta
witness-pinned, single row; pitch/ramp/glyph/count are LAW).

## F5 [measured capstone BYTE-TRACE 0x53e58 prologue/epilogue, CORRECTS F2]
## — THE TRUE ARG SLOT MAP. Frame at callee entry E: [E]=ret, [E+4]=LAST
## pushed, [E+8]=first pushed. Prologue 3 push + sub esp,4 -> esp=E-16.
##  - ramp race read [esp+0x16] sar16 = [E+6] = HIGH HALF of [E+4].
##  - REC passed to 0x5cf96 = ebx SAVED at 0x53e62 (entry ebx, survives via
##    local [esp] -> 0x53ec7 mov ecx,[esp+8] -> 3rd push), NOT the stack arg.
##  - Y = 0x53ec1 mov ebx,[esp+0x14] (esp=E-16 after add esp,4) = [E+4] =
##    LAST-PUSHED dword.
## CALLERS (byte-exact):
##  SHIP COLUMN 0x14fba: eax=surface[esp+0x78], edx=shipicon lib, ecx=edi=X,
##    ebx=0 -> REC 0; pushes (race, 0x11) -> Y=[E+4]=17, ramp high-half=0 ->
##    c=byte[0x12e18]=0 -> ramp {16,17,18,19} IDENTITY. 'rec 0x11' WAS THE Y.
##  RACEFLAG 0x53dd8(0x14f4c: edx=2, ebx=4 DEAD, ecx=race): pushes (race,
##    edx=lib-id-word 32) -> Y=[E+4]=32; ramp high half = 0 -> SAME identity
##    ramp; entry ebx = byte[0x12e17+494*race] = T17[race] (0x53e43) ->
##    REC = T17[race] = 19 FOR RACE 0 (raceflag.shp has 21 recs — ONE FLAG
##    PER RACE, indexed by the T17 table; the t8 F23 'REC 4, Y=2' reading is
##    DEAD — ebx=4 is a dead arg, overwritten before the blit).
##  0x5cf96 arg map (push order 0x53ec5..): (surface, lib, REC, X, Y).
## RAMP TEMPLATE (0x53e97..0x53ea9, template ds:0x7d37e installed by 0x5cf77):
## buf[19-i] = (4c+19)-i, i=0..3 -> c=0: buf[16..19]={16,17,18,19} IDENTITY;
## all other template bytes = ambient ds:0x7d37e (witness shows 0xf2->0xf2
## identity too). PIP COLOUR LAW = IDENTITY for race 0 at BOTH pip sites.

## F6 [measured witness dbg-tSYSSCR9gA-a1/79_crell_after.png] — PIP COLUMN +
## OWNER FLAG LOCATED AND FITTED. Raw index dump x468..504 y305..345 shows:
## (A) THE OWNER FLAG GLYPH at (477,315): 17x25 pattern of {19,242,16..18} =
##     raceflag REC 19 (T17[0]) under the identity template, fit running F7.
## (B) THE SHIPCOLUMN: shipicon rec0 (8x7 diamond, indices {16,17,19} ONLY)
##     fits at (492,328) 28/34 = 0.824, pitch scan x=482..511: NEXT PITCH
##     POSITION x=497 FITS 0.000 -> COUNT = 1 IN THE WITNESS (rec33 age
##     100..199 days per the clamp law — save check F8). Delta icon-flag =
##     (492-477, 328-315) = (15, 13); LAW delta = (18-2, 17-32) - (L,T)diff:
##     consistent iff rec19 rect (L,T) = (1,-28) — F7 checks the FILE.
## (C) t9I F4(c) 'pip column x599..615' = TEXT COLUMN MISATTRIBUTION (dump
##     shows 8-row repeating text glyphs 97..110 there); the REAL pip column
##     is x492..499 y328..334 INSIDE the t9I-masked 'race-pip strip' region.
## (D) y342..345 x478.. shows a SECOND pip-row family (indices 115..122 =
##     shipicon rec1/rec2 index band) at pitch ~8 — NEXT ROW's chrome band,
##     NOT this row's pips (row pitch 84; y342 = row-1 territory of the
##     post-scroll composite; named, not modelled).

## F7 [MEASURED, THE FIT BAR] — OWNER FLAG + PIP COLUMN FIT THE LAW EXACTLY.
raceflag.shp REC 19 (T17[race0]=19; rect (0,0,14,24) 15x25, indices
{0x13,0xf2,0x10..0x13}) fit vs 79_crell_after.png: 375/375 = 1.000 AT
(477,315), next candidates 0.699 — DECISIVE. Template = IDENTITY for race 0
(confirmed: glyph 0x13/0xf2 pixels observed as 19/242 UNTRANSLATED).
shipicon rec0 fit 28/34 = 0.824 at (492,328) (next 0.294; misses = the
t9I F4(c) 1-px composite band region y>=333 overlap — the grab is a
post-scroll composite; geometry is settled by the flag's 1.000).
LAW->WITNESS DELTAS (both EXACT): desc origin D=(474,311) (= flagX-2,
flagY-4 = iconX-18, iconY-17); vs the t9H FITTED ship-content dest
(471,320): FLAG = ship_dest + (6,-5), PIP i = ship_dest + (21+5i, +8).
COUNT IN WITNESS = 1 (icon fit at x=492, next pitch x=497 = 0.000) —
consistent with the clamp((turn-[rec+0x52])/100,0,10) age count for rec33
(save read check F8). OWNER FLAG = raceflag rec T17[race] at fixed offset
(+6,-5) from the ship dest; PIP COLUMN = shipicon rec0 at (+21,+8) pitch 5,
count = ship-age-in-centuries clamp 10. RACE COLOURING: the ramp writes
buf[16..19] = 4c+19-k; the vendor's race arg NEVER reaches c at these two
sites (byte-high-half straddle reads 0 — F5), so for ALL races the pip/flag
ramp band is {16..19} IDENTITY: the flag glyph's 0x10..0x13 pixels are
NEVER race-tinted (vendor quirk, MEASURED: race-0 witness identical bytes;
non-race-0 unverified but the code path is race-independent BY THE STRADDLE
— the straddle reads [E+6] = high half of the last push which is the
constant Y at both sites).

## F8 [MEASURED, save read] — THE COUNT LAW PREDICTS THE WITNESS EXACTLY.
dbg-tSYSSCR9gA-a1 save/60.sav (H=136): turn u16@0x254e10 = 1086; ship table
ds:0x3a095 stride 0x162 (F49 law re-confirmed: rec33 sysptr 0x256945 = Crell,
owner race 0); [rec33+0x52] = 970 (u16, birth day); age = 1086-970 = 116;
clamp(116//100, 0, 10) = 1 — THE WITNESS SHOWS EXACTLY ONE PIP AT x=492 AND
ZERO AT THE NEXT PITCH SLOT x=497 (fit 0.824 / 0.000). THE COUNT LAW
clamp((turn - [rec+0x52])/100, 0, 10) IS THE PIP COUNT, WITNESSED.

## F9 [MEASURED, THE COMPLETE R3 LAW] — RACEFLAG REC = T17[race], DESC-pair
## DELTAS, AND THE TEMPLATE STACKING. Re-trace of 0x53dd8 (byte-exact):
## entry (eax=surface, edx=2, ebx=4 DEAD, ecx=race); pushes (ecx=race, edx=2)
## so [E+4]=2 -> Y=2 (0x53ec1 read), ramp straddle [E+6]=high half of 2 = 0 ->
## c=0 IDENTITY ramp; ebx = byte[0x12e17+494*race] = T17[race] (0x53e43,
## SAVED before the c-recompute overwrites it — 0x53de2 saved the DEAD 4,
## 0x53e43 OVERWRITES bl, and 0x53e58 saves the POST-overwrite ebx) ->
## raceflag.shp REC = T17[race] = 19 FOR RACE 0. WITNESS: raceflag rec19
## (15x25, indices {13,f2,10..13}) fits 79_crell_after.png 375/375 = 1.000 AT
## (477,315), next candidate 0.699 — OWNER FLAG = raceflag rec T17[race] at
## DESC_A + (2,2), desc_A = fn arg [esp+0x78] origin (475,313) for the
## witness row. SHIP PIPS use desc_B [esp+0x80] (0x14fce): origin (474,311),
## pip i content origin = desc_B + (18+5i, 17); witness icon (492,328) EXACT.
## desc_A = desc_B + (1,2). SHIP BLIT uses a THIRD desc [esp+0x88] whose
## 0x2fed0 centering put content at (471,320). PORT DELTAS (witness-pinned,
## row-2 single data point, row-invariance ASSUMED+named): FLAG = shipDest +
## (4,-7); PIP i = shipDest + (21 + 5i, +8).
## TEMPLATE STACKING: the pip/flag blit 0x53e58 installs the ramp TEMPLATE
## (buf[16..19] = {16,17,18,19} identity for c=0) OVER the ambient ds:0x8308
## that the SHIP BLIT just installed (block +0x600) — only bytes 16..19
## change; all other indices keep the block translation. Witness confirms:
## flag src {13,f2} observed {19,242} = block600 acts IDENTITY on them
## (block600[19]=19, block600[242]=242 — check teamblock_law.h) and pip src
## {16,17,19} is forced identity by the ramp. PORT: draw flag+pips through
## blitShapeIndexed(block600) iff block600[16..19]==identity AND
## block600[242]==242 (verify; else apply the ramp override explicitly).
## COUNT LAW WITNESSED (F8): clamp((turn-[rec+0x52])/100,0,10); witness
## turn 1086, rec33 +0x52=970 -> 1 pip at x=492, pitch slot 497 EMPTY (0.000).
## RACE-FLAG ON PLANET ROWS: the sphere arm 0x14c97 calls the SAME helper
## (ecx=byte[pl+0x57] owner) -> planet rows draw raceflag T17[owner] at THEIR
## desc_A+(2,2) too (t8 rows: port currently draws NO flag — named gap,
## out of R3 scope; t8 witness asserted sphere px only).

## F10 [MEASURED save 60.sav + teamblock_law.h] — THE TRANSLATION STATE AT
## PIP PAINT TIME IS IDENTITY. save/60.sav (H=136): ds:0x8308 (the ACTIVE
## installed table) = 256/256 IDENTITY bytes ([16..19]={16,17,18,19},
## [242]=242); the TEMPLATE buffer ds:0x7d37e at save time holds pointer
## garbage (bytes 16..19 = 218,1,0,0) — the save snapshot caught a NON-paint
## moment; the pip/flag paint sequence (install 0x5cf77 then blit 0x5cf96)
## ran with an AMBIENT IDENTITY template. WITNESS CONFIRMS: raceflag rec19
## observed 242->242 and 19->19 (identity), while block600 maps 242->196 and
## 16..19->{16,16,16,17} — IF block600 were ambient at pip time the flag
## chrome would read 196; it reads 242. => THE PORT DRAWS flag+pips RAW
## (identity), and the ramp {16..19} is IDENTITY for c=0, so the pips render
## IDENTICALLY raw or block-translated (srcs are {16,17,19} only) — the flag
## is where ambient matters, and the witness says identity. Residual: the
## FULL template bytes 20..255 are only witnessed as identity at the 19
## observed indices (13/19/f2 + pip 16/17/19); the t9I block600 fit masked
## this region — named, non-gating.

## F10b [MEASURED save 60.sav — TEMPLATE QUESTION CLOSED] ds:0x7d37e is a
## POINTER (u32 = 0x19d56c); the 256 B at that pointer are 256/256 IDENTITY
## ([16..19]={16,17,18,19}, [242]=242, zero non-identity bytes). So the
## pip/flag ramp TEMPLATE is the identity table and the c=0 ramp write
## buf[16..19]={16..19} PRESERVES identity — the pip/flag blits paint RAW
## (identity translation), exactly matching the witness (flag 13->19? NO:
## flag src 0x13=19 observed 19, f2=242 observed 242 — RAW). The ship blit's
## block600 install is OVERWRITTEN by the identity template before the
## flag/pip paints (0x53e58 installs at every call) — PAINT ORDER: ship
## (block600) -> flag (identity) -> pips (identity), and the pip/flag pixels
## are NOT block-translated. PORT: draw flag+pips RAW (blitShape), ship
## through blitShapeIndexed — EXACTLY the vendor sequence.
## CORRECTED WITNESS DELTAS (F9 typo fix): ship content dest (471,320);
## FLAG raceflag-rec19 at (477,315) = shipDest + (+6,-5);
## PIP i at (492+5i,328) = shipDest + (+21+5i, +8). Desc origins: flag desc_A
## (475,313), pip desc_B (474,311); all three descs are per-row caller args so
## the deltas are ROW-INVARIANT ASSUMED (witness = one row; named residual).

## F11 [MEASURED, THE DECISIVE FIT] — OWNER-FLAG AND PIP ANCHORS ARE
## ROW-PARAMETRIC AND EXACT. raceflag rec19 (T17[race0]; ALL 21 raceflag recs
## rect (0,0,14,24)) fit vs 79_crell_after.png at x=477: row 0 (477,147)
## 1.000 (375/375), row 1 (477,231) 1.000, row 2 (477,315) 1.000, next
## candidate 0.699 EVERYWHERE. => OWNER FLAG = raceflag rec T17[owner] at
## (477, 147+84*row) = the NAME-BAND origin, drawn on EVERY ROW (planet rows
## via the sphere arm 0x14c97 call, ship row via 0x14f30 — SAME helper, same
## desc+(2,2)); identity template (F10b) = RAW paint. PIP COLUMN: shipicon
## rec0 fit 0.82 at (492, 328) row 2 ONLY (rows 0/1/2 y-offsets all 0.000
## except row 2) => pip0 = (492, 160+84*row), pitch 5 (x=497 fit 0.000 ->
## COUNT=1 for the witness ship, EXACTLY clamp((1086-970)/100,0,10)=1 from
## the 0x4a96c AGE LAW). PIP/FLAG DELTAS: pip0 = flag + (15,13); flag =
## ship-content-dest + (6,-5) at the witness row. RACEFLAG REC INDEX LAW:
## 0x53dd8 ebx = byte[0x12e17+494*race] = T17 (the SAME table the team-block
## selector uses); T18 = byte[0x12e18+494r] = the ramp colour byte (0 for
## race 0; census 21 races x 60 saves: T17 UNANIMOUS [19,2,11,0,9,255,255,0,
## 0,38,255,254,0,0,37,1,205,0,0,0,0], T18 varies by RUN at races 4/11 —
## ramp colour byte NOT STABLE, but c=0 at BOTH pip call sites by the
## high-half straddle (F5), so ramp identity holds regardless).

## F12 [MEASURED BYTE-TRACE, ABI FINAL] — 0x53e58 ARG MAP DERIVED FROM THE
## PROLOGUE (the F2 push-order reading is SUPERSEDED). Prologue: 3 push +
## sub esp,4 -> at entry E: arg1=[E+4] (LAST push), arg2=[E+8]. Ramp race
## read [esp+0x16] = [E+6] = HIGH HALF OF ARG1. Blit args built at
## 0x53eb2..0x53ece: push template; push ebx(=entry ebx = REC INDEX);
## push esi(=entry ecx = X); push [esp+8] (=saved ebx = REC — ecx arg of
## 0x5cf96 = [E-16] = the SAVED ebx = REC ✓); push ebp(=lib); push
## edi(=surface); call 0x5cf96(surface, lib, REC, X, Y) with Y = [esp+0x14]
## after the install-add = [E+4] = ARG1. => 0x53e58(surface, lib, X=ecx,
## REC=ebx, Y=arg1, arg2=IGNORED-race-intent). RACEFLAG CALLER (0x53dd8,
## entry edx=2 ebx=4 ecx=owner): pushes (race, 4) -> arg1=4 -> Y=4, X=2,
## REC=T17[owner] (bl set 0x53e43 AFTER the dead ebx save); ramp c = high(4)
## = 0 IDENTITY. SHIP-COLUMN CALLER (0x14fba): ebx=0 REC 0, pushes (race,
## 0x11) -> arg1=0x11 -> Y=17, X=edi=18+5i; ramp c = high(0x11) = 0 IDENTITY.
## THE 'race' ARGUMENTS ARE DEAD AT BOTH SITES (the callee reads arg1's high
## half, callers pass constants there) — THE PIP/FLAG RAMP IS IDENTITY FOR
## EVERY RACE BY CONSTRUCTION, not just race 0. WITNESS CONFIRMS (F11):
## raceflag rec19 painted RAW (13->19, f2->242 observed as 19/242 — the
## TEMPLATE at [0x7d37e] deref = 256/256 IDENTITY in save 60.sav, F10b).

## F13 [MEASURED, PORT PLAN] — WITNESS-ANCHORED SCREEN LAW (79_crell_after,
## rows 0/1/2 all fit): OWNER FLAG raceflag rec T17[owner] at (477,
## 147+84*row) — 1.000 (375/375) at rows 0 (477,147), 1 (477,231), 2
## (477,315), next candidate 0.699 — FLAGS ARE ON PLANET ROWS TOO (rows 0/1
## are Crell I/II PLANET rows; sphere arm 0x14c97 calls the SAME flag helper,
## gate [pl+0x57]!=0xff = has-owner). PIP COLUMN shipicon rec0 at (492,
## 160+84*row) pitch 5 — 0.824 at row 2 ONLY, all other rows 0.000 (pip is
## SHIP-ROW ONLY, gate [esp+0x50]==-1 own). PAINT ORDER (byte-verified):
## art -> flag -> name text -> pips (ship arm 0x14f00/0x14f30/0x14f7c/0x14fba;
## planet arm 0x14c70/0x14c97/0x14cf8). NAME TEXT X CORRECTION: vendor name
## text first column = x494 rows 0/1 (flag occupies 477..491; port drew text
## at 477 = the t8 band-start mis-attribution; y law 147+84i unchanged).
## ALL PIP/FLAG PAINTS ARE IDENTITY-TEMPLATE (F5 straddle + F10b template
## deref 256/256 identity) = RAW blitShape in the port. COUNT =
## clamp((turn - birth)/100, 0, 10) (0x4a96c idiv 100; witness age 116 -> 1
## pip, pitch slot 2 empty 0.000). PORT: ShipInTransit.birthTurn (vendor
## [rec+0x52] analogue, set at launch site campaign.cpp:1885 = turn_),
## sysview.h sysShipPipCount + anchors kSysShipFlagX=477/
## kSysShipPipX0=492/pitch 5/cap 10/flagY=nameY/pipY=nameY+13, ui.cpp loads
## shipicon.shp (12 recs, rec0 8x7 indices {16,17,19}) + draws flag rec
## sysShipT17(race) (guard <count; T17 255/254/205 non-human slots skip =
## named residual) then pips; name text 477->494 (witness rows 0/1 first
## text column 494, flag rect 477..491 — t8 x-law correction, y unchanged).
## WITNESS/PIN UPDATES REQUIRED: t8 pin txt.draw 477->494 statement; t9h/t9i
## witnesses mask the flag rect (477..491, y band..+24) + pip rect from the
## ship-art px check (vendor paints them AFTER the blit — t9I masked the same
## regions as post-blit painters) and the row-0 empty-name band check moves to
## x>=492.
