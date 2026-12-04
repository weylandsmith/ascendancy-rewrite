# tSYSSCR-22 WIP — 0x44290 specnum-change param-load hook (disasm-only) — LANDED to income-law.md S-TSYSSCR22

Source: work/r331_disasm.txt lines 57191-57427 (fn 0x44290..0x44631, ret 0x44631).
Call site: 0x3e6d7 (inside writer 0x3e6bc). Sole caller of 0x44290 in the whole
image (grep `call 0x44290` -> 1 hit).

## W1 — WRITER 0x3e6bc (the row writer, called ONLY from roster-draw tail 0x22fa6)
```
3e6bc: push ecx; mov ecx,eax; call 0x3e648          ; per-row RESET helper (W3)
3e6c6: mov [ecx],dl                                  ; row+0 = owner index (tSYSSCR-19 writer confirmed)
3e6cb: mov al,[ecx+1]                                ; old row+1
3e6ce: cmp eax,edx (edx=sxext bx)
3e6d0: je  0x3e6dc                                   ; NO CHANGE -> skip hook
3e6d4: mov [ecx+1],bl                                ; row+1 = new specnum
3e6d7: call 0x44290                                  ; THE PARAM-LOAD HOOK (eax = row ptr)
3e6dc: pop ecx; ret
```
Roster-draw tail context (0x22f6c..0x22fa6, the tSYSSCR-20 law loop): ecx is the
owner index; ecx==0 leg (0x22f8d) takes bl=[esp+0x10]=player spec NO DRAW and
STILL calls the writer 0x22fa6 -> THE HOOK FIRES FOR ROW 0 TOO (player row gets
its RACE%02d.DIP params loaded by the same hook).

## W2 — HOOK BODY 0x44290 (esi = row ptr = 0x12e16 + 0x1ee*row) WRITE SET (exhaustive, mechanical census of lines 57191..57427)
1. 0x4429f al = [esi+1] (NEW specnum); push al; push 0x21f0 (format, pool-relative
   per OQ-004 law; diplomacy.md S8 t13 decoded the pool: RACE%02d.DIP family,
   "%s %d" strings at pool 0x2216..0x22b5); call 0x76c79 (sprintf-style, 0x79345,
   buffer 0x620b6). Pre-stores ds:0x74734/0x74738/0x7473c = -10 (parser sentinels).
2. 0x442d8 call 0x206c0 (open file); NULL -> error box (ebx=0x55, edx=0x21fd,
   0x2a428) then CONTINUES (parse of invalid handle yields zeros; +0x19d still written).
3. PARAMETER LOADS via 0x77fe1 (token/format parse; tokens 0x2216..0x22a3 + pool
   "%s %d" 0x84de1..0x84e65), field order and monotonic guards IDENTICAL to the
   t13 DIPVALUES positional map (diplomacy.md S8):
   +0x1c9 DECLARE_WAR (guard >prev else err 0x64@0x2222)
   +0x1cb ACCEPT_PEACE  (> +0x1c9, err 0x64)
   +0x1cd PROPOSE_PEACE (> +0x1cb, err 0x68@0x2237)
   +0x1cf BREAK_ALLIANCE(> +0x1cd, err 0x6c@0x224c)
   +0x1d1 ACCEPT_ALLIANCE(> +0x1cf, err 0x70@0x2261)
   +0x1d3 PROPOSE_ALLIANCE(> +0x1d1, err 0x74@0x2276)
   +0x1d5 START_ATTITUDE (no guard)
   +0x1b0 SHIP_PATIENCE
   +0x1d7 BIO_PERIOD, +0x1d9 BIO_MAXPOSITVE, +0x1db BIO_MAXNEGATIVE
   +0x1dd/+0x1e1/+0x1e5 floats BIO_SIN_X/HALF/TWICE (fild/fstp)
   +0x1c7 NEG_PLAYER_TURNS
4. 0x4460c: al=[esi+1]; mov BYTE [esi+0x19d],al   ; ABILITY BYTE MIRROR — THE
   sole writer of +0x19d in the whole image (census: 1 write site, 0x4460f).
   THIS IS THE STATIC EXPLANATION OF THE tSYSSCR-19 IDENTITY row+1==+0x19d.
5. 0x44617: mov DWORD [esi+0x19e],0               ; dword after ability byte zeroed.
6. 0x44621: call 0x773be (close file). ret.
NO writes to colours, names, home, relation state, or attitudes. Write set =
14 param fields + ability mirror + 0x19e zero + 3 parser sentinels ONLY.

