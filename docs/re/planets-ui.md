# planets-ui.md — planet-screen paint routine: gauge + population LAWS (t198)

Scope: the PLANETALLOC screen (extracted/ascend00/windows.txt:1485 TYPE 7
NAME PLANETALLOC, WINITEMS 0; five TYPE-29 panels L->R at windows.txt:1535
PLRES / :1552 PLIND / :1569 PLPRO / :1586 PLPOP / :1603 PLBUILD). All asm
from work/ascend_restored.bin (base-0: image addr == file offset). Full
listing banked: work/t198_planwin.asm (objdump -b binary -m i386
0x3aa0a..0x3e342). Method + pitfalls in docs/re/_wip_t198.md.

## 1. WHERE THE PAINTING HAPPENS [verified]
Paint body entry **0x3b96c** (push ebx/ecx/esi/edi/ebp; sub $0x380,%esp;
MOV EBP,EAX = widget ptr; __regparm). Blit sites inside: 0x3b9df, 0x3ba1e,
0x3ba4a, 0x3c0c2, 0x3c13e, 0x3c1ab, 0x3c82d, 0x3cd2e, 0x3cdc2, 0x3ce2c,
0x3ced7 (+0x3dbd5 next function). Every gauge blit obeys the banked S12.1
blit arg law (arg1 = descriptor copy LEA ESI,[EBP+4]; arg2 = cache payload
from FUN_0001fc34(cache 0x9f10c, slot idx); arg3 = u32 selector; arg4/5 =
screen x/y).

STRUCTURAL FACT: the gauge widgets carry SHAPEFRAME -1 and windows.txt has
only SEVEN SHAPEITEM lines (1starmap x4, 3cfgnew x3) — there is NO
windows.txt shape binding for planres/planind/planpro, and the generic
widget pass FUN_00031384 only understands descriptor byte0 types 0/1 with a
FIXED desc+5 selector (shp.md S11.1). Level->record selection is therefore
100% code-side in this routine. [verified]

## 2. THE SELECTOR DISPATCH [verified 0x3cc15..0x3cca6]
```
3cc15  mov 0x47(%eax),%eax        ; key = widget byte +0x47 (SENDPARAM1 area)
3cc18  mov %eax,0x4c(%esp)
3cc1c  cmp $0x4,%eax / je -> key:=3          ; PLPOP-style param -> key 3
3cc30  sar/mov +0x43(%eax)>>16 == 0x33 -> key:=4
3cc73  cmpl $0x2,key / jg -> switch
3cc94  cmp $0x4,key ; ja default
3cc9f  jmp *cs:0x27fe8(,key,4)
```
Switch table content VERIFIED LIVE (the table is RELOCATED at runtime;
image bytes at 0x27fe8 are code — t43-class law): in 41.sav at member
image_off 0x3cb98 the five entries are exactly
[0x3cca7, 0x3cd3b, 0x3cdcf, 0x3ce39, 0x3cefd].
Key semantics fully resolved against windows.txt: the switch byte is the
widget's SENDPARAM1-slot byte (+0x47) with two code-side remaps —
0x3cc1c maps value 4 -> 3 (= PLPOP, whose SENDPARAM1 is 4), and 0x3cc29 maps
ANY widget whose +0x43 dword >>16 (SENDMESSAGE) == 0x33 (=51, i.e. PLBUILD,
whose SENDPARAM1 1 would otherwise fall into the IND-gauge case) -> 4.
Hence: key 0 = PLRES, 1 = PLIND, 2 = PLPRO (SENDPARAM1 0/1/2), 3 = PLPOP
population grid (0x3ce39), 4 = PLBUILD current-project panel (0x3cefd);
key > 4 -> default 0x3d1bc (unreachable).

## 3. LEVEL->RECORD LAW (the gauge compression map) [verified]
Common tail of cases 0/1/2 (verbatim, case 0 at 0x3cca7):
```
66 a1 90 fd 06 00   MOV AX,[0x6fd90]      ; CACHE SLOT INDEX global
8b 15 08 35 04 00  MOV EDX,[0x43508]      ; PL = current planet object ptr
66 8b 42 46        MOV AX,[PL+0x46]       ; LEVEL word (u16)
68 00 00 e8 3f     PUSH 0x3fe80000        ;  ; second half of the double
6a 00              PUSH 0x0               ; 0.75 (f64, hi=0x3fe80000 lo=0)
db 44 24 64        FILDLL level           ; double conversion
call 0x78a90                             ; FUN_00078954 = pow() (decompile:
                                         ;  log2/ABS/exp path; 2 doubles in)
call 0x76e08                             ; x87 ROUND-TO-NEAREST (fldcw $0x1f
                                         ;  + frndint, restores cw) — NOT trunc
db 5c 24 5c        FISTP selector
clamp: test EAX,EAX / jge / ->0 ; cmp $0x14 / jle / ->20
then PUSH 0; PUSH 0; PUSH selector; PUSH slot; PUSH 0x9f10c; CALL FUN_0001fc34;
PUSH payload; PUSH desc+4; CALL FUN_0005caac
```
So, for planet record PL (word fields per income-law.md/income-law census):

| panel | slot global | level field | record index |
|---|---|---|---|
| PLRES (research)      | [0x6fd90] | u16 [PL+0x46] RES | clamp0..20( round( RES **0.75 ) ) |
| PLIND (manufacturing) | [0x6fd92] | u16 [PL+0x44] IND | clamp0..20( round( IND **0.75 ) ) |
| PLPRO (prosperity)    | [0x6fd94] | u16 [PL+0x48] PROS | clamp0..20( PROS ) — identity |

[verified] The exponent constant is the double 0.75 (=3/4), built from the
push pair 0x0 / 0x3fe80000; FUN_00078a90 is the two-double pow trampoline
(FUN_00078954 uses log2/ABS per its decompile); FUN_00076e08 is round-to-
nearest (fldcw trick), so the law ROUNDS, it does not floor.

CORPUS MEASUREMENT [verified, 2900 planet records over the 20-save playcap
corpus, locator law = STATE cells-in-{7,11,23,45,73} AND cap==cells+10 AND
slot-ptr sane; DAT_00043508 pointer law member = ptr+0x88 verified 20/20,
60.sav target = "Icarus II", law-valid]:
  +0x44 IND max 77, +0x46 RES max 52, +0x48 PROS max 16 (never saturates);
  pow-0.75 selectors span 0..20 (IND rec 20 reached from level >= 53:
  pow(53,0.75)=19.64 -> round 20 [t199 recompute; the t198 line said 20.2 —
  wrong arithmetic, same conclusion]; IND max 77 -> clamped), RES reaches 19
  at 52 and would hit 20 above ~57. Non-uniform histogram (e.g. IND sel0 x820,
  sel2 x640) — the map COMPRESSES exactly like the vendor's 21-record ladder
  (header dword[1]=21 for planres/planpro, t196) while the PLAYER SEES ~60
  levels of IND/RES growth. The "~60-levels-vs-21-records" question is
  ANSWERED: pow(0.75) + round + clamp0..20 is the compression map.
  Cross-check vs the rewrite's own field law (campaign.cpp:768 "+0x44 IND,
  +0x46 RES, +0x48 PROS" — income-law.md): consistent.

T199 RECOMPUTE + LANDINGS [verified]: the full first-level-per-selector table
(k=0..20 -> L=) is
  0,1,2,4,6,8,10,13,15,18,21,23,26,30,33,36,39,43,46,49,53
(unclamped 21 from L=57, so clamp20 is a REAL branch at IND>=57). Exact .5
ties are IMPOSSIBLE: L^0.75=(2n+1)/2 requires 16*L^3=(2n+1)^4, whose 2-adic
valuations differ (even vs odd), so C++ lround == the x87 frndint-nearest
result on every integer input. The laws are now CODE in the rewrite:
ui::gaugeSelector / ui::prosSelector (src/ui/layout.{h,cpp}, pinned by
tests/layout_planet_gauge_selector_law_t199 over the corpus anchors 52/53/77
plus both-side boundary-exactness at all 21 selectors) and
Campaign::popBands/popBandsFor (src/game/campaign.h, pinned by
tests/campaign_pop_band_law_t199 incl. the independent band-histogram check
count1==used / count2==pop-used / count3==cap-pop over a seeded campaign).
Rendering stays blocked on OQ-005 (ui-runtime.md §2/§2a).

## 4. POPULATION SLOT LAW [verified 0x3ce39..0x3cef8, key 3 = PLPOP]
```
loop ESI = 0 .. u16[PL+0x4a] (CAP)          ; exit jge when ESI >= cap
  EDX counter starts 1;  incl EDX when ESI == u16[PL+0x4c]; incl EDX when
  ESI == u16[PL+0x42]                        ; 0x3ce96 / 0x3ceae
  selector = EDX
  slot idx = [0x6fd9c]; cache 0x9f10c; FUN_0001fc34 -> FUN_0x5caac
  column EDI += 0x0a per slot; when ESI%10 == 9 (idiv 10, CMP EDX,9 at
  0x3cef2) column resets to 0 and row EBP += 0x0a (ebx := 0xa at 0x3cedc)
```
=> SEL(i) = 1 + [i >= used(+0x4c)] + [i >= pop(+0x42)], drawn over
i = 0..cap(+0x4a)-1, TEN slots per row. Census 2900/2900 records satisfy
used <= pop <= cap, so exactly three band shapes occur:
  slots 0..used-1            -> SEL 1  (pop that is PUT TO WORK: "busy")
  slots used..pop-1          -> SEL 2  (pop not working: "free/idle")
  slots pop..cap-1           -> SEL 3  (beyond population: EMPTY slot icon)
