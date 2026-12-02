# tSYSSCR-5 — S2b/S3 RUNTIME WITNESS AT 0x2837d (working log)
Task: docs/STATE.md NEXT ACTION (2026-12-01). Acceptance = slot word + 256B
table + blit rect at 0x2837d during a live state-16 paint; same dump resolves
the S3 list-slot [0x6fd44+2*state].

## F0 — SAVE-STATE READ OF THE "RUNTIME FIXUP" GLOBALS (free, pre-debugger)
scripts/tSYSSCR5_slotread.py over work/r1/bank-t1086-preplay (6 saves, H=136,
dims+DATA signature verified each). THE GLOBALS ARE NOT ZERO IN SAVE RAM —
tSYSSCR-4 F8's "runtime fixups, zero in the restored image" is only true of
the RESTORED IMAGE; a live save holds loaded values:
  [0x48c33] = 0xfcdc7c in 6/6 saves (matches tSELGREY's 40/40 base — the
    translation-table block base; block21 head 309731329e..., distinct 87,
    block22 head identity-ramp distinct 20 — both reproduce tSELGREY exactly).
  word[0x6fd44 + 2*i] i=0..17 = IDENTITY 0,1,2,...,17 in 6/6 saves. So the
    "slot table" is an identity map AT SAVE TIME (map screen): slot k -> record
    k. The slot==-1 branch (install table 22) is NOT the steady state.
  [0x4846a + 4r]>>16 and [0x4846c + 4r]>>16 = 0 for r=0..3 (nraces word
    [0x13b96]>>16 = 4 in this save). THE LIB HANDLES ARE ZERO AT SAVE TIME —
    consistent with per-screen lib open/close: the emblem lib is CLOSED on the
    map screen, so only a LIVE stop inside the paint sees the handles. This is
    exactly what the debugger leg must witness.
  race record 0x12e16+0x1ee*r: r0(+2=0,+8=101) r1(1,101) r2(6,98) r3(2,92) —
    +8 colour family bytes as F8 described.
  ds:0x9f10c (the lib-id string pushed to 0x1fc34 as eax) = EMPTY STRING in
    save RAM — either the string is written per-paint, or 0x9f10c is a
    struct/word not a C string. Resolve at the stop (dump 32B).
  ds:0x48c44 = ASCII "GIF87a\x80\x02\xe0\x01\xd7" = a GIF87a header 640x480
    GCT-present (packed 0xd7 -> 256-entry GCT at 0x48c51)! The 0x48c44 push is
    NOT a 256B colour table — it is a SURFACE/GIF descriptor. tSYSSCR-4 F3/F8's
    "pushes 0x48c44 as the table argument" REFINED: the table-install branch
    (0x2833c call 0x5cf77) is the only table path; 0x48c44 is the destination
    surface descriptor (the screen GIF header).

## F1 — ARG MAP AT 0x2837d (static esp trace, to verify live)
At the call (10 args, add esp,0x28): [esp+0]=win+4, +4=shape (0x1fc34
(libid 0x9f10c, dx=slot word[0x6fd44+2*iter])), +8=0, +0xc=0,
+0x10=[0x4846a+4r]>>16 (lib handle A), +0x14=[0x4846c+4r]>>16 (lib handle B),
+0x18=0x48c44 (GIF87a surface), +0x1c=0, +0x20=0x10000, +0x24=0x10000,
+0x28=flag (1 iff [race+3]==-1, which also installs table 22 via 0x5cf77).
FLAG BRANCH GATE: 0x282e3 tests [win+0x19]>>0x18 & [race_rec+0xd8] (visibility
mask) — races failing it draw NO emblem; 0x282ff cmp byte[race*0x1ee+0x12fd6],0
/ cmp esi,race — player-race special-case.

## F2 — DEBUGGER SESSION PLAN
Legs (BP cs:P0+off, code BP per t299/t302/t305 laws, core=normal, FirePat):
  emblem_blit 0x2837d  (state-16 paint fn 0x26b8f..0x28e6e)
  list_blit   0x2cdcc  (S3 planets-list scaled blit, scale 0x5555)