## W3 — RESET HELPER 0x3e648 (called by 0x3e6bc BEFORE the row+0 write, and by
row-table init 0x3e5e0 loop over 20 entries from ds:0x74590 stride 0x14):
+0x1aa=18, +0x1ac=22, +0x1ae=0, +0x19b=0, +0x1d9=0, +0x1db=0, +0x1e9=0xe
(DA_NoDipAction init), +0x1ea=0, loop 7x: byte[+0x1c0..+0x1c6]=0 (relation
states), word[+0x1b2..+0x1b8]=0 (attitude cells), dword[+0x3]=0. The hook then
overwrites +0x1d9/+0x1db from the dip file.

## W4 — MID-GAME row+1 CHANGE QUESTION: ANSWERED NEGATIVE (both ways)
STATIC: writers of row+1 = (a) 0x3e6d4 inside the roster-draw writer 0x3e6bc
(sole caller 0x22fa6, the tSYSSCR-20 draw tail — setup chain 0x2142e/0x214b0/
0x24f8f/0x52cb6/0x52dfe->0x226e4->0x22ce4), (b) ONE direct immediate write
0x52ccc `mov BYTE ds:0x12e17,dl` with dl=0 (xor dl,dl at 0x52cbb, right after
call 0x226e4 at 0x52cb6; it also zeroes ds:0x7458e player-species — a
setup-path default-species force of ROW 0 ONLY). No other immediate-address
write of 0x12e17 exists in the 140902-line image.
MEASURED (corpus sweep, this iteration, 28 lineages / 558 saves): consecutive-
save comparison of the row triples (row+0 owner, row+1 specnum, +0x19d ability)
for owners 0..n-1: CHANGES ACROSS SAVES = 0/530 comparisons. row+1 is FROZEN
after setup in every banked lineage. (A naive first pass counted 35 "changed"
purely from owner-count growth changing the compared row-set; length-guarded
comparison = 0.)
=> THE HOOK FIRES AT SETUP ONLY. The port's setup-time roster-ordered dip load
   (tSYSSCR-21) covers 100% of firing occasions. NO mid-game divergence candidate.

## W5 — PORT COVERAGE AUDIT (does tSYSSCR-21 cover every field the hook writes?)
- 15 DIPVALUES fields -> port DipFile.values (15 keys, diplomacy.h:19-27) loaded
  per owner IN ROSTER ORDER at setup (main.cpp:314-321 loop). COVERED.
- ability mirror +0x19d -> port abilities[] vector, same roster-ordered loop.
  COVERED (tSYSSCR-21).
- +0x19e zero, parser sentinels: no port-side field, no consumer. N/A.
- reset helper fields (relation/attitude zero-init): port ctor zeroes
  dipState_/war_/contacted_ equivalently. COVERED by construction.
- RESIDUE (named, non-blocking): the vendor loads dip params for ROW 0 (player)
  too (W1 hook-fires-for-row-0). The port loads dip files for owners 1..N only
  (aiDip_[owner-1]); every port-side DIPVALUES consumer reads owner>=1 cells
  (dipState_ is AI->player, gap-row-12 residue banked t204 D2 / t280), so there
  is NO port-side field the vendor re-initialises at change time that the port
  sets only once. The player-row DIPVALUES fields exist vendor-side but feed
  only the AI->AI/pair-cell paths the port does not model (banked gap).
- tSYSSCR-19 exception (r1ad-20261011-102543 row2 +1=5 vs +0x19d=16, stable):
  the hook makes +0x19d := row+1 unconditionally at every fire, and is the SOLE
  +0x19d writer, so the static writer set predicts 150/150. The exception is
  NOT explained by the hook (would need a row+1 write bypassing it; none found
  statically, none observed across saves). Stays a banked stable exception.

## W6 — SIBLING 0x441e8 (called 0x25a14, 0x26144): scenario ROW SAVE/LOAD
rep movs 0x7b dwords + 1 word = 0x1ee bytes (the row stride) to/from file via
0x20b44/0x20c48, with 0x3e5e0 name-array refresh (ds:0x74590, 20 entries stride
0x14) and +0x7 home-star-pointer fixup (star table 0x13bc5 + (idx*31)*32...
0x44227-0x44246). Save-format law, NOT a gameplay law; no port delta (the port
has its own save format). Banked here for completeness.