This is the player's testimony (capacity-sized array; empty circles; two
pose classes) arriving as a CITED law; the assignment SEL1=busy / SEL2=free
follows the used<=pop ordering law but the icon identity per SEL value needed
the [0x6fd9c] library's art — RESOLVED t254 [verified live-RAM]:
u16[0x6fd9c] = 44 (bank-t251-live1255/41.sav) -> cache slot 44 verbatim
content-match = 17np.shp (gwshare.txt:45; slot == gwshare line - 1, control
slot 41 = 14intel.shp). Records: SEL1 k1 = sideways red humanoid (busy),
SEL2 k2 = front-facing yellow figure (free), SEL3 k3 = hollow green ring
(empty); dims 9x9/7x9/8x8 fit the 0x0a pitch (planets/planitem/planalNN are
EXCLUDED by min-dims 11/24/47). Full chain + live pixel census:
docs/re/shp.md S23.
The 0x3b9df trio (header strip: 3 blits incl. an overlay gated by
byte[widget+0x18b]&4 at fixed (0x198,0x128)) and the 0x3be7d quad (4 x
FUN_0005bf71 rect fills gated by byte[widget+0xab]==0xff) are the panel
frame/backdrop draws — cache slots from widget fields, no level logic.

T199 LANDING [verified]: the band law is CODE in the rewrite as
Campaign::popBands (pure, src/game/campaign.h) + popBandsFor (operates on
usedPopFor()/pop/storedCapFor = the +0x4c/+0x42/+0x4a analogs), pinned by
tests/campaign_pop_band_law_t199: synthetic shapes for all four edge classes
(used<pop<cap, all-empty, all-busy-full, all-free, zero-cap) plus the corpus
invariant used<=pop<=cap checked against the rewrite's own seeded state, and
band HISTOGRAMS counted independently of the formula (count1==used,
count2==pop-used, count3==cap-pop). Vendor-formula fidelity past the corpus
law (used>pop input -> values still in 1..3 per verbatim increments) is
pinned too.

## 5. CONSEQUENCES BANKED
1. OQ-005 SELECTION CENSUS (partial, cited): the planind library's records
   are addressed by selector values 0..20, so the 13 span-undersized
   (X-class, t196/t197: dims canonical, frames complete) records k0..k12 are
   ALL inside the drawable range — the "never-drawable placeholder" reading
   is REFUTED for planind. 1starmap: windows.txt SHAPEITEM lines select
   records 3,4,5,7 (two of the t196 EXACT-H residue k3/k4 are SELECTED;
   k6 not per those lines). 3cfgnew: SHAPEITEM selects record 0 only;
   k1..k12 unselected by windows.txt. cos_star (COSMOSWnd STAR_SHAPES,
   windows.txt:208) selector site 0x2925c reads ship/star state — its
   residue k40..k51 selection NOT adjudicated this pass [open].
2. The bottom "past-span bands" question (t197 S3) is ANSWERED by the law
   for the gauges: the blit gets NO clip rect (clip fields = the caller's
   widget widget-rect, shp.md W3.2) and every gauge draws exactly ONE
   complete record — the desynced tail band exists in the cache bytes but is
   never addressed (selector picks record k's own stream start via the
   runtime table, t197/S17).
3. PITFALLS (see _wip_t198.md S0): Ghidra get_function_callers under-reports
   (15 of 75 blit sites — use the E8 byte-pass census
   scripts/r1_t198_blit_callers.py, which reproduces t83's 75/53 exactly);
   run_script_inline is POISONED by pre-existing broken scripts in
   ~/ghidra_scripts (T66Callsites/SeedFns/Diag compile errors make the whole
   build skip every script); switch tables are relocated (image bytes at the
   jump-table symbol are code — read the table from a save member).

## 6. COSMOSWnd STAR-PIP SELECTOR LAW (t200) [verified static + measured census]

Scope: the STAR_SHAPES library (DATA\COS_STAR.SHP, windows.txt:208; file
extracted/ascend01/data/cos_star.shp, 55 records k0..k54, t196/t197 dims-zero
residue = k40..k51). Listings: work/t200_cos_star.asm (0x2925c..0x29731),
work/t200_coswnd2.asm (0x2976c..0x2a493).

1. THE PAINT LOOP IS FUN_00029788 (coswnd.cpp; enclosing function of the
   t198 census site listed as 0x2925c — t198's "one blit site" was actually
   the FUNCTION START; the real site is 0x298dc, second cosmos site 0x2a223)
   [verified: functions_full.tsv hex-size span 2925c+0x1237=0x2a493 + E8
   byte-pass]. Iterates a dword cursor of DISPLAY NODES (starts at the
   handler's eax object, step +4, count [wnd+0x400]); each node: +0 POINTER
   to the stride-0x60 RUNTIME STAR RECORD (static base 0x13bc5; list built
   by FUN_00028fc0 at 0x2903a: stores 0x13bc5+0x60*i into [w+0xb3] storage,
   count word [w+0xb7]), +4 dispatch tag (zeroed for stars at 0x2904f),
   +3/+5 x/y 16.16, +0xd float. The star record matches ships.md S11
   (coords +0x08/+0x0c/+0x10, stride 0x60, +0x59 owner ptr).

2. STAR DISPATCH on BYTE [entry+4] (zeroed for stars at 0x2904f):
   0 -> star-pip blit (below); 1 -> lane line FUN_0005bf71 with its own
   7-class ladder (0x29bd5 chain: >=0xdc->7 else cmps 0x93/0x49/... with
   bases 0x10/0x30/0x68/0x70; SEPARATE LAW, banked not closed); 2 -> label
   FUN_00053e58; >=3 -> nothing drawn.

3. STAR-PIP SELECTION LAW [verified 0x2986d..0x298dc; arg map checked with a
   per-instruction esp walk]:
       SEL = 4*K + cls
       K   = u32 [star_record + 0x00]  (star type index)
       cls = 4-band ladder on v = frndint(f32[star+0xd] + f32@ds:0x105e):
             v >= 0xdc -> 0 ; 1..0xdb -> 1 ; -0xdc..0 -> 2 ; v < -0xdc -> 3
       payload base arg = [wnd + 0xab]  (the preloaded cos_star buffer; t198
       right on this arg) ; x = s16 hi([child+3]), y = s16 hi([child+5]).
       CORROBORATION [measured 60.sav]: guest RAM holds exactly TWO '1.10'
       lib buffers; the one at member 0xfd2934 matches cos_star.shp
       byte-for-byte over its header+directory first 24 B (0x4078e8 is a
       different lib — directory differs at +0x10).
   K MEANING [measured]: census over 20 saves x 50 stars
   (scripts/r200_kcensus.py RC=0): K in {0,1,2,4,5,6,7,8,9,11,12}, a subset
   of {0..12} — matches starstat.txt's 13 types (mapgen.md S1); types 3/10
   absent from these 20 new-game saves (10 is the 1.48%-weight type).

4. RESIDUE ADJUDICATION [cited measurement, strict-close grade]:
   SEL reach = 4*max(K)+3 = 4*12+3 = 51 -> k40..k51 ARE ADDRESSABLE by the
   vendor selector law (need K in 10..12); k52..k54 are NOT reachable by any
   K <= 12 (would need K >= 13, outside the 13-type domain — a STARMAP
   selector can never address them). The dims-zero k40..k51 slots are the
   TYPE 10/11/12 x cls 0..3 cells of the 13x4 = 52-selector grid (k52..k54 =
   3 spares). FILE MEASURED t200: k40..k51 = the complete dims-zero set of
   cos_star.shp (dims u32 pair (0,0) at the law slot; span 0x1b each,
   file_offs 0x8f2..0xa1b contiguous). MECHANISM [inferred]: a dims-zero
   record walks zero rows, so the pip draw paints nothing; the blit's -1
   @0x5cb2b dims check is against the WINDOW shape-struct ([arg1]+4/+8,
   verified 0x5cabd..0x5cad4), NOT the record — no error code fires.
   => OQ-005 SHRINKS for cos_star: 12 residue records are now provably
   addressable-and-empty (rare star types' pips), 3 (k52..k54) are provably
   UNADDRESSABLE. What REMAINS OPEN is WHY the slots are empty (vendor data
   defect vs a dims-location unknown) — still player/vision territory, row
   stays OPEN. NOTE the payload arg [wnd+0xab] must be the TRANSFORMED
   runtime table (S12 decisive negative: verbatim file bytes would make
   payload+8+8*sel read the u64 directory and desync at sel=2; t64 already
   proved raw payloads are never drawn against) — which table holds the
   cos_star runtime entries keeps the slot-identity residue alive.
   HONEST NEGATIVE [measured 20/20 saves]: zero dwords anywhere in guest RAM
   equal member 0xfd2934 — no COSMOSWnd object existed in the corpus (ring
   = title/new-game states), so [wnd+0xab] itself is a live-capture-class
   residue like the t198 cache globals; the SEL LAW (the selector ARG) is
   fully static-verified regardless.
5. SITE 0x2a223 IS NOT STAR ART [verified]: cache 0x9f10c slot u16 [0x6fd96],
   SEL in {9 ALLIANCE state, 8 WAR state, -1 skip} from the t189 relation-
   state byte (table 0x12fd6 + 0x1ee stride), fixed x=0xe y=3, gate skips
   own-race. A relation-badge blit in the cosmos window, not STAR_SHAPES
   (STAR_SHAPES is drawn ONLY via [wnd+0xab] at 0x298dc). Slot library
   identity stays in the t198 honest-negative family (zero direct writers).
6. PITFALLS (t200 session): functions_full.tsv sizes are HEX (int(x,16)) —
   a decimal read silently yields wrong spans; heredoc-with-unquoted-
   delimiter eats $var inside python (write scripts to files instead);
   in the installed capstone o.mem.base==41 does NOT mean ESP (resolve via
   ins.reg_name) and cdecl CALL preserves ESP — scripts/r200_espmap.py is
   fixed for both; invoke it with LO AFTER the prologue's `sub esp,N` (base
   P = esp right after that instruction).

## 7. WINDOW COMPOSITION LANDED AS CODE (t276, 2026-11-02)

The S1-S4 laws are now wired in rewrite/src/ui/planetwin.{h,cpp} (pure, no
SDL; module template hudlayout.h t264). Working notes docs/re/_wip_t276.md.

1. PANEL TABLE [verified windows.txt lines 1536/1553/1570/1587/1604, joined
   against the SHIPPED file by the test]: kPlanetPanels[5] carries
   (rect, SENDMESSAGE, SENDPARAM1, HELPINDEX) verbatim — PLRES 7,7..114,106
   (50,0,plres), PLIND 123,7..230,106 (50,1,plind), PLPRO 239,7..346,106
   (50,2,plpro), PLPOP 355,7..454,106 (50,4,plpop), PLBUILD 463,8..632,106
   (51,1,plbuild). File order == left-to-right (disjoint X-bands, uniform
   9 px gutter from x=7; PLPOP 100 px INCLUSIVE = the t254 grid anchor;
   PLBUILD Y0=8 is the only off-grid edge). Parent PLANETALLOC TYPE 7
   0,0..639,479 msg 3; children PLANLIST (10) and PLSQUARE (14) are NOT
   panels — planetPanelFor returns nullopt inside them.
2. DISPATCH [verified S2]: ui::paintKey(msg,param) implements the two
   remaps (param 4 -> 3; msg 51 -> 4). THE REMAP IS LOAD-BEARING: PLBUILD's
   SENDPARAM1 is 1, which without the msg-51 override collides with PLIND's
   key 1 — mutation-proved catcher: deleting `if (sendMessage == 51) key = 4;`
   fails planetwin_dispatch_key_law_t276 (the five panels must key 0..4
   exactly once each, and key == enum index == file order).
3. HEADERS [verified static.txt, joined byte-exact by the test]: #147
   'Under Construction at %s', #148 'Being Refitted at %s', #149
   '\\nMoving to Planet', #150 '\\nMoving to Starlane' (FILE bytes carry a
   literal backslash-n; module constants carry a real newline — loader-
   interprets law [inferred], both forms pinned), #151 '%s  (%d Planet%s
   Occupied, %d System%s Controlled)' and #152 '%s  (%d Ship%s, %d more
   allowed)' (DOUBLE SPACE byte-exact, asserted directly), #153 'Player
   Species', plural pair #28 ''/#29 's'. PLURALIZATION for #151/#152 is
   singular-iff-==1 [inferred — the pair's ==1 use is cited only for the
   ability countdown, aicode.md §8.2]; live witnesses are plural only
   ("(60 Planets Occupied, 26 Systems Controlled)", "(25 Ships, 12 more
   allowed)"). The planets count fed to #151 must be the MAINTAINED counter
   (PROOF 3: heap-window u16, NOT the table count — 80 vs 60 @t1086);
   formatPlanetHeader takes it as an argument, nothing derives it.