Drive: title -> BREAK -> arm -> RUN -> enter campaign -> click home star
(state 16). At each stop: EV eip attribution, EV regs, MEMDUMPBIN ss:esp 40
(the 10 args), MEMDUMPBIN ss:0x242000+0x4846a 0x40 (handles live),
ss:0x242000+0x6fd44 0x24 (slots live), ss:[win] rect, ss:0x242000+0x9f10c 32
(libid bytes), and [0x6fd44+2*state] for S3. t303 census safety: arm only
around POLLED clicks; bank cap small; BPDEL fired idx -> RUN -> liveness.
IF 0x2837d NEVER fires while the system view paints -> honest negative: the
header disc is NOT the emblem blit -> F10 child-widget vtable paint
(0x26ec1..0x26ee1) becomes the named next trace.

## F3 — SAVE-RAM READ OF THE LIB MANAGER ds:0x9f10c (free, pre-debugger)
ds:0x9f10c is NOT a string — it is the SHAPE-LIB MANAGER struct (the eax arg
0x1fc34 expects: [mgr+0x2eec] count-check, [mgr+0x7d0] record table, stride
50 = name up to 41B + dword fields). NAME TABLE MEASURED (bank-t1086-preplay,
H=136, scripts/tSYSSCR5_slotread.py + /tmp probes): slots 0-6 DATA\SMRACE{19,
02,11,00,09,05,06}.SHP, 7-13 LGRACE (same race order), 14-20 SMSHIP, 21-27
DKSHIP, 28 gizmos, 29 PLANETS, 30 planitem, 31 restree, 32 raceflag, 33
racering, 34 smhome, 35 shipicon, 36 listbox, 37 help, 38-40 planres/planind/
planpro, 41 14intel, 42 smraces, 43 9endgame, 44 17np, 45 0OPENING, 46
1STARMAP, 47 3CFGNEW, 48 7RACESEL, 49 8SHIPDES, 50 13NEGOT, 51 16BATTLE,
52 SUNS, 53 lanes, 54 nebulae, 55 shield, ... 144 records, table ends at 143
(145+ empty). [mgr+0x2ee8]=12776128 (loaded-bytes?), [mgr+0x2eec]=-1 in the
save (closed state). THE EMBLEM PAINTER LOOP (0x28262..0x283e2, re-read):
iterates RACES (bound [0x13b96]>>16 = 4 in the save), EDI=4*(race+1):
  lib handle A = [0x4846a+4r]>>16, B = [0x4846c+4r]>>16 (ZERO in save =
  per-screen lib open/close — the debugger must catch them live);
  shape struct = [win+4] (0x1fc34(mgr=eax arg 0x9f10c... wait — eax at the
  call = 0x9f10c pushed; 0x1fc34 esi=eax=mgr, edx=slot word -> record table
  mgr+0x7d0 + (19*slot)*4-ish index, returns SHAPE PTR);
  slot word = word[[lib]+0x6fd44+4*(race+1)] — in SAVE RAM the 0x6fd44 table
  is IDENTITY (0,1,2,...,17 at word stride 2) => slot(race r)=r+1;
  flag [ebp+0x2c] at 0x5d5a1 = 1 iff race-rec byte[rec+3] != -1 (0x28324
  branch INVERTED vs tSYSSCR-4 F8's reading): flag==1 -> TABLE blit 0x5cf96
  (0x5e10b test [ebp+0x2c],1 -> 0x5cf96), flag==-1 -> raw 0x5caac AND the
  0x5cf77 install of table 22. ARG MAP at 0x2837d (10 args): shape=[esp+4],
  0,0, libA, libB, 0x48c44, 0, scale 0x10000, 0x10000, flag. NOTE 0x5d5a1
  tail (0x5e10b..0x5e147) passes args 8..12 = the SAME 5 (shape,0,0,libA,libB)
  straight to 0x5cf96/0x5caac — the rect comes from the SHAPE RECORD + win
  offsets INSIDE the blitter, NOT from esp+0x10/0x14 (tSYSSCR-4 F8's
  "rect [ebp+0x10]-0x82" note is WRONG for this call site; corrected here).
RETRACT PART OF F0: [0x9f10c] empty-string note — it's the mgr struct head
(zeros when closed), not a lib-id C string.

## F4 — STATIC CONSEQUENCE: THE EMBLEM IS smrace{NN}.shp RECORD race+1
The lib handle array is PER-RACE (0x4846a+4*race) and the record table names
SMRACE per race; slot word identity => emblem = smrace[race].shp record
(race+1) drawn scale 1.0 through the per-race colour table at 0x48c44 (the
table 0x5cf77 installs when flag==1; 0x48c44 itself is a GIF87a 640x480
surface header in save RAM, i.e. the DEST surface arg, NOT a table — F0).
NEXT STATIC CHECK (free): census smrace00..20 + smhome record sizes for a
14x14 bbox; pair-model fit vs the measured disc (tSYSSCR4_sundither model).

## F5 — FULL ARG MAP + LIB-MANAGER LAW (disasm re-read + save-RAM census;
SUPERSEDES F3's arg sketch and F4's record claim)
F5a ARG MAP at 0x2837d (esp-traced byte-exact): 0x1fc34(mgr=eax 0x9f10c,
slot=edx word[0x6fd44+2*iter]; stack args (0, libA, iter, 0x48c44, 0x10000,
0x10000, flag)) -> eax=SHAPE PTR; then 0x5d5a1(win+4, shape, 0, libA, iter,
0x48c44, 0, scale 0x10000, 0x10000, flag). At 0x5d5a1 BOTH scales==0x10000
AND arg7==0 => JUMP 0x5e10b TAIL: test flag,1 -> TABLE blit 0x5cf96(win+4,
shape, 0, libA, iter) ELSE raw 0x5caac — the scaled path 0x5d5cd is NOT
taken by the emblem call at all (tSYSSCR-3's "scaled blitter" label applies
only to the 0x5555 sites like 0x2cdcc). FLAG LAW: flag=1 iff race-record
byte[rec+3]==-1 (0x28324 cmp ecx,-1; ecx=[ebp+3]); MEASURED race bytes
+3: r0=0 r1=0 r2=0 r3=0xff (bank-t1086 41.sav) -> race 3 TABLE blit (table
22 installed by 0x5cf77 at 0x2833c), races 0..2 RAW blit.
F5b LIB MANAGER ds:0x9f10c (0x1fc34 prologue law: esi=mgr, edi=slot, record
= mgr+0x7d0+50*slot; guard slot<0xc8, [mgr+0x2eec]!=0): NAME TABLE read from
bank-t1086-preplay 41.sav stride 50: 0-6 SMRACE{19,02,11,00,09,05,06},
7-13 LGRACE same order, 14-20 SMSHIP, 21-27 DKSHIP, 28 gizmos, 29 PLANETS,
30 planitem, 31 restree, 32 raceflag, 33 racering, 34 smhome, 35 shipicon,
36 listbox, 37 help, 38-40 planres/planind/planpro, 41 14intel, 42 smraces,
43 9endgame, 44 17np, 45 0OPENING, 46 1STARMAP, 47 3CFGNEW, 48 7RACESEL,
49 8SHIPDES, 50 13NEGOT, 51 16BATTLE, 52 SUNS, 53 lanes, 54 nebulae,
55 shield, 56-118 battle/expl/bullet/orb, 132-142 planal00..10, 143 20RES,
144 TESTDLG; table ends (145 empty). THE S3 LIST BLIT 0x2cdcc slot
[0x6fd44+2*state] indexes THIS table: state 29 = planets.shp (tSYSSCR-3's
"planets.shp scaled blit" CONFIRMED at the name-table level).
F5c SLOT TABLE word[0x6fd44+2i] = IDENTITY 0,1,2,... in 582/642 banked saves
(the in-game banks t289/t438 included — handles NONZERO there: [0x4846a+4r]
>>16 = e5/3b/e4/18e r0..3, [0x4846c+4r]>>16 = 3e/e7/191/e8 — lib handles
ARE live in save RAM; the 60 zero-handle saves are title/pre-campaign).
=> emblem iter i = NAME-TABLE ENTRY i (identity slot) = SMRACE file per the
scrambled load order; the SECOND blit 0x283cd raw-draws record byte[rec+2]
(r0->0, r1->1, r2->6, r3->2 = the smrace FILE NUMBER per race) from slot
word[0x6fd86] = table idx 33 = racering.shp?? NO — 0x283af loads dx=[0x6fd86]
as the SLOT and eax=byte[rec+2] as the STACK record arg (arg order differs
from blit 1: (rec, libA, libB)). RESOLVE LIVE: which file handle 0xe5 is, and
the shape struct's rect.
F5d SIZE KILLER for F4-as-written: smrace*.shp records are 100x100,
smhome 52x52, raceflag 15x25, smraces 100x100, suns 76..133 px (census
/tmp/libcensus.py) — NO 14x14 record anywhere in the emblem families, and
the emblem blit is scale-1.0. So EITHER the shape rect arg clips a 100x100
record down to 14 px (0x1fc34's loader/rect args carry iter + 0x48c44 +
scales — rect resolution happens inside 0x1fc34/0x5cf96, NOT statically
resolved here) OR the header disc is NOT the emblem blit and F10's
child-paint dispatch 0x26ec1..0x26ee1 (call [ecx+4] msg 0xfffffe2d over the
child list [esi+0x67], count [esi+0x6b]) is the real painter. THE DEBUGGER
LEG DECIDES: arm 0x2837d + 0x283cd + 0x26eda + 0x2cdcc, dump at each stop
args (esp+0..0x28), shape struct, ACTIVE TABLE ds:0x8308 (256 B),
ds:0x4846a..+0x40, ds:0x6fd44..+0x50, and the win+4 dest rect.

## F6 — DEBUGGER SESSION 1 (run work/r1/dbg-tSYSSCR5-a1-20261201-171744):
FOUR-LEG ZERO FIRE — honest, WEAK (no liveness control). Rig
scripts/tSYSSCR5_session.py (composes r1_dbg_session v2: BREAK lottery won
attempt 1, core=normal CONFIRMED in session.conf, 4 legs armed BPLIST-verified
3x, star click (182,284) entered the system view (diff=94712 entered=True
DAT_43504 delta Icarus->Vega, screenshot 11_star0_screen.png SHOWS the state-16
view WITH the header sun disc), 100 s armed hold, whole-log FirePat census
{embl1 0x2837d:0, embl2 0x283cd:0, child4 0x26eda:0, listblit 0x2cdcc:0}; pty
ESC[42m stop lines exist only at BREAK points (DOS-idle IPs) — zero leg fires
is REAL, not a detector miss. MGR PRECHECK PASSED: ring-save slot0 name
'SMRACE19.SHP' == prediction (mgr struct at ds:0x9f10c CONFIRMED live).
Interpretation limits: (a) no CONTROL leg was armed, so "arms work" is
unproven this run (t308 precedent: cold leg 0x28ec2 fires 1x per star click,
same fn region — arms in this region DO work historically); (b) the click's
open-paint fell INSIDE the armed window, so if the header paints at open,
0x2837d had its chance and missed; (c) the view may be STATIC without input
— the emblem/backdrop/list paths may only run on full-window damage, which a
dial rotation forces. Session 2 MUST add control leg 0x28ec2 (w43504, fires
on the star click itself) + paint-path entries 0x26b8f (state-16 paint fn) +
0x26f10 (backdrop blit, slot [0x6fd52+2*batmode]@(0,0x150)) and FORCE repaints
(dial clicks) inside the armed window. Verdict harness bug (set-not-JSON at
verdict write) fixed post-run; census/hits/log banked.

## F7 — BLIT ARG STRUCTURE STATIC RE-READ (0x5d5a1/0x61058/0x1fc34; the
session's raw arg dump decides the last ambiguity)
0x5d5a1 fast tail (scales both 0x10000 AND arg[ebp+0x20]==0 -> 0x5e10b) hands
args 0..4 straight to 0x5cf96 (table) / 0x5caac (raw). 0x5d5a1's SIZE probe
0x61058 (disasm 0x61058..0x61080): esi = [arg0 + 8 + 8*arg1] + arg0, then
w = [esi+0x10]-[esi+8]+1, h = [esi+0x14]-[esi+0xc]+1 — i.e. ARG0 = LOADED LIB
IMAGE BASE, ARG1 = RECORD INDEX, and a lib image carries an 8-byte-stride
INDEX ARRAY at +8 of (u32 rec_off, u32) pairs, record header L,T,R,B at
rec+8..+14 — EXACTLY the on-disk .shp layout load_lib() uses (starts[] =
u32s at 0x10+(j-1)*8, header at start-0x10). So the emblem blit arg0 is the
LIB IMAGE (0x1fc34's return), not a window record. CAVEAT: my linear disasm
of 0x1fc34 misaligns at 0x1fc8d (.byte garbage from 0x1fc8d..0x1fca0 — the
0x8b 0x84 0x85 mov with disp32), so the exact return of 0x1fc34 (cached
mgr[slot] lib ptr vs fresh load) is [inferred]; the push-order esp trace at
0x28377/0x2837c put win+4 at callee [ebp+8] and the 0x1fc34 return at
[ebp+0xc], which CONTRADICTS 0x61058's (base, index) usage — one of the two
readings is wrong; the LIVE arg dump at 0x2837d (a[0..11] raw, banked by
bank_stop5) settles it: whichever arg is a heap pointer into a loaded lib
image (header magic + index array) is arg0 of 0x61058.
CONSEQUENCE FOR THE FIT: the drawn record = lib[slot word [0x6fd44+2*iter]]
record arg1, rect from the lib's own header (NOT a caller rect) — so the
14x14 header disc must be a 14x14 RECORD of the slot lib OR clipped by
0x5cf96 internals. smrace*.shp records are 100x100 (F5d) — so if the emblem
blit draws 14x14, the clipping/size law lives INSIDE 0x5cf96/0x5caac (rect
clip arg [ebp+0x14] = the 0 pushed at 0x28366, or the window clip), OR the
disc is painted elsewhere (child vtable 0x26eda leg). The session answers
which.

## F8 — DEBUGGER SESSION 2 (tSYSSCR5b, work/r1/dbg-tSYSSCR5b-a{1,a2}-20261201-18*):
CONTROL LEG FIRES, ALL SIX PAINT LEGS ZERO — ATTRIBUTION REFUTED.
Legs armed 7 (embl1 0x2837d, embl2 0x283cd, child4 0x26eda, listblit 0x2cdcc,
ctrl43504 0x28ec2, paint16 0x26b8f, backdrop 0x26f10), BPLIST-verified each
arm; phases baseline/star1/viewrepaint (star click (182,284) ENTERED system
view — diff=94712 entered=True DAT_43504 delta — then inside the armed window
a second star click (182,285) + dial keys Down,Down,Up,Up,Left,Right to force
repaints). BOTH attempts identical: PTY WHOLE-LOG CENSUS
{embl1:0 embl2:0 child4:0 listblit:0 ctrl43504:2 paint16:0 backdrop:0}.
ctrl hit 1 tag star0_182x284#0 wall 18:20:18 (view entry), hit 2 tag
viewrepaint#0 (re-click). eip_file_off of ctrl hit == 0x28ec2 EXACT — arms
work and address mapping is correct; session-1 raw-pty census already proved
the detector sees stops. CONCLUSION: during view ENTRY + forced repaints, the
DAT_43504 state writer (0x28ec2, fn 0x28e70 prologue 0x28e70, called from
0x27332 INSIDE the 0x26b34 blob) fires, but NONE of the five blit/paint sites
in the same blob region fire. The tSYSSCR-4 attribution "the state-16 paint fn
0x26b8f..0x28e6e paints the header disc on view paint" is REFUTED at witness
level: those sites are not executed on view-entry/repaint. ctrl-hit register
bank (hits.json): esi=0xfd2310 (window), ebp=0x247a4c, ebx=0x10, ecx=edx=1;
slot_words banked identity [0,1,2,...] matching the save-state read (F9).

## F9 — SAVE-STATE + STATIC CROSS-CHECKS (this iteration):
(a) slot words word[ds:0x6fd44+2i] = IDENTITY i for i=0..17+ (save 41-43,
bank-t1086-preplay; matches live debugger bank) — the emblem slot table is a
plain identity map, so "slot word selects lib" collapses to iter-index.
(b) STATIC REACHABILITY (scripts/tSYSSCR5_gifcheck.py + scan): ZERO direct
E8/E9 call/jmp anywhere in restored.bin to 0x26eda, 0x26f10, 0x2837d, 0x283cd,
0x2cdcc, 0x28ec2, 0x26b34; only 0x27ef0->0x28264 and two jcc into 0x26b8f.
BUT 60 absolute dword pointers INTO the blob 0x26b34..0x28e6e exist in data
(image offsets 0x2e4..0x88608), entry 0x26b34 referenced at data-seg 0x88604
(= live 0x247a54, docs/re/debugflags.md:51) — the blob is a POINTER-DISPATCHED
window-message handler family. F8's ctrl hit (0x27332 inside the blob calls
0x28e70) proves the blob IS executing live. The blit sites are branch-targets
inside it that view-entry/repaint does not take.
(c) THE 0x48c44 "256-byte translation table" IS A 640x480 GIF87a IMAGE
(102,790 B, 256-colour palette) in the data segment at runtime
(scripts/tSYSSCR5_gifcheck.py on bank-t1086-preplay/41.sav, H=136,
lin 0x28accc head 'GIF87a' 640x480). Its pixels AT THE DISC RECT
x482..496 y15..28 are indices {248,251,252,253} — NOT the measured disc ramp
{82..87/113..119/228..233 + core 15}. So 0x48c44 is NOT a translation table
and NOT a source containing the disc; tSYSSCR-4 F8's "table 0x48c44" reading
is wrong (it is a loaded full-screen GIF buffer — dest or splash). No further
GIF behind it in RAM.
(d) caller census: 0x5d5a1 (scaled blitter) has 25 callers incl. 0x2837d and
0x2cdcc; 0x5caac (raw blitter) 75 callers incl. 0x26f10, 0x283cd; 0x5cf96
(table blitter) 18 callers NONE of them in the 0x26b34..0x28e6e blob — the
table blitter is called from 0x14dfc..0x154ba and 0x3120a..0x3c083 regions;
0x56ad4 (called immediately after the DAT_43504 write at 0x28ed8) has 44
callers spread app-wide — candidate invalidate/paint-request fn.

## F10 — NEXT ROUTE (tSYSSCR-6, named): dispatcher witness, not blit witness.
The paint path is reached by MESSAGE DISPATCH through the pointer table at
data-seg 0x88604-area into the 0x26b34 blob (entry prologue: esi=eax=window,
msg=dx at [esp+0x38]). Next session: arm ONE leg at the blob entry 0x26b34
dumping msg(dx), window(esi) + the branch-relevant words, plus 0x56ad4 entry
(44-callr common fn, fired at view entry per F8 ctrl-bank ret0=0x28ed8), then
let the branch targets be DERIVED from which msg values arrive at entry vs
which legs fire — empirical handler map instead of guessed blit sites. If
msg==paint arrives and NO in-blob blit fires, the header disc is painted by
another window proc entirely (pointer table has 60 entry points; dump the
whole table 0x88604..0x88700 area from a live bank and correlate handlers).
CAVEAT for next session: bank_stop5's mgr/lib dumps read ds offsets WITHOUT
the BDA shift in the debugger address space (ctrl-bank lib_handles read as
garbage; ring-save read path D_BASE+off+H is the correct law) — fix
bank_stop5 or ignore those fields.
