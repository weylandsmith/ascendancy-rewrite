# tSYSSCR-10 — S2 HEADER OWNER EMBLEM CLOSED BY MEASUREMENT (OQ-SYSSCR seam S2)

Task: STATE.md NEXT tSYSSCR-10. The t4-F8 premise ("slot/table globals are
runtime fixups = ZERO in the restored image, so a static census CANNOT close
S2") is the one t9i refuted. Offline attack only, no capture. RESULT: the
header emblem is the OWNER-RACE raceflag glyph drawn by fn 0x16420 ITSELF
(call 0x16672 -> helper 0x53dd8 -> 0x53e58 -> translated blit 0x5cf96), at
dest (615,10), record raceflag.shp rec T17[owner], through the team ramp
TABLE[0x10..0x13] = (c-3..c), c = 0x13+4*T18[owner]. Witness fit 375/375
EXACT at the law dest. The t4 chase (blob emblem loop 0x28264) was the WRONG
path — consistent with the t5 armed-zero there.

## F1 — THE HEADER PAINTER HAS AN EMBLEM BLIT (fn 0x16420 msg-0x1c01)

The header window proc fn 0x16420 (t7b: fill 0x1646a -> backdrop 0x1650e ->
SUN 0x165b3) CONTINUES past the sun into an owner-emblem + text tail
(capstone work/ascend_restored.bin, hexdump-verified 0x165b8..0x16677):

```
0x165b8  edx = 0xf3                       ; DEFAULT name ink = WHITE
0x165bd  ebx = -1                         ; OWNER SLOT DEFAULT
0x165c2  cx  = word [0x13b98]             ; race count
0x165ce  word[esp+0x68] = 0xf3 ; word[esp+0x64] = -1   (rect-block fields)
loop 0x165ee/0x165df over race idx ax (count cx):
  0x165fd  skip race if [0x12e19 + 0x1ee*ax] == -1        ; absent race
  0x16606  cl = byte[[DAT_43504] + 0x14]                  ; STAR owner OR-mask
  0x16609  break to 0x16633 if cl == 0                    ; unowned star
  0x1660d  edx = 1 << cl                                  ; THE OWNER'S BIT
  0x1661c  ecx = cl | edx
  0x1661e  if ecx == edx  -> ACCEPT cl (SOLE owner, mask == its own bit)
  0x16622  else if race-rec-ptr [0x12e1d+0x1ee*ax] != DAT_43504 -> next race
  0x1662a  if !(cl & (1<<ax)) -> next race
  0x1662e  word[esp+0x64] = ax ; ACCEPT (co-owner race whose record == star)
0x16633  edx = sar16(word[esp+0x64]) ; cmp -1 ; je 0x16677  ; NO OWNER -> NO EMBLEM
0x1663f  ecx = ACCEPTED idx (ax)
0x16650  al = byte[0x12e18 + 2*(489*idx)]     ; T18 TEAM COLOUR (t9M law)
0x16657  eax = (eax<<2) + 0x13                ; ink = 0x13 + 4*T18[idx]
0x16669  word[esp+0x68] = ink                 ; NAME INK OVERRIDE
0x1666e  eax = &rect_block(esp+0x3c)  edx = 0x8d (X)  ecx = 0
0x16672  call 0x53dd8                           ; THE HEADER EMBLEM BLIT (ebx=3=Y)
```

NOTE 0x1660d..0x16618 read carefully: cl first holds the owner mask
(0x16606), is saved to edi (0x16612), then ecx := ax = LOOP INDEX and
`shl edx,cl` = 1<<race_idx. Accept test 0x1661e: (mask | (1<<idx)) ==
(1<<idx) i.e. mask is EXACTLY the single bit idx (sole owner); else the
co-owner branch requires race-rec-ptr == star AND mask & (1<<idx).

So the header emblem = THE OWNER RACE'S FLAG GLYPH from the SAME helper the
list rows use (t9J raceflag 0x53dd8), coloured by the SAME team ramp
0x13+4*T18[race] (t9M), NOT by the 0x28264 blob emblem path t4 chased. The
t5 armed-zero at 0x2837d is CONSISTENT (different path, never taken).

rect block (esp+0x3c) = 5x movsd COPY of [ebp+4] (window rect) at 0x16541
overwritten by 0x1656f..0x16580 = {ptr [ebp+4], 474, 7, 632, 37} = the
kTurnCount chrome rect (mapchrome.h); word[esp+0x64]=owner idx,
word[esp+0x68]=ink are the same block's +0x28/+0x2c.

## F2 — HELPER CHAIN 0x53dd8 -> 0x53e58 (FULLY READ, capstone this session)

0x53dd8(eax=rect, edx=X, ecx=race, ebx=Y): lib record = 0x1fc34(libmgr
0x9f10c, recidx = word[ds:0x6fd84]) — THE SAME raceflag.shp lib slot t9J
cited for the ROW flags ([0x6fd84] = slot 32, t427); race guard cx <
word[0x13b98] (race count); ebx := T17[race] = byte[0x12e17 + 494*race]
(0x53e43; the RECORD INDEX, t9J's T17 law re-used); pushes (race, Y) ->
0x53e58(eax=rect, edx=record, ecx=X, ebx=T17[race], stack Y).

0x53e58 (0x53e67..0x53ed3): RAMP INSTALL then TRANSLATED BLIT:
  race  = sar16(stack arg) (t9J's reading CONFIRMED);
  c     = 0x13 + 4*T18[race]   (T18 = byte[0x12e18 + 494*race], t9M law);
  loop a=0..3: TABLE[0x13 - a] = c - a   (table ptr = [ds:0x7d37e]) — the
    loop counter clobbers ebx at 0x53eaa so the INDEX is 0x13-a, not 0x13-c+a;
  call 0x5cf77(table) INSTALL (memcpy 256 B to ds:0x8308, t9J law);
  call 0x5cf96 TRANSLATED blit (screen := TABLE[src]).
FOR RACE 0 (T18=0): c=0x13 -> TABLE[0x10..0x13] = 16,17,18,19 = IDENTITY on
the glyph's indices 16..19; the raceflag record's own palette indices ARE
{16,17,18,19,242} so race 0 draws RAW; other races shift the ramp.

## F3 — HELPER CALL ABI + BLIT DEST LAW

0x5cf96 args (rect, record, T17-slot, X, Y): destx = clipx0 + [ebp+0x14] =
clipx0 + X, desty = clipy0 + [ebp+0x18] = clipy0 + Y (0x5d02b/0x5d034; the
record bbox is NOT added for this arg shape — the flag records carry L=T=0,
bbox-diff dims 15x25, so bbox addition is a no-op here anyway).
HEADER CALL ARGS: rect = header block {474,7,632,37}, X = 0x8d = 141,
Y = 3 => DEST SCREEN = (474+141, 7+3) = (615, 10).
t9J's row-flag pair re-read: the row call passes X=2 Y=4 -> row dest =
row-rect(475,143)+... consistent with his empirical (477, 147+84r).

## F4 — WITNESS FIT 375/375 EXACT (scripts/tSYSSCR10_flagfit.py)

raceflag.shp rec19 (T17[race0]=19; 15x25, bbox L0 T0, src index hist
{16:7, 17:21, 18:25, 19:131, 242:191}) through the race-0 IDENTITY ramp fits
the Crell witness header glyph (dbg-tSYSSCR9gA-a1 79_crell_after.png)
375/375 non-transparent px EXACT at the law dest (615,10); witness glyph
bbox x615..629 y10..34 = EXACTLY 15x25; sweep max, next best 0.560 at +-1
px (a 1-px shift breaks 177/375). Parser note: the port's shp.cpp parse law
(bbox-diff dims, stream rec+0x18, bbox quad rec-8) gives 21 clean 15x25
records; an ad-hoc dims-at-+0x10 read MISREADS this lib (nested-header trap
— the record header at rec+0 is itself '1.10' magic-like: rec19 starts
31 2e 31 30 15 = the NEXT record's header pattern; use the port law).

## F5 — OWNER LOOP SAVE-VERIFIED (dbg-tSYSSCR9gA-a1 save/60.sav, B=0x1bf4d8)

Star grid ds base 0x13bc5 (linear 0x255bc5) stride 96: Crell k36 name@+0x1c
inline 'Crell', owner OR-mask byte +0x14 = 0x1 = SOLE race 0 -> loop ACCEPTs
race 0 via the sole-owner branch -> emblem rec T17[0]=19 identity ramp —
matches the witness fit EXACTLY. Race table rows (0x12e16 stride 0x1ee):
T17(+1) = {19,2,11,0,9,ff,ff} = sysview.h kT17 verbatim; T18(+2) =
{0,1,6,2,2,0,0}. Port model: Campaign::starOwner(star) == the sole-owner
branch (the port has no co-ownership state; the co-owner branch requires the
race-record-pointer identity the port doesn't model — named seam, unreachable
in the port's owner model).

## F6 — NAME-INK BONUS LAW (same window proc)

0x16677..0x166c4 draws the STAR NAME ([DAT_43504]+0x1c inline name, desc
0x7d3a2) with ink = rect-block word +0x28: DEFAULT 0xf3 WHITE (0x165b8),
OVERWRITTEN at 0x16669 with 0x13+4*T18[owner] ONLY when an owner was found —
the tSYSSCR1-F12 "header name pal19" fit is now DERIVED (owner race 0,
T18=0 -> 19) and the port's always-green name is WRONG for UNOWNED stars
(must be white). Class text 0x16725 (desc 0x7d382) pushes ink 0xf3 ALWAYS =
white (tSYSSCR1 F12 class-white CONFIRMED as law).

## F7 — PORT (this iteration)

sysview.h: kSysHeaderEmblemX/Y (474+141, 7+3), sysHeaderEmblemRec(starOwner)
= sysShipT17(owner) (same T17 table, same lib slot [0x6fd84]), owner<0 -> -1
no draw; sysHeaderNameInk(owner) = pal 0x13+4*T18[owner] else 0xf3.
ui.cpp header block: emblem blitShape(raceflagLib, rec, 615, 10) BEFORE the
name text (vendor order: emblem 0x16672 BEFORE name 0x166c4), name ink via
sysHeaderNameInk. Race-0 identity ramp = raw blit (the port's blitShape);
the AI-team ramp shift is the t9M ineligible seam (T18 run-random).