4. GAUGES + POP + ICON [wiring, laws cited upstream]: planetGaugesFor =
   {gaugeSelector(res +0x46), gaugeSelector(ind +0x44), prosSelector(pros
   +0x48)} over Campaign::channelWordsFor (seed-2024 campaign: selectors
   match per-star and sit on the S3 ladder bounds); popPanelFor composed
   with origin (355,7) keeps every cell + 9 px sprite inside the PLPOP rect
   (the t33 cap<=100 clamp is what guarantees it); plbuildIcon =
   data\\planitem.shp identity, CITED only for 34 -> k34 (shp.md S23.4),
   domain 0..39 (40 recs, shp.md S23.3), boundary edges tested.
5. TESTS: tests/test_planetwin_t276.cpp, 8 cases, suite 158/0. No OQ row
   moved (composition of already-cited laws; the planitem identity extension
   for 39 items stays an OQ-005 contact-sheet fold, the pluralization stays
   [inferred] — strict-close unaffected).

## 8. STATUS-SIDE PLANETS LIST LANDED AS CODE (t402, 2026-11-15)
The rail-opened PLANETS LIST (state 10 STATUSWND child STATPLANLST, windows.txt
ln1019/1504) is now a real screen in the rewrite: rewrite/src/ui/statuslist.{h,cpp}
(pure law, compiled into run_tests per the planetwin precedent) + the ui.cpp
status painter/click branch. Laws, all cited in statuslist.h headers:
- ROW STRING (0x50647..0x5091f): line1 = "%s (%s %s Planet)" (#136) with size
  word table static.txt #41-45 (Tiny..Enormous) and type word table #46-56
  (Husk..Cornucopia) — the vendor reads them via pointer tables indexed by the
  planet-record +0x14/+0x16 WORDs; the rewrite indexes its own sizeIdx/terrainRow
  (content-anchor census scripts/r402_sizetype_census.py PASS: slot order ==
  runtime table order). Self-Managed substitution (#137) at 0x5077f.
- LINE2 (0x507fc..0x508d5): "Building %s%s" (#140); suffix " - No Progress"
  (#138) on the 0xffff sentinel leg, else " - %d day%s until completion" (#139,
  singular iff days==1, pair #28/#29 cited 0x5084e/0x50855); no-project leg
  "No Project" (#141) + "   (No Free Population)" (#142, THREE leading spaces,
  appended iff pop==used, 0x508da).
- DAYS LAW = FUN_0x47010 verbatim shape: ind<=0 -> 0xffff sentinel, else
  (cost-acc-1)/ind+1. Automation x3 leg (FUN_0x394d8) NOT modelled — named seam
  [SUPERSEDED tSYSSCR-14 2026-12-04: the x3 leg IS modelled — item 35 at the
  priced slot triples cost before 0x47010; game::buildCostWord; the 0x17 ship
  design branch stays unmodelled. See income-law.md tSYSSCR-14 block].
- MEMBERSHIP t249 law (owner==player planets only); HEADER = #151 via
  planetwin::formatPlanetHeader (t248 PROOF 3 maintained counter); row pitch 112
  + three visible rows MEASURED on work/screens/t3/planets_header_t1086_after_open.png
  (selection markers native y-centres 135.6/248.8/360.8).
PINS: tests/test_statuslist_t402.cpp 7 cases (word tables joined vs SHIPPED
static.txt; both templates byte-exact; days law; membership+window clamp;
header counts; row geometry). MUTATION 8/8 CAUGHT (M0 word-table content,
M1 days division, M2 singular law, M3 self-managed leg, M4b zero-ind wrong
sentinel — original M4 ind<0 mutant was a SIGFPE crash not a clean catch,
skill rule 7 re-scope —, M5 scroll overrun, M6 hit off-by-one, M7 header
systems). Driver scripts/t402_mutate.py reverts by FILE COPY (/tmp snapshot) —
the land was uncommitted, git checkout would have destroyed it (skill rule 1).
WITNESS scripts/t402_status_witness.sh (Xvfb): rail STATUS opens the screen,
scroll x2 lands ("ui status scroll down 2"), row click selects ("ui status
select Amoroso"); shots /tmp/t402_shots/ show "Amoroso I (Small Husk Planet)"
/ "No Project" rows and the #151 header "(2 Planets Occupied, 1 System
Controlled)" with correct singular/plural — D11 "planets list screen is wrong
and unusable" is no longer true of the rewrite. D11 ITSELF stays open until
the USER ruling (strict-close).

## 9. PLANET VIEW (STATE 17) + PROJECT-SET LAW LANDED AS CODE (t406, 2026-11-16)
The status row click now OPENS the planet display (planet.txt info05), and
the PLBUILD panel opens the project list whose click SETS the project
(planet.txt info04). Laws, citations in rewrite/src/ui/planetview.h:
- MEMBERSHIP UPGRADE: the list holds ONE COLONISED planet per owned star
  (t248 PROOF 1/2 owner-byte law; the port's PlanetState is per star). The
  old per-star-record-NAME loop fabricated uninhabited rows — the machine
  form of D13 "displays planets I don't own".
- ORDER LAW fn 0x38840 cmd0 (r331_disasm verbatim): queue-empty 0x388e2 &&
  item<39 0x388ec && (pop-used) >= UPOP 0x388f7..0x38922; reject stores
  NOTHING (silent, SOUNDCHANNEL 0); acc word untouched (resets 0x39290);
  the cell stays the t43 completion picker. The 0x3892a leg is UNRESOLVED
  and unexercised (honest negative).
- ROWS TOP MEASURED 117 (t3 capture table border native 116.8; art header
  cells y 48..85 on 10status k0) — kills the t405 "na" clip; text columns
  follow the art cells (icon 136..167, text from ~200).
Full working log: docs/re/_wip_t406.md F0-F9. Pins test_planetview_t406
x4 (suite 360/0); witness scripts/t406_planetview_witness.sh PASS.

## 10. STATUS BACKDROP + ROW GEOMETRY — MEASURED CORRECTION (t417, 2026-11-17)
Two S8/S9 claims are REFUTED by cited measurement on the very capture S8
cited (work/screens/t3/planets_header_t1086_after_open.png); full numbers
docs/re/_wip_t417.md F1-F5:
- THE BACKDROP IS NOT 10status k0. Registration of the decoded k0 index
  plane (game.pal colour space, scripts/t417_k0_register.py) against the
  t3 vendor capture = 4.5% exact; k0's navy interior (idx 242, 12,32,48)
  vs the vendor's BLACK interior. windows.txt binds no SHAPEFILE to state
  10 (TYPE-100 census: only 0,1,3,7,8,13,16,20,TESTDLG). The vendor status
  screen is CODE-DRAWN chrome: black interior, perimeter mottled texture
  band (x0..6/x633..639/y0..6/y472..479), per-pixel dark header speckle
  y8..36, divider ramp y38..46 to solid (33,56,57) at y46, left border x7
  (33,56,57), NO row separator lines. The port's ui.cpp full-frame k0 blit
  is the D15 "background uses an unused image" defect (k0 = the D1
  "A-series historical curiosity" asset).
- ROW GEOMETRY: rows top 57 (flag-box bands 57/198/339), pitch EXACTLY
  141 (column-profile autocorrelation, single peak 0.634; user original
  agrees ~140), exactly 3 visible rows (57+3*141=480). The t402 pitch 112
  was fit to the surface-THUMBNAIL art-centres (135.6/248.8/360.8 = row
  top + ~78), not row tops. Selection marker: RED x16..69, top+2, h~24.
Fix implementation (constants + backdrop law + pins) = STATE t417b — LANDED
2026-11-17 (t417b): ui/statusbg.{h,cpp} pure law + pins; witness
scripts/t417b_statusbg_witness.sh + t417b_witness_census.py VERDICT PASS
(including the census-caught weights/modulus bug: first-draft weights summed
119 vs modulus 98, starving the rare teals — rekeyed to sum EXACTLY 98);
suite 413/0. Working log docs/re/_wip_t417.md F8-F9.

## 11. PLANET-VIEW GRID + ISOMETRIC + ADJACENCY LAWS MEASURED (t418, 2026-11-17)
Implementation deferred to t418b; full derivations docs/re/_wip_t418.md F1-F5:
- GRID (FUN_000395c4/0x3965c, work/r331_disasm.txt): 15 row-slots per size
  class; valid cols B[size][row]..B+C; cell = cumWidth(size,row)+col-B.
  B = grid B tokens 45..119 (DAT 0x7445c) + C = grid C tokens 120..194
  (DAT 0x744a8) of planitem.txt (loader FUN_00037fc0, t294). The t294
  loader skipped grid B "no consumer" — grid B's consumer is NOW CITED.
- ISOMETRIC (paint body 0x3b96c, work/t198_planwin.asm 0x3bb2c..0x3c26d):
  center = origin + col*(34,17) + row*(17,-34); x-cursor 110 +17/row (end
  365), y 410 -34/row; tile diamond 68x34; hit |dx|/34+|dy|/17<=1; bare
  fill pal[150]; per-class colour table 0x892ac UNRESOLVED (named seam).
  [SUPERSEDED t421 — see §12: the per-class reading was a MISPARSE; uniform
  pal[150] IS the vendor law.]
- ADJACENCY (checker 0x385b7..0x3870d): four probes (row±1,col),(row,col±1)
  via 0x395c4; ACTIVE (word+2 bit0) neighbour refuses an inactive new item;
  skips cell>=+0x18, own-ACTIVE, item 5, item 38.
- DISC: vendor provenance inside 0x3b96c UNRESOLVED (0x3b98b = 17np k4/k5
  backdrops); port default planal[terrainRow].record(sizeIdx) [inferred].
  [t428c RESOLVED for k4: k4 IS blitted — registration anchor screen (7,115)
  = the 0x3b9c0 pushes; scripts/t428c_field_register.py z-test + shuffle
  control; docs/re/_wip_t428c.md F2. k5 registers too (screen (224,107),
  z=18.6) but only 14.6% — widget/selector open. The lattice index law is
  15*[planet+0x14] + row for BOTH B and C reads (_wip_t428c F1) — the port's
  rowOffset[psize][row] at ui.cpp:1767 already matches.]

## 12. THE 0x892ac 'PER-CLASS COLOUR TABLE' IS REFUTED (t421, 2026-11-17)
Full derivation docs/re/_wip_t421.md F1-F5; probes scripts/
r1_t421_referrer_census.py + r1_t421_c3_runtime.py (RC=0).
- COPY SITE (ascend_restored.bin 0x3c274..0x3c2d9): mov $0x960000 stores the
  SAME immediate into ALL FOUR vertex colour slots (esp+0x268/0x280/0x298/
  0x2b0 of the 24B-stride diamond record), then mov $0x892ac,%esi is an
  UNINDEXED immediate copy of 8 bytes to esp+0x310 (movsd x2). The only esi
  write in the 13-insn window is the load itself. A per-class table cannot
  be addressed by a constant; the t418 "selects per-something-per-class"
  reading was a misparse.
- CENSUS: capstone detail-mode operand walk over the whole code span finds
  EXACTLY ONE referrer of 0x892ac in the image (0x3c2a3); zero data-region
  pointers point into the block. esp+0x310 has exactly two refs in the
  painter (the copy target; overwritten at 0x3c5b4) and callee 0x61770 never
  reads the caller stack — the 8 bytes {00 00 01 03 01 03 02 02} are a
  fixed draw-parameter artifact with no per-class consumer.
- RUNTIME: mem[B+0x892ac] byte-verbatim in 178/178 independent saved runs
  (+ deepest slot 60); no writer in any captured state.
- CONSEQUENCE: the port's uniform pal[150] fill (t418b) MATCHES the cited
  law; no rewrite delta; the seam leaves the live re-check list.
  [tGREY-1 RETRACTION, 2026-11-29: the 0x892ac per-class TABLE refutation
  STANDS, but F5's POSITIVE "uniform pal[150] fill IS the vendor law" is
  RETRACTED — the four 0x960000 stores write the COLOR WORDS of the vertex
  records (the hover leg 0x3bea5..0x3bec4 pushes pal 0x96 from the same
  slots into the LINE primitive 0x5bf71; the inset/tiny legs push `mov ax,di`
  class-pen into the same slot). The paint fn 0x3bb19..0x3c335 has NO
  full-diamond polygon fill — its only fills are the overlay 0x62d15 calls.
  The port's per-cell pal-150 fill was therefore an invention (D37 item 3
  "still grey around the non-adjacent tiles"); DELETED, with the overlay
  interior now mapping the decoded disc pixel (docs/re/_wip_tGREY1.md).]

## 13. THE FOURTH PAINT-BODY BLIT: 17np k5, PLANLIST-GATED (t428e, 2026-11-19)

Full working log: docs/re/_wip_t428e.md (E0-E7). Durable laws:

- SITE [verified work/t198_planwin.asm 0x3c7bc..0x3c82d]: after the lattice
  row loop exits (0x3c4ed jle; bound WORD[planet+0x1a]), the body looks up
  widget 0x1f06 via 0x56d1c(game obj 0x7a35c) and, IFF DWORD[widget+0x35]==-1,
  fetches 17np (lib slot esp+0x370 = WORD[0x6fd9c] = 44) RECORD 5 (immediate
  push $0x5) and blits via 0x5caac with struct {112, stale, 528}. No ret
  exists between the head (0x3ba5e) and this site: every paint reaches it.
- WIDGET IDENTITY [measured]: 0x1f06 + 0x82bb0 = 0x84ab6 = "PLANLIST"
  (adjacent ..\planwin.cpp). Control: RESWIN imm 0x2c0c + 0x82bb0 = 0x857bc
  = "RESWIN" — the pool-relative law (REFUTED-ROUTES t344) holds for 0x56d1c
  name immediates.
- ORIGIN [open]: 0x5caac composes x = p4 + struct[+4] + *(payload+0x10), y
  twin (work/combat_decomp/5caac.c:58-64), and this site pushes ONLY p1,p2 —
  p3/p4/p5 are frame leftovers; payload rect fields are runtime cache state
  (shp.md S12.2). Witness B: k5 peak 1566/10748 (14.6%) at screen (224,107)
  (permute control ~360), but (112,120)=56, (120,120)=43, (408,296)=28,
  (0,0)=436 [scripts/t428e_k5_origin.py]. NOT ported (strict-close).
- BLIT-2 CENSUS NEGATIVE [measured]: no size-class record registers at
  (408,296) on B (rect 71% pure black) -> blit-2 stays unported; law stands
  (t428d F4).

## 14. THE k5 BLIT IS GATED OFF LIVE — ORIGIN QUESTION CLOSED AS A
## NON-QUESTION; (224,107) PEAK = FALSE POSITIVE (t428f, 2026-11-19)

- LIVE GATE WITNESS [measured, run work/r1/dbg-t428f-20261119-210504, tool
  scripts/r428f_k5_session.py]: BP at 0x3c7cd fired on the planet-detail paint
  (Oct-29 RESUME.GAM t1086, Planets click -> row click; blit1 control fired
  same paint). eax = 0xfe6814 = widget head (magic 0x12345678, NAME@+0x20
  "PLANLIST"); DWORD[widget+0x35] == 0 -> cmpl $-1 FAILS -> 0x3c835; the k5
  fetch+blit NEVER executed (k5_blit leg armed, 0 fires). Offline corroboration
  [measured]: bank-t251-live1255 20/20 slots PLANLIST+0x35 == 0; 0/126
  magic-records in RAM hold -1 there.
- ARG-COUNT CORRECTION to §13/E6 [verified asm + live]: the k5 site pushes
  FIVE args explicitly — $0 (y), $0 (x), $5 (sel) before the 0x1fc34 fetch
  (Watcom clobber discipline), then handle + &struct; `add $0x14,%esp` proves
  it. "p3/p4/p5 are frame leftovers" RETIRED (the composition law
  5caac.c:58-64 itself stands).
- CONSEQUENCE: the t428c (224,107) registration peak (1566 px, z=18.6) is a
  FALSE POSITIVE — lattice/pop-art pixels sharing k5's speckle palette; the
  vendor draws NO k5 on this screen class. k5 STAYS UNPORTED (porting it would
  add art the original does not draw). Seam T428c-A CLOSED.
- RESIDUAL (banked, unchased): what sets widget+0x35 == -1 — writers of -1:
  0x3ab24 (bulk init after the 0x56ce4 widget loop, also +0x39=-1, +0xab=0xff,
  +0xac=-1), 0x3d3a7 (button-handler branch); 0x3d765 clears +0x35/+0x39 to 0.
  k5 would paint at (0 + struct[+4] + dir[+0x10], 0 + struct[+8] + dir[+0x14])
  in such a state — no witness of that state exists in any captured screen.
- HARNESS LAW [measured]: cold-leg censuses must POLL-BY-BREAK (BREAK -> EV
  eip -> attribute -> bank; resume = BPDEL fired-index only + RUN) — the stock
  resume_and_rearm BPDEL * releases a pending halt at the NEXT cold leg
  unbanked (t428f attempt 1 lost exactly the gate stop this way).

## 14. THE TILE LATTICE PITCH + EDGE-COLOUR LAWS (tPL-V1, 2026-11-23)
Full working log docs/re/_wip_tPLV1.md F0-F4. Durable laws:

- PITCH [verified asm work/t198_planwin.asm 0x3bb19..0x3c274 + witness]:
  the paint record's SYMMETRIC +-0x22-offset field is X, the 0/+0x11/+0x22
  field is Y => centre(row,col) = (410 + 34*(col-row), 127 + 17*(col+row));
  col step (34,17), row step (-34,17), |det| = 1156 == the 68x34 diamond
  area => EXACT edge-to-edge tiling, NO gaps. The t418 F2 shorthand
  "origin + col*(34,17) + row*(17,-34)" TRANSPOSED the two cursors
  (|det| 1445, 80% coverage = the D26 "rows have gaps" complaint).
  VENDOR WITNESS scripts/tplv1_lattice_witness.py on
  work/r1/screens/t254/02_planet_detail.png: 100.0% edge support for the
  corrected law vs 26.0% for the transposed one; shifted-fit controls
  <=52.9%, baseline edge density 0.6%.
- EDGE COLOUR [verified asm 0x3bbd6..0x3bc52 + 0x3bd3a]: EXACT compares on
  the slot CLASS byte (BYTE[rec+0x10]+0): 0 -> pal 0 black, 2 -> 117 red,
  3 -> 146 green, 4 -> 255 blue, default 12 white (game.pal conv:
  (0,0,0) (190,44,16) (44,195,12) (0,0,255) (203,203,203)); a rock-flagged
  byte (class|8) matches NO compare -> white. The companion grey-ramp fill
  selector (7/8/9/10/13) is gated by widget byte +0x18b bit0 (0x3bbcb je
  0x3be53) and drew ZERO pixels in the witness. BOTH former seams CLOSED at
  bytes/bank-saves tPF-3d (docs/re/_wip_tPF3.md F15): bit0 is SET AT
  CONSTRUCTION (ctor 0x3a7cf `mov BYTE PTR [ecx+0x18b],0x5`, sole alloc chain
  0x577b5->0x3a750->0x3a7b0; the only other writers are an interactive
  `xor [eax+0x18b],0x1` toggle at 0x3ae66 and a set/clear helper pair via
  0x3ca85), and the [0x48c33]+idx*0x100 blocks ARE the fill MAPS — runtime
  heap 256-entry colour-translation tables read from banked saves (idx 0: 39
  distinct; idx 7/8/9/10/13: 103/92/80/83/112 distinct; filler 0x62d15 law
  `screen := MAP[old]` at 0x63023/0x63026; the fill INDEX is the ramp slot at
  [esp+0x364], NOT the class colour). The tile
  FILL stays the cited uniform 0x96=150 (t421).
- PORT: tileCenter corrected; tileEdgePaletteIndex new pure law; painter
  fills-then-outlines two passes so shared edges stay visible; the t418b
  invented (24,24,32) outline + rock-darker fill DELETED (no vendor basis).
  Pins planetgrid_lattice_t418b RE-DERIVED + planettile_edge_colour_tPLV1;
  suite 502/0/0. FORMAL PORT CENSUS CLOSED tPL-V1f (2026-11-24): census v2
  scripts/tplv1f_census_v2.py VERDICT PASS on a clean geometry grab
  (winpos + root-crop; the name grab failed because the window title flips
  "Ascendancy" -> "Ascendancy rewrite (P5a)" at RESUME). size-1 fill 11/11,
  adjacency 12/12 (3px-inside probes; the v1 "midpoint non-black" premise
  was invalid — class-0 tiles draw BLACK edges per 0x3bbd6, so the gap
  signature is a black INSIDE point, not a black midpoint), and an
  anti-vacuity control (law-A centres outside the painted union all black;
  mutant M-T1 re-transposing tileCenter -> census FAILS,
  scripts/tplv1f_mutate_census.sh). The v1 >=200-white-px premise is also
  invalid for the seed-5 home planet (all surface classes 0). Details
  docs/re/_wip_tPLV1.md F5.

## 15. THE PLANLIST FILL LAW 0x3b6f3 + THE CHECKER IS FULL ORDERABILITY (tPF-6b, 2026-11-26)
- SITE RECOVERED [verified]: fn 0x3aa0a is the PLANLIST widget's message
  handler (t428e E3 widget 0x1f06; entry eax=widget, dx=msgid, ecx=param).
  msg 0x33 (51) handler 0x3b6f3 FILLS the rows: gate byte DAT_0007458e ==
  byte[DAT_00043508+0x57] (fill runs only for the owner race); param 1 ->
  word[widget+0xae] := 0xffff FIRST; loop ecx 0..0x26 with UNCONDITIONAL
  skip of item 5 (0x3b76a je); append iff checker 0x3830c(item=dl, cell=
  word[widget+0xae] in ebx) nonzero; row record stride 5 (byte item @+0xb2,
  u32 0 @+0xb3); repaint 0x314e8+0x56ca4 iff count > 0 (count==0 leaves the
  PREVIOUS rows on screen — TPF6-A witness note).
- THE CELL IS ALWAYS -1 FOR HUMAN PLAY [verified]: the only msg-51 producer
  in the planet window is PLBUILD, SENDPARAM1 1 (windows.txt ln1615; the
  other msg-51 widgets ROTRIGHT/WEAPONS/BATROTRIGHT/RESROTRIGHT live in
  other windows — msg-id space is per-window, tPF-7a law). The armed value
  msg 5 writes into +0xae never reaches a fill. So vendor list membership =
  item<39 AND item!=5 AND REQUIRES AND FREEPOP, cell legs inert.
- CHECKER 0x3830c IS NOT PLACEMENT-ONLY (full body audit): LEG-A REQUIRES
  0x3835d (req!=0xFF -> race-mask word[0x74744] > req AND tech bit
  (1<<race) at req-UPOP row 0x7478b sar 0x18); LEG-B FREE-POP 0x383b3
  (acc = word+0x42 - word+0x4c + SBYTE UPOP(pending@+0x54) when pending
  != 0xff; pass acc >= UPOP(item); item 23 -> 0x39a9c replaces the verdict
  at 0x38422 — seam TPF6-SHIP: 0x39a9c = first-empty-cell word+2 bit0 AND
  0x402d8(race*160+0x12e16) > 0, semantics unrecovered); item==5 -> pop-leg
  exempt 0x38435; LEG-C cell 0x3843a (cell >= word[+0x1a] cell-count jumps
  to the final AND at 0x386fe — THE SENTINEL: cell -1 runs ONLY legs A+B).
  Flags word 0x73e46 = stride-0x28 item table +6 (bit0/race-table 0x12fb3
  grant, occupancy/bit2 grant, XOR surface-ring + rock + terraform +
  adjacency vetoes as banked tPL-B1/F10). Return -1 on PASS.
- PORT SHIPPED (planetview.{h,cpp}): projectOptionsFor now skips item 5
  always and applies freePop = pop - usedPopFor(star) >= upop for item != 23
  on EVERY open (armed and unarmed). Vendor acc nets to pop - ACTIVE-used
  because usedPopFor stores ACTIVE items only (pending addback cancels).
  The tPF-6 armed placementBlock filter REMAINS (port tile-first flow,
  justified by popup D6, not by the fill law). THE POPUP LEG TOO: the
  54-loop 0x3d579 calls the SAME full checker, so the ui.cpp popupButtonIds
  buildable-lambda now runs freePop + requiresAvailable + placementBlock
  (item 0xff demolish + item 23 exempt) — previously placementBlock only.
  Pins planlist_fill_law_tpf6b (3 legs: skip-5 both paths; free==0 keeps
  only upop<=0 + item 23; pop-up anti-vacuity) + planlist_popup_leg_wiring_
  tpf6b (source-text: lambda carries all three legs); fixture pop 0 -> 50
  (the old zero-pop premise was invalid under the new law — it emptied the
  list and made the filter checks vacuous). Suite 598 -> 600/0/0; MUTATION
  3/3 CAUGHT (M1 skip-5 removed: 2 fails; M2 free-pop leg disabled: 34
  fails; M3 popup lambda reverted to placementBlock-only: wiring pin 2
  fails).

## 16. THE BUILD BUTTON IS NEVER ABOVE AN EMPTY LIST (tPF-6a, 2026-11-26)
Full working detail: docs/re/_wip_tPF6a.md (F1-F8). The law:

- MONOTONICITY [verified + inferred]: checker 0x3830c(item, cell) = LEG-A
  (REQUIRES 0x3835d) AND LEG-B (FREE-POP 0x383b3) AND LEG-C (cell 0x3843a).
  Legs A and B read only world state — no cell operand (0x39a9c, the item-23
  pop-replacement, pushes/restores ebx and derives its own cell via the pure
  first-empty scan 0x3958c: cell-independent at every callsite). LEG-C at
  cell -1 bypasses to the final AND 0x386fe with edi pre-granted (S15/P6).
  => pass(item, c) => pass(item, -1) for every item.
- THE POPUP AND THE FILL AGREE [verified]: the popup Build loop 0x3d550..
  0x3d58e (fn 0x3d2fe, reached ONLY on the empty-cell path 0x3d3bc cl==0xff)
  and the fill loop 0x3b75e share the SAME checker 0x3830c, the same item
  domain [0,0x27), and the same UNCONDITIONAL skip-5 (0x3d55f / 0x3b76a —
  load-bearing, since the checker passes item 5 at every cell via the
  0x38430..0x38435 exemption). The popup runs at word[widget+0xab] (an armed
  EMPTY cell), the fill at -1; by monotonicity the popup's witness item is
  always in the fill's row set. THE VENDOR NEVER SHOWS A BUILD BUTTON WHOSE
  PLANLIST HAS NO BUILDABLE ROW. TPF6-A CLOSED at mechanism.
- F6 DIRECTION CORRECTION [verified bytes 0x3840a..0x38430]: ebp is cleared
  at 0x3834b; the pop test sets it -1 on PASS; 0x3841d jne SKIPS the 0x38422
  item-23 comparison on pop-FAIL. The 0x39a9c replacement therefore REVOKES
  a pop-PASSING ship row (needs first-empty active cell + 0x402d8 race leg —
  seam TPF6-SHIP stays open but is emptiness-irrelevant: identical verdict
  at both callsites); it NEVER exempts a pop-short one. The tPF-6b wording
  "item 23 exempt" was the direction reversed.
- PORT SHIPPED: projectOptionsFor gates item 23 on freePop like every other
  row (planetview.cpp, 0x38416 jl comment); the ui.cpp popup lambda drops
  its `item != 23` exemption (0x3d579 runs the same checker). Pins:
  build_button_implies_nonempty_fill_tpf6a (every cell: Build => armed AND
  plain lists non-empty AND contain the witness; plus popup skip-5 direct
  leg with item-4 anti-vacuity) + planlist_popup_leg_wiring_tpf6b extended
  (lambda must not contain "item != 23") + planlist_fill_law_tpf6b leg (2)
  tightened (no 23 exemption at pop 0). Suite 600 -> 601/0/0; MUTATION 3/3
  CAUGHT (M1 lambda exemption: wiring pin; M2 list exemption: fill-law pin
  :237; M3 skip-5 removed: invariant pin :369 + tpf2d :66).

## 17. THE 0x39a9c SHIP LEG: SHIP ROWS REQUIRE AN ACTIVE SHIPYARD AND A
## FLEET BELOW THE SYSTEM CENSUS (tPF6-SHIP CLOSED, 2026-11-26)
The last unrecovered leg inside checker 0x3830c (fill 0x3b6f3 + popup Build
loop 0x3d550 share it, S15/S16). 0x38422..0x3842e replaces the verdict for
item 23 ('Ship') ONLY after a pop PASS (0x38420 jne — tPF-6a F6 direction
law). The replacement is `call 0x39a9c` (sole call site 0x38429), body
0x39a9c..0x39b24 [verified]:
  1. race = byte[planet+0x57] (bounds-checked vs word[0x13b96]>>16).
  2. c = 0x3958c(planet, 0x16) — first cell whose BUILT-ITEM byte (cell+1)
     == 22 (Shipyards; planitem.txt row 22). c == 0xffff -> RETURN 0.
  3. word[cells+c*4 + 2] bit0 (0x39af3) — the ACTIVE flag; clear -> RETURN 0.
  4. 0x402d8(0x12e16 + race*0x1ee) <= 0 -> RETURN 0 (0x39b11/0x39b16 jle);
     else -1 (pass). The leg reads NO cell operand (cell-independent, F1).
0x402d8 body 0x402d8..0x40347 [verified, fn size 112 — no desync]:
  ebx = 1; ebp = 0x40ec0(edi, 0, 0); loop i < word[0x16145] over star
  records 0x13bc5 + i*0x60: if byte[rec+0x14] == (1 << byte[edi]) inc ebx
  (SOLE ownership — equality with a single bit);
  eax = ebx - ebp; then if byte[DWORD[edi+7] + 0x14] & (1<<byte[edi]) inc
  eax; return. i.e.
      0x402d8(row) = 1 + SOLE_STARS(r) - SHIPS(r) + HOME_BIT(r)
  - 0x40ec0 (0x40ec0..0x40f7b) = race SHIP census: walks the live ship array
    base 0x3a095 stride 0x162 (pership-spec A1), matches slots with
    ship+0x54>>16 == byte[row] (owner handle law, cross-confirmed 0x39a54),
    returns the MATCH COUNT at [esp+8]; scan capped at 107 slots, early stop
    when matches reach u32[0x43489]>>16.
  - DWORD[edi+7] == DWORD[0x12e1d + r*0x1ee] is the race's HOME STAR record
    pointer — the SAME field as the t246 PLANETALLOC header-law exclusion
    pointer, measured live (scripts/r1_t246_header_law.py ln12).
  - 0x13bc5/0x16145/+0x14 owner-mask laws: t248 (star+0x14 and 0x7f ==
    OR(1<<owner)); word[0x16145] == star count MEASURED 50 == stars 20/20
    (diplomacy.md ln632).
Other 0x402d8 callers (per-function scan): 0x3e6f8 (sign-tested), 0x40e02
(<=0 -> error 0x741@0x2098 + return 0), 0x51b8c (DISPLAY: clamped abs,
0..100, in the PLANETALLOC header format family — the value is the
"Planets Occupied"-style per-race count). The ORDER path (fn 0x38840)
contains exactly ONE call (0x38ba4) — NO ship gate; a queued order is never
re-gated, so projectOrderable stays unchanged.
MEANING [inferred]: a race keeps being OFFERED Ships while its fleet stays
below 1 + sole systems (+1 home slack) AND the planet has an active
Shipyards cell — an anti-spam fleet-to-expansion governor at list/popup
time only.
PORT: planetview.{h,cpp} vendorShipLegAllowed (fleet() = ship-census analog,
homeStarFor = row+7 analog, starOwner = +0x14 analog; port items are ACTIVE
only so the item-22 scan IS the active-yard scan); wired into
projectOptionsFor (id==kShipItem) AND the ui.cpp popup lambda (one checker
for both paths). Pins: ship_leg_tpf6ship (no-yard revoke + anti-vacuity +
saturation boundary EXACT + HOME-slack leg isolating +HOME_BIT +
cell-independence) + planlist_popup_leg_wiring_tpf6b extended
(vendorShipLegAllowed presence; window 1600->2200). Suite 601 -> 602/0/0;
MUTATION 3/3 CAUGHT (M1 yard leg removed, M2 census always-pass, M3
HOME_BIT dropped — all named FAILs in ship_leg_tpf6ship; AFTER-RESTORE
md5 42f5132d4f4c4753b728ddcca0a0fd07 green).


## 18. THE POPUP FRAME LIB SLOT ds:0x6fd8e == help.shp (tPF5-A, 2026-11-27)

Full working log docs/re/_wip_tPF5A.md P0-P7. Headlines (D28 item 9 closed
as reproduction+fix; no OQ row):
- THE msg-50 popup builder FUN_0x3db80 resolves its frame BEFORE the key
  switch: 0x3dbb3 mov eax,0x9f10c / mov dx,[ds:0x6fd8e] / call 0x1fc34 /
  push record / push widget+4 / call 0x5caac (blit). ds:0x6fd8e == lib id 37
  == 'data\help.shp' [verified live-RAM 60/60 saves over three banks,
  scripts/tPF5A_indlib.py — the registry join ctx+0x7d0+id*0x32 is static
  under the pointer law]; frame record 0 (composer 0x341b5: [rec+0x18]=id,
  [rec+0x1e]=0). help.shp has EXACTLY 2 records (k0 336x256 frame, k1 171x76
  text box). NO WRITE SITE to the slot exists — static init, identical in
  every save. The third site (display-queue consumer fn ~0x557xx, 0x559e5)
  blits the same slot for the queued-text popup family: 0x6fd8e is THE
  popup-frame lib slot, not an indicator oddity.
- A7 RESOLVED: the four tiles' SHAPEFRAME -1 means exactly "the frame comes
  from the slot, not the file" — no per-widget word was ever needed.
- GEOMETRY LAW: frame blits 1:1 AT THE WIDGET ORIGIN; the builder's content
  rect (origin+10 .. origin+0x145/0xcf) is the TEXT box only. Agreement on
  the tile popup: PLSQUARE 152,120 -> frame 152..487 x 120..375 == PLSQUARE's
  own rect == tPF-2d D8's measured k0 extents; content right inset 10; bottom
  inset 48 = the button-band cut-out (k0 rows 217..247 transparent).
- SHIPPED: ui.cpp loads help.shp (silent-degrade to the tPL-B2 dim backing)
  and blits k0 behind EVERY planet popup (tile and indicator — one draw
  block, key-independent). Pins test_indframe_tpf5a x4; MUTATION 5/5 CAUGHT
  (tPF5a_mutate.py: M1 origin, M2 size, M3 wiring, M4 record idx, M5 gating);
  runtime witness PASS (tPF5A_witness.sh: frame edges outside the old backing
  1.000 non-black, control 0.494; log 'ui planet popup plres', no refuse).
- WITNESS TRAP (nav): ships.md's cited map coord (439,331) hits nothing on
  the port's seed-5 map — the port's planet-view nav is the tPF5_port chain
  (STATUS rail 553,145 -> row 0 300,100); the app.log prints the home-star
  coords, so witnesses can self-locate.
- RESIDUES (named, not law): PLPOP frame crosses x=640 by 51 px, clipped
  (no flip law at any site — do not invent); the popup WINDOW record object
  is still unmodelled port-side (blit-at-derived-rect only).

## 19. THE PLANLIST ROW LABEL IS THE BARE ITEM NAME (tLISTLABEL-1, 2026-11-28)
THE LAW: a PLANLIST row's text is the item name and NOTHING ELSE — no reason
suffix, no dimming. Every orderability gate expresses itself as row MEMBERSHIP
(section 15 / projectOptionsFor), never as per-row annotation.
  STATIC [verified, bytes banked in _wip_tPF6b.md P4/P5/P7]: the fill is msg-0x33
  handler 0x3b6f3 inside fn 0x3aa0a, and per accepted row it writes ONLY
  `byte[edi+0xb2] := item; dword[edi+0xb3] := 0` (stride 5) — an item INDEX plus
  a zero u32. There is no string-building path anywhere in the loop, so no gate
  class has a suffix to render.
  PIXEL [verified this iteration, first read of a pre-existing capture]:
  scratchpad/original-planet-screen-build-list.png shows four rows reading bare
  "Factory" / "Agridlot" / "Laboratory" / "Outpost" in a UNIFORM text colour;
  the selected row differs ONLY by the full-width teal band; the Current Project
  panel reads "No Project" in the same frame.
GATE-BY-GATE DISPOSITION (all four are membership-or-silence, none is text):
  REQUIRES-fail  -> row ABSENT (checker LEG-A 0x3835d).
  FREE-POP-fail  -> row ABSENT (checker LEG-B 0x383b3 / jl 0x38416).
  placement-fail -> INERT at list time: PLBUILD SENDPARAM1 == 1 (windows.txt
                    ln1615) forces word[widget+0xae] := 0xffff, and 0x3843a's
                    `cmp bx, word[esi+0x1a]; jae` bypasses every cell leg; the
                    refusal happens at the TILE CLICK.
  QUEUE-BUSY     -> rows shown UNCHANGED. The queue-empty gate 0x388e2 lives in
                    the ORDER command fn 0x38840 cmd0, NOT in checker 0x3830c,
                    and that reject is SILENT — "reject stores NOTHING
                    (silent, SOUNDCHANNEL 0)" (planets-ui.md:355-357).
THE DEFECT THIS CLOSES (D36, user build faaacf1, verbatim in DECISIONS.md):
"after 50 days, it shows a free population, but when I pull up the build list,
it shows 'no free population' next to every option." The paint site derived the
row text from projectOrderable (the ORDER gate) applied to rows that had already
passed membership. For such a row legs 1 (inOrderDomain) and 3 (freePop >= UPOP)
are UNREACHABLE — leg 3 tests the identical expression the list filter used — so
the only reachable falsity was the queue leg 0x388e2, while the only available
string blamed free population. 100% misattribution, and it fires the instant
anything is queued.
CONSEQUENCE FOR THE D34/D35 BUILD-LOCK STORY: this FALSIFIES "vendor starvation"
as the explanation of the user's locked list (starvation needs freePop == 0; the
user measured freePop > 0). The growth-cadence findings stand on their own and
tGROW-1 still owes its vendor-side witness; the two questions are independent.
Full separation: docs/re/_wip_tLISTLABEL.md L0-L5 + the D36 annotation appended
to docs/re/_wip_tBUILDLOCK.md.
SHIPPED: rewrite/src/ui/planetview.h projectRowLabel() is the single home of the
label law (returns the name unchanged) so the paint site cannot reintroduce a
reason string; rewrite/src/ui/ui.cpp's per-row projectOrderable read and the
kText/kDim split are removed (rows draw projectRowLabel(name) in kText, band =
selection only). The CLICK legs (ui.cpp:1206/1284/1303) were already correct:
they refuse via orderProject silently, matching the vendor.
PINS: rewrite/tests/test_listlabel_tll1.cpp x5 (suite 653 -> 658, 0 fail) —
P1 the misattribution witness (pop=30 freePop=30 rows=5 orderable=0, D36
reproduced from state), P2 membership invariant to a pending project, P3 bare
label for every gate + the absence half, P4 indicator key == queue key AND
completion clears (cost=30, 30 turns -> "No Project"), P5 rate witness (fresh
seed-2024 home world star=42 pop=2 freePop=1, Factory cost=30, IND/turn=1 ->
30 turns). MUTATION scripts/tLL1_mutate.sh 5/5 CAUGHT (M1 suffix restored 15
failures, M2 membership made queue-sensitive 3, M3 free-pop leg removed 40,
M4 REQUIRES leg removed 2, M5 item-5 skip removed 2), restore md5-verified.
AMPLIFIER (measured, pin player_planet_queue_is_auto_kept_busy_tLISTLABEL1):
the rewrite AUTO-QUEUES the player's planets (campaign.cpp:1396 `if (!aiPick)`
over kBuildOrder — a documented port default with NO vendor counterpart, since
the vendor's selector never runs on human planets, income-law.md S-T341/S-T342).
Witness: the player's home queue is busy 41 of 60 early turns, so the mislabel
was wrong on most turns of an ordinary game and the user needed no unusual state
to hit it. Whether to remove the auto-queue is a USER ruling (it changes what a
do-nothing player builds) and is NOT decided by this row; the label law holds
either way.
RESIDUE (named, NOT law, NOT part of this row): whether the PLPOP pip panel
should count the PENDING item's UPOP. The vendor's budget word +0x4c includes it
(280/280 corpus records, _wip_tBUILDLOCK.md), which is why the vendor runs its
colonies at visible free-pop ZERO during a build, while the port's usedPopFor
counts ACTIVE items only. The port's list MATH is right either way (the
checker's addback nets out); its pop DISPLAY can read "free" while the queue is
busy. Needs a per-turn vendor pop-panel witness before any change.

## 20. CONSTRUCTION/FREE-POP EVENT NOTICES (tEVENTS-1, 2026-11-29)

Strings VERBATIM extracted/ascend00/help.txt (md5 e1e433b5df8d1a80f83b6b6174f21e19):
event01 @2553 text 2556-2557 "Construction of %s is complete on %s." +
"@@%s has %d free population for additional projects."; event15 @2814 text
2817 "Colony %s has free population."; event25 @2998 lab report ("%s
Scientist Report: ...", button Go^to^Research). The BIN carries NO event text
(byte-sweep zero hits; topic fetched via format "event%02d", literal 0x83c9c).

Queue primitive FUN_00055a60: per-context ring <=32 entries (u16 topic,
u32 p1=ebx, u32 p2=ecx) at ctx+0x475a/+0x475e stride 10; every call site
passes EAX=0x7a35c (global campaign context); renderer FUN_00055ae8 pops ONE
per pump gated on current-state==1. EVENTWIN rect windows.txt 60,100-395,355;
EVENTBUTTON0 70,320-180,345 Go^to^Planet / EVENTBUTTON1 275,320-385,345 OK
(t245 witness ships.md:1337-1338).

Fire sites (all 19 call sites of 0x55a60 swept; detail _wip_tEVENTS.md S2-S3):
event01 0x39136 + event25 0x390f7 in FUN_00038f68 completion tail (PLAYER-
owned only 0x390b2/0x39102; lab leg falls through to event01); event15
0x393a4 in the growth branch: EDGE pop(+0x42)==used(+0x4c) BEFORE increment
(0x3935f), owner 0x39343, pending suppresses unless FLAGS bit 0x20 (0x39375),
latch 0x39131 set / 0x39365 test = at most ONE of {event01,event15} per
planet per tick, completion wins.

OBSERVABILITY LAW (probe scripts/tEVENTS_probe.cpp): the FLAGS-0x20 EXEMPTION
is unreachable-by-proof — COST-1 party items always complete the tick they
are queued (storedIndFor>=1 always, t19 grant), so the wrap tick IS a
completion tick. The @@ second para fill rule stays named residue (t245
witness read line one only on a zero-free-pop planet).

Port: campaign.cpp fireEdgeNotice lambda (one definition, both paths) +
completionNotice latch local; ui.cpp noticeQueue modal (EVENTWIN law, Escape
closes per close_eventwin, MODAL while up). Pins E1-E9
rewrite/tests/test_events_tEVENTS.cpp; MUTATION 8/8 CAUGHT (M1 level-test
E6, M2 invert E1, M3 owner E8, M4 latch E4, M5 consume E9, M6 star E7,
M7 text E4, M8 suppress-all E1; scripts/tEVENTS_mutate.sh, restore md5
8ce406ea... verified, AFTER-RESTORE 668/0).

## 21. THE SELECTED-TILE HIGHLIGHT IS A TRANSLATION-TABLE SWAP, NOT A GREY
## FILL (tSEL-GREY, 2026-11-30)
Full working log docs/re/_wip_tSELGREY.md F0-F15. Durable laws:

- 0x5cf77 IS `memcpy(ds:0x8308, arg, 256)` [verified bytes 0x5cf77..0x5cf95
  == 558bec53565706fc1e078b7508bf08830000b940000000f3a5075f5e5bc9c3,
  self-checked against work/ascend_restored.bin]: `esi := arg; edi := 0x8308;
  ecx := 0x40; rep movs DWORD`. ds:0x8308 is the ACTIVE 256-entry COLOUR
  TRANSLATION TABLE that the blitters consume (14 x `mov al,[eax+0x8308]` in
  0x5d1c1..0x5e5b9, the 0x5cf96/0x5caac family). The t427 label "palette
  update" for this callee is WRONG — it touches no palette. The swap is
  GLOBAL and STICKY (static buffer, no save/restore anywhere).
- 0x76e30(al=pen, ebx=count, eax=dst) IS a byte-fill [verified bytes
  0x76e30..0x76e47: replicates al across a dword then calls 0x7a0c0], i.e. it
  builds a FLAT table mapping every source index to one pen entry.
- SELECTED-CELL LAW [verified asm 0x3bf2f..0x3c118]: gate is
  cellIdx == BYTE[DAT_0043508+0x52] (the cell the UI points at; +0x50 is its
  companion coord, scaled *0x22). Pen := 0xf2, and 0x96 if
  cellIdx == widget WORD[+0xac]; flat-table(pen) installed, blit #1 via
  0x5cf96; THEN, only when cellIdx == widget WORD[+0xac],
  `0x5cf77([ds:0x48c33] + 0x1500)` installs TABLE 21 before blit #2. The
  non-pointing arm 0x3c0cf does the same table-21 install on the same
  widget+0xac equality, else a plain 0x5caac blit.
- TABLE 21 MEASURED [scripts/tSELGREY_block21.py, 40 saves across
  bank-play-20261111-t377 + bank-t1086-preplay; every save self-verified
  (639/479/640/480 + 'DATA'), [ds:0x48c33] == 0xfcdc7c everywhere, blocks
  20/21/22 + the seven ramp slots each ONE variant across 40/40]:
  21[150]=150, 21[242]=193, 87 distinct outputs, grey_frac 0.258. Neighbours
  are degenerate: idx20 4 outputs {14,15,79,87} grey_frac .996; idx22 20
  outputs grey_frac 1.000. (grey_frac = share of mapped outputs whose
  game.pal entry has channel spread max-min <= 8.)
- CONSEQUENCE FOR THE D38 "turn grey" ASK [inferred from the two above]: the
  vendor's selected-tile affordance is a BRIGHTEN (0xf2 -> 0x96 pen plus a
  table that maps 242 -> 193, i.e. up), NOT a grey fill. The grey ramps
  7/8/9/10/13 remain CLASS-gated (0x3bbd6 is gated only by +0x18b bit0 — the
  selector computes ramp and edge colour as one pair: default 13/12, class 0
  -> 7/0, 2 -> 8/117, 3 -> 9/146, 4 -> 10/255), never selection-gated. So
  implementing D38 item 1 as "paint the selected tile grey" would ADD a
  behaviour the vendor does not have; the cited vendor difference is the
  table-21 highlight. Whether the user's "grey" is this highlight or a
  different affordance is an OPEN question for the ruling page, not a
  derivation target (docs/re/_wip_tSELGREY.md F15).


## 22. THE CURRENT-PROJECT BOX (PLBUILD) SHOWS THE ETA AT MEASURED LAW
## (tPROJ-ETA, 2026-11-30)
D38 item 2 (user PLAYTEST 5 verbatim: "In the current project box in the upper
right, when a project is selected, it should display the time to completion
(IE, '30 days until completion')"). The box is PLBUILD, windows.txt 463,8-
632,106 (ln1604, HELPINDEX plbuild) — planet.txt ln151-153 verbatim: "The
rightmost panel at the top of this screen is the Current Project area."
- THE STRING LAW [verified disasm work/ascend_restored.bin base-0, box body
  0x3cbb1..0x3d120; ghp5 attributes the mega-range coarsely to fn 0x3aa0a —
  cite the BODY; static.txt planwin slots #36..#40, one call site each, found
  by the t402 getter census pattern (mov EAX,imm + call 0x21a20)]:
    idle        0x3cf41 getter(36) "No Project"; no-project tail 0x3d143
                APPENDS getter(40) "(No Free Population)" iff WORD[PL+0x42]
                == WORD[PL+0x4c] (pop==used) — the SITE cited for tPROJ-NONE.
    armed       0x3cf65 getter(37) "Pick a Location" (widget BYTE+0xab set:
                a list pick awaits the tile click).
    ordered     NAME line ALWAYS (tail 0x3d096..0x3d0e0 loads planitem name
                0x73e40+item*40+0xa and draws it UNGATED) PLUS the ETA built
                at 0x3cfdc..0x3d004: sprintf getter(38) "%d day%s until
                completion" with the plural pair getter(28)"" iff days==1
                else getter(29)"s". NO leading " - " (the dash is the
                STATUS-LIST slot #139 law only).
    FLAGS gate  0x3cfc0..0x3cfd2: WORD[0x73e46 + item*40] (planitem FLAGS
                u16@+6) & 0x20 != 0 -> NO ETA line. Bit 5 == the special
                one-shot items ONLY (Alien Hospitality / Interstellar
                Trucking / Endless Party / Scientist Takeover — planitem.txt
                flag position 5; census: exactly 4 rows of 39). NO normal
                structure has bit 5, so every human-orderable structure GETS
                the ETA line.
    sentinel    days == 0xffff -> 0x3d00e getter(39) "No Progress".
- T428 WITNESS-B RETRACTED-AND-RESOLVED (not a retraction of pixels): t428
  recorded "the vendor panel shows NO days line (witness B)" from the t1086
  capture — vision re-read this iteration confirms the box reads "Scientist
  Takeover" + thumbnail. Scientist Takeover IS a bit-5 row: the capture sat
  on the EXCEPTION arm; generalising it to a law is what made the port drop
  the ETA line for everything (D38 item 2).
- THE NUMBER [verified 0x39558 -> 0x394d8 -> 0x47010]: IND := WORD[PL+0x44],
  acc := WORD[PL+0x50]; cost := WORD[0x73e48 + item*40] (COST u16@+8; the
  0x394d8 0x17-shipyard and 0x39545 Automation-x3 legs stay named unmodelled
  seams, inherited from t402) [SUPERSEDED for the x3 leg tSYSSCR-14 2026-12-04:
  0x39545 `cmp bl,0x23 / imul eax,3` is item 35 AUTOMATION and the guard holds
  at all 6 call sites -> WIRED as game::buildCostWord; the 0x17 shipyard design
  branch stays unmodelled (needs OQ-019 design-pointer state); income-law.md
  tSYSSCR-14 block carries the 6/6 call-site census]; FUN_0x47010: IND <= 0 -> 0xffff, else
  (cost-acc-1)/IND + 1 == ceil((cost-acc)/IND) — AND NEW: 0x47029..0x4702e
  `cmp eax,1 / jge / mov eax,1` CLAMPS the result to >= 1 (the port's
  labelled clamp-at-0 in statusDays was refuted; pinned both ways).
- SHIPPED: rewrite/src/ui/projbox.{h,cpp} projectBoxLines/projectBoxDays/
  projectBoxNoFreePop (pure); ui.cpp's PLBUILD paint draws name top + line-2
  with a once-per-string witness log "ui planet projectbox \"...\"";
  statusDays clamp fixed. PINS tests/test_projbox_tprojeta.cpp (days law incl.
  the clamp, idle/armed/ordered strings, singular "1 day until completion"
  exact, the bit-5 census == 4, paint wiring + anti-hard-code + gate
  statement); mutation scripts/tPROJETA_mutate.sh; witness
  scripts/tPROJETA_witness.sh. SUPERSEDED by S23: the two-line y-offsets ARE
  statically resolved (the tPROJ-ETA "labelled port choice" note and the
  pb.y1-14 paint guess are both retired by the tPROJNONE esp trace below).

## 23. THE CURRENT-PROJECT BOX IS A THREE-ARM TWO-LINE RENDERER (tPROJNONE,
## 2026-11-30) — D38 item 3 "No Project (No Free Population)" split across two
## lines IS the vendor law. Working log docs/re/_wip_tPROJNONE.md F0-F9.
- THE RENDER IS TWO DRAW CALLS, NOT ONE WRAPPED STRING [verified disasm
  0x3d143..0x3d1b7, work/ascend_restored.bin base-0]. getter(40)'s raw bytes
  carry NO newline/control (static.txt slot 40 payload is exactly
  "(No Free Population)"), and the wrap bound cannot fire (below), so the
  earlier tPROJ-ETA note "appends getter(40) at buffer+4" is REFUTED — the
  movsd x5 at 0x3d181/0x3d1b2 copies the WIDGET RECT into the static template
  0x7d3aa, not text.
- TEXT PRIMITIVE FUN_0002fb38 regparm: eax=draw struct W, ecx=TEXT (proved:
  0x2fb48 stores ecx->[esp+8], 0x2fbbf clones it and scans NUL), ebx=Y ANCHOR
  (added to rect y0 by the per-line draw 0x2f8a0's rect copy 0x2f935..0x2f94f),
  edx=0, pushes (flags=2 CENTRE, ink=-1->0xf3, screen=0xff, bound=0). bound<1
  => 0x2fbaa recomputes bound := [W+0x14]-[W+0xc] = x1-x0. Greedy wrap 0x2fc0e
  breaks at the LAST SPACE (0x2fc2b tracks it); forced break only on 0x0a
  (0x2fbf8). W rect x0@+0xc y0@+0x10 x1@+0x14 y1@+0x18 (0x2f8a0 clip cmps
  0x2f973/0x2f98c/0x2f999; the widget+4 20-byte copy is the same block the
  blit arg-map shp.md S12 uses as a clip rect).
- THE THREE ARMS (line 1 = draw2 0x3d18b ebx=0xa; line 2 = draw1 0x3d123/
  0x3d162, falls THROUGH into line 1):
    IDLE (0x3d143, byte[S+0x68]==0xff): IF WORD[PL+0x42]==WORD[PL+0x4c]
      (pop==used, 0x3d148) draw getter(40) "(No Free Population)" at y0+25
      (ebx=0x19, 0x3d162) THEN fall through 0x3d186 to draw getter(36) "No
      Project" at y0+10. UNEQUAL (free pop) -> jne 0x3d150 skips line 2. THE
      D38-3 SHAPE, fully derived, no ruling needed.
    ORDERED: line 1 = planitem name30 (0x73e40+item*40+0xa stashed [S+0x44]
      at 0x3d0c1), line 2 = ETA sprintf / "No Progress" at y0+80 (ebx=0x50,
      joined via jmp 0x3d141->0x3d17f). FLAGS&0x20 skips the sprintf (0x3cfd2)
      leaving the line-2 stack buffer STALE (t428 witness B).
    ARMED (widget BYTE[+0xab]!=0xff): line 1 = the ARMED ITEM'S NAME (same
      stash 0x3d0c1 runs armed, bx=0xffff helper 0x3c84c), line 2 = getter(37)
      "Pick a Location" at y0+80. REFINES tPROJ-ETA's "Pick a Location ONLY".
- NO-WRAP MEASURED: bound = x1-x0 = 632-463 = 169 px (windows.txt PLBUILD
  463,8..632,106); widest box string "(No Free Population)" = 99 px (smfont) /
  109 px (bigfont) by .fnt per-glyph advance sum (fnt.md advance==width). 60+
  px margin => the greedy wrap 0x2fc0e cannot fire on ANY box string. The
  .shp font record (slot WORD[0x6fd9c]=44=17np.shp) face is undecoded
  (tPOPUPLAYOUT residue, measured pitch 12 between the two .fnt faces); the
  proxy faces bound it, so "wraps" is REFUTED within that bound, "no wrap" is
  the honest reading.
- SHIPPED: projbox.{h,cpp} projectBoxLines idle arm returns
  {"No Project","(No Free Population)"} iff pop==used; projectBoxLine2Y
  returns the cited anchor (25 idle-pair / 80 armed-ordered / -1 none); the
  armed arm returns {armed-name,"Pick a Location"}. ui.cpp PLBUILD paint draws
  line 2 at pb.y0 + projectBoxLine2Y (retires the pb.y1-14 guess). Pins
  tests/test_projbox_tprojeta.cpp projbox_nofreepop_pair_tprojnone +
  projbox_paint_wiring_tprojnone; mutation scripts/tPROJNONE_mutate.sh.
  RESIDUAL: the .shp face's exact glyph widths (does not affect the no-wrap
  conclusion given the 60px margin).
