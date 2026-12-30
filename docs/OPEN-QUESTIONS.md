# OPEN QUESTIONS — live closeout ledger (v2, strict-close)

Statuses: open | CLOSED. Nothing else. A question closes ONLY with cited
evidence (Ghidra address / extracted-file offset / pointer-law guest-phys
measurement from a named capture) + the rewrite site upgraded + docs/re/
updated + a gate or test pin. FINAL-DEFAULT is not closing (docs/GOAL.txt).
v1 full evidence text for every row: archive/ralph-v1/OPEN-QUESTIONS.md.
v2 FULL LEDGER (every CLOSED row's complete evidence text, archived
2026-11-03 when this file was slimmed to open rows + pointers):
archive/state-v2-full/2026-11-03/OPEN-QUESTIONS.md (md5 e897be73e0fd4b06cb51aa0881c0ff5d).
Full per-iteration working notes for ALL of v2: archive/state-v2-full/2026-11-03/wip/.
Do-not-retry prohibitions: docs/REFUTED-ROUTES.md.

Format: ID | area | question | status | what closes it (in-hand route)

OPERATIONAL STATE (t439, 2026-11-20): a LIVE production game exists again
(pid 1182156, TL expiry 2026-11-22 12:02:26, ring banking 10 s, resumed to the
strategic map at turn 1086). This changes NO status cell: the three open rows
below stay open under strict-close. It does mean their live-capture routes are
executable again — OQ-016 Phase-Bomb nuke-law sub-capture, OQ-019 sugar-cube
session (scripts/r297_order_session.py), OQ-027(a) heap tune-table capture.
Recovery procedure + the window-origin/input laws: docs/re/selfplay.md
"GAME-RING RECOVERY LAW (t439)".

OQ-005 | shp | .shp shape-library codec: in-record DIMS location for the
80-record residual class (container CLOSED 208/208; grammar CLOSED t61-t69)
| CLOSED 2026-11-09 t367 — D1 USER RULING, the row's own named closer | CLOSING (t367): USER RULING 2026-11-09 12:45:01 (from ruling page; duplicate submit 12:45:31, applied once), docs/DECISIONS.md, verbatim: "USER: D1 mouse k5/k6/k7 = keep as-is / D1 batch 41 dispositions = accept all 41 / D1 A6 keep=True, A7 keep=True, A8 keep=True / D1 B-rows misidentified = none" + notes (A series keep as historical curiosity; B3 = star-map research menu button icon; B4 unrecognized; B5-B16 new-game menu, B17-B29 planet-screen manufacturing indicators). The ask's closure bar was the ruling or a drawn-frame capture (R13 bars self-grading) — the ruling landed. t367 MEASURED (shp.md S28): k5/k6/k7 signed-bbox dims 78x47 walk 47/47 rows, planes byte-identical md5 b2d049bbf5b571bfc4ea3b97db7a4fa7 (census 543287, nonzero 3666); rewrite corner-anchor gate fallback (shp.cpp decode(), TEST shp_corner_anchor_fallback_t367) admits EXACTLY these 3 corpus-wide — cos_star k40..k51 / 1starmap k1 / sg50expl k9 stay rejected per the vendor blit -1 gate @0x5cb2b (S25.2). Decision sheet rebuilt via generator (dispositions final: 40 NO-ASK + 1 JUNK-CERTAIN + 3 KEEP-RULED). Residue render-fidelity testimony (B5-B29 top-part chain) banked shp.md S28 — not a ledger row. | CLOSED PORTION (full evidence: archive 2026-11-03 + shp.md):
control-byte grammar verbatim FUN_0005caac 0x5cca3..0x5ce77 (shp.md S9); blit
5-arg law + stream=PAY+(tsz|u64dir[k-1])+0x18 (S12/S14); runtime table uniform
delta{sel0:8,k>=1:24} 4 libs x 43 selectors live-RAM (S17 r1_shp_ramtable.py);
corpus MEASURED 208 libs/1557 recs/1484 decode-pass; dims-gate + span-bound
validator artifacts corrected t182/t197 (shp.md S18/S21 — do NOT re-litigate
those 31 records, they decode); cos_star selector law t200 (SEL=4*[star+0]+
cls ladder; k40..k51 addressable-empty, k52..k54 unreachable); pop-slot library
= 17np.shp (t254). CODE SITE: rewrite/src/formats/shp.{h,cpp} ShapeLibrary
(container laws, blit-faithful clamp, 4096 dims cap) + tests/test_shp.cpp.
RESIDUE (80 records/31 files, decomposed t278 shp.md S24.2): 25 zero-byte
ladder slots + 12 cos_star k40..k51 + 4 invalid-dims (mouse k6/k7, 1starmap k1,
sg50expl k9) + 2 t197 demotions (mouse k5, sg64expl k0) + 3cfgnew k12 (vendor
EOF truncation). W3 route EXECUTED NEGATIVE (all 75 decoder sites read dims
from record header only; docs/REFUTED-ROUTES). Closure class = human-verifiable
drawn frame (R13 blocks self-grading) OR user ruling on the shipped decision
sheet work/r1/shp_png/decision-sheet.md (88 rows, docs/DECISIONS.md D1) OR a
vendor draw-capture session. Blind sweeps FORBIDDEN (R2). Default in force:
decode per S16 V/A law, residual skip-and-warn in tooling only (rewrite renders
its own vector art; codec = validation asset). T328 FEASIBILITY PASS (shp.md
S25, cited): of the 44 C-rows, 39 are CITED-NO-WITNESS (12 cos_star k40..51
zero dims every slot -> blit -1 gate @0x5cb2b draws nothing; 25 ladder slots
zero STREAM bytes span==header + batfx.txt battle attribution; 1starmap k1
zero-stream + no selector), 1 junk-certain (3cfgnew k12 vendor EOF
truncation — t423 MEASUREMENT: the truncation is IN THE SHIPPED ARCHIVE
(ascend01.cob blob size 27349 == extracted twin md5 b2550068bb6260f8980d5de65d680db4,
scripts/t423_f5_sibling.py), rows 0..~54 walk clean (bbox glyph y25..79),
so the vendor PAINTS the orb glyph + resident-bytes rows; the port
partial-paints via walkRows partialOk on the LAST record only (rewrite/src/formats/shp.cpp,
TEST shp_span_free_t197 flipped to assert k12 decodes with glyph content —
docs/re/_wip_t423.md F5b/F10 witness shot), 1 UNREACHABLE (sg64expl k0 combat, t323), and ONLY mouse
k5/k6/k7 remain witnessable — real art 46x77x2038B with dims u16@rec+0
(EXACT-H walk; t196 "not walkable" was canonical-slot-only) vs canonical
u32@+0x10 zero-component: a dims-slot-location dispute. T330 DRAW-CAPTURE
EXECUTED (run work/r1/dbg-t330b-20261107-080216, shp.md S26, cited): 4
live deref stops inside mouse.shp (records k0/k2) MEASURE draw-time dims =
u16 pair at rec+0 stored [H-1,W-1], u32@+0x10 REJECTED; blit_refuse 0 fires
whole-log; mouse.shp is on the blit path (bar-panel glyphs) loaded OUTSIDE
the 200-slot cache. C27-C29 'invalid dims' premise REFUTED ((46,77) = 78x47
valid under the +0 law); their drawn-frame witness stays impossible (no
selector names k5/k6/k7; CURSORSHAPE 2 only) -> they remain in the human
ask re-classified 'valid dims, no selector'. ROW STAYS OPEN strict-close:
generalizing the +0 law beyond mouse needs per-library witnesses (corpus
+0x10 uniformity check fails 1526/1567). T344 SELECTOR LAW + LIVE CORNER WITNESS (shp.md S27, cited): the MOUSE.SHP referrer IS an immediate — pool-relative imm 0x1764 at fn 0x309d4 0x309f9 (t328 zero-u32 scan scanned 0x84314, wrong value under the OQ-004 law); geometry query fn 0x64ea9->fn 0x61058: W=u32[rec+0x10]-u32[rec+0x8]+1, H=u32[rec+0x14]-u32[rec+0xc]+1, hotspot fn 0x6108c=int32[rec+8]/u16[rec+0xc]; FILE MEASURED 12/12 records bbox-diff == u16-pair+1 (slots AGREE on size, SIGNS carry the anchor) — k5/k6/k7 'zero-component' was one half of a signed bbox pair; k4..k7 are ONE 78x47 glyph at the four screen-corner anchors. Selector law fn 0x54650 (held->id1, release->id0) + mode chain 0x5473b..0x547a6 (cursor pos (0,0)/(0,639)/(479,0)/(479,639) -> id=mode+4). LIVE run work/r1/dbg-t344d-20261108-161132 leg cur_req=0x30AA7: root click (0,0) -> id 4 rec 0x48b=k4, (799,0) -> id 5 rec 0xc99=k5 (lib 0x2EC03C byte-exact TOC); exact edge required (guest 630 fires nothing). C27-C29 re-classified: valid dims, SELECTOR KNOWN (corner modes, TL/TR live-witnessed), drawn-frame pixels capture-limited (zero blit_deref at k5/k6/k7 offsets; corner glyph not drawn through FUN_0005caac in captured play). ROW STAYS OPEN strict-close: pixel MATCH never landed; generalization beyond mouse still needs per-library witnesses; D1 ask unchanged in substance. T347 DECISION-SHEET REBUILD (2026-11-09, ZERO capture, moves NO row): generator scripts/r1_t278_decision_sheet.py verified to run post-slim and reproduce decision-sheet.md BYTE-IDENTICAL (md5 54f07195806cd8cfe6b30c0d2db37ce9) from banked inputs only (index_t278pristine.txt + ids.tsv; all quotes/citations live in the script — no _wip dependency, none repointed). It now writes index.txt too (pointer header + identical bytes), repairing the t182-dumper-clobbers-index.txt pitfall structurally. Each of the 44 C-rows carries a cited DISPOSITION from the law table (S25/S26/S27 + t323), and the script ASSERTS the split: MEASURED 40 NO-ASK + 1 JUNK-CERTAIN (3cfgnew k12) + 3 ADJUDICABLE (mouse k5/k6/k7) = 44, i.e. 41 rows leave the ask. The assertion earned its keep: the author's hand-count of 38 failed the first run. Stale premises purged from the sheet (mouse 'invalid dims / only paint-capture could resolve'; k5 'W=0 H=46' half-pair; '16-record dims-unknown remainder'). docs/DECISIONS.md D1 rewritten to the t347 shape and the 10status/2savegam/4loadgam triad (A6-A8, user: 'possibly junk data') promoted from 'restatement only' to a live keep/junk call. HONEST NEGATIVE: no new measurement was produced — the ask shrank on paper only, the blocker is USER TIME, and R13 still bars self-grading. The k5/k6/k7 pixel route retired UNEXERCISED by the ruling, not refuted. | closed-by-ruling t367

OQ-016 | loop | campaign per-turn constants: income formula, pop growth
curve/cap, starting items, build order, expansion cadence, home placement
| open | CLOSED SUB-LAWS (full evidence + retraction history: archive
2026-11-03 + docs/re/income-law.md): income channel law 138/139 battery (pin
campaign_channel_law_oq016); POP GROWTH pop==+0x42 UPOP dots, counter-50,
colonise :=2 (verified chase capture r1deep-20261007-224831); BUILD QUEUE + AI
SELECTOR LAW (queue 1/planet, acc+=stored IND 0x39005, complete acc>=COST
0x390a3, selector queue-empty-only caller 0x3ead6, COST/IND>=70 abort; rewrite
buildPhase pendingItem/buildAcc + pin campaign_build_queue_law_oq016); POP-CAP
recalc +0x4a = clamp(0..100, +0x55 + MPOP sum ALL active slots) 72066/72066
(income-law T33 — t31/t32 '+2 residual' was the missing +0x88 harness artefact,
RETRACTED); +0x55 seed law nb//3+5 @0x37f84..0x37f9e + pin
campaign_pop_cap_seed_law_oq016; TERRAIN GENERATION LAW end-to-end (rng%5 size,
rng%11 row, draw chain @0x37eb7..0x37ee0, T36); terrain-mutation via item-36 +
world-gen |8 rock only (t29b 40k-sample census); HOME JOIN MEASURED t270
(DWORD[0x12e1d+race*0x1ee] == star base NAME-0x1C; trust turn>=1 only, turn-0 =
template residue) + home placement RUN-LOCAL (11 distinct sets/11 lineages;
rewrite pickHomeStars was a documented MISMATCH (deterministic max-min BFS) —
SUPERSEDED t295 by the cited HOME-STAR DRAW LAW, see S-T295 below);
pending-build reserves its
slot (t271: byte1:=item id, word2 bit0 CLEAR — pending IS ring-observable).
ATTRIBUTION FIXES t273 (binding for all future mining): owner INDEX byte +0x56
(NOT handle u16+0x54); stale-echo pairs mint phantom deltas; the t251 mine is
VOID on both bugs; damage-vs-non-at-war-owner STILL ZERO corpus-wide.
RESIDUE (each with a route): (1) Phase Bomb nuke law — t326 PREFLIGHT
MEASUREMENT 2026-11-07 (docs/re/income-law.md S-T326 + docs/re/_wip_t326.md
S1-S5, tool scripts/r326_precensus.py exit 0): known-tech mask field LOCATED
(ds:0x7478e+0x4b*i bit(1<<race), count word ds:0x74744; cheat-body law);
race 0 AND 2 ALREADY OWN row13 Molecular^Explosives at t=1086 (research leg
vacuous); cidx-70 carriers ZERO in 30 ship rows; 30 owner-0 ORBITAL Shipyards
exist (build leg UI-satisfiable). t326b WALK LANDED 2026-11-07
(docs/re/ships.md S49 + docs/re/_wip_t326b.md S1-S8): the 0x4d/0x4e
"value-writing family" is TABLE INDEXING (gizmo-index space, fn 0x17b2c, ZERO
posters cited — INDEXING half STANDS). t331 STATIC WALK 2026-11-08
(docs/re/_wip_t331.md S6-S7, fresh whole-code objdump): t326b's CONSUMER leg
REFUTED — fn 0x1aef8 dispatch tail 0x1b7cd cmp dx,0x50 / jb / jbe means dx==0x51
FALLS THROUGH onto 0x1b7dd BYTE[+0xb7]=1 (MODE-1 ARMED, bytes cited); both 0x51
posters (0x1615d, 0x161d1 inside BatControlWnd handler fn 0x156d4, class 0x5850 =
file-0x88400 table, ctor fn 0x15630) target [[ebp+0xbb]+0x41] = registry slot 63 =
BatModeWnd MEASURED (record resident 20/20 saves, state 0, class P0+0x88498);
the entry = msg 0x1c01 delivered to slot 61 -> jump table (RAM-rebased, member
0x1d4b04) entry[1] -> gizmo-flag gate 0x15fed (bit0x80 abort / 0x20 shield fn
0x49e78 / CLEAR -> post 0x51; Phase^Bomb gizmos.txt flag_list {3} => all three
bits CLEAR by FILE DATA). RESIDUE 1 = ALIVE-IN-IMAGE cited; sole uncited edge =
who posts 0x1c01 to slot 61 (image-wide imm census: none; road law fn 0x33320).
t322 armed-zero re-scoped: fn 0x156d4 NEVER armed in any capture. t332 forced
capture JUSTIFIED (legs named at _wip_t331 S7). t332 CAPTURE EXECUTED 2026-11-08
(work/r1/dbg-t332-20261107-124717 rc=0, docs/re/ships.md S51 + _wip_t332.md
S4-S8, tool scripts/r332_batctrl_session.py): ALL EIGHT chain legs {fn156d4_entry
0x156D4, tbl15ef1, gate15fed, post1615d, relay1616f 0x1616F, post161d1,
mode1_1b7dd 0x1B7DD, backch_1b180} ZERO whole-log with control btn_hdlr firing 8x;
save axis holds BatControlWnd[+0xb7]=0/+0xb9=0 and BatModeWnd[+0xb7]=0 in every
save before/after every click. The delivery edge is now NAMED MECHANICALLY (it was
never an immediate): fn 0x156d4's own shared tail 0x16162..0x1616f relays msg 0x1c01
to ITSELF through its class table (`mov ebx,[ebp+0xa7]; mov edx,0x1c01; mov eax,ebp;
call [ebx+0xc]`) — which is why t331's imm census saw nothing. WHY ZERO, MEASURED:
STATE 1 16 is EXCLUSIVELY the 19-window battle-map family (fresh windows.txt census)
while banked stops name the owners of the My^Items/Other^Items pixels as
NEXTTURNCONT (state 1) on the map and PLIND/PLBUILD (state 17) in the rowjump view —
the t253 rowjump enters the PLANET/orbital state, NOT a battle screen. t333 THEN
TOOK THE LAST NAMED EDGE (the "global active-screen-state writer") AND FOUND IT IS
A CATEGORY ERROR, so it is no longer an edge: fn 0x31d58's ONLY store 0x31dd0
`mov WORD PTR [eax+0xa],dx` writes a CONTROL record, byte-decoded against
windows.txt:429 `RACE1CONTROL 1 479 449 495 465 0 20` (id,x,y,x,y,flags,size —
ids 1,2,4,8,16,32,64 = the RACEnCONTROL bitmasks), so [win+0xab] is the CONTROL
table and the loader loop 0x58aff..0x58b3e `shl eax,cl` writes per-race-slot
ENABLEMENT (measured 372/372 saves: ids 1,2,4,8 flags=5, ids 16,32,64 flags=0);
there is NO global active-state datum (`mov WORD/BYTE PTR ds:0x13b98` = ZERO hits
in the whole 139,026-insn image, so the loader's loop bound has no writer); and
BatControlWnd 0xfdbebc / BatModeWnd 0xfdc924 measure +0xab=+0xaf=+0xb1=0 in
372/372 saves, which makes the sole runtime switcher fn 0x31f30 bounds-assert on
them (it cannot be called successfully with count=0). windows.txt STATE-line
grammar MEASURED 123/123 lines: `STATE <count> <id>...`, so BatModeWnd's
`STATE 1 16` = one state of id 16, and the state-16 family is 20 windows (t332
said 19). CONSEQUENCE FOR THE ROUTE: it no longer points at fn 0x31d58 and no
capture is justified; the STATE line is consumed at windows.txt PARSE TIME and its
runtime home is NOT in the window record — the keyword literals (PARENT,
NUMCONTROLS, SHAPEFRAME, HELPINDEX, X0, BACKGRNDCOLOR) occur ZERO times in
work/ascend_restored.bin / ascend_payload.bin / ascend_raw.bin / t73c_obj1slab.bin
and only in game/ascend00.cob (NUMCONTROLS n=1 @0x2aefb, PARENT n=123), so any
further walk needs the archive-side parser, not the RE image. t334 THEN WALKED
THE ATTACH SITE 2026-11-08 (docs/re/ships.md S53 + docs/re/_wip_t334.md S0-S13,
tools scripts/r334_parse_map.py + scripts/r334_state_array.py both exit 0): the
STATE line DOES have a parse-built runtime home — parse loop 0x57ee6..0x57ff5
writes win+0x6d stride 13 (id==0: NAME->handle via 0x315c4 then compactor
0x31690 `dst=win+13*[win+0xa1]+0x6d`, 13-byte movs, counter [win+0xa1]++; id==1:
tag + u16 index via 0x1fe20; else vendor assert winmgr.cpp:0xcd6), CORRECTING
t333's "runtime home is not in the window record" wording — BUT the array's only
in-image WALKER is paint fn 0x31384 (literal +0x6d operands: only 0x57f06 and
0x316de; walker reaches slots via `add ebp,0x6d`+`add ebp,0xd` arithmetic; its
2 callers 0x3117f/0x3135a are inside paint fn 0x30fb8, reachable in-image only
through an outside-image table — 0 LE pointers to 0x30fb8 in the bin), rendering
slots as TEXT/HANDLES (byte0 0 -> format 0x7d3aa, 1 -> resolve fn 0x1fc34, >1 ->
assert) — never a screen selector; and 196 needle-verified
saves show the slots zero/garbage (agreement only on count==0 cases; [win+0xa1]
nonzero exactly for the id==0 family). ds:0x13b98 = WORD 4 MEASURED 196/196
(cites t333's [inferred] enablement bound; 4 = player count). The attach sites
0x57d56/0x57e48 are fallthrough-only sequential parse code guarded by scanner
status [esp+0x3a6] (no writer in-body); no allocator at the attach site.
DISPOSITION: residue (1) keeps its "no runtime screen-selection mechanism in this
image" verdict, now cited by mechanism-completeness rather than absence; no
capture justified (the parse machinery is fully walked; the surviving unknown —
what consumed the array in the vendor's full build — is outside this image).
t335 RE-DERIVED THE BRANCH VERBATIM AND FALSIFIED THE STATE-ARRAY READING
2026-11-08 (docs/re/ships.md S54 + docs/re/_wip_t335.md S0-S4, tools
scripts/r335_state_records.py + scripts/r335b_item_array.py both exit 0, 196/196
needle-verified saves, truth side = on-disk windows.txt): the win+0x6d stride-13
array is the WINDOW-ITEM array — [win+0xa1] == TEXTITEM+SHAPEITEM line count
22398/22398 EXACT (vs the STATE count: eq 3844/neq 18554); record byte0 == item
kind (0 TEXTITEM/1 SHAPEITEM) 4900/4900; tag0 u32@+1 resolves through interner
ds:0x6fda8 to the file item's literal name verbatim 3528/3528; windows ever
having records == exactly the 15 item-line windows. The id-branch tests the
item-kind %d output (ds:0x3107="%s %d", file kinds {0,1}), so the else-assert
0x5804c is unreachable for shipped data and the `STATE 1 16` paradox DISSOLVES —
the STATE line has NO consumer in fn 0x575e4; "t334: the STATE line DOES have a
parse-built runtime home at win+0x6d" is RETRACTED (mis-attribution of the item
builder; fn 0x31690's 0x9f-gate is the counter<4 item cap, not a type check).
t333's "windows.txt resident in saves" also fails to reproduce: NUMCONTROLS in 0
of 284 save dirs. RESIDUE-(1) DISPOSITION after t335: the STATE ids have no
in-image consumer at all (control table ruled out t333, item array t335, no
global datum t333); "no runtime screen-selection mechanism in this image" stands,
now with the STATE-line consumer question closed BY MEASUREMENT rather than
inference. t336 RE-OPENED-THEN-CLOSED THE STORE SIDE 2026-11-08: the STATE ids DO have a store — the GLOBAL winmgr per-id window-handle table winmgr+0x3068 (u16 count) / +0x306a (32 u32 handles) at stride 0x8e per id, written by fn 0x57194 from parse block 0x59021 (PARENT-block fallthrough, fmts '%s %d' 0x85fdb + '%d' 0x85fe1); MEASURED 196/196 needle-verified saves at W=0x2bc3e4, 16/18 ids EXACT windows.txt order (id 1 runtime-appended EVENTWIN/Go^to^Planet/OK in 16 saves, id 17 slot-substituted in 22), sum(counts)=135=file STATE tokens, winmgr+0x4226=18=distinct ids (scripts/r336d_state_census.py exit 0; docs/re/ships.md S55 + docs/re/_wip_t336.md S4). STATE-line DISPOSITION now: stored in a live runtime registry, not a window-record field. t337 CLOSED THE READER SIDE 2026-11-08 (docs/re/ships.md S56 + docs/re/_wip_t337.md S0-S7, tools scripts/r337_state_readers.py + scripts/r337_state_word.py both exit 0): the table's readers are the SCREEN ROUTING machinery — dword winmgr+0x4226 is TWO u16s (LOW group count, HIGH = CURRENT STATE ID winmgr+0x4228, sole runtime writer 0x56f66 inside SET-STATE fn 0x56e10), MEASURED 537 saves at B=0x2bc3e4: histogram {0:122, 1:236, 16:5, 17:174} with group[state] residency 537/537 (the 5 state-16 saves = work/r1/t299-leg-20261105-112859/save/43..47.sav, i.e. recorded play DOES enter the battle state). STATE switching is a click-posted RING-A record (poster fn 0x56ad4, code-1 arm of resolver fn 0x55df4 passes the record's u32 PARAM as the new state; static param-0x10 posters 0x28ed8/0x51ad1/0x5200f/0x36b0b). t333's "there is NO global active-screen-state datum" is SUPERSEDED (the datum exists: u16 core+0x4228); t335's "the STATE ids have no in-image consumer at all" is SUPERSEDED by t336 (store) + t337 (readers). NO fn 0x56b5c broadcast site ever targets group 16 (all 9 sites name fixed groups {1,2,3,4,5,d,e,f}), and BatModeWnd magic-rec +0xb7 = 0 in every save including the state-16 five — the mode-1 arming edge SURVIVES. t338 DROVE THE GAME INTO STATE 16 LIVE AND THE CHAIN IS ZERO THERE TOO 2026-11-08 (work/r1/dbg-t338-20261107-224027 rc=0, docs/re/ships.md S57 + docs/re/_wip_t338.md, tool scripts/r338_state16_session.py): the state-16 TRIGGER is MEASURED (galaxy-map Icarus-pip click (238,282) enters the system view; SET-STATE fn 0x56e10 witnessed with edx=0x10 on core 0x2bc35c; 13 oracle reads state==16 through the battery; hit_test fn 0x56890 fired x2 and btn_hdlr x17 ON the state-16 family rows — pixels t332 measured NEXTTURNCONT-owned in state 1), yet all eight chain legs {0x156D4, 0x15EF1, 0x15FED, 0x1615D, 0x1616F, 0x161D1, 0x1B7DD, 0x1B180} are pty-whole-log ZERO with BatModeWnd +0xb7==1 in 0 oracle reads. SECOND independent zero; t337's "wrong screen state" candidate explanation for t332 is REFUTED as the cause. Mechanism banked: every state-16 row click routes to a CHILD button record (My^Items/Other^Items/W..I/Pass/Auto/Repeat); BatControlWnd itself is a TYPE-19 parent with rect 0,0-0,0 and can NEVER be a mouse hit target — entry at fn 0x156d4 requires a non-mouse 0x1c01 poster to registry slot 61. Evidence: docs/re/ships.md S52 + S53 + S54 + S55 + S56 + S57 + docs/re/_wip_t333.md +
docs/re/_wip_t334.md + docs/re/_wip_t335.md S0-S4 + scripts/r333b_state_layout.py
(exit 0, 372 saves) + scripts/r334_state_array.py (exit 0, 196 saves) +
scripts/r335b_item_array.py (exit 0, 196 saves) + scripts/r338_state16_session.py
(run rc=0) + scripts/r339_intake_census.py + r339_cfg156d4.py + r339_xreach.py
(exit 0; docs/re/ships.md S58 + docs/re/_wip_t339.md S0-S7). t339 LANDED THE
INTAKE DECODE 2026-11-07: NO poster of 0x1c01 to slot 61 exists — the eighth
leg is cited-dead BY CONSTRUCTION (whole-image literal census, windows.txt
max SENDMESSAGE 1006, CFG gate-block reachability, ctor b9=0 default exit,
0x320 posters aimed at BatModeWnd's NULL state table), and the 804..813
parent-post road is structurally blocked (pump parent-priority 0x56c34 +
parent rect 0,0-0,0). Row stays OPEN strict-close: the ONLY movement left is
user ruling D2-c (accept cited-dead, DECISIONS.md D3/OQ-016 note).; (2) setup-time home DRAW law — CLOSED
MEASURED
2026-11-04 t295: uniform rejection draw per race in race order, k=draw%T,
store row_r+0xd @0x22edd, claim gate 0x22ee0 (FUN_00022ce4 0x22eb4..0x22f55
full disasm + census scripts/r295_home_draw.py: equal-marker 30/30 turn<=2,
distinct 36/36, index chi2=31.0 df=49 crit 74.92); docs/re/income-law.md
S-T295 + docs/re/_wip_t295.md; rewrite pickHomeStars upgraded, stream
interleave vs world-gen stays UNMEASURED (isolated homeLcg_, distribution
law); (3) word[+0x16] template source — CLOSED MEASURED 2026-11-04 t294:
FILE TABLE, planitem.txt ASCII block after '#' (scalar->DS:0x66e4 @0x3802c,
11x4 weights->0x744f4 row-major @0x3801e..0x38067, grid B->0x7445c, grid C
->0x744a8); EXE-constant hypothesis dead two ways (0x744f4 past the
initialised data segment; image-wide SIB-aware store census = ONE writer,
the loader @0x3805f); file == banked runtime == live RAM 58/59/60.sav; the
INDEX itself stays the rng%11 draw @0x23a97; rewrite upgraded
(TerrainTables+loadTerrainTables economy.{h,cpp}, cfg.terrain consumed
campaign.cpp, main.cpp injects; pins tests/test_terrain_t294.cpp x5,
mutation-verified; income-law.md t294 block); (4) per-slot shield-byte
consumer (OQ-019 family) — CLOSED MEASURED 2026-11-08 t340 (ONE launch,
work/r1/t340-shieldc-20261108-014705 rc=0, docs/re/income-law.md S-T340,
tools scripts/r340_shield_complete_session.py + r340_writer_site.py +
r340_slot_writers.py exit 0): whole-83-slot per-turn ring diff — while
pending the SOLE mover is the acc word += stored IND; at the completion turn
(54+6=60>=COST 60, t1091) FUN_00038f68 0x3928b `or WORD [ebx+eax*4+2],dx`
(dx=0x0f00; gate flag-word bit8 SET @DS:0x74256 measured + slot>=cells) sets
word2 0x0000->0x0f01 (byte3=15 = ONE-TIME marker, t325 census fully
explained), then 0x39290..0x3929a resets +0x52=0xffff/+0x54=0xff/acc=0;
BPLM fired EXACTLY ONCE at EIP-linear 0x1f86e0=file 0x39290, esi=Gridsor I
record linear verified. NEW named observation (candidate residue 6, NOT
part of the closure): slot43 byte1 ff->00 at the same boundary = item 0
FACTORY auto-reserved on the HUMAN planet at completion, queuer undecoded —
the buildPhase "no auto selector on player planets" comment claim needs a
witness. t341 CLOSED CANDIDATE RESIDUE-(6) 2026-11-08 WITH CITED MEASUREMENT
(zero capture; docs/re/income-law.md S-T341 + docs/re/_wip_t341.md S0-S5,
tools scripts/r341_dis.py + r341_queue_writers.py + r341_writer_paths.py exit
0): the t340 "HUMAN planet" reading was an OWNER MISATTRIBUTION — Gridsor I
owner byte (NAME+0x33 == +0x57, t248 law) = 1 (AI) in all 20 ring saves; the
re-queue is the banked AI selector (fn 0x24f24 turn tail runs FUN_00038f68
per planet BEFORE FUN_0003e6e0/FUN_0003ea54 per race; queue-empty caller
0x3ead6; sole writer fn 0x38840 0x38af5..0x38b26; item 0 absent + COST/IND=5
< 70 -> deterministic first pick per t28 law). MEASURED LAW BANKED: the
vendor NEVER auto-queues for the human (local-race gate 0x3eabf..0x3eacd on
[p+0x5a]!=0, all owned planets read 0; 13/13 empty owner-0 queues persisted
over 7 turns). buildPhase comment upgraded to cite the witness; no code
delta. Rewrite buildPhase confirmed, comment cites 0x3928b/0x39290;
(5) human build-order minutiae — DISPOSITIONED PLAYER-INPUT CLASS 2026-11-08
t342 (ZERO capture; docs/re/income-law.md S-T342 + docs/re/_wip_t342.md, tool
scripts/r342_queue_census.py exit 0): corpus census of 4891 pending owner-0
queue rows (60 saves: playcap t1086 + bank-t1254 + t340 ring; caps EMPTY),
FULL-CORPUS PASS 3324 saves / 144,302 owner-0 pending rows, 0
complete-then-requeue vs AI control 180 —
[p+0x5a]==0 4891/4891, netplay==0 60/60 (selector gate 0x3eabf..0x3eacd
statically excludes FUN_0003f130 from every row); turn-sorted transitions
owner-0 PROGRESS 247 / DRAIN 8 / complete-then-requeue 0 while the SAME
instrument fires the AI signature 3/3 (Gridsor I, Arcturus I, Sarsaparilla
III); all 8 human DRAINs = completion + slot word2 bit0 SET + queue empty
next save; every anomaly class collapses to a banked law (flag-bit1 0xffff
cell t341; orbit slots cap=cells+10 t340; governor 33/34/35 acc-growth +
mode-3 select t45; ship COST=design value t27 with frozen bank rows). UI
writer legs named verbatim (fn 0x3aa0a 0x3b0d1/0x3d887/0x3b349/0x3b411/
0x3b482/0x3c9fc/0x3ca44/0x3daa9; fn 0x3a174 0x3a3f0/0x3a455; 0x3ae99 nougat-
gated). NO residue-(7): no pending owner-0 row requires a non-UI writer.
buildPhase comment upgraded to cite the corpus witness (no code delta). The
OQ-016 residue list is now EXHAUSTED ((1) cited-dead x8 legs = user ruling,
(2)(3)(4) CLOSED, (6) CLOSED as misattribution) — row movement per D3 is
USER ADJUDICATION; row stays open strict-close.
HOME-PLACEMENT SUB-LAW EXTENDED tPL-D1 2026-11-24 MEASURED (income-law.md
"tPL-D1 HOME-PLANET-BY-RACE TABLE LAW"); tSPEC-1 2026-11-27: the port's
Begin path now supplies the player SPECIES (RACELIST word -> NewGameSettings
-> cfg.playerSpecies; docs/re/boot.md tSPEC-1 block; witness scripts/
tSPEC1_species_witness.sh rc=0 Chamachies 45/row7 vs Minions 73/row5), so the
human home takes the TABLE path exactly like the AI homes — the "human -1
keeps rng" default now only covers non-Begin builds. Row status unchanged (D3).
Home SIZE CLASS and TERRAIN ROW are
per-SPECNUM static tables (payload 0x88f90 / 0x88fe4), 85/85 homes across 26
independent lineages; no special home capBase seed (cap55==nb/3+5 144/144);
t30's index-operand reading corrected (race row, not star cluster). Port +
4 pins test_homeplanets_tpld1; row status unchanged (D3).
item-35/35 completion branches = MEASURED zero-witness + AI-unreachable
(REFUTED t271, re-open conditions there). t299 debugger leg witness ran
(2026-11-04): zero fires; t301 re-attributed as ARMING-FAILURE not a bypass
law (see OQ-019 note + ships.md S28); no OQ-016
constant moved, row stays open. T345 (residue-(4) follow-through, income-law.md
S-T345): marker-byte law closed MEASUREMENT-WISE — gate-bit8 population =
{18,19,26,27} runtime 48/48 (scripts/r345_gate_word_census.py exit 0), writer
census exhaustive (completion 0x3928b constants 15/35 vs setter fn 0x39760
ship-index; getter 0x396cc 25/25 sites item-23-gated -> shield constants inert),
corpus circle 360/360 ACTIVE ship rows resolve owner+0x59+0x58==3 (scripts/
r345_marker_census.py exit 0). Rewrite code site NOT landed: no per-ship
build-slot state exists to carry it (OQ-019 boundary); shieldThreatFor/
orbitalThreatFor sets runtime-verified unchanged. No code delta; row stays
open per D3. t397: D11 grading page is the answer channel
(http://<this-host>:8613/, work/r1/d1page + scripts/t397_grading_page.py);
acceptance close still requires the USER ruling, nothing closed here.
tADJ-RULING-PAGE NOTE 2026-11-27 (zero capture; docs/re/_wip_tADJ-ruling-
page.md T1-T5): the D2/D3 adjudication page SHIPPED and its SUBMIT round-trip
is VERIFIED on a scratch server (all three fields append verbatim USER: lines;
real DECISIONS.md untouched). The OQ-016 ask (accept cited-dead x8 legs / name
a new capture target / defer) is live at http://<this-host>:8613/. Row STAYS
OPEN — shipping the mechanism closes nothing (strict-close).
tGROW-1 2026-11-30 (docs/re/income-law.md "tGROW-1 LIVE VENDOR GROWTH
WITNESS", docs/re/_wip_tGROW1.md, tools scripts/tGROW1_drive.py +
tGROW1_census.py): the D35-missing VENDOR player-home growth witness RAN —
fresh campaign to day 55; home word(+0x48)=1, +1/turn, pop stepped ONCE
(2->3 ~day 50), AI homes +2..3/turn at pop 4; the port's storedProsFor +
50-wrap + alien-boost legs all match the live vendor. The build-lock's
VENDOR-LAW half is no longer provisional; the growth CADENCE sub-question
moved (KEEP-vs-SOFTEN = user ruling D39). Row status unchanged (D3 + D39).
tSYSSCR-11 2026-12-03 (zero capture, docs/re/research.md S18 +
docs/re/_wip_tSYSSCR11.md F1-F5, tools scripts/tSYSSCR11_maskcensus.py
(4478 saves decoded) + tSYSSCR11b/d/e/h): RESIDUE (1) KNOWN-TECH MASK FIELD
CENSUSED, PORT-SEEDING QUESTION ANSWERED NO, and the field SPLIT IN TWO.
(a) OFFSET IDENTITY: the three banked spellings (0x7478e+0x4b*i /
0x74743+i*0x4b / dword[rec+0x47]>>24) are ONE byte rec+0x4a (post-increment
spelling; cheat body 0x47853/0x4785f + legality reader 0x46d73 verified).
(b) THE FIELD IS A PAIR: rec+0x4a = KNOWN (read by every gameplay gate:
legality 0x46d3c, AI picker 0x4004f, gizmo gates, steal counter 0x43f12,
disk fill 0x481ba); rec+0x4b = SEEN (sole reader 0x4843d -> research-tree
ring frame 3 at 0x48452). MEASURED 4478/255/317-save samples: B STRICT
SUBSET OF A (0 B-only bits); AI races B==A EXACTLY (r2 4711/4711, r3
3142/3142; r1 4866/4886 — the 20 exceptions ALL inside the steal gate
holders>=2); local race A=11115 B=12 (6/317 saves carry race-0 B=2 = fresh
acquisition; onset witness bank-t261-final-1150 t1136 row 58 grant
signature). B cleared for the LOCAL race only by the research-window msg
2/3 arm 0x47d7f->0x47721 clear-all loop (UNGATED; cheat bodies gated
ds:0x10ba0 measured 0 in 266/277 ordinary saves). => B = the vendor's "NEW
technology" badge. (c) BOOT LAW WIDENED: mask all-zero for every race in
872/872 turn<=1 saves (tPF8 had 72) — the port's zero-seed is
measured-correct; (d) MONOTONICITY: zero A-bit re-clears in 317 multi-save
runs; (e) prereq strict-AND 2265 violations rows [30,39,46,49,50,55,56,58,
62,64] races {0,2} = the prereq-free grant/steal writers (aicode t203 S1),
port already reproduces both prereq-free — mask is the legality INPUT not an
invariant; variant rows 66..99 mask zero 4478/4478 (6c widened to corpus).
(f) SIBLING CORRECTION: 0x46d3c returns TRUE for owned (0x46d81/0x46d8a
jmp 0x46dd5 ebp=0xffffffff) — S7's "already-owned -> FALSE" wording is
WRONG; drawn-set extent (owned UNION frontier) unchanged. (g) PORT DELTAS
NAMED NOT LANDED: resNodeFrame maps owned->frame 3 where the vendor maps
SEEN->frame 3 (steady-state owned rings are k1 dim blue, k3 red = NEW-only;
weak capture corroboration: one k3 cluster in t252 capture); needs a NEW
flag in the port model + a capture witness — OQ-SYSSCR seam list. Row
status UNCHANGED (D3 adjudication pending; residue (1) CLOSED as a question
(the field needs nothing from the port; seeding law re-confirmed 872/872)).
tADJ-BRANCH 2026-11-30 (zero capture, docs/re/_wip_tADJ-BRANCH.md D1): the
BLOCKED.md "Nuke law" header still advertised a LIVE one-run Phase-Bomb capture
after t326b/t332/t339 had retired it — header re-labelled CITED-DEAD with the
superseding chain (ships.md S49-t326b =>, S51, S58); closure of the residue
named as the accept-cited-dead ruling (D3/D2 ask), not capture. No row movement.
tSYSSCR-13 2026-12-04 (zero capture; docs/re/_wip_tSYSSCR13.md A0-A3/B0-B1):
OQ-016 ASSIGNED TAIL BOTH WORKED. (A) PER-CELL TERRAIN/NUKE WIRING SIZE-UP +
TRIVIAL SLICE WIRED: T39b branch-table decomposition — item-36 Terraforming
completion (word2:=0, byte1:=0xFF, byte0:=1 per income-law T39b) is the
trivially-portable cited slice and REFUTED-ROUTES t271 reopen condition (a)
IS NOW SATISFIED (human build-order UI shipped: t406 PROJECT SET + tPLACE-1
cell click, ui.cpp orderProject); WIRED: buildPhase completion branch +
drawItemCell tfDraw barren-only picker leg (checker 0x38554 legality; rule-G
applies — exemptions are items 5/35 only); pins test_terraform_tsysscr13 x3,
suite 741->744/0, mutation scripts/tSYSSCR13_mutate.py (verdict in
work/r1/tSYSSCR13_mutate.out). Item-35 Automation word2|=2 + FUN_0x394d8
0x39545 x3-days consumer: needs per-SLOT word state (port items are a
vector, not the vendor slot array) — SIZE NAMED, not wired. Shield byte:
T271 S4 no-consumer decision STANDS. T39a mid-game rock-consume: NOT
portable (T271 S6 — no mid-game rock writer). NUKE gizmo 70: CITED-DEAD,
no route (BLOCKED.md). (B) HOME-PLACEMENT VERIFICATION: home-STAR law
re-confirmed on the corpus (r295_home_draw re-run: distinct 46/46, own-byte
30/30 turn<=2, index chi2=36.5 < 74.92 NOT rejected;
work/r1/tSYSSCR13_home_draw.out). NEW MEASUREMENT scripts/
tSYSSCR13_homeorbit.py: HOME-PLANET ORBIT at turn<=2 (pre-colonisation
mine[0]) observed {1:12,2:6,3:6,4:4,5:1} n=29 vs uniform-over-nplanets
expectation {14.28,6.28,4.78,2.45,1.2}: chi2=1.7 df=4 crit@.01=13.28 ->
UNIFORM-OVER-NPLANETS NOT REJECTED (0x239af static law now MEASURED; the
all-turns P4 skew was the colonisation confound mine[0]=lowest owned orbit;
1 violation listed: r1deep-20261005-233706 race1 nmine=2). PORT DELTA NAMED
NOT LANDED: port home planet is always orbit I (planets_[0]); orbit index
has zero sim surface under the per-star PlanetState model (naming-only
delta) — queued candidate. Row status UNCHANGED (D3 adjudication pending).
tSYSSCR-14 2026-12-04 (zero capture; docs/re/_wip_tSYSSCR14.md F0-F8 +
income-law.md tSYSSCR-14 block): THE ITEM-35 x3 DEFERRAL RETIRED — WIRED.
tSYSSCR-13's deferral ('needs per-SLOT word state') rested on a misread, now
measured out: the 0x39545 leg keys on bl == 0x23 == 35 == AUTOMATION at the
PRICED SLOT (bl = slot item-id byte, loaded 0x394f4), and the
`cmp si,[ecx+0x52]` guard is SATISFIED AT ALL SIX CALL SITES of FUN_000394d8
(0x390a3 completion, 0x39573 days, 0x3bf78/0x3c669 gated hovered==pending,
0x3dd8b status row, 0x3e08f bl:=0xff leg-inert) — the resolver only ever
prices the PENDING slot, so the port's pendingItem IS the guard; no slot-word
vector needed. word2|=2 (0x3920d completion write) has ZERO consumers (all
27 slot-word2 readers take bit0 / the charge byte / whole-word != 0) — DEAD
STATE, same class as the T271 S4 shield byte. S8's 'item 23 (Ship) ...
TRIPLED' in income-law.md was a 0x17/0x23 conflation, CORRECTED there: Ship
takes the separate 0x17 design branch (design-pointer state, OQ-019-owned)
and is never tripled. WIRED game::buildCostWord(cost,item)= item==35 ? x3 :
cost at FIVE cited sites (completion gate 0x390a3; planetview 0x5080d,
status-list row 0x3dd8b, PlInd KEY-1 0x3dd17->0x3dd8b = SEAM TPLB2-A CLOSED
for the x3 half, projbox 0x3cfa6 days); NOT wired with reason: ship-launch
budget (0x17 branch), AI 70-day abort 0x3f6d8 (reads RAW table word),
shopping-list price column (prices the not-yet-pending item), 0x3e08f
'No progress' row (bl preset 0xff). PINS test_automation_tsysscr14 x4
(law-fn value table; completion-gate TURN COUNT at IND 1..2 vs tick-1
passthrough; three display seams vs literal 3*COST with discriminating-
fixture guard; wiring text-pins), suite 744->748/0, MUTATION 8/8 CAUGHT
(scripts/tSYSSCR14_mutate.py, verdict work/r1/tSYSSCR14_mutate.out,
AFTER-RESTORE GREEN, five touched files md5-verified). HONEST NEGATIVE:
ZERO vendor witnesses of an item-35 completion exist corpus-wide (t271
census: item 35 in ZERO slots of 1074 saves) — this wire is LAW-DRIVEN from
the cited branch tables + the exhaustive 6/6 call-site census, NOT
witness-driven. Row status UNCHANGED (D3 adjudication pending).
tSYSSCR-16 2026-12-04 (zero capture; docs/re/_wip_tSYSSCR16.md + income-law.md
S-TSYSSCR16): THE tSYSSCR-13(B) HOME-ORBIT DELTA CLOSED AS A PORT (branch (a)
— the draw ORDER proved citable from banked disasm, work/r331_disasm.txt
17080..17420): per star-record the vendor draws nplanets rng%5+1 (0x23da4);
the k = rng%n draw at 0x239af is GATED on the home-owner join match (`test
ecx,ecx/jl 0x239c9` — non-home stars consume NO draw); CONSUMER 0x23aaa..
0x23af1 compares k against the orbit sub-loop index and hands the MATCHING
record the tPL-D1 spec tables 0x88f90/0x88fe4 by specnum — the k-th orbit
RECORD of the home star IS the home world, so the home world is NAMED
"X <roman(k+1)>" (uniform 1..n, chi2 1.7 n=29 measured tSYSSCR-13(B)); the
port was always "X I". WIRED: pickHomeOrbits() (homeNext()%nplanets per owner,
isolated homeLcg_, draw LAW ported / stream position named non-port per t295),
homeOrbitFor + colonisedOrbit accessors, five display sites switched from
planets[0]/front() (free-pop event + Laboratory notice campaign.cpp,
statuslist row key, sysview row, ui notice-goto). NAMED NON-PORT: colonised
non-home stars keep record 0 (0x239af is home-gated; the vendor colonisation
path draws no orbit index). PINS test_homeorbit_tsysscr16 x5 (domain+spread
200 seeds kills always-orbit-I; determinism; roman(k+1) naming + row-key
agreement; wiring text-pins), suite 748->753/0. MUTATION 7/7 CAUGHT
(scripts/tSYSSCR16_mutate.py, verdict work/r1/tSYSSCR16_mutate.out,
AFTER-RESTORE GREEN, five touched files md5-verified; M7 both-event-sites
caught by the BEHAVIOURAL free-pop-name pin P5 + text-pin — first campaign
run aborted at M3 anchor-in-header (skill rule 12), re-ran with campaign.h in
FILES). WITNESS HEALTH: tPROJNONE_witness.sh grepped the literal 'ui status
select Amoroso I' — seed 5 now draws Amoroso II (measured: seed5 home star
Amoroso nplanets=2 orbit=1), anchor relaxed to the star BASE name; witness
RE-RUN after the change: VERDICT PASS (pair-witness round 4, 'build complete
star 13 item 0 cell 5'). Full scripts/ sweep: tPROJNONE was the ONLY fixture
grepping an orbit numeral (research.md S20 witness-health law applied
proactively, not after rot). Row status UNCHANGED (D3
adjudication pending; this closes the queued (B) delta, not the row).
tSYSSCR-17 2026-12-04 (zero capture; docs/re/income-law.md S-TSYSSCR17 +
_wip_tSYSSCR17.md): THE tSYSSCR-16 COLONISED-ORBIT NAMED NON-PORT CLOSED AS A
CITED LAW — [SUPERSEDED IN PART by tSYSSCR-18 below: the score reading here
mis-gated the +1 leg and the trait-byte census used the wrong row base; the
argmax mechanism, the branch refutations and the 58.4% cost STAND] the vendor draws NOTHING; FUN_004105c (0x4105c..0x411fe, banked
disasm) picks the target PLANET at LAUNCH: among the star's unowned records
([planet+0x57]==0xff) ARGMAX of FUN_0039b28 terrain score ([rec+0x10] slot
byte0: class>=2 -> +2, else +1 iff race trait [row+0x19d]==2 — trait byte 0
on ALL 5 observed races -> leg dead, score = 2x rich-cell count), ties ->
lowest orbit index (0x4110d jbe), threshold 30 halved to 15 off-own-star
(0x41118/0x411df shr/0x411ec jbe), alliance-owns-star guard 0x4107c..0x410c5;
arrival 0x41ce3..0x41d7b just consumes transport+0x5e (owner store 0x41d64,
pop:=2 0x41d5e, CB picker 0x41d7b = t41 law). VALIDATED end-state (score
reads only static terrain bytes): 1147 saves, singleton non-home owned planet
== argmax 4144/4182 = 99.1%, AI races ZERO strict misses, 38 mismatches =
ONE human override replayed (bank-play Zoroaster, orbit0 score4 vs orbit1
score10, saves 41..60); multi-planet end-state sets match greedy top-m only
892/2568 (arrival contention 0x41ce6 abort + conquest + human picks — honest
negative: sequence needs per-turn captures, corpus has NONE: all 872
255->owner deltas sit on each run's FIRST save transition, pass-2 histogram
is a materialisation artefact). BRANCH VERDICT: (a) always-orbit-0 REFUTED
(orbit0 == argmax 2441/4182 = 58.4% -> port's record-0 default names the
wrong planet ~42% of colonised non-home stars); (b) lowest-vacant REFUTED
(gapped owned sets (1,3)x1692, (0,2)x900); (c) uniform draw REFUTED (no draw
site on the path); (d) multi-planet-per-star is the corpus SHAPE (61.4% of
non-home owned stars, gapped). PORT NOT WIRED (named non-port REFINED, cost
measured not assumed): argmax needs per-ORBIT terrain counts; port models
ONE PlanetState per star (cellClasses seeded per star, campaign.cpp
~:235-265) — wiring = per-orbit terrain model, its own task. colonisedOrbit
comment now cites S-TSYSSCR17 (comment-only, zero behaviour delta, no pins
changed; suite unchanged 753/0). Scripts tSYSSCR17_colonycensus.py /
tSYSSCR17_land2.py / tSYSSCR17_argmax_endstate.py; verdicts
work/tSYSSCR17_*.out/.json. Row status UNCHANGED (D3 adjudication pending).
tSYSSCR-18 2026-12-04 (zero capture; docs/re/income-law.md S-TSYSSCR18 +
_wip_tSYSSCR17.md F4-F7): THE S-TSYSSCR17 LAW WAS TWO CLAIMS WRONG AND ONE
MEASUREMENT WRONG-BASE, AND THE PORT DELTA IS NOW WIRED. (1) SCORE MISREAD
(disasm re-read, primary source): 0x39b3a test cl,cl/je gates the +1 leg on
BARREN only — class==1 scores +1 UNCONDITIONALLY (0x39b3e), class>=2 +2 on the
RAW zero-extended byte0 (0x39b5d mov cl,[edx] — a rock cell class|8 scores +2,
contrast FUN_00038ba4's strict CMP 2/3/4); the stale "else +1 iff trait"
reading conflated barren with class-1. (2) ROW-BASE BUG: the "+0x19d == 0 on
all 5 observed races" census read base 0x12e10 = THE TURN COUNTER (r1_slot.py:
92), six bytes below the documented race-row base 0x12e16 (aicode.md 8.2;
diplomacy.md:667 pins 0x12fb3 == row+0x19d measured 20/20; identity dword
[row+0x19a]>>24 == row+0x19d verified 4881/4881, scripts/tSYSSCR18_traitbase.
py). At the right base +0x19d IS the ability number 0..20 (SpeciesAbility) and
== 2 == SA_BuildOnBlack for the colonising AI (owner 1, 838 save-star pairs):
THE BARREN LEG IS LIVE (the ability name and the score leg agree — semantic
lock). (3) RE-MEASURED with both fixes (tSYSSCR17_argmax_endstate.py
T17_LAW=2, 1147 saves): T1 4145/4182 = 99.1% overall, 100.0% for EVERY AI
race (abil11 2973/2973, abil2 838/838, abil10 27/27, abil13 27/27, ZERO AI
strict misses; 37 misses all human race-0 choice); T2 multi-planet greedy set
match 34.7% -> 67.4% (1730/2568) — the "sequence not derivable" reading was
an artefact of the wrong scorer; T3 port-default orbit-0 == argmax 2442/4182
= 58.4% UNCHANGED (the rich term dominates ordering), so the ~42% naming cost
stands and is now wired away. DISCRIMINATOR: stale vs corrected argmax differ
on 3/4182 stars (corpus INSENSITIVE to the correction; it rests on the
disasm; score VALUES 23 -> 60 distinct values matter for the 30/15 threshold
leg); tie rate 3.4% -> 20.7% makes the 0x4110d lowest-index tie-break
load-bearing. (4) PORT WIRED: per-RECORD terrain draws (size%5 0x23a86 /
row%11 0x23a97 verified per-planet inside the star sub-loop esp+0x114 vs
ebx=nplanets; home record overridden from 0x88f90/0x88fe4 at 0x23ab4 WITHOUT
consuming draws) on an isolated colonLcg_ stream (t295 precedent — DRAW LAW
ported, stream POSITION named non-port; worldLcg_/rng_ untouched, gate 3l
byte identity preserved); seedColonisationOrbits per non-home star;
colonTerrainScore = 0x39b28 legs verbatim (barren leg gated on ability ==
SA_BuildOnBlack per 0x410ca); colonArgmaxOrbit = strict->, ties lowest index;
colonisedOrbit = home star drawn orbit (tSYSSCR-16 unchanged) else argmax,
LATCHED on first ownership (vendor fixes the target at LAUNCH 0x40228 ->
transport+0x5e, conquest does NOT re-pick); threshold 30/15 + alliance guard
NOT ported (decide WHETHER, colonisedOrbit says WHERE). PINS x7
test_colonorbit_tsysscr18.cpp; suite 753 -> 760/0. MUTATION 10/10 CAUGHT
(scripts/tSYSSCR18_mutate.py: M1 drop class-1 leg, M2 class-1 trait-gated =
the tSYSSCR-17 misread, M3 barren unconditional, M4 rich +2->+1, M5 rock-bit
masked (caught by the raw-byte rows), M6 tie-break -> highest index, M7 seed
site removed, M8 accessor reverted to record-0 (1892 failures — the display
delta is real), M9 draws off worldLcg_ (isolation text-pin), M10 trait leg
wrong ability (205 failures); AFTER-RESTORE green, md5-verified). tSYSSCR-16
P3 pin (non-home star keeps record 0) superseded -> domain fence (it was
vacuous: fresh campaigns own no non-home stars). Row status UNCHANGED (D3
adjudication pending).
tSYSSCR-19 2026-12-04 (zero capture; docs/re/income-law.md S-TSYSSCR19 +
_wip_tSYSSCR19.md F0-F5; scripts/tSYSSCR19_rowbase.py, work/tSYSSCR19_rowbase
.out): THE SPIN-OFF QUESTION CLOSES NEGATIVE — NO tPL-D1 JOIN BUG EXISTED —
AND A NEW PORT DELTA IS FOUND AND NAMED. (1) CRUX RESOLVED FROM DISASM: fn
0x238e8's [esp+0x110] is THE STATE BASE 0x12e10 (anchors [base+0xd88] count
word 0x2395c, [base+0x3333] star count 0x23d90, base+0xdb5==0x13bc5 star
table, 0x12e10 immediates at all four callers 0x21438/0x214ba/0x24f9d/
0x52a67), so the home-table index byte 0x23aeb [STATE+0x1ee*r+7] IS the
documented row base 0x12e16's row+0x01 — ONE byte, three names (specnum ==
ability index: raceNN.dip header token == kTokens[N] 20/21 + Orfa tokenless/
ability-2). The tSYSSCR-18 collision worry dissolves: home STAR POINTER =
DWORD at STATE+0xd (0x22edd mov [eax+0xd],edx; r270 0x12e1d law), a DIFFERENT
address from the index BYTE at STATE+7 (row+7-at-0x12e16 == ability byte
0/150 — it is the pointer low byte). (2) MEASURED 28 lineages/150 rows:
byte[STATE+0x1ee*r+7] == byte[0x12e16+r*0x1ee+1] 150/150; identity row+1 ==
+0x19d == dword[+0x19a]>>24 149/150 (ONE stable exception r1ad-20261011-102543
row2 +1=5 vs +0x19d=16, home join still keyed +1 and HIT); THE HOME-TABLE JOIN
RE-MEASURED CORRECT AS-KEYED T1 90/90 T2 90/90 (home size==T1[k], terrain row
==T2[k], k = the vendor index byte, non-template lineages); row+0 == owner
index 62/62 (writer 0x22f08). TRIAGE: the 0x12e10 base is CORRECT for
STATE-level fields (turn +0, count +0xd88, T +0x3333, star table +0xdb5, home
ptr +0xd, spec byte +7, colour +8); six-bytes-low ONLY for row-internal
(+0x19d-style) offsets — exactly ONE prior casualty (tSYSSCR17_argmax_test.py:
97, already superseded; banner added). No tpld1 re-key needed (clarified in
tpld1_race_join.py header). (3) NEW FINDING LAW 2 MEASURED 28/28: THE VENDOR
OWNER->SPECNUM ROSTER IS A PER-RUN RANDOM PERMUTATION (owner0 == player
species 28/28; owners 1..N shuffled, e.g. [0,7,5,16,14], [0,2,4,3,12,13,19])
— the port's ascending specOf (campaign.cpp:206-211/main.cpp/speciesmenu.cpp)
matches 0/28. Per-spec LAWS hold for whichever owner holds the spec (T1/T2
90/90); divergence = owner->identity assignment ONLY. NAMED NON-PORT comment
in campaign.cpp (zero behaviour change; shuffle RNG law unpinned — setup
chain 0x2142e->0x226e4->0x22728 rng 0x7824f->0x234a4->0x22ce4 (body banked
work/t295_22ce4.txt) QUEUED, inventing a shuffle = forbidden approximation;
seed-source probe: 23 distinct maps/28 runs, FIVE runs share map
[0,2,4,3,12,13,19] with DIFFERENT star-name grids -> the roster draw does NOT
continue the mapgen stream, seed source separate/coarse [SUPERSEDED
tSYSSCR-20: ONE clock-seeded stream, roster BEFORE mapgen in 0x226e4; grids
further depend on size/density params — see tSYSSCR-20 block]). PORT
RAW-ADDRESS
EXPOSURE ZERO (grep
0x12e10/0x12e16/0x12fb3 in rewrite/src = comments only, all correct bases).
tSYSSCR-20 2026-12-04 (zero capture; docs/re/income-law.md S-TSYSSCR20 +
_wip_tSYSSCR20.md F1-F7; scripts/tSYSSCR20b_rngtraj.py +
tSYSSCR20d_deepscan.py, work/tSYSSCR20d_deep400k.out): THE ROSTER SHUFFLE
LAW IS PINNED FROM DISASM (fn 0x22ce4 tail 0x22f6c, work/r331_disasm.txt):
owner0 = player species NO DRAW (0x22f8d), owners 1..N-1 each draw rng()%21
(0x7824f LCG state ds:0x9730, s'=s*0x41c64e6d+0x3039, out=(s>>16)&0x7fff)
REJECTION-SAMPLED against assigned rows 0..r-1 (retry 0x22fba, modulus stays
21), accept -> writer 0x3e6bc row+0=owner-index (THE writer behind the
tSYSSCR-19 row+0==r 62/62) + row+1=specnum + 0x44290 param-load hook. L1
Fisher-Yates/L3 shuffle-all REFUTED BY CONSTRUCTION (L1/L2 distributionally
identical — disasm is the sole discriminator). LCG law CONFIRMED EMPIRICALLY
on saved state (24/28 lineages save-to-save exact LCG advance <=40 draws).
SEED SOURCE CITED: DOS CLOCK at new-game (0x213fc <- 0x7821c int-21h
date+time -> 0x7b683 combine), scenario-record seed (0x21490), RE-SEEDED
FROM CLOCK AT EVERY LOAD (0x59aa9, load-flag gated). CONSEQUENCES: the
tSYSSCR-19 "separate seed source" reading SUPERSEDED (one stream, roster
draws precede mapgen, grids further depend on size/density); the roster
stream is UNWITNESSABLE from banked saves (load-reseed destroys it —
backward-LCG scan: 21/28 matches at depth 400k = the N=5 false-positive
floor 3.4/run, the five 7-owner runs match ZERO vs 0.017/run floor = real
negative); SAME-SEED VENDOR PARITY IS IMPOSSIBLE FOR ANY PORT (wall-clock
seed) — the portable object is the LAW + DISTRIBUTION (uniform ordered
distinct subset of the 20 non-player specs). Corpus arbitration of the
statically-ambiguous row-0 arg: AI rows never hold spec 0 (~140 draws,
p~8e-4) and hold spec 9 in 5/28 -> row 0 held the player species during the
scan; caller 0x52ccc re-forces row0=player. PORT: ascending specOf stays as
named stand-in (campaign.cpp comment updated, ZERO behaviour change); law
port on an isolated stream QUEUED tSYSSCR-21 (blast radius F7: specOf,
speciesSpecnumOfOwner mirror, 6 test files, gate-3l identity via isolation).
Row status UNCHANGED (D3 adjudication pending).
tSYSSCR-21 2026-12-04 (zero capture; docs/re/income-law.md S-TSYSSCR21 +
_wip_tSYSSCR21.md): ROSTER LAW PORTED (the queued tSYSSCR-20 half).
speciesRosterDraw(seed,N,ps) = vendor 0x22f6c rejection law VERBATIM (row0=
player NO DRAW; owners 1..N-1 rng()%21 rejection-sampled vs rows 0..r-1,
redraw 0x22ff4; modulus stays 21; idiv bias faithful) on an isolated stream
state := seed^0x5205 (t295 precedent; vendor stream clock-seeded =
unwitnessable, parity correctly NOT attempted). Wiring beyond the F7 list:
main.cpp buildCampaign loads raceNN.dip+abilities IN ROSTER ORDER (the
0x44290 param-load-hook analogue — F7 named only the UI mirror; ascending
dip order desyncs dip params from the owner's spec); PREFIX PROPERTY (law
corollary: owners draw in order from one stream -> roster(k) is a prefix of
roster(k'), the dip-load clamp stays consistent); speciesSpecnumOfOwner
DELEGATES to camp.speciesRoster() (single source). Fixture re-keys (law
preserved, witness terrain moved — the roster shuffle changes AI home T1/T2
table values -> worldLcg_ cell-draw counts shift -> downstream terrain
moves): tplace1 red/green 11->33 (measured frontier {0,1,2,3} seed 33; blue
2024 {0,4} holds), tbl1 buildlock 2024->33 (probe_tsysscr21b: done t30,
growth t50, CB-neighbour free). PINS x6 test_roster_tsysscr21.cpp (owner0/
distinct/domain/determinism/PREFIX/COVERAGE-20-specs-over-400-seeds/anti-
ascending/campaign+UI wiring/main dip-order source + P3b stream golden);
SUITE 767/0. MUTATION 7/7 CAUGHT (scripts/tSYSSCR21_mutate.py: M1 modulus
21->20, M2 rejection removed, M3 row-0 draw, M4 scan off-by-one, M5 UI
mirror re-ascending [caught by roster_campaign_wiring + t409], M6 main dip
loop ascending [source pin], M7 salt off-by-one [golden]; AFTER-RESTORE
md5-green). tSYSSCR-22 2026-12-04 (zero capture, docs/re/income-law.md
S-TSYSSCR22 + _wip_tSYSSCR22.md W1-W6): the 0x44290 specnum-change param-load
hook READ IN FULL (last unread callee of the roster-writer chain). Write set
censused: 14 DIPVALUES param fields (t13 positional map, writer now cited),
+0x19d ability mirror (SOLE writer in image — the tSYSSCR-19 row+1==+0x19d
identity is a static consequence), +0x19e zero, 3 parser sentinels; NO
colour/name/home/relation/attitude writes. Hook fires for ROW 0 (player) too.
MID-GAME CHANGE QUESTION CLOSED NEGATIVE BOTH WAYS: static — row+1 writers =
roster draw 0x3e6d4 (setup chain only) + one setup force 0x52ccc row0; MEASURED
— corpus 28 lineages/558 saves consecutive-save row-triple compare 0 changes
/530 comparisons. PORT COVERAGE COMPLETE: tSYSSCR-21 setup-time roster-ordered
dip load covers 100% of firing occasions and consumed fields; residue named
(vendor loads player-row dip params, port has no owner-0 dip consumer —
banked gap-row-12 residue, no divergence in practice). No code delta (port
already covers); row status UNCHANGED (D3 adjudication pending).
tSYSSCR-23 2026-12-04 (zero capture, docs/re/_wip_tSYSSCR23.md W1-W6): the
0x3e648 reset-helper triple NAMED. +0x1aa/+0x1ac are WORD build thresholds
(18/22, corpus-constant 5444/5444 rows over 62 lineages/1200 saves; readers
0x3fa58/0x3fb60 inside fn 0x3f758 = AI per-planet ORBITAL BUILD CHOOSER:
(IND+RES)/BYTE[planet+0x59|0x58] vs threshold-minus-lane-adj, arm A items
{26,27,0} shields, arm B {28,29,30} weapons, payload 0x89360 confirmed);
+0x1ae has ZERO own readers (dword-read artefact; the real field is WORD
+0x1b0 = SHIP_PATIENCE, gates hull-class accept 0x4047d + peace-floor 0x3ee98).
0x2d042-cluster "+0x1ac" readers REFUTED (different object, >=0x94e stride).
STABLE-EXCEPTION EXPLAINED: the 20/5444 +0x1b0 mismatches are ALL
r1ad-20261011-102543 row2 (row+1=5, +0x19d=16) whose FULL 11-word DIP ladder
matches race16.dip 10/11 (0/11 race05) -> the hook loaded race16 params when
row+1 was 16; a later setup re-key (0x226e4 re-call 0x52cb6 + direct force
ds:0x12e17=dl at 0x52ccc) changed row+1 WITHOUT re-firing the hook (fires iff
row+1 changes, 0x3e6d0). tSYSSCR-19 exception = sequence effect, not a writer
bypass; tSYSSCR-22 hook law stands. Row status UNCHANGED (D3 pending).
tADJ-AI-BUILD 2026-12-05 (zero capture, docs/re/_wip_tADJAI.md W0-W2): fn
0x3f758 ORBITAL ARMS PORTED + PINNED (rewrite aiOrbitalBuildPick +
laneHopsFromHome, campaign.cpp; test_orbitalbuild_tadjai.cpp 5/5, suite
772/0). Lane-table sub-problem CLOSED BY MEASUREMENT: ds:0x45beb grid ==
BFS hop-distance over the lane pool 5000/5000 cells on two banked saves
(scripts/tADJAI_lanetable.py) — port computes BFS, no static dump. Control-
flow corrections vs tSYSSCR-23 W1b banked (W2): arms run when item 22 IS
available OR a queue-22 gate fails; pre-arm gate +0x1e >= 2 (jl 0x3fc40,
NOT >2 — >2 is branch a's 0x3f894 gate); arm-A list cap 2 (0x3fa76 cmp 2,
third list byte never read); research filter = owned-bit (1<<race) ==
requiresAvailable. NAMED DIVERGENCES (unported, ai-dossier S12 standing):
branches a/b (items 25/24, per-turn rng draws) and branch 2 (AI ship-item
placement via 0x40de0/0x40358/0x39760). Row status UNCHANGED (OQ-016 keeps
its capture-gated sub-laws).
tADJ-AI-CORPUS 2026-12-05 (zero capture, docs/re/_wip_tADJAI.md W4.1/W4.2):
CORPUS VALIDATION of the ported arms — scripts/tADJAI_corpus_census.py over
2969 unique saves / 235 lineages / 66037 AI planet-snapshots: (1) research
owned-bit filter law 0 violations (AI never owns item 27/29/30 whose req rows
43/37/61 are unowned — AI arm lists EFFECTIVELY reduce to {26}/{28}; vendor
AI item_hist {26:46165, 28:33068}, 27/29/30 zero); (2) ARM-B THRESHOLD
QUANTIFIED: presence of {28,29,30} among idle ring>=2 research-conditioned
AI snapshots 10776/10776 (100%) ABOVE q_B=(IND+RES)/max(1,+0x58) > 22-adj vs
44/2751 (1.6%) BELOW — 60x separation at the ported 22-adj law (self-
limiting divisor: +0x58 counts arm-B items themselves); (3) ARM-A threshold
18 NOT corpus-discriminable (divisor +0x59 self-limits q_A below band in
steady state — honest negative, leg rests on cited disasm + W3 pins);
(4) ring gate +0x1e>=2 never the limiter (0/66037 snapshots below). Rewrite
headless census (build-complete witness +owner field, seeds 11/2024/7/99,
1200t): same qualitative shape — 26 dominant, 28 present, 27/29/30 never.
Build-order sub-law: evidence ADDED; row stays OPEN (S1/S5 capture-gated).

OQ-027 | audio | intro TUNEID index base + per-button vendor SFX id
| CLOSED 2026-11-20 t440 | OPENED t388b 2026-11-14 (docs/re/audio.md §6). Two named residues
of the sound-fidelity row. (a) TUNEID base: subtitle.txt DIGITALMUSIC
TUNEID 6@FRAMENUMBER 20 / 7@988 maps into music.txt either 0- or 1-based;
the tune table is heap-relative (FUN_00074a88 stores [handle+0x8868]; same
limitation class as audio.md §3.4 +0x48a6 fields — no static base). Port
law in force: 1-based (6=intro00, 7=intro01; sizes fit that order only:
intro00 2,000,000 B = 90.7 s covers frames 20..988 unlooped; 0-based would
loop intro01 ~4x + play race00 over the opening). Closes on: user hearing
(user = grader) or a capture read of the heap tune table via the pointer
law. (b) per-button SFX id: FUN_000500e0 UI callers 0x17488/0x1749b read
indices from control-record +0x1bcc/+0x1bce (runtime window-item tables);
windows.txt SOUNDCHANNEL census {0 x118, -0 x1} carries NO sound id. Port
names (click08 NEXTTURN / laser01 map / bang01 captured) stay DOCUMENTED
port choices (audio.md §5). Closes on: capture diff of +0x1bcc across
control classes, or user hearing. --audio-trace instrument ships for the
wiring half (pins audio_tune_switch_law + audio_subtitle_script_cues_oq018;
t395 adds boot_tune_entry_law_t395, audio_invalid_tune_guard_t395,
audio_click08_offmanifest_t395 — the last one MEASURED click08.voc is off
soundfx.txt, so play("click08") had been a no-op; census re-run
scripts/t395_soundchannel_census.py re-pins {0 x118, -0 x1}, closes nothing).
t397: item (a)+(b) both askable on the D11 grading page (item 4 = paste the
`audio:`/`degraded:` startup line); row OPEN until the ruling lands.
t403: D11 item-4 answer recorded 11:37 ("seems OK at first listen... will
answer better when the game is more playable") — per this row's own bar that
is NOT the closing verdict; the ask RE-ISSUED as D12 item 5 (paste + match/
differ verdict on the rebuilt sheet :8613). Row STAYS OPEN (strict-close).
t404 update: the port-name list above is SUPERSEDED — laser01 map-click was
a placeholder REGRESSION (owner D13), now removed; port law is
sfxForPress/sfxForEvent (click08 on rail/next-turn/title presses, map clicks
SILENT, bang01 on "captured") — audio.md §6.7, pins sfx_*_t404 x5 + witness
scripts/t404_sfx_witness.sh PASS. Strict-close held: removing a placeholder
measures nothing about the vendor's per-button choice; (a) and (b) both stay
OPEN on their own closure bars.
t429 update (docs/re/audio.md S6.8, trail docs/re/_wip_t429.md): the (b)
closure bar's PREMISE is REFUTED by static measurement — +0x1bcc/+0x1bce are NOT
control-record fields and windows.txt SOUNDCHANNEL does not feed them. They are
columns 3/4 (sfx1/sfx2) of batfx.txt, loaded by the battle-control window ctor
0x1acd0 (sscanf "%d %d %d %d") and read HIWORD-first by KEYBOARD gizmo-fire
handlers 0x17af3..0x1a1c2 indexed by key charcode (0x17439 lea ebx,[ecx+4*key]).
MEASURED census of the whole play path (34 sites, every one eax=0x78638 audio
object): 17 batfx-keyboard table reads (13 wrapper + 2 direct + 2 variants); 8 immediate-0 sites (= manifest[0] "button",
md5 cef40f13a210357d8d9379d52a5ab484) of which 0x1b0b0/0x1b1c5/0x27e46 sit
inside rectangle click hit-tests; 7 sites read a per-RECORD sfx id at +0x57
HIWORD with -1 = silent (0x30e75/0x3220f/0x3336f/0x3af9e/0x4e453/0x4e512,
records reached through control pool
0x7a35c — the STRATEGIC control pool per t428e). FUN_000500e0's id-space is the
86-name soundfx.txt manifest, so button01/button02/click08 are vendor-UNREACHABLE
by construction. NET: (b) is narrowed to one measurable question — which
id-0/+0x57 site covers the strategic rail/NEXTTURN press, and does windows.txt
SOUNDCHANNEL write +0x57 (if it does, the t395 census {0 x118} means the vendor
plays "button" on those controls). Row STAYS OPEN (strict-close: no strategic-UI
site identified yet; sfxForPress unchanged, click08 remains a documented port
choice).
t437 update (docs/re/audio.md S6.9, trail docs/re/_wip_t437.md F1-F6): ITEM (b)
IS CLOSED BY MEASUREMENT (zero capture). (i) windows.txt SOUNDCHANNEL IS stored
by the parser at window-record +0x59 (0x57e7a mov WORD [edx+0x59],ax; grammar
position pinned by the X0/Y0/X1/Y1 rect stores +8/+c/+10/+14 in file order) —
+0x59 IS the HIWORD of dword[+0x57], the exact value the seven strategic play
sites read. (ii) The strategic press handler is identified: 0x30c9c..0x30edb,
rect hit-test over [rec+8..+0x14] then play HIWORD(dword[rec+0x57]) (site
0x30e75) then SENDMESSAGE/SENDPARAM1 dispatch into control pool 0x7a35c.
(iii) VALUE MEASURED: SOUNDCHANNEL == 0 on all 119 file lines (the "-0" scans
to 0), and +0x59 == 0 on 2,400/2,400 file-declared window records across 20
saves (scripts/t437_soundchannel_store_census.py); the only -1 records are the
four runtime windows COSMOSWnd/BatModeWnd/INTROFLIC/WMGRDEBUG (silent branch).
=> the vendor plays soundfx manifest[0] "button" on every file-declared button
press and nothing on the map surface; there is NO per-button vendor id. CODE
SITE CHANGED: rewrite/src/ui/audio.cpp sfxForPress RailButton/NextTurn/
TitleButton click08 -> "button" (click08 off-manifest, vendor-unreachable);
MapClick nullptr now cited. Pin sfx_press_buttons_button_t437; witnesses
t404_sfx_witness.sh + t395_sound_witness.sh updated to "sfx button", both live
VERDICT PASS. t440 update (docs/re/audio.md S6.1/S6.3/S6.3a, trail docs/re/_wip_t440.md F0-F7;
adopted from a killed session whose draft contained three errors, all corrected
and re-verified end-to-end): ITEM (a) IS CLOSED BY MEASUREMENT — the row's own
named bar ("a capture read of the ... tune table") is met, and the
"heap-relative" PREMISE of that bar is REFUTED (it described the wrong
subsystem). (i) audio.md S6.1's dispatch claim was FALSE: the type-word
dispatch 0x2eea5..0x2eebd sends 0x1e (DIGITALMUSIC) to 0x2ee3b — mov eax,0x78638
(fixup slot); mov edx,[rec+0x208]; movsx; call 0x4f86c — NOT to 0x2edf5 (that is
the ax==3 branch); FUN_00074a88's [handle+0x8868] is a PIT/timer-slot table the
cue never calls (0x742f5 eax=tuneid*10000/8380 -> PIT 8253). (ii) THE OBJECT IS
NAMED BY THE INSTRUCTION: the save's copy of site 0x2ee3b reads b8 38 a6 2b 00
(Watcom fixup) -> runtime LINEAR 0x2ba638; found run-independently by scanning
the Memory member for tail 8b 92 08 02 00 00 (site linear 0x1ee28b == P0+0x2ee3b,
pointer law consistent). COORDINATE LAW banked: member offset = linear + H; the
object is .bss (0x242000+0x78638), exists ONLY in saves. (iii) THE INDEX LAW
0x4f929..0x4f945 (movsx di; lea [edx*8]; sub edx; shl 2; lea edx,[esi+0x37a];
add) = obj+0x37a + tuneid*28, NO bias; bound WORD[+0x6fa]==29 (0x4f89a).
(iv) WITNESS: applying the law to banked work/r1/bank-t438-ring-2200 decodes
29/29 pitch-28 names in EXACTLY music.txt order ([0] theme00 ... [5] victory,
[6] data\\intro00.raw, [7] data\\intro01.raw, [8..28] race00..20); CENSUS
20/20 saves 41..60 identical (scripts/t440_music_table.py VERDICT PASS RC=0).
=> TUNEID IS ZERO-BASED: 6=intro00, 7=intro01. REFUTED: the 1-based port
justification (theme00=1 -> 6=victory) AND the older docs' scare that "0-based
would loop intro01, 7=race00" (muddled arithmetic). CODE SITE: port OUTCOME was
already correct; comments corrected to the measured law in rewrite/src/ui/audio.cpp
trackNames(), rewrite/src/ui/ui.{h,cpp} cue table; pin audio_tuneid_zero_based_t440
(music.txt 0-based indices + cue pairing {20->1},{988->2}; mutation-verified:
cue-swap mutant CAUGHT) — 467 tests 0 fail. No debugger session/scratch tree/
INT 21h breakpoint needed; D12 item 5 (user hearing) is now MOOT for (a).
ROW CLOSED: (b) t437 measurement+code-site, (a) t440 capture read+code-site.

OQ-019 | ships | per-ship design model (hull+gizmo inventory), sugar-cube->
hop scale, vendor cost hack, Orbital Docks effect
| open | CLOSED PORTION (full evidence: archive 2026-11-03 + docs/re/ships.md):
gizmo record law FUN_00049074 stride 0x6a x 76 == file census, RESREQ bitmask
+0x33, cat-switch copies Level->+0x52/56/5e/62, generator Power->+0x66 (§6);
cost hack CLOSED t16/§9 (sole gizmo-record write = loader parse 0x491b5; the
inherited +0x46-writers pointer is STALE — do NOT re-census); inventory law
CLOSED t46 (landed ship = active item-23 ring row, §10); Orbital Docks readers
§12-13 (upkeep/propulsion/range/step/fuel; executor has NO drive->distance
term); BUDGETS CITED t101: MOVES=[ship+0x94] refilled each resolver call to
drive stat SUM [ship+0x10] (FUN_0004a658, live 32/35), POWER=[ship+0x88];
SCALE MEASURED t183 (ships.md §17): FUN_00049f54 walks min(d/160, MOVES) sugar
units per resolver call, steps=max(1,round(walk)) capped by fuel; const pool
live 20/20 (1/160@0x25ff, 32.0, 5.0, grid quantizer DAT_000895dc=32);
round-robin = min-fuel one-ship-per-call inside turn loop FUN_00024f24
 (0x12e10 zero obj0 writers — no autonomous day-tick); LANE-STEP
LAW two corpora zero violations (|dx| == step0 or step0/3, step0=u16[+0x8]+
u16[+0xc]; /3 lane-scoped) + TURN-ATOMICITY (same-turn st5 dx EXACTLY 0,
17,595 pairs — t187 '4.67=3 substeps' DEAD, 4.6667 is one step); st4 = DWELL
state, in-system march resolves inside one turn boundary, invisible at 10 s
ring cadence (t265, 21 runs d=0.00 — corpus mining class CLOSED t49/t58/t265,
scripted capture ONLY); MAGNETRON runtime witness ZERO x3 (t265 off-grid
instrument P(false neg)<0.1%, t273, t285) — use-site stays static-cited
(gizhelp.txt:1173-1181 verbatim; kind==5 handler 0x21f58).
t359 NOTE (2026-11-09): user ruling D2=(b) commissioned the per-ship sim; its
BUILD CONTRACT is docs/re/pership-spec.md (t359, zero new measurement — a
dossier of already-cited laws + explicit non-goals; row closure still per the
t329 disposition packet / user acceptance at t365, NOT on this file).
t363R NOTE (2026-11-09): the sim MODEL now carries the gizmo inventory
(ring + recalc + upkeep burn + carrier/cargo fields, shipsim.{h,cpp}, ships.md
S62) — the magnetron/Phase-Bomb residue HOME is the ring field + carriesCode
accessor (zero-carried in the corpus; C5 chooser NOT modelled, per spec N4/N2).
Row STAYS OPEN (strict-close, user-gated): no named residue closer was touched;
the sugar-cube-clamp and destination-widget residues are unchanged.
t365 NOTE (2026-11-10): MODEL EXISTS, AWAITING USER ACCEPTANCE — the engine
flip landed: Campaign::combatPhase() resolves every engagement in the per-ship
engine (campaign_fleet_bridge.{h,cpp} driving ShipSim; aggregate demoted to
game/aggregate_oracle.{h,cpp}, test-only), pinned-seed suite green (223/0) and
seeds 1/2024/23 byte-identical pre/post (docs/re/engine-flip-t365.md). Closure
remains the user's call per the t329 packet.
t366 NOTE (2026-11-10): I/O SURFACE COMPLETE — write side shipped
(shipsave.{h,cpp} serializeRecord/writeShipRecords/rebaseRecord; write-back
byte-identical on 20/20 ring saves; pins test_shipsave_t366 x3, suite 226/0,
mutation 6/6; ships.md S63 + docs/re/_wip_t366.md). No game-emitted vendor
save is headlessly producable (cited-broken click path); honest note banked.
Closure remains the user's call.
t370 NOTE (2026-11-11, playtest witnesses, ships.md S64): residue-(1)
destination-widget annotated MEASUREMENT-WISE (amended, NOT deleted, NOT
closed — user-gated). First runtime witnesses from the user's own session
(turn 1253->1254, banks work/r1/bank-play-20261111{,-late}/): magnetron use
WITNESSED (power burn = gizmos.txt Power field exact, ring slot consumed);
gizmo use-counter decrements WITNESSED (cidx==gizmos.txt entry index for
9/60/73); empty-space destination orders write [+0x6c] triple ATOMICALLY per
issued order (type->3, one frame) — the two-click x/y-then-z testimony is
UNRESOLVED at field level because the 10 s watcher cadence cannot resolve
clicks inside one gap (adjacent XY->Z census = 0, cadence-blind, not
refuted); placement source vs star triples UNIDENTIFIED (honest negative S64
neg-(a)). Row closure remains the user's call per the t329 packet.
t377 NOTE (2026-11-11, static re-read + RAM corroboration, ships.md S19
corrections C1/C2 in place, full audit docs/re/_wip_t377.md): the magnetron
USE-SITE law was corrected against raw bytes — the range gate rejects a TOO-
CLOSE target (fail iff dist < Range*32; t185's wording inverted), the
TARGETLANE flag is a return-word bit not a commit gate (0x4cbd4 tests bit0
only), and the dispatcher prologue DECs the slot use word BEFORE the handler
ungated (a failed use still consumes). RAM design-row readout
(scripts/r377_design_rows.py, bank 3/3): row 60 cat=5 flags=0x2 power=10
range=50 numUses=1 == file row exactly. Code landing NOT done this session
(budget); sim seam design banked _wip S3. Row STAYS OPEN (user-gated;
strict-close — corrections refine cited law, they are not the named closer).
t377R NOTE (2026-11-12, CODE LANDED): the corrected law is now IN THE
REWRITE — ShipSim::useMagnetron (rewrite/src/game/shipsim.{h,cpp}) composes
C7-DEC-before-handler -> C1 corrected range gate -> C2 bit0-only commit
(TARGETLANE wired as a return flag, bridge bitpos 1) -> C3 min-charge ->
FUN_00021f58 placement + snapGrid -> C4 clearSlot single-use. 12 pins
test_shipsim_t377.cpp (M1 burn-exact/slot-gone/placement-form; C7
gate-fail-DECs x2; mode-0 lands nothing; zero-carried; no-second-use),
MUTATION 9/9 CAUGHT, suite 238/0. ships.md S65. Row STILL OPEN — the named
closer (sugar-cube residue, user ruling) is untouched; strict-close holds.
tT377-MAGNETRON-POLARITY NOTE (2026-12-27, CODE LANDED, CORRECTS THE t377
C1 LINE ABOVE): the range gate at 0x4cb76..0x4cb95 is MAX-RANGE, not
too-close. Two independent measurements (docs/re/_wip_tT377POLARITY.md F1/F2,
instrument scripts/tT377POL_decode.py over save 54.sav runtime bytes + an
executed x87 transcription of the five-instruction leg): `fild budget; fcomp
dist; fnstsw; sahf; jae PASS` passes iff budget(=design[+0x3a]<<5) >= dist,
EQUAL PASSES, and the fail leg 0x4cb95 writes ebx AFTER `xor ebx,ebx`
(0x4cb01) so it stores FALSE into the accumulator that 0x4ca79 initialised
-1/TRUE — the t377 C1 note had both halves inverted, including its witness
corroboration (M1's gate distance is the 257.2 to the LANE MOUTH per
_wip_tP10SHIPL6TARGETS F17, not the ~4571 to the star). The gun gate
0x4ba9d..0x4baae (`fld dist; fcomp limit; jbe pass`) is the same predicate
with the operands swapped — cross-check F3. PORT FIX: shipsim.cpp
useMagnetron `rangeOK = dist <= range*32` (was the inverse); pins
test_shipsim_t377 rebuilt on the MEASURED aim triple (257.27 near mouth PASS /
4517.2 far mouth REFUSE / 800-1600-1601 boundary trio / range-0 unlimited),
7 pins kill the old predicate as a mutant. NO PLAYER-VISIBLE CHANGE: no UI or
campaign path calls useMagnetron yet (the Create-Colony-class TRIGGER for
gizmo use is unmapped, D46), so this is a latent-defect fix inside the sim.
Row STILL OPEN (strict-close: the named closer is the sugar-cube residue /
user ruling).
t378 NOTE (2026-11-12, CODE LANDED): the M3 destination-atomicity law is now
IN THE REWRITE — ShipSim::issueDestination/clearDestination
(rewrite/src/game/shipsim.{h,cpp}): the empty-space order writes type 3 + the
+0x6c triple in ONE step (4 witnessed issue frames), refusal writes nothing
(sim-level no-target sentinel — the cited 0xffff sentinel is the OWNER-half
law at 0x24a00/death, already pinned t364/t360, NOT an order-field value
honest negative _wip_t378 S2); order-end clears both atomically; object
orders refuse. 4 pins test_shipsim_t378.cpp, MUTATION 9/9 CAUGHT, suite
242/0. ships.md S66. Row STILL OPEN (user deferred; two-click sub-gap stays
cadence-blind, N8).
t379 NOTE (2026-11-12, CODE LANDED): the M5 death-vs-reclaim shapes are
RECONCILED to ONE measured law and are IN THE REWRITE — the C4 corpse is
in-place (word-level witness: exactly 5/177 words change; +0x62/+0x63/+0x68
RETAINED, the pre-t379 clears removed) and the "slot vanished" reading is the
count DEC at a lower index orphaning the top live record (s40 byte-identical,
never written). New seam ShipSim::liveCount/countWindow/orphanedShips mirrors
the count-word walk law (count == live census, 60/60 saves; corpse in-window;
orphan id >= census). 5 pins test_shipsim_t379.cpp (incl. corpus dead-row
shape both banks + s40 byte-identity), MUTATION 9/9 CAUGHT, suite 247/0.
ships.md S67. HONEST NEGATIVES banked (_wip_t379 S2/S4/S5): DEC writer
unattributed ([ds:0x3067b]==0 both banks), corpse refill-skip cause
unmeasured, s12 death producer unattributed (integrity survived — NOT the
hull<1 path in this witness). Row STILL OPEN (user deferred).
t380 NOTE (2026-11-12, CODE LANDED + CORRECTION): the QUANTIZER STORE LAW is
now in the rewrite and the S64 mid-transit signal is REFRAMED — every
committed galactic position store (walk incl. PARTIAL walks, placement,
scatter) passes the triple through FUN_000533e0 g=32 (walk quantizer call
0x4a2cf unconditional, copy-back gated by mode==1 only; placement 0x2202a and
scatter 0x399df store via the quantizing helper 0x49aa8); the t361-era
"arrival-time-only snap" reading is SUPERSEDED. Runtime census
(scripts/r380_grid_census.py): kinds 1/3/4 rest rows 100% on the 32-grid
(4020+800 rows, zero exceptions); ALL off-grid rows are kind-5 LANE-LOCAL
frames (S22 L4), so the (14,1,-224)/(28,0,-2144)/144.7 rows never contradicted
the law. 6 pins test_shipsim_t380.cpp (mid-transit snap, tie-away-from-zero,
lane-END grid rest, lane-local frame boundary, scatter invariant, corpus
census), 2 goldens corrected in place, MUTATION 7/7 CAUGHT incl. M7 = the
superseded arrival-gated reading. ships.md S68; _wip_t380 S1..S5. Row STILL
OPEN (user deferred).
t381 NOTE (2026-11-12, CODE LANDED + CORRECTION): the S64 M2 row is RE-READ
from the raw stream — the "LOST 2x Invasion Module" summary HID multiplicity
(Ignatz held SIX cidx-73 slots; EXACTLY the first TWO cleared at launch, four
survive). The consumption site is FUN_0003a174 0x3a2a2..0x3a38b: need :=
min(count, activeShieldUnits+1), walk-order first-match clearSlot — landed as
ShipSim::resolveInvasion. Handler-1 FUN_0004c794 CHARGES design[+0x36] under
gate affordable AND inRange AND (flags AND 0xc) (0xc = TARGETORBIT|
TARGETSURFACE, first cited consumer as a gate): the t364 "non-gun handlers
charge nothing" reading is SUPERSEDED; M2 -6 EXACT pinned twice. ds:0x85312
== f32 2.0 file-measured; cidx-0x2f handler-1 range leg is DEAD (dist*0.75
vs dist). 10 pins test_shipsim_t381.cpp, MUTATION 10/10 CAUGHT
(scripts/r381_mutate.sh). ships.md S69; _wip_t381 S0..S3. Row STILL OPEN
(user deferred).
RESIDUE: (1) sugar-cube per-turn clamp/arrival granularity — t293 SPENT the
3-launch scripted-capture budget, NEGATIVE (order never issued: orbital-grid
dot-clicks navigate, never select; full autopsy docs/re/_wip_t293.md +
ships.md t293 block; drive background=true, 420 s foreground cap kills a full
session). t296 CLOSED THE SELECTION SUB-PROBLEM STATICALLY (ships.md S24 +
_wip_t296 S1..S9, every block re-dumped verbatim): four cited gates — clip
exists iff [ship+0x58]==4 (builder 0x1d6bb), clip kind==2 (0x1b6fc/0x1b9f6),
owner [ship+0x54]>>16==ds:0x7458e (0x1b709/0x1ba16), MOVES [ship+0x88]>0
(0x1b716/0x1ba2c) -> [batwin+0xb7]:=2 (0x1b71f/0x1ba39); the dots are kind-3
PLANET clips so G2 always skipped, and in mode 2 a plain map click CLEARS
selection (0x1b114). REMAINING UNKNOWN = the destination-entry widget that
posts msg 0x50 (ds:0x43508 := [sel+0x42+ebx*4] @0x1b5dd/0x1b5e6 + command-ring
0x56ad4 code 0x11): no widget-side poster outside the batmode family in the
image-wide imm census; t297 re-read the msg-4 ROUTER 0x1b070..0x1b0d6
(verbatim, _wip_t297 S1/S2): a non-null [win+0xaf] routes EVERY click to the
batcon handler 0x1b91c(ecx=1) BEFORE the mode-2 deselect branch, and the
0x1ba8c leg publishes ds:0x43508 + ring code 0x11 directly at mode 0 — the
mouse route MAY reach publication with NO msg-0x50 widget. LIVE SESSION #1
t297 (work/r1/t297-order-20261104-152048, scripts/r297_order_session.py)
NEGATIVE: picker bug aimed it at an owner-1 ship (owner==0 filter missing —
fixed same-session), no kind-2 ever appeared. MEASURED corrections T297-A: ds
globals live at B+0x82bb0+X NOT B+X, and BOTH have non-order writers (0x43504
= 0x256825 non-null at idle t1086; 0x43508 churns without input) -> DELTA-only
witnesses. T297-B: batwin INSTANCE unpinned (u32 0x1aef8 zero refs in RAM;
0x1b91c only inside a verbatim payload-image copy at 0x22cac1/0x22eb3b).
GATING FACT: at t=1086 owner 0 has NO kind-4 ship (11 ships, kinds {3,5}) —
nothing is selectable; slot 8 becomes kind-4 MOVES=12 at t=1087 (the t293 5->4
lander) -> t298 MUST End-Turn ONCE before picking, target slot 8, and find the
sprite by COLOUR CLASS (ships.md S25). LIVE SESSION #2 t298
(work/r1/t298-order-20261104-174236, scripts/r298_order_session.py, 3
launches, mouse budget SPENT): End-Turn-once worked, full S1-S7 battery ran,
STILL no kind-2 — but the battery never saw the target (ships.md S26):
FLEET-LIST ORDER IS NOT ARRAY ORDER (measured rows Sparrowhawk/Erebor/
Erchamion/Ignatz = slots 18/7/16/22; sort law UNKNOWN) and unbounded colour
finders return SIDEBAR CHROME (client rect x 7..465 hard bound). New
measured law: RAM pointer VALUES are guest-PHYSICAL (target = member
value+0x88; t297-B zero-refs negative refuted — physical pattern of 0x1aef8
has 1 hit @0x247978); ds:0x43504 = current-system STAR record ptr ("Icarus"
read from it) = system-identity oracle; ship_array_law count 30 UNDERCOUNTS
(named owner-0 ships at 31/32/33; header "14 Ships" == 14 named records);
command ring churns from non-order input (delta-only, not an oracle).
NEXT WITNESS = DEBUGGER CLASS t299 (BPLM 0x1ba39/0x1ba5e/0x1baa7/0x1bad3/
0x1b114, r290 poke skeleton, dosbox-debugger.md) — no fourth mouse launch.
t299 RUN (2026-11-04, 6 debugger sessions work/r1/t299-leg-*): instrument
PROVEN (8 code BPs armed incl. handler 0x1aef8 + router 0x1b070, control
MEMDUMPBIN byte-exact) and NEGATIVE x3 with attribution: the same sessions'
FLEET/row/End-Turn clicks changed game state, yet ship/planet/empty clicks
in the Icarus system view fired ZERO legs. t301 RE-ATTRIBUTES the negative
(runs t299-leg-{213540,214042} + offline law, ships.md S28 + _wip_t301): the
TOGGRID control-click ZEROED but was INVALID (rect 557,403-587,433 pixel-black
in the Icarus view; windows.txt gives the SAME rect to TOGSHIPS/COSMOSWnd and
TOGGRID/BatModeWnd — sibling ambiguity), and the offline dispatch law shows
every msg goes `mov ecx,[win+0xa7]; call [ecx+4]` into the ACTIVE window's
class table (slot 1 = universal dispatcher file 0x30d08, verified in all
sampled tables). t299/t300 armed NEITHER slot-1 NOR the active class slots —
zero-fires = ATTRIBUTION FAILURE, not a bypass law; the WORKING FLEET/End-Turn
clicks executed type-0 class 0x247cb8 legs nobody armed. Window-record law
(magic 0x12345678, NAME@+0x20, table@+0xa7) + re-armed r299_leg_session.py
(router/cos_*/btn_* legs, stop dumps record NAME) are in hand; NEXT = one
debugger run, witness on the class the stops name (ships.md S28). t302 RAN IT
(run work/r1/t299-leg-20261105-004605 rc=0, ships.md S29 + _wip_t302): the
dispatch law is LIVE-CONFIRMED (cos_hdlr stop names COSMOSWnd, msg 0x3b
periodic; End-Turn fires btn_hdlr on NEXTTURN record with edx=0x7 ==
windows.txt SENDMESSAGE 7 VERBATIM = positive control; the turn-advancing
click fires COSMOS slot 3 edx=0x0). The t299-era zero-fires are fully
re-attributed: wrong legs + a fire-detector pattern that never matched this
build's DrawCode form. t303 RAN THE CENSUS (2 sessions
work/r1/t299-leg-20261105-{015611,020416} rc=1, _wip_t303 + REFUTED t303
amendment): whole-log pty census {cos_hdlr:15, all five call-[ecx+4] sites:0}
— the 0x3b pump reaches cos_hdlr WITHOUT slot 1, and t302's own log shows
btn_hdlr firing with router armed+silent, so the t301 "universal slot-1
router" law is REFUTED; a pixel-proven WORKING sprite click (modal "Ship
'Sparrowhawk'" dialog, vision-cited) fired NONE of cos_hdlr+5 sites. Map-click
entry is neither cos_hdlr nor slot-1 [verified negative]; the real dispatch
instruction is UNKNOWN. REMAINING RESIDUE: no per-ship selection WRITER
witnessed; t304 = [esp] caller-witness at any cos_hdlr stop (bank_stop
already patched: ret_stack.ret0/ret0_file_off) -> arm census at the named
caller; controls need close_eventwin between clicks + btn_hdlr armed. Row
stays open.
(2) per-ship build/redesign path =
BUILD DECISION not RE unknown (t256c census 62,762 rows, AI dossier row 16
GAP->BOUNDARY; docs/DECISIONS.md D3); (3) magnetron witnessed use (scriptable
via t289 drive class). | open
t304 note (run t299-leg-20261105-033648, ret_stack witnesses): the working sprite click DOES walk the class msg layer — btn_hdlr msg 0x1 NAME='Leave Orbit' via pump site file 0x56cda (ff 56 08 call [esi+8]); planet/empty clicks both hit the SAME 'Cancel' record msg 0x4 via 0x56c74 = modal residue, controls INVALID-AS-RUN (re-run with dialog-drain loop needed); NEXTTURN = btn_hdlr msg 0x8 NAME='PLSQUARE' direct E8 call site 0x3d38f. Selection WRITER still unnamed — row stays open (strict-close).
t305 note (run t299-leg-20261105-061825 rc=0, close_eventwin pre-arm + FIXED fire detector, docs/re/_wip_t305.md S4): per-target msg-ids MEASURED under normal core — baseline pump s2_56cda+cos_hdlr msg 0x3b COSMOSWnd (15/60 s); sprite(48,151) s2_56cda x2 msg 0x8 NAME='PLIND' + btn_hdlr x1; planet(439,331) s2_56cda msg 0x8 NAME='PLANETALLOC' (t304 'Cancel residue' SUPERSEDED for planet once drain applied); empty(236,200) fires ONLY site 0x56c74 (unbanked render, autosave-gap proven); NEXTTURN s2_56cda x2 msg 0x8 NAME='PLSQUARE' + btn_hdlr x1; 20 other slot-2 sites ZERO in every window. Selection WRITER still unnamed (msg 0x8 = repaint/dispatch at window records, not the selection store) — row stays open (strict-close).
t306 note (run t299-leg-20261105-101054 rc=0, batmode sites armed under corrected core + FirePat, docs/re/_wip_t306.md + ships.md S32): BATMODE STATIC-GATE ROUTE CLOSED AS A NEGATIVE — working sprite click (48,151, PLIND msg 0x8 btn_hdlr witnessed, control alive) fired ZERO at entry 0x1aef8, msg-4 router 0x1b070, and BOTH effect writers 0x1b71f/0x1ba39; selection oracle pairs moved nothing attributable (consistent with gating fact: t=1086 owner-0 has no kind-4 ship, but entry/router zeros are pre-gate). Writer hunt re-scoped to the non-batmode t296 store-census members: DAT_43508 {0x51a8e, 0x51fc2, 0x55bbd} + DAT_43504 {0x28ec2, 0x28ef6, 0x36b01, 0x52003, 0x55d35} (ships.md S24/S32). Selection WRITER still unnamed — row stays open (strict-close).
t307 note (run t299-leg-20261105-112859 rc=0, the eight non-batmode census
legs armed from the galaxy map + new --star-click battery, docs/re/_wip_t307.md
+ ships.md S33): FIRST LIVE FIRE AT A CENSUS MEMBER — w43504_28ec2 stopped
with EAX=0x256825 (Icarus star record) seconds after the (238,282) star click
that ENTERED the system (REQ-correlated pty render, follow-on bytes match
disasm 0x28ec7..0x28ed8 incl. ring post code 0x10). The writer is the COSMOS
FALLBACK star-select publisher (fn 0x28e70, caller 0x27332; gates: empty clip
list [win+0x582]==0, ds:0x7e582>>16==1), NOT the per-ship selection writer —
OQ-019 residue (per-ship select + destination widget) UNTOUCHED, row stays
open. Census instrument now LIVE-VALIDATED (it catches these writers), so the
seven remaining zeros are context statements. Binding instrument law from the
fire: data-segment immediates are REBASED +0x242000 in code RAM
(a3 04 55 28 00 @0x28ec2). NEXT: resolve the DAT-base question (true
DAT_43504 = B+OFF-0x88+X reads 0xff idle = SELECTED-NONE vs the t297-A
oracle address 0x28558c star ptr — ds:0x4358c zero disasm refs), then the
ring-consumer windows (0x55a60 family fires only on a turn advance).
t308 note (runs t299-leg-20261105-{140250,143815} both rc=0, docs/re/_wip_t308.md
+ ships.md S34): DAT-BASE QUESTION CLOSED — the oracle was NEVER off-target
(sav Memory member = linear+0x88; member B+SL.OFF+0x43504 IS linear 0x285504 =
the rebased store target; the t307 0xff datum read the member as if linear = a
different variable, REFUTED t308 amendment). DAT_43504 STAR-CASE WRITER FULLY
WITNESSED WITH A REAL DELTA: green-annulus pip law click (182,284) ENTERED
Vega; w43504_28ec2 stopped EAX=0x255BC5 (= star-record base k=0, name law
0x255be1-0x1c 'Vega'; screenshot vision 'Vega / White Dwarf'); oracle pair
0x256825 'Icarus' -> 0x255bc5 'Vega'; fire reproduced 3/3; DAT_43508 unchanged
(order-destination semantics consistent). STILL OPEN (strict-close): OQ-019
residue = per-SHIP selection writer (kind-2 clip; no kind-4 owner-0 ship at
t=1086) + the msg-0x50 destination widget (DAT_43508 legs zero x3 runs,
instrument live-validated); NEW SHARPENED HOLE: ring code 0x10 POSTED 3x but
the 0x55a60 consumer family never ran inside any armed window incl. a
NEXTTURN-msg window — consumer timing unresolved. NEXT: t309 ring-consumer
windows (arm the 0x55a60 family + advance the turn INSIDE the armed window).
t309 note (run t299-leg-20261105-161711 rc=0, consumer/post family legs armed
in every window incl. two HOT HOLDS, docs/re/_wip_t309.md + ships.md S35):
THE RING SELECTION CHANNEL IS DORMANT AT MAP IDLE — measured, not inferred:
leg ringB_post (RING-B POST FN ENTRY 0x55a60, gate-free prefix) fired ZERO
whole-log across baseline+star+hold+nextturn+hold, snapshots ringB_count=0/
widx=0 in EVERY window, consumer 0x55ae8 zero, and the star-click RING-A post
BODY never ran (its sole side effect inc [core+0x44ac] left idx 0 through
every snapshot; post-fn entry leg zero too). RING-B is structurally shut at
idle (pump gate [core+0x475a]==0 blocks unconditionally), so 'consumer timing'
was the wrong question — SELECTION IS RENDER-DIRECT (direct DAT stores). NEW
WRITER INVENTORY (whole-image a3+89/15 sweep): DAT_43504 has SIX writers (the
t296 census missed 0x51ac9 in fn 0x51b68, edx=0x13bc5+32*k star record addr);
DAT_43508 has SIX (missed 0x55bcc); fn 0x51b68 owns three of twelve. mode4226
IS A VIEW ID (map=1, system=0x10) — the consumer's mode==1 gate confines it to
the galaxy map. Star witness delta reproduced 4th time (Icarus->Vega). Turn
advance across NEXTTURN UNRESOLVED (1086->1086 but 10 s sav granularity,
t260 law — claim neither way). OQ-019 row STAYS OPEN (strict-close): per-ship
selection writer + msg-0x50 destination widget still unnamed; NEXT t310 = arm
fn 0x51b68 trio + ringA post entry/body legs {0x56ad4,0x56b4e} + snapshot
rd(0x7e5aa)/rd(0x7e89e), star-click + hold; EAX dump at 0x56ad4 settles the
core-base identity live.
t310 note (run t299-leg-20261105-173627 rc=0 attempt 2, order battery pre-turn
1086->1087 + sprite + planet + digit keys 1..9 + NEXTTURN, legs {w43508_51a8e,
w43508_51fc2, w51ac9 NEW, w43504_52003, s2_1616f NEW, btn_hdlr}, docs/re/
_wip_t310.md + ships.md S36): THE WRITER'S CLASS IS NAMED — fn 0x51834 is the
STATUSWND msg handler (RAM class-grid scan: fn entry+P0 exactly 1 hit RAM
0x248050; sole window-magic referrer of the instance class ptr 0x247FC0 named
'STATUSWND'; FILE-image scan 0 hits = relocation blindness CONFIRMED). The
msg-0x1c01 destination path (0x51A67: mouse-X gate -> DAT_43508=system ptr +
ring-A 0x11 / DAT_43504=star addr 0x13bc5+k*96 + ring-A 0x10) was NOT reached:
whole-log zeros on all five writer/relay legs with btn_hdlr x4 alive; digit
keys entered the dispatcher (ret0 0x56c77, ret1='1') but a 'Cancel' popup held
focus, not STATUSWND. ds:0x484ec MEASURED = last mouse X (0x30/0x1b7 after
x=48/x=439 clicks) — 'turn gate' reading REFUTED (REFUTED-ROUTES t310
amendment binding). Span fix: 0x51ac9 lives in fn 0x51834, NOT fn 0x51b68
(label builder). OQ-019 row STAYS OPEN (strict-close): destination-widget
fire still unwitnessed; per-ship select untouched. NEXT t311 = STATUSWND-
focused digit keys: close_eventwin to the bare map immediately before the key
window + ENTRY leg at fn 0x51834 0x51834 (dx=msg id, ret0=dispatch site) —
witnesses or refutes 0x1c01->STATUSWND in one run.
t311 note (run t299-leg-20261105-182822 rc=0 attempt 1, ENTRY leg
fn51834_entry FIRST (census MATCH=True 7/7) + {w43508_51a8e, w51ac9,
s2_1616f, btn_hdlr}, battery pre-turn 1086->1087 -> close_eventwin +
assert_on_map BARE MAP -> digit keys 1..9 one armed window (post-arm popup
reguard) -> sprite -> planet -> NEXTTURN -> hold, docs/re/_wip_t311.md +
ships.md S37): BRANCH (c) MEASURED — STATUSWND RECEIVES NO MSG TRAFFIC AT ALL
(entry leg gate-free, fires for any caller; whole-log fn51834_entry:0 with
btn_hdlr x4 alive). Focus defect FIXED: bare-map keys hit btn_hdlr window
'NEXTTURNCONT' (edx=0x3, ret0 file 0x3177d), NOT the 'Cancel' popup — the
key-focused window on the bare map is a button-family class, so the digit-key
sender's call [esi+8] structurally cannot reach fn 0x51834 from map focus.
0x1c01-into-STATUSWND REFUTED as a live trigger (REFUTED-ROUTES t311
amendment binding). OQ-019 row STAYS OPEN (strict-close, honest negative):
destination-widget fire still unwitnessed; per-ship select untouched. NEXT
t312 = ORDER-PLACEMENT choreography (t298-B: select ship mode 0->2 -> click
planet clip dl==3 @0x1bad3 relay 0x326 ecx=4) with the TWO NEVER-ARMED
destination writers armed — w43508_51fc2 + w43504_52003 (the fn 0x51b68 pair;
0x51ac9 belongs to fn 0x51834 per t310 span fix) — plus s2_356a5 (the digit
sender's own call site, closes the t311 sender question) + fn51834_entry
first; all four legs already exist in LEGS, no script delta. fn 0x51b68 is
table-member-called (t309), the run names its caller from ret_stack. Pre-turn
gate must yield a kind-4 owner-0 ship (t298 law) or the sprite select is a
no-op.
t312 note (run t299-leg-20261105-192246 rc=0 attempt 1, BREAK lottery won
first try, scripts/r312_relaunch.sh, zero script delta; legset fn51834_entry,
w43504_52003, w43508_51fc2, s2_356a5, btn_hdlr; battery = t298-B order shape
pre-turn 1086->1087 -> bare-map keys -> rowjump -> sprite 48x151 -> planet
439x331 -> NEXTTURN, docs/re/_wip_t312.md + ships.md S38): BRANCH (b)
MEASURED — SECOND HONEST NEGATIVE. Whole-log {fn51834_entry:0,
w43504_52003:0, w43508_51fc2:0, s2_356a5:0, btn_hdlr:4}, census MATCH=True
7/7. DECISIVE: sel43510=0 in EVERY oracle snapshot (sprite_before AND
sprite_after included) and mode4226 0x1->0x11 is the map->system VIEW id —
the sprite-pixel click NEVER selects, so the t298-B order never exists and
fn 0x51b68's writer pair stays structurally dark (REFUTED-ROUTES t312
amendment binding: sprite-pixel select DEAD; both msg-0x1c01 senders
s2_1616f+s2_356a5 measured dead — do not re-run any map/key battery shape
for this row). SENDER QUESTION CLOSED (negative): digit keys reach a window
(btn_hdlr 'NEXTTURNCONT') yet s2_356a5 zero => the taken keysym path is not
the 0x1c01 sender. OQ-019 row STAYS OPEN (strict-close): the two residues
(destination fire + per-ship select) are ONE hole. NEXT t313 = fn 0x51b68
CALLER hunt OFFLINE on this run's own save/ dir — class-grid RAM scan for
0x51b68+P0 (t310 route: grid slot index FIRST, then infer which table the
game consults; file scan is blind, RAM only), and inventory what dispatches
slot hits for that class; only if the caller names a FLEET-window path does
a new capture shape earn its keep.
t313 note (OFFLINE, zero capture; save dir of run t299-leg-20261105-192246;
scripts/r313_class_scan.py + r313_name_b.py + r313_fleetwnd_map.py +
r313_writer_callers.py + r313_handler_chain.py; docs/re/_wip_t313.md +
ships.md S39 + REFUTED-ROUTES t313 amendment): CALLER HUNT LANDED — THE
WRITERS ARE FLEETWND's. 0x51b68 is mid-body of fn 0x51b64 = FLEETWND class-
grid slot 3 (cp 0x247fa8, magic rec 0xfe7a90 'FLEETWND'); FLEETWND handler fn
0x51cc4 has its OWN msg-0x1c01 path (je 0x51f3b exact) -> confirm leg (ecx==5,
string 0x2b6b) or jne 0x52059 -> system-state table (file 0x3d100 unrelocated;
RAM instance 0x211188 {0x51fb5 x3, 0x51ff6, 0x52037} runtime-composed, whole-
RAM unique, identical 3/3 savs) -> state 1/2/3 writes DAT_43508+ring 0x11,
state 4 writes DAT_43504+ring 0x10. CLASS LAW FIXED (grid stride 6, cp =
base-0x88, dispatcher 0x30d37 call [cp+0xc]; t310's slot-4 was an 8-byte-
shifted read). t312 dark writers EXPLAINED: digit 0x1c01 hit 'NEXTTURNCONT'
focus, never FLEETWND. Row STAYS OPEN (strict-close — offline chain names the
mechanism but no live store witnessed). NEXT t314: ONE capture — legs
fn51cc4_entry (NEW, census leg[0]) + w43508_51fc2 + w43504_52003 + btn_hdlr
control; establish FLEET-window focus via open_fleet, then digit-key + a
map-click x>150 variant; oracle DAT_43504/43508 + sel43510 + mode4226.
t314 note (runs t299-leg-20261105-{210255,212402} both rc=0, docs/re/
_wip_t314.md S0-S7 + ships.md S40 + REFUTED-ROUTES t314 amendment): FLEETWND-
FOCUS TEST RUN VALID + NEGATIVE. Run 1 exposed a drive law (rowjump click
(200,93) CLOSES the FLEET window, rails 188->0) so its keys went to 'PLBUILD'
— invalid, not counted. Run 2 VERIFIED focus at arm (reguard logs rails=188,
popup-closed) then pressed 1..9: whole-log census {fn51cc4_entry:0,
w43508_51fc2:0, w43504_52003:0, btn_hdlr:4} — FLEETWND received NO msg of any
kind with its window open; the single fleet_keys stop was btn_hdlr win=
'STATSHIPLST' edx=0x3 ret0 file 0x32943 (inside STATSHIPLST's own slot-2 fn,
cp 0x247c70 read from RAM). GAP named: s2_356a5 was NOT armed run 2, so
"sender never fires under FLEET focus" stays t312-extrapolation. Offline this
session (objdump verbatim): sender branch 0x35675..0x356a5 fully decoded —
gated on [ebp+0xaf] (max digit 9, 10 if ==1), sends edx=0x1c01 ecx=0 via
call [esi+8] on ITS OWN window [ebp]; fn 0x32fa4 = 8-stride accessor
[[win]+0xc7+idx*8] (idx from msg arg, 0..0xff bound) — the writer-block state
byte [eax+0x58] reads a TABLE-SELECTED record (t313 "system-record" label
unproven); STATSHIPLST[+0x58]==0 in 40/40 saves across both runs (rec datum
only); payload store census for [r+0x58] = ZERO sites (computed offsets, file
blind). Row STAYS OPEN (strict-close — no live store witnessed). NEXT t315
(offline, zero capture): name the digit-handler window — find the fn containing
0x35696 (ret-bounded walk + E8 census), then RAM grid scan for fn+P0 (r313
route, NEW target so not spent) and magic-rec naming; that window is who the
digit key talks to, and its class decides whether FLEETWND can EVER receive
0x1c01 from keys.
t315 note (OFFLINE, zero capture; scripts/r315_handler_scan.py; docs/re/
_wip_t315.md S0-S6 + ships.md S41 + REFUTED-ROUTES t315 amendment): DIGIT-
HANDLER WINDOW NAMED — IT IS 'LOADSCREEN' (loadwin.cpp save/load screen). fn
0x35696 lives in fn 0x354f8 (unique prologue 56 57 55 81 ec 44 01; ZERO E8
callers); RAM hit exactly 1 @0x247db0, grid 0x247da8 slot 2, cp 0x247d20,
magic rec 0xfd705c NAME='LOADSCREEN' 3/3 saves both runs (controls 1-hit
exact, 5th reproduction). The digit->0x1c01 route is a MENU MECHANISM:
FLEETWND can NEVER receive 0x1c01 from keys (t314 zero explained, not just
measured). Whole-payload 0x1c01 census CLOSED at 5 sites (LOADSCREEN sender,
BatControlWnd receiver fn 0x16420 grid slot 3 cp 0x247850, relay 0x16169
t311-dead, msg-emit builder 0x33375 via fn 0x56ca4, E8-operand false
positive 0x1756b) — no in-game-window sender exists. GATE CHAIN MEASURED
EXACT: caller 0x51f3b eax=[rec+0xab] -> fn 0x32fa4 [win+0xc7+idx*8] ->
record; gate 0x52059 rec[+0x58] in 1..5; writer arms copy rec[+0x59..c] to
DAT_43508/43504. FLEETWND chain 0xfe7a90 -> inst 0xfe7ac0 -> slot0 rec
0x600000: GATE BYTE GUEST 0x600058 == 0, datum 0x600059..c == 0, 212/212
valid-chain saves (221 have [win+0xab]==0 -> accessor error path). Row
STAYS OPEN (strict-close — no live store witnessed; the gate byte was again
never evaluated live). NEXT t316 = the state-byte WATCHPOINT route on guest
0x600058 designed against the msg-emit path fn 0x56ca4 (NEW target), the
only route left that can witness a writer (key shapes are dead-by-mechanism
per t315 amendment; FLEET-rect interior click still untried as the intake
shape, t314 residue (a)).
t316 note (OFFLINE, zero capture; scripts/r316_registry_dump.py +
r316_registry_probe.py; docs/re/_wip_t316.md S1-S5 + ships.md S42 +
REFUTED-ROUTES t316 amendment binding): THE DYNAMIC 0x1c01 EMIT TARGETS
FLEETWND BY SLOT ID. Emit-builder = fn 0x33320 (sole `bb 01 1c 00 00`
0x33374; span [0x33320,0x33456); EXACTLY ONE E8 caller 0x32778 inside
STATSHIPLST slot-2 fn 0x32664 in-rect msg-0xc branch — NOT a map/HUD pump).
Road selector global 0x9f100 (runtime 0x2e1100) == 0 measured -> 0x1c01 road
(else 0x1c02); target edx = [w+0x63] == 95 in 685/685 saves; rec+0x41 =
registry slot-id PROVEN STATICALLY (ctor fn 0x3264c stores fn 0x5712c's
return there; FLEETWND rec [+0x41] == 95). Chain continuous end-to-end
offline: ship-list in-rect click -> fn 0x33320 -> fn 0x56ca4(0x7a35c, edx=95,
msg) -> [slot95].win = FLEETWND rec -> call [rec+0xa7+8] = fn 0x51cc4 ->
gate 0x600058 -> writer pair DAT_43508/43504. HONEST NEGATIVE: registry table
[mode 0x4226]==0 AND [count 0x3000]==0 in 685/685 saves, zero RAM pointers
to the FLEETWND rec — REGISTRY IS RUNTIME-REBUILT, save scans can never
witness delivery (third blindness class). Row STAYS OPEN (strict-close: no
live store witnessed; chain is static-cited only). NEXT t317 = THE LIVE
CAPTURE per REFUTED-ROUTES t316 amendment (4): legs {fn 0x56ca4 entry,
fn51cc4_entry, w43508_51fc2, w43504_52003}; FLEET open + click inside
STATSHIPLST rect (7,46,632,472; verify fn 0x33058 msg-arg semantics vs the
[w+0xbf]=28 guard BEFORE picking coordinates); NO rowjump.
t317 note (LIVE run work/r1/t299-leg-20261106-012002 rc=0 + offline;
docs/re/_wip_t317.md S0-S8 + ships.md S43 + REFUTED-ROUTES t317 amendment
binding): THE t316 CHAIN INTAKE IS LIVE-REFUTED. Vendor gutter clicks
(x=620, strip law 632-[w+0xbf]28 verified, [w+0xb3]=-1) arrive at registry
dispatcher fn 0x56ca4 AS MSG 8 ON STATSHIPLST'S OWN ENTRY (4/4 clicks,
edi=edx=0x8, eax=0xfe7ac0 NAME='STATSHIPLST', coords verbatim ebx=620;
baseline 0) -> fn 0x33058 row bookkeeping (gutter sub-branch 0x33158 =
self-send 0x193 + row-table clearers fn 0x56730/fn 0x56434, decoded NOT
dispatchers). WHOLE-LOG fn51cc4_entry ZERO, w43508/w43504 ZERO,
gate 0x600058=0 datum 0 after every window, oracles unmoved: NO 0x1c01
delivery happened; the emit road's msg-0xc premise never occurs and
[w+0x4f]=0x30 is additionally required (0x66; direct-store census CLOSED —
sole store movb $0,[r+0x4f] @0x30bdb, so 0x66 is copy-written). Row STAYS
OPEN (strict-close: no live store witnessed). NEW SEED: the msg-0xc/4
delivery road into fn 0x32664 is the BROADCAST PUMP fn 0x56b5c (per-entry
slot-2 dispatch call *[tgt+0xa7+8] @file 0x56c74; posters 0x54aa9/0x54ab2
driven by click record ds:0x484ec/0x484f0; suppression ds:0xa2024) — t317
armed s2_56cda only, so msg-0xc/4 deliveries were structurally invisible.
NEXT t318 = ONE live run legs {s2_56c74, s2_56cda, fn51cc4_entry,
w43508_51fc2, w43504_52003} + the proven --shipclick choreography
(_wip_t317 S8); a msg-4/0xc stop at s2_56c74 on the STATSHIPLST rec plus
s2_56cda edi=0x1c01 closes the destination-fire residue.
t318 note (LIVE run work/r1/t299-leg-20261106-021602 rc=0 + offline;
docs/re/_wip_t318.md S0-S6 + ships.md S44 + REFUTED-ROUTES t318 amendment
binding): THE PUMP DISPATCH IS COLD. 9 armed census windows (540 s, 6 legs,
full standard tail incl. ONE witnessed turn boundary (pre-turn 1086->1087;
the NEXTTURN after-oracle still read turn 1087, so a second advance is
UNWITNESSED): s2_56c74 ZERO whole-log;
s2_56cda 26 (18x msg 0x3b COSMOSWnd periodic; 4x msg 8 STATSHIPLST at the
x=620 gutter clicks — t317 reproduced verbatim; msg 8/6 PLIND; 2x msg 8
PLANETALLOC); fn51cc4_entry ZERO (2nd independent confirmation NO msg of any
id reaches FLEETWND); writers ZERO; literal 0x1c01/0x1c02 absent from every
banked reg/stack. Honest scope: legs are deleted between windows and during
fire-cycle re-arm gaps, so this is "delivered nothing observable", NOT "fn
0x56b5c never called". Static poster-block re-read (disasm 77195-77245): the
msg-4-vs-0xc choice at pump-call 0x54ac5 is gated by cmp edi,ds:0x484a4
(0x54a3f) then cmp edi,[esi+0x24da4] (0x54a88) + [esi+0x489e]==0 — the
poster gate is the NAMED BLOCKER. Row STAYS OPEN (strict-close: no live
store witnessed). NEXT t319 = ONE run legs {pump_entry_56b5c 0x56B5C,
p54a47, p54a88, s2_56c74, s2_56cda} same choreography — separates
caller-never / gate-never-equal / mask-empty in one shot (_wip_t318 S6).
t319 note (LIVE run work/r1/t299-leg-20261106-030727 rc=0 attempt-1 +
offline; docs/re/_wip_t319.md S0-S5 + ships.md S45 + REFUTED-ROUTES t319
amendment binding; scripts/r319_{relaunch,analyze,gate_read}.py NEW;
r299_leg_session.py LEGS +3): THE POSTER ROAD FIRED LIVE — THE THREE-WAY
QUESTION RESOLVED AS GATE-NEVER-EQUAL. Banked EV stop 6 s after gutter click
y=453: fn 0x56b5c entry, edx=0x4 MSG-4 (NOT 0xc), esi=eax=0x2bc35c core obj,
edi=0xffffffff (=[core+0x24da8]), ret0 file 0x54aca = E8 call site 0x54ac5
THE POSTER, esp_p8=0. pty-whole-log-census {pump_entry:1, p54a47:0,
p54a88:1, s2_56c74:1, s2_56cda:106 (102x msg 0x3b COSMOSWnd, 4x msg 8
STATSHIPLST gutter VERBATIM 3rd time, 1x msg 0x193 self-send)}; the
p54a88/s2_56c74 counts are re-arm-gap renders (t305 law; contexts verified
verbatim). msg 0xc REQUIRES [core+0x24da4]==-1 — measured 0 (r319_gate_read,
oracle-law addressing, cross-checks t318 gate_484ec=0x1ff exact); equal road
requires ds:0x484a4==-1 — measured 0. Block-entry key ds:0x484dc==-1 AND
ds:0x484d0!=0 set by mouse-state recorder fn 0x2a7a4 — ONCE in 28 min. NO
0x1c01/0x1c02 literal in any of 108 banked stops; DAT oracles unmoved: the
msg-4 poster is NOT the destination road. Row STAYS OPEN (strict-close: no
live store witnessed). WRITER CENSUS LANDED SAME ITERATION (static,
_wip_t319 S5): [core+0x24da4] is fn 0x54650's OWN mouse-active flag — set -1
@0x546a5 iff ds:0x484ac!=0 (writer fn 0x2a629), reset 0 @0x546d0 iff
ds:0x484ac==0; so msg 0xc fires iff the mouse is ACTIVE in the SAME main-loop
pass the poster block runs; the witnessed msg-4 = the quiet pass. NEXT t320 =
offline ds:0x484ac census over the run's own save dir (r319_gate_read now
prints it) + fn 0x51cc4 msg-4 branch decode; only if the census shows input
traffic CAN hold 484ac!=0 at poster time does the mouse-active-poster-pass
capture shape earn its keep.
t320 note (LIVE run work/r1/t299-leg-20261106-041522 rc=0 attempt-1;
docs/re/_wip_t320.md S0-S11 + ships.md S46 + REFUTED-ROUTES t320 amendment
binding; scripts/r320_relaunch.sh NEW; r299_leg_session.py +--pulse-clicks):
THE MOUSE-ACTIVE POSTER-PASS RUN FIRED THE POSTER 27x — ALL MSG 4, ZERO MSG
0xc. pty-whole-log-census pump=27 (caller histogram 27/27 POSTER 0x54ac5,
every stop edx=0x4 edi=0xffffffff esp_p8=0); baseline windows 0 (idle law);
28 pulse clicks logged inside armed windows; 1/20 run saves froze the entry
conjunction (484d0=1, 484dc=-1) — save axis corroborates the traffic law,
saves remain BLIND to 484ac/24da4 (19/20 all-zero). ds:0x484ac RECLASSIFIED
(static, t91_code_disasm 24853-24866 verbatim): BIOS int 16h AH=2 BUTTON-HELD
word — -1 iff left/right held AT POLL, cleared by the next ms-scale poll; a
50-ms pulse press cannot cover the ~20 s poster period. xdotool absent + SDL
rejects synthetic motion: motion levers dead here. Row STAYS OPEN (strict-
close: no msg-0xc stop, no live 0x1c01/DAT_43508 store). NEXT t321 = the
press-only Button1 HOLD shape (xsend.c clickhold/clickrelease, release
ALWAYS before tail) IF the loop still wants the 0xc road; else the fn 0x51cc4
msg-4 branch decode (offline, t319 S6) — the msg-4 poster has now been shown
twice to move no oracle.
t321 note (OFFLINE decode, zero capture; docs/re/_wip_t321.md S0-S7 +
ships.md S47 + REFUTED-ROUTES t321 amendment binding): fn 0x51cc4 FULLY
DECODED — msg 4 AND msg 0xc have NO dedicated branch (fall through 0x51d00
-> tail-call fn 0x336b4), and fn 0x336b4's complete tree stores NOTHING to
ds:0x43508/0x43504 (msg 4 -> rect-gated ring-post or registry forward fn
0x56ca4; msg 0xc -> rect-gated ring post code 5 only). The 0x1c01 handler
0x51f3b -> 0x52059 state table (RAM instance {0x51fb5 x3, 0x51ff6, 0x52037},
t313) is the window's ONLY store road. msg-0x50 sender census re-closed
image-wide (3 mov edx,0x50 sites all non-msg). DECISIVE HARNESS FACT: the
batcon-family stores 0x1b5e6/0x1baa7 (fn 0x1aef8/fn 0x1b91c, t296 chain)
were NEVER ARMED as legs in any capture t307..t320 — every writer-zero
negative covered the OTHER eight sites only. Row STAYS OPEN (strict-close:
offline decode + re-verification, no live store witnessed this iteration).
NEXT t322 = batcon two-click capture, legs {batmode_dead 0x1aef8,
fn1b91c_entry 0x1b91c, w43508_1b5e6 NEW, w43508_1baa7 NEW} + btn_hdlr
control + Icarus-view battery, recorder-first reads of [win+0xaf]/[+0xb3]/
[+0xb7]; decision tree _wip_t321 S7 (a: 1aef8 fires -> script choreography
from live state; b: 1aef8 silent with btn_hdlr alive -> blocker = BatModeWnd
window composition/activation, offline STATE-bytes probe). Button1 HOLD for
the pump is DEAD per REFUTED t321(1).
t322 note (LIVE capture work/r1/t299-leg-20261106-055549 rc=0 attempt-1;
docs/re/_wip_t322.md S0-S6 + ships.md S48 + REFUTED-ROUTES t322 amendment
binding): the batcon click-road legs {batmode_dead 0x1AEF8, fn1b91c_entry
0x1B91C, w43508_1b5e6, w43508_1baa7} were armed LIVE FOR THE FIRST TIME over
the full t298-shape battery (pre-turn 1086->1087, fleet open, rowjump, sprite
48x151, planet 439x331, NEXTTURN). MEASURED decision-tree branch (b): pty
whole-log {batmode_dead:0, fn1b91c_entry:0, w43508_1b5e6:0, w43508_1baa7:0,
btn_hdlr:3} — BatModeWnd received ZERO msgs all session while the control
lived and the instrument verified (census-ctl MATCH=True); sel43510=0 9/9;
DAT_43508 churn 0x26fe77->0x26f00d writer-less (writer-less law re-observed).
THE t321(3) BLIND SPOT IS NOW CLOSED AS A BLIND SPOT: the mouse road was
tested and is dead IN-CAPTURE — BatModeWnd is composition-shielded at the
campaign/system map (windows.txt line 1178 STATE 1 16 never active in captured
sessions). Row STAYS OPEN (strict-close: no live store witnessed; the negative
is the datum). NEXT t323 = OFFLINE activation decode ONLY (zero capture,
per _wip_t321 S7 decision tree): who writes the window-record STATE field /
what shows BatModeWnd (fn 0x1d7dc / fn 0x1be10 exit-side candidates, registry
instance via t313/t316 tools, handler member 0x247978); a capture is justified
ONLY after the decode names a concrete activator widget/keypress. NO third
mouse battery.
t323 note (OFFLINE activation decode, zero capture; docs/re/_wip_t323.md
S0-S6 + ships.md S49 + REFUTED-ROUTES t323 amendment binding): THE ACTIVATOR
DOES NOT EXIST — honest negative, census-complete. STATE 1 16 is NOT a
visibility flag: the STATE line builds the per-window state-RECORD table at
windows.txt load (14B records; loader fn 0x31d58, sizing fn 0x32000); runtime
state = WORD [win+0xb1]. COMPLETE [win+0xb1] writer census (14 sites, all
classified): constructors fn 0x31c54/0x3377c/0x33d08/0x33c34; char-input
cycler fn 0x339a4 (unreachable for BatModeWnd — no char handler in its msg
tree, t296 S5+t321); fn 0x364d2 (writes the TABLE not a window field); the
ONLY runtime switcher fn 0x31f30 <- EXCLUSIVELY fn 0x32100 (generic
state-rect-click msgs 0..8, jump table cs:[0x1d524]) which is NOT in the
cited BATMODE class table (t296). Every runtime "BatModeWnd" naming is inert
or foreign: fn 0x2351c name arg = dead assert-string (overwritten @0x23558;
body = layout bookkeeping ds:0x48c44); fn 0x528ec@0x52a76 result unused;
fn 0x156d4 (BATCTRL) stores the lookup unread and resets BatListWnd instead.
fn 0x1d7dc = repaint/teardown, fn 0x1be10 = cursor chooser — neither writes
state. Msg 0x53/0x50 re-probe inside the candidate set: no poster exists
(fn 0x32100 covers msgs 0..8 only). DISPOSITION per task spec: OQ-019
select/destination residues (destination widget msg 0x50, live stores via
fn 0x1b5e6/0x1baa7) = UNREACHABLE-BY-CAPTURE; law stands static-cited (t296
S5 four gates + t321 S1-S4); t322 armed-zero EXPLAINED as design, not an
untried activator. Row STAYS OPEN (strict-close: no live store witnessed;
the narrowed negative is the datum). Re-open condition: RAM census showing a
[rec+0xb1] writer (e.g. fn 0x32100) installed in BatModeWnd's RAM class
table at [rec+0xa7]. NEXT: OQ-019 remaining live-open scope = the sharpened
t308 ring-consumer hole is CLOSED (t309/t310); with the mouse+activation
roads both dead, the per-ship select leg has NO remaining capture route at
t=1086 — remaining candidates must come from a DIFFERENT sitting/save state
(kind-4 owner-0 ship exists) or the row's residue is dispositioned
permanently per the t323 amendment.
t324 note (OFFLINE, zero capture/zero guest boot; scripts/r324_census.py +
docs/re/_wip_t324.md S0-S4): THE t323 RE-OPEN CONDITION IS DISCHARGED —
NEGATIVE ABSOLUTE. Live-RAM census of the BatModeWnd class table (read
surface = production save `Memory` ZIP member per the pointer law; 10/10
saves 50..59 t=1086 identical; model validated per-save via the Icarus star
record 0x256825 name read): the table at data payload offset 0x58e8 — the
SOLE `[rec+0xa7]` install target (image census, 62 stores: 0x58e8 only at fn
0x1ac21) — reproduces the cited BATMODE table BYTE-FOR-BYTE: RAM slots
0x1da04c/0x1f0158/0x1da348/0x1dcca8/0x1f0608/0x1dde2c == P0+0x1abfc/0x30d08/
0x1aef8/0x1d858/0x311b8/0x1e9dc (6/6 in-code), fn 0x32100 ABSENT (and
0x31f30/0x339a4 too). Rebase model measured: table base = unrebased data
offset, slots = P0+static fn offset. Caveat (honest): the census anchored on
the unique installer's target offset, not on a physically located BatModeWnd
RECORD — no resident record exists in the t=1086 save (no u32 -> "BatModeWnd"
name pool found), consistent with t322's never-in-view finding; that state is
itself the closed class. Task-text correction: [wmgr+0x3337] stride 0x27 is
the LANE POOL (data 0x16147), not a window-name registry. Every OQ-019
capture route is now cited-dead: t319/t320 pump, t322 mouse, t323
activation, t324 class-table. Row STAYS OPEN (strict-close: no live SELECT
store ever witnessed — this is a cited-dead-route closure). Disposition
packet = t329 (drafts only; the row closes on USER ruling).
t329 note (DISPOSITION PACKET delivered, zero capture; docs/re/_wip_t329.md
S1-S5 + scripts/r329_magnetron_census.py exit 0): final row text DRAFTED at
_wip_t329 S4 — DO NOT APPLY; row status flips to closed ONLY on USER ruling
(D2 commission, or accept boundary + cited-dead notes). New MEASUREMENT this
iteration (magnetron residue): carriage census — production playcap/save
(t=1086) 20 saves/600 ship-rows hold ZERO cidx-60 (Lane Magnetron) slots,
while scratch epochs t261-drive (360 owner-0 slots) and t288-probe-* (252)
DID carry and STILL produced zero uses across the t265/t273/t285 mines ->
residue is WITNESS-CLASS, not absence-only. Scripted-drive idea RETIRED
(cited-indirect, _wip_t329 S2): gizmo-use orders arm only via the batmode
family state-WORD tail 0x15c63/0x15da6 (`mov eax,[ebp+0xb1]` gate -> [ship
+0x62/0x63/0x67] stores), the field t323 proved has no in-session writer and
t324 proved unswitchable in live RAM; commit edges 0x25560/0x25570 (t88a) are
unreachable without the armed order. CAVEAT banked: no census names the
window record owning the 0x15xxx block — identity inferred from t88 'batmode'
labels + gate shape, closure class same as t323 accepted. Row STAYS OPEN.
t397 NOTE: acceptance stays DEFERRED per standing ruling (do NOT re-ask);
the D11 grading page does NOT ask D2 and must not be edited to. Nothing
closed; only a USER ruling on the deferred packet closes the residue.
tOQ19-AUDIT NOTE 2026-11-27 (zero capture; docs/re/_wip_tOQ19-audit.md A1-A6):
the STATE.md assignment "run the ONE scripted-move capture session
(r297_order_session.py)" was AUDITED DEAD and NOT run — the scripted-mouse
class is budget-spent (REFUTED-ROUTES.md:465-467) and the batcon select/
destination road is cited-dead three ways over (t322 mouse live-zero with the
instrument verified, t323 no in-session activator, t324 class table absent
fn 0x32100). The row has NO remaining capture route of ANY class and is
USER-RULING work (D2 + accept cited-dead; t329 S4 draft stays DO-NOT-APPLY).
Row STAYS OPEN (strict-close — honest negative; a refuted route is not a
closure).
tADJ-RULING-PAGE NOTE 2026-11-27 (zero capture; docs/re/_wip_tADJ-ruling-
page.md): the OQ-019 disposition ask (accept-cited-dead-and-close-with-
residue / fund-debugger-witness with the named budget consequence / defer) is
live at http://<this-host>:8613/ alongside the D3 loop-lifetime row. An
accept ruling is what licenses applying the t329 S4 draft; until then it
stays DO-NOT-APPLY and the row STAYS OPEN.
tSHIPYARD-1 NOTE 2026-12-09 (zero capture; static census for the ship-design
screen series, docs/re/_wip_tSHIPYARD1.md F1..F12) — NEW MEASURED INPUTS to
this row's design-model side, row STAYS OPEN (strict-close, nothing closed):
the SHIPDESSCREEN window-class message handler is located at 0x26b34 (class
table file 0x885fc, slot2 = 0x88604, ctor 0x26818 installer `mov [eax+0xa7],
0x5a4c`; the table is the ONLY data u32 in the image pointing into
[0x26b00,0x27e80)); it dispatches the seven pad buttons' SENDMESSAGE 50..57
and the button arms TOGGLE THREE mutually-exclusive bit PAIRS in design-mode
byte [win+0xc0] (pair {0,1} msgs 50 HULL/51 WEAPONS, pair {2,3} msgs 52
DEFENSES/53 SENSORS, pair {4,5} msgs 54 ENGINES/55 ENERGY; msg 57 SPECIAL
separate arm 0x27b58; msg 56 no button), HULL(50) gated by [win+0x39]==-1 else
error 0x2a428 code 0x2ec, and the bit state feeds float-arg calls 0x283e4/
0x28428 (cost/space recompute — the JJTTODO cost-hack hunt enters here); the
design-object handle is [win+0xab] read as a POINTER at +0x34 (0x3c980 ->
ds:0x74520) and +0x8cd (0x51f92 -> [win+0xaf]); 8shipdes.shp record index =
SHAPEFRAME DIRECTLY (rec3 69-wide == the 69-wide HULL button rect, the only
non-30 rect/record; corrects _wip_tPLN2-5 T10's n-1 reading); gizmos.shp is
76 records == gizmos.txt rows (icon lib indexed by gizmo index); shape-cache
residency 20/20 saves: 8shipdes slot 49, gizmos 28, shipicon 35, dkshipNN/
smshipNN per owner. NEGATIVE: none of the four SHIPDESSCREEN string sites
(0x27bb9/0x3b878/0x3c980/0x51f5d) OPENS the window (close/consumer paths
only) — the create site is unmapped; the [win+0xc0] pair->gizmo-list mapping
is unmapped. NEXT for this row via tSHIPYARD-2: the create site + the hull
selector (msg 50 arm + [win+0x39] gate + what the HULL press actually changes
in the design object).
in the design object).
tSHIPYARD-2 NOTE 2026-12-09 (zero capture; recursive-descent walk + 640-state
simulation + 397-save runtime witness; docs/re/_wip_tSHIPYARD2.md F0..F10) —
THE HULL SELECTOR IS CLOSED AT MEASUREMENT, and it CORRECTS tSHIPYARD-1 F10:
window class 0x885fc (handler 0x26b34) is COSMOSWnd, not the design screen
(its error path 0x27d7f raises pool string 0xef0 = "..\coswnd.cpp" and its msg
map is COSMOSWnd's ROTLEFT/ROTUP/ZOOM children exactly), so the [win+0xc0]
bit-PAIR toggle is cosmos rotate/zoom velocity, NOT a design-mode field. THE
SHIP-DESIGN WINDOW IS CLASS 0x88ac4 (..\shipwin.cpp), handler 0x4dd50; msg 50
HULL -> arm 0x4de1a -> the HULL CYCLE 0x4e63c (NOT the category selector
0x4e5e4, which msgs 51/52/53/54/55/57 call and msg 50 never does — this is
why t264's live probe saw the GIZLIST unchanged: HULL is not a category tab).
CYCLE LAW: hull class byte 3 of [design+0xa7] walks 0->1->2->3->0 (0x4e66e cmp
4 / 0x4e673 xor), SKIPPING class 2 unless bit(race ds:0x7458e) is set in
ds:0x74d1c and class 3 unless set in ds:0x750a0 (class 1 is NEVER gated); the
two datums ARE research rows (0x74d1c-0x7478b = 75*19 'Advanced^Exploration',
0x750a0-0x7478b = 75*31 'Large^Scale^Construction', OQ-013 row law) and are
the SAME three datums the build-side gate 0x4047d uses (tSYSSCR-23 W3), so UI
and AI build share one research gate. Candidate == current -> stop WITHOUT
changing (0x4e6c2/0x4e6c6); otherwise redesign 0x497a8, which REFUSES when
cap[new] < filled (cap = u16@0x6842+2*hull = {5,10,15,25}, ships.md S18) and a
refusal keeps cycling; success sets [win+0xbd] and [win+0xc1] to -1. RUNTIME
WITNESS: 4141 saves, owned-row hull histogram {1:64912, 2:46, 3:5852} with
ZERO outside 0..3; 397 saves / 2809 PLAYER-owned rows with ZERO gate
violations (gate (0,0) -> {1:4}, gate (1,1) -> {1:2259, 2:4, 3:542}) — honest
residue: no save in the corpus has a half-unlocked gate (1,0)/(0,1), so the
two gates are corroborated as a PAIR, not independently. LATENT VENDOR DEFECT
(F8, 640-state instruction-exact simulation, scripts/tSHIPYARD2_hulllaw.py
RC=0): the loop's ONLY exits are the same-class stop and a redesign success —
gate-skips and capacity refusals set no stop flag — so if the design's CURRENT
class is itself gated off AND no admissible class can hold its gizmo count,
neither exit is reachable and 0x4e665 spins forever (96 of 640 states). All 96
violate invariants the game itself maintains (a design never exceeds its own
hull's cap; an owner's hull gate is always set), which is why it never hangs
in play. PORTED: ui::hullCycleNext (rewrite/src/ui/shipdesign.{h,cpp}) bounded
to one turn of the domain, agreeing with the vendor loop on all 152 legal
states (0 mismatches); ui.cpp msg-50 arm runs the cycle + mutates the bound
star's orbiter hullClass instead of selecting a blank category tab; pins
rewrite/tests/test_hullcycle_tshipyard2.cpp (7 tests, expectations generated
from the simulation, not by hand), suite 872/0. ROW STAYS OPEN (strict-close):
the hull SELECTOR is closed but this row's remaining questions are NOT — the
gizmo inventory [design+0x15e] the capacity refuse reads is still unmodelled
(so the port passes filled=0 and the refuse edge cannot fire), the redesign's
record-side effects (re-init at the new class, hull-name re-copy, the
[win+0xbd]/[win+0xc1] dirty stamps and their consumers) are unread, and the
HULL tile's class READOUT is unmeasured. Also NEW for this row: restree.txt
row k is FILE LINE 3+k (count line + blank line; row 19 = line 22, row 31 =
line 34) — an off-by-two that bit the pin test on first run.
tSHIPYARD-3 NOTE 2026-12-09 (zero capture; recursive-descent walk + 4141-save
runtime witness + 55/55 pick/paint cross-check; docs/re/_wip_tSHIPYARD3.md
F1..F11) — THE HULL GRID IS CLOSED AT MEASUREMENT AND PORTED. THE LATTICE:
pick 0x4d748 (msg 8 hover) + paint 0x4e6f8 are exact inverses — 14 rows,
LEFT {0,0,1,2,3,4,5,5,4,3,2,1,2,3} / WIDTH {2,3,3,3,3,3,3,4,5,5,5,5,3,1}
(obj1 intra 0x684c/0x685c, identical in RAM in 4141/4141 saves), silhouette
MASK[class+4*row] at obj1 BSS 0x764cc (ONE distinct value across the corpus),
cell (row,bit c) valid iff bit c set; MASK popcounts {5,10,15,25} == the S18
cap law INDEPENDENTLY. Cell centre SCREEN X = 0x193+36*(L+c-row), Y =
0xa6+18*(L+c+row) (axis assignment settled by the msg-4 rect clip 0x4e3c6
against the manifest x0/x1 — the swapped pairing puts cells outside the
window rect); the cell INDEX is the row-major ordinal among valid cells
(pick popcount seed -1 0x4d83a == paint slot counter 0x4e934, 55/55).
PLACE 0x49698: slot = design+0xab+7*idx (stride 7), refuse iff idx>cap (idx==
cap ADMITTED — the S18 phantom slot), refuse same-id-same-slot (0x496b4),
filled++ only empty->occupied; REMOVE 0x496e4 inverse. REDESIGN 0x497a8:
refuse iff new_cap < filled (EQUAL admits), else order-preserving compaction
of occupied slots to 0..filled-1. THE RAIL (0x4dcb4) lists category rows
gated by resReq==0xff OR owned restree row — availability is enforced at the
RAIL, placement itself has NO research gate. OPEN STATE 0x4dfb8: the window
OPENS ON CATEGORY 4 (ENERGY tab 55), REFUTING the tPLN2-5 'default WEAPONS'
named seam; the category selector auto-selects the rail's first row when
non-empty. CLICK FLOW: hover (msg 8) caches the pick in ds:0x6974, the click
arms (0x4e3bb place / 0x4e485 remove) READ THE CACHE and do not re-pick; the
selected gizmo is byte 3 of [win+0xb8] written by the rail's 0x1c01 arm.
PORTED: shipdesign.{h,cpp} kHullGrid* tables + hullGridPick/CellCentre +
shipDesignRailRows; campaign ShipInTransit designSlots[25]+designFilled +
place/remove/redesign-sweep verbatim; ui.cpp open-on-ENERGY + rail select +
hover cache + place/remove click arms + grid paint. pins
rewrite/tests/test_hullgrid_tshipyard3.cpp (5 tests), suite 877/0. ROW STAYS
OPEN (strict-close): the slot stride bytes 1..6 (per-slot stats) are still
unmodelled; designSlots are NOT serialised (save/load of the design model is
OQ-019's own residue); the per-slot gizmo ICON art record and the ghost
paint's sprite law are unmapped (text/box stand-ins ported); the HULL tile's
class READOUT is still unmeasured (tSHIPYARD-5).
tSHIPYARD-5 NOTE 2026-12-09 (zero capture; recursive-descent walk + 4141-save
runtime witness; docs/re/_wip_tSHIPYARD5.md F1..F6) — the two residues this
row named at tSHIPYARD-3 are ANSWERED, and the row still does NOT close.
(1) THE HULL-TILE READOUT IS MEASURED (was "still unmeasured"): the design
screen's repaint 0x4ebe5..0x4ec30 sprintfs pool[0x281e] == `%s "%s"%s` and
draws it; arg2 is `[[win+0xab]+0x34]` = the DESIGN NAME of the record being
edited (0x4ebec/0x4ebf4), and the block is skipped for the 0x784d4 static
working copy (0x4eb62 `cmp ebx,0x784d4; je`) and when the 0x4a41c cost query
returns -1 (0x4ebaf) or the dirty stamp [win+0x22f] != -1 (0x4eb74) — i.e. it
is NOT tab-gated. THE NAME FIELD'S LAW IS MEASURED: it DEFAULTS TO THE
HULL-CLASS NAME — DAT 0x78484 + hull*0x14 = {Small, Medium, Large, Enormous},
one distinct value in 4141/4141 saves (the static image at 0x78484 is CODE,
built at scenario load from pool indices 0x83..0x86 through 0x21a20, so only
the save witness counts — t43 stale-DAT law), and 40,608 live rows carry it
verbatim while a 2,696-row bank carries player names (Adirondack, Excelsior B,
Erebor, Ipshitz...). Redesign 0x49838..0x49867 re-copies the class name
UNCONDITIONALLY — past the player-name gate that build/init 0x49534 honours —
so CHANGING THE HULL RENAMES THE DESIGN even over a player name, and a REFUSED
redesign (0x497da new_cap < filled) returns before the copy and keeps the old
name. PORTED: ShipInTransit::designName (default = the class name for
hullClass), setOrbiterHullClass re-stamps on accepted change only, and the
design screen draws `"<designName>"`; pins test_shipname_tshipyard5.cpp, suite
880/0. STILL UNRESOLVED (named seams, NOT ported): arg1 (race name — table DAT
0x74590 stride 20 Minions..Chamachies indexed by byte[0x12e17+494*race], and
that 494-per-race table is NOT a race permutation: 255/254/205 values appear)
and arg3 (the suffix — pool[0x1c]/[0x1d]/[0x87] fragments 's you the title of
%s' + 'y%s)' do not compose into English, so the readout's index space is not
the one that table resolves) and the DRAW POSITION (0x2fb38 style structs on
the stack, stat rows anchoring off [ebp+0xe], a runtime scratch that reads
all-zero in every banked save at block @0x6978). (2) THE SLOT STRIDE BYTES
+1..+6 ARE MEASURED (were "still unmodelled"): exactly ONE reader exists across
the 16-function design-record walk — the upkeep walk FUN_0004a658 0x4a6b6..
0x4a727 iterates the ring (`add ebx,7` 0x4a6cf) and gates each occupied slot's
power draw on `cmp dword [ebx+3], -1` (0x4a6f9), so +3..+6 is a CHARGE dword
and a READER INPUT, while the u16 at +1..+2 has ZERO readers and is per-gizmo
constant for 27 of 30 ids ({0:580281, 1:109208, 2:543, 3:12072}). The corpus
proves the charge is live state, not padding: 10,922 of 702,104 occupied slots
hold -1 and it is gizmo-SELECTIVE (cidx 0x0c 66.4%, 0x0f 6.2%, 0x09 0.4%, every
other id 0.0%) — scripts/tSHIPYARD5_slotfields.py. STRIDE IS 7 not 9 (filled
invariant holds at 7*idx on 70,810/70,810 rows ONLY IN ITS CAP-INCLUSIVE FORM
(filled == count of occupied slots over indices 0..cap INCLUSIVE); the strict
0..cap-1 form FAILS on 230 rows, which is itself the finding — cap is an
INCLUSIVE max index, so a hull legally carries cap+1 modules (all 230
exceptions are cap=10/filled=11 with gizmo 43 at index == cap and nothing
beyond, in 6 banks, 214 banks zero; scripts/tSHIPYARD5b_phantomslot.py; a UI
click cannot produce it since the Medium mask popcount is 10, so its producer
is a non-UI path — NAMED SEAM; the port's placeDesignGizmo already admits
cell==cap per 0x4969b's signed jg, and the round-trip keeps the slot: pin
shipsave_phantom_slot_survives_roundtrip_tshipyard5, mutation-pinned). Writers
compute 7*idx by
`lea edx,[ebx*8]; sub edx,ebx` at 0x496a3/0x496c3/0x496e7) and 0xab+7*25 ==
0x15a, exactly the cap field. PORTED: ShipSave::Record::ringCharge parsed from
+0xab+7i+3 and WRITTEN by serializeRecord, so a parse->mutate->write cycle can
no longer silently drop a value the vendor's upkeep pass consumes (the
write-back-into-existing-member idempotence pin shipsave_writeback_idempotent_
t366 passes against real saved bytes, which is the independent proof); +1..+2
stays an untouched gap per the cited-only patch law. ROW STAYS OPEN
(strict-close): the player-facing designSlots SAVE/LOAD is still absent — there
is NO campaign-state writer in the port at all (measured: the only ofstream in
rewrite/src is formats/cob.cpp; ui.cpp:1191 prints the t382 seam notice), and
D40 already routes that decision to the USER, so building it unilaterally would
override a standing ruling. REMAINING RESIDUES AFTER tSHIPYARD-6 (2026-12-09,
docs/re/_wip_tSHIPYARD6.md F1..F6): the readout's arg3 IS CLOSED — it is a
BUILD-TIME ESTIMATE, pool[0x87] " (%d Day%s)" with pool[0x1c]""/0x1d"s" chosen
by cmp days,1 (0x4ebb6), days = 0x47010(cost, IND, acc). The getter law itself
was ALREADY CLOSED at aicode.md §2h (t96: getter(n) == nth quoted string of
static.txt); what tSHIPYARD-5 F5 got wrong was dereferencing the saved POINTER
TABLE into the arena, which the save does not store — re-read the FILE
(scripts/tSHIPYARD6_pool.py reproduces count 191 exactly, 190/190 pointer
deltas == len+1 once multi-line records are joined, 116/116 of the file's own
//N comments). COST LAW CLOSED: 0x4a41c =
per-hull table {70,170,240,410} at obj1 0x687c (one distinct value 4141/4141
saves — the VALUES, where ships.md §18 had banked only the structure) + gizmo
row +0x46 == the gizmos.txt Industry column over occupied slots
below cap, EXCLUSIVE (scripts/tSHIPYARD6_cost.py; 76/76 rows match the file,
zero variation across 4141 saves) — ported (ui/shipdesign.h kHullBuildCost/
designBuildCost/designBuildSuffix, pins designdays_*_tshipyard6, 4 mutations
caught). The readout's STAT ROWS are the five design-record fields the recalc
0x49acc accumulates from gizmo rows +0x52/+0x56/+0x5e/+0x62/+0x66 (F4; field
identities were banked in this row's closed portion — new here is that the
paint block's five dwords ARE those fields, that bars advance stat*14/4, and
that bar 3 seeds from the hull [rec+0x14]) — their
BAR VALUES are determined; the bar LABELS are sprite art (0x5caac/0x1fc34),
which is the open seam. STILL OPEN: arg1's row->name map (the index law IS
measured — byte +1 of the player's diplomacy row, 0x12e16+0x1ee*r+1, resolving
to DAT 0x74590 in 79/79 distinct save combos with 0 out-of-table hits,
scripts/tSHIPYARD6_readout.py — but Campaign carries no species roster to index)
and the readout's DRAW POSITION (the style block is copied at 0x4eb46 from DAT
0x6978, which is RUNTIME state — all-zero in every banked save, so it needs
live RAM and D41 is unanswered), the per-slot ICON art record, the ghost
paint's sprite law, and the campaign writer.
tSHIPYARD-5-SAVE NOTE 2026-12-19 (D40 ruling "commission-save-writer";
docs/re/_wip_tSHIPYARD5SAVE.md F1..F5) — THE CAMPAIGN WRITER SHIPPED (port
format, NOT vendor .gam: the vendor writer's byte law was never recovered and
D40 commissioned a port writer, not a vendor-format reverse). rewrite/src/game/
camsave.{h,cpp}: 'CSAV' v1 little-endian blob of the WHOLE Campaign inventory
(galaxy, planets, ships, tech, economy, dip, events, RNG streams) + the
ShipSim plain-value blob (designs_ excluded — rebuilt via setDesigns); the
fleet bridge is a pure function of campaign state so its blob rebuilds the
bridge, never replays it. MEASURED: pins tests/test_camsave_tshipyard5.cpp —
P1 write->read->equal on a seeded campaign, P2 CONTINUED-RUN equality (save at
turn N, advance both N+6, states identical: this is the pin that CAUGHT the
contacted_ omission — visNext() draw counts diverged while every stored field
matched), P3 truncated/corrupt blobs refuse with a named reason and never
mutate the target, P4 empty-campaign round trip, P5 save-then-load leaves the
live campaign untouched. Suite 1063/0 (the tPF-1d quit-cause census moved 5->6
with the new save-screen-quit path, pin updated in the same commit). UI LEG
WIRED: in-campaign Alt-S opens the vendor save screen (windows.txt LOADSCREEN
STATE "3 2 4 15" serves save-state 2) with a writer callback bound to the live
Campaign; a row pick WRITES the slot and resumes play (help savescr "save ...
and take you to the Galactic Display"); a failed write prints the named reason
and the screen stays open. The TITLE screen keeps the t382 refusal — no live
campaign to serialise — so gate 4c-c's refusal witness still holds.
CAMPAIGN-WRITER RESIDUES, row STAYS OPEN (strict-close): (a) the port format
is NOT the vendor .gam byte layout — vendor serialisation law stays unrecovered
(D40 routed around it by ruling, this is not a claim it was measured);
(b) title-screen save of an EJECTED campaign (campaign alive in RAM after ESC,
t285) is unwired; (c) the vendor ring 1..99 autosave cadence is unmeasured, the
port writes only the slot you click; (d) load-side is writer-tested only —
no live in-game Alt-L pick of a port save has been witnessed on screen yet.
tSHIPYARD-4b NOTE 2026-12-10 (zero capture; recursive-descent walk + the t253
screenshot witness; docs/re/_wip_tSHIPYARD4b.md F0..F4) — THE DESIGN SCREEN'S
MODULE-CHOOSER CHROME (D44 item 9's last chrome sub-item) IS MEASURED AND
PORTED, and one tSHIPYARD-3/4b-session claim is REFUTED BY THE WITNESS.
(a) CLOSED: the per-ROW gizmo ICON art record index (the tPLN2-5 named seam
"per-row gizmo icon art record indices"): row painter 0x4d6c4 (installed over
the TYPE-10 generic 0x1d8e8 by the design init 0x4df8a on the GIZLIST handle
[win+0xc5]) blits `push edi` = THE GIZMO ID ITSELF as the shape record index
(0x4d708, library = cache slot WORD [0x6fd7c] = gizmos.shp, slot 28 per the
tSHIPYARD1 F7 residency census, count 76 == gizmo rows so no remap) at the
ANCHOR (struct.x0+0x3f, rowTop+0x2d) plus the record's signed bbox. Witness:
predicted icon ink 516..583 / rowTop+9..+60 vs measured 516..583 / +9..+60.
The per-SLOT (hull-grid) icon and the ghost paint stay open.
(b) ROW GEOMETRY CLOSED: pitch 64 (init 0x4df95), first row RECT top = Y0+1 =
87 (paint loop 0x32a48..0x32aa8); the tPLN2-5 "band starts 89/153/..." were
TEXT tops (rowTop+2), not row tops.
(c) TEXT LAW CLOSED WITH ONE REFUTATION: pen is 0xf3 white (the 0x2fb8f
straddle leg writes 0xf3 into [surface+0xf3] — the naive read of the pushed
0xff is WRONG), NO background fill (flags 8 fails the `and al,0x80` test at
0x2fb52), and the NAME IS CENTRED ON THE ANCHOR COLUMN x=549 — the
left-aligned-at-anchor reading is REFUTED by the witness (six DEFENSES-tab
names, ink spans 41/83/75/53/90/43 px, centres 549.0/549.0/549.0/549.0/549.5/
549.0; predicted lefts 529/508/512/523/504/528 vs measured 529/508/512/523/
505/528). The 0x2fb38 alignment branch reads the HIGH halves of words written
at 0x2fce4/0x2fcef, so it is not statically decidable — the witness IS the
measurement there.
(d) THE SELECTION BAR IS A LIST-CURSOR PAINT, NOT A SELECTION PAINT: the
paint loop hands the row painter ecx = (row != [win+0x8cf]) - 1 (0x32a81..
0x32a97) and 0x4d6cc `test ecx,ecx/je` skips the 0x5e940(0x96) fill when
ecx==0 — so the SOLID 0x96 row bar paints ONLY on the row equal to the LIST
CURSOR [win+0x8cf], a field DISTINCT from the selected gizmo [win+0xbb]: the
cursor inits 0xffff (0x325d5/0x326fd/0x33135), is CLEARED to 0xffff by every
rail refill (0x4dcb4 -> 0x32fdc tail 0x33027), and has exactly ONE writer of
a real index in the whole image, the list click 0x3326a. That explains the
witness corpus (zero 0x96 px in the rail on all twenty t253 screens — all
fresh-open captures; the corpus's only 0x96 region is the map RACES window
474,286-632,316). HONEST NEGATIVE: there is NO POSITIVE witness of the bar
(colour 0x96 + full-row extent are static-law only; a post-click capture
needs the rig, D41 unanswered) — the bar is ported from the static law.
PORT: ui.cpp rail paint = icon blit (gizmos.shp rec = gizmo id at anchor+bbox)
then centred white-0xf3 name at rowTop+2, 0x96 bar only while the new
designRailCursor (the [win+0x8cf] analogue: -1 at open, set by the row click,
cleared by every tab switch) marks a row; row hit-rect moved 89 -> 87. Pins
test_shipdesignrail_tshipyard4b (3 tests; mutations 87->89 and left-align
both CAUGHT), suite 888/0. ROW STAYS OPEN (strict-close): the bar's positive
witness, the per-slot icon, the ghost paint, arg1's race-name roster, the
readout draw position, the campaign writer.
tSHIPYARD-6b NOTE 2026-12-10 (zero capture; disassembly + save census +
t253 witness; docs/re/_wip_tSHIPYARD6b.md F1..F3) — THE FIVE STAT BARS ARE
MEASURED AND PORTED; the "X origin unresolved" residue and the
caller-locals theory are REFUTED. The blit clip rect is a STACK rect with
d1/d2 = CONSTANT 7 (0x4eb03/0x4eb07 class writes; [ebp+0xe] is that constant,
not a window local), so the bars land SCREEN-ABSOLUTE at (47+14j, 27+14i).
Loop 0x4ed04..0x4ed78 byte-exact: bar i frame 7+i (once per bar, 0x4ed15),
X reset 40 per bar (0x4ed34) +14 per cell, 15 cells (0x4ed75 cmp esi,0xf),
per-bar clip x1 = 46 + (stat*14)>>2 (0x4ed24/0x4ed3d); blit 0x5caac indexes
the lib at [lib+8*frame+8] — frame IS the .shp record index; lib slot
[0x6fd8a] = gwshare line 35 = data\shipicon.shp (census 35 in 4141/4141
saves), records 7..11 five 12x12 sprites. CELL LAW: cell j visible iff
stat >= 4j+1, boundary cell clips mid-sprite, stat 0 paints nothing.
WITNESS (t253 design2_defenses_game.png): weapons 3 cells x 47..81 y 26..38;
shields 1 cell; drives cell 0 + 7 CLIPPED px of cell 1 (x1=67 => stat 6 —
a direct witness of the clip arithmetic); sensors empty (stat 0); power 3
cells y 82..94. STAT SUMS (save census, exact 5-6 rows/category): Level col
(+0x52/56/5e/62) over weapon/shield/drive/scanner cats, POWER col (+0x66,
OQ-019's column) over generators; hull drive base [rec+0x14] = 0 in
70791/70791 ship rows; +0x5a never summed. PORTED: ui/shipdesign.h
designStatBarCells + ui.cpp paint (shipiconLib recs 7..11 at
(47+14j, 27+14i)); pins test_statbars_tshipyard6b (2 tests), suite 890/0.
THE BAR-ART SEAM THIS ROW CALLED OPEN IS CLOSED. ROW STAYS OPEN
(strict-close): arg1's race-name roster, the readout draw position (D41),
the per-slot icon, the ghost paint, the campaign writer.
tSHIPYARD-4c NOTE 2026-12-10 (zero capture; recursive-descent walk of paint
0x4e6f8's cell loop 0x4e7cd..0x4e93b + the t253 witness; docs/re/
_wip_tSHIPYARD4c.md F1..F8) — THE PER-SLOT HULL-GRID ICON AND THE GHOST
PAINT ARE MEASURED AND PORTED. FOUR LEGS into ONE blit (fetch 0x1fc34(cache
0x9f10c, slot) + blit 0x5caac(struct 0x4850c, lib, record, x=esi, y=edi);
0x5caac adds struct x0/y0 then the record bbox rec+8/+c/+10/+14; NO
translucency/remap arg EXISTS in the call shape — the GHOST IS THE PLAIN
FULL-OPACITY SPRITE): (A) GHOST gate [0x89524]>=0 && ==cell ordinal && byte
[win+0xbb]!=0xff -> record [win+0xbb] (the selected gizmo, dword [win+0xb8]
sar 24 — same field tSHIPYARD-3 F9 pinned) lib gizmos.shp slot [0x6fd7c];
the ghost REPLACES the occupant (legs A/C are the two branches of cmp
0x4e83c). (B) hover with NO selection (0x4e886) -> record 1 of lib [win+
0x18] = the window's own SHAPEFILE (writer 0x57cdc mov ax,[manifest+0x30ea]
-> [win+0x18]; SHIPDESSCREEN SHAPEFILE = DATA\8SHIPDES.SHP, residency slot
49; rec1 bbox (-36,-18)..(37,18) = 74x37 centred = THE HOVER FRAME).
(C) OCCUPIED (0x4e8b2): slot=[[win+0xab]+0xab]+7e, gate byte [slot+3] (the
tSHIPYARD-5 slot byte), record = that gizmo id (ids >=0x4c trip assert
0x27fd; gizmos.shp count 76 == ids 0..75), lib gizmos.shp — SAME lib and
record law as the rail icon (tSHIPYARD-4b). (D) EMPTY (0x4e903): record 0
of [win+0x18] (8shipdes rec0) — rec0's FILE header has no bbox quad (the
shp.md k==0 dims law puts (37,18) where 0x5caac reads the bbox; loader-
synthesised runtime header, NAMED SEAM unported); the t253 witness shows
empty cells PURE BLACK (hull-0 cells 1/2: 0/289 non-black px in a 17x17
patch at the measured centres), so the port draws NOTHING. Anchor = the
cell centre (the tSHIPYARD-3 55/55 pick-vs-paint centre); the per-cell
advance edi+=0x12/esi+=0x24 (0x4e872/0x4e876) and the ordinal e=7c+k
(0x4e818 imul 7) re-confirmed inside the paint itself. Witness cross-check:
occupied cell 0 (403,166) ink x 363..437 y 133..206 contains the predicted
gizmo-icon span x 369..437 y 132..181 (gizmos rec1 bbox -34,-34,34,15) —
consistent, not pixel-clean (backdrop overlaps the patch). PORT: ui.cpp
hull-grid block now blits occupied = gizmoLib rec gid, ghost = gizmoLib rec
designSelGizmo (full opacity), hover-no-selection = shipdesLib rec 1, empty
= nothing; the grey 5x5 box and "gNN" text stand-ins are DELETED. Pure-law
helper ui/shipdesign.h hullCellSprite + kHullHoverFrameRec; pins
test_hullgrid_spritelaw_tshipyard4c (3 tests; mutating Ghost->HoverFrame
CAUGHT 4 CHECKs), suite 893/0. HONEST NEGATIVES: no POSITIVE witness of the
ghost itself exists in the t253 corpus (all captures are fresh-open, hover
cell -1; a post-hover capture needs the rig, D41) — the ghost leg is
static-law only; the [win+0x18]=49 identity is INFERRED (measured writer +
manifest SHAPEFILE + residency census, no live window-object read). ROW
STAYS OPEN (strict-close): arg1's race-name roster, the readout draw
position (D41), the slot stride bytes 1..6, designSlots serialisation, the
rec0 empty-cell runtime header seam, the campaign writer.
tROSTERREADOUT NOTE 2026-12-13 (zero capture; Ghidra re-read + save-census
re-measure; docs/re/_wip_tROSTERREADOUT.md F1-F3) — ARG1'S RACE-NAME ROSTER IS
CLOSED AT MEASUREMENT and the readout now SHIPS THE WHOLE FORMAT. The index
law re-verified instruction-exact (0x4ebf7..0x4ec1f: 247*[0x7458e] ->
byte[0x12e16+0x1ee*r+1] -> 20*idx + 0x74590), and the two halves the earlier
notes called unresolved are both measured: (1) DAT 0x74590 slots 0..20 are
BYTE-CONSTANT across 81/81 distinct (race byte, index row, name table) combos
over the banked save corpus and EQUAL static.txt's race block (lines 302-323,
pool 101..121, Minions..Nimbuloids) — scripts/tROSTERREADOUT_names.py RC=0;
the combo tSHIPYARD-6 F5 filed "out-of-table at index 20" is Nimbuloids, the
21st race (its dump stopped at 20 entries — 79/79 becomes 81/81, 0 failures);
(2) byte +1 of a dip row IS the row's specnum (roster writer 0x3e6bc,
income-law S-TSYSSCR20/21), and the port models exactly that value as
speciesRoster()[0] (tSYSSCR-21), so the "Campaign carries no species roster"
blocker was STALE. The format string push at 0x4ec25 (0x281e raw pool offset,
obj1 0x853ce) was re-read this iteration: `%s "%s"%s` with arg3 = the
tSHIPYARD-6 suffix buffer — so the WHOLE readout line now ships as
ui/shipdesign.h designReadout(raceName, designName, days), fed at the ui.cpp
paint site by kRaceNames[speciesRoster()[0]] (campaign.h kRaceNames = the
measured 21-name table; NOT the raceNN.dip header spellings, which differ:
"SNOVEMDOMAS" vs measured "Snovemdomas"). Pins test_readoutrace_trosterreadout
(3 tests; mutations: quote-stripped format CAUGHT 5 CHECKs, hardcoded
kRaceNames[0] CAUGHT 2); designdays_wired pin updated to scan
designReadout( (the suffix call moved inside it). Suite 929/0. ROW
STAYS OPEN (strict-close): the readout DRAW POSITION (D41), the slot stride
bytes 1..6, designSlots serialisation, the rec0 empty-cell runtime header
seam, the campaign writer.
tSTYLEBLOCK NOTE 2026-12-13 (zero capture; static disasm + save-RAM fixup
read + one pixel witness; docs/re/_wip_tSTYLEBLOCK.md F1-F9) — THE READOUT
DRAW POSITION IS CLOSED AT MEASUREMENT and PORTED; the "needs live RAM / D41"
premise is REFUTED, and with it the addressing error behind it.
(1) THE 0x6978 PREMISE WAS AN ADDRESSING BUG: `mov esi,0x6978` (0x4eb46) is a
LOAD-TIME FIXUP SITE — the static immediate is an intra-object offset the
loader rewrites. Measured in 3 banked saves (41/55/60, B=0x1bf4d8 unanimous
6/6, P0=0x1bf450): the runtime immediate is 0x248978 = P0+0x82bb0+0x6978, and
8 further sites in the same function carry the same +0x242000 (obj1 data base)
rewrite (0x4eaf3/0x4ec0c/0x4ec1f/0x4ec6c/0x4ec75/0x4e72b/0x4e91e) while a code
ref (0x76c89 -> 0x620b6) carries +0x1d4000 (obj0 base) — the OQ-011 law shown
to apply to CODE-SIDE immediates, not just pointer tables
(scripts/tSTYLEBLOCK_fixup.py). Every earlier "reads all-zero in every save"
that read guest-linear == the static immediate read DOS low memory
(tSHIPYARD-6 F6(b) is that error; F9 of the wip lists the audit candidates).
(2) THE BLOCK IS NOT A STYLE TEMPLATE: the fixed-up target holds the orbiter
STATE-NAME strings (InVoid/InShipyard/InShipdock/InOrbit/InSystem/InStarLane/
BOGUS, 16-byte slots; the file image at payload 0x89528 is BSS-zero, the
strings live at payload 0x8943c/0x894a8), and the 50-byte copy feeds the
0x76c79 sprintf chain as format-buffer state, never a coordinate. The writer
chain the assignment named (FUN_00020e28/FUN_00020f74, 5 refs to [ecx+0x6978])
is a boot-once 5-name/500-byte NAME-LIST LOADER on a DIFFERENT object (the
static object at 0xa0f8, sole caller 0x2073f behind the [0xa0f4] boot guard) —
it never touches the readout's block. Byte-sweep: absolute 0x6978 has EXACTLY
ONE referrer (0x4eb46) and ZERO writers in the whole image.
(3) THE ANCHOR IS STATIC: the draw struct written at 0x4eb0c..0x4eb1c is the
literal box {7,7,0x130=304,0x66=102} (black-filled by the 0x5e940 leg), drawn
via 0x2fb38 with pushed FLAGS=2 (the tPOPUPLAYOUT centre law x = x0 +
(boxW-w)/2) and ink 0x13+4*T18[race] (race-0 census T18=0 -> pal 0x13).
WITNESS work/screens/t253/design2_defenses_game.png (scripts/
tSTYLEBLOCK_witness.py): ink x 85..226 CENTRE 155.5 == 7+297/2 EXACTLY
(predicted left 84.5 vs measured 85, the sar-vs-round rounding is a named
residue), rows 10..20 = 11 px = bigfont height (fnt.md h=11, so y = box y0+3),
ink (0,170,82) == game.pal[0x13] scaled.
(4) PORT: ui.cpp readout draw moves from the tSHIPYARD-6 placeholder
(dp.x+8, dp.y+6, small face, kText white) to x = 7 + (297 - width)/2, y = 10,
BIG face, pal-0x13 green; pin tests/test_readoutanchor_tstyleblock.cpp
(mutation: reverting the draw line CAUGHT 2 CHECKs; suite 930/0).
ROW STAYS OPEN (strict-close) for the remaining residues: the +-1 px centring
rounding rule at 0x2fd01, the stat-row LABEL origin [ebp+0xe] (caller local,
sole ref 0x4ed24 — the stat BARS themselves stay pinned screen-absolute by
tSHIPYARD-6b), the slot stride bytes 1..6, designSlots serialisation, the rec0
empty-cell runtime header seam, the campaign writer.
CORRECTION TO NOTE (2) ABOVE (tFIXUPAUDIT 2026-12-13, docs/re/
_wip_tFIXUPAUDIT.md F1): the fixed-up value 0x248978 was read AS a member
offset; the correct member is guest+0x88 = 0x248a00, which reads ZERO — the
state-name pool sits at obj1+~0x68f0 (member 0x248978, file-backed there).
"The block IS the orbiter state-name pool" is REFUTED; residue F7(c) re-opens
on its original terms. The shipped anchor (3)/(4) rests on the static
draw-site disasm + the pixel witness and is UNAFFECTED.
tFIXUPAUDIT CORRECTION TO THE t316 NOTE ABOVE (docs/re/_wip_tFIXUPAUDIT.md
F3/F5/F6, REFUTED-ROUTES R-tFIXUPAUDIT — binding): the t316 "HONEST NEGATIVE:
registry table [mode 0x4226]==0 AND [count 0x3000]==0 in 685/685 saves,
REGISTRY IS RUNTIME-REBUILT" is VOID — an addressing artifact (both r316
scripts indexed the save with a guest-linear value, 0x88 low, into zeroed
BSS). At the correct base (member = B+0x82bb0+0x7a35c) the registry holds
count=124 with 123 named entries in 789/789 saves, slot 95 = FLEETWND 789/789,
mode4226 in {0x12,0x10012,0x110012,0x100012} (high word >= 0: fn 0x56ca4's
bail test never fires) — scripts/tFIXUPAUDIT_registry.py. The registry IS
persisted and save-readable; the live-leg requirement for the delivery witness
stands on its own grounds (t297-A globals move without input). Slot-id law
corroborated independently (slot 95 = FLEETWND, 96 = STATSHIPLST). Row STAYS
OPEN (strict-close: still no live store witnessed). The t315 gate-record chain
derivation is FLAGGED: rec+0xab = 0xfe7ac0 is registry slot 96's record
(STATSHIPLST), not a FLEETWND instance — re-derive the gate's owner from
fn 0x51cc4's disasm before spending a live leg on watchpoint 0x600058 (the
gate byte itself reads 0 in 120/120 under both addressings).
t631-COLONIZE-EXEC 2026-12-14 TOUCHED this row's gizmo-inventory half and
CLOSES NONE OF IT. What is now cited: the gizmo INDICES the ship popup reads
are the loaded gizmos.txt indices — "Colonizer" = 71 = 0x47 and "Invasion
Module" = 73 = 0x49 (extracted/ascend00/gizmos.txt index census, matching the
popup builder's immediates at 0x3d3e6..0x3d503); the CONSUME is one unit of
0x47 at commit 0x3b02c (leg 0x496e4), which happens BEFORE the unowned-planet
guard 0x3b052, so a refused commit still spends the colonizer — ported and
mutation-killed (removing the consume fails 4 pins). The per-ship gizmo
INVENTORY REPRESENTATION (where a ship's gizmo list lives vs the design
record), the per-slot gizmo ICON art record, and the per-ship select +
destination widget residue named above are ALL STILL OPEN — this iteration
read the gizmo index and the consume site only, it did not model an inventory
store, so the row STAYS OPEN (strict-close: a shipped feature is not a closed
question). docs/re/_wip_t631COLONIZE.md "THE COMMIT LEG FULLY DECODED" +
"EXECUTION" holds the cited chain.
t631-SHIPINPROG 2026-12-15 TOUCHED this row's design-model half (the mid-build
hull class) and CLOSES NONE OF IT. What is now cited: the vendor CREATES the
ship record AT ORDER TIME and BINDS THE DESIGN WINDOW TO IT, which is why a
mid-build hull class is editable there and was not in the port — order path
0x3f84b -> 0x40de0 get/create, kind BYTE[+0x58] := 1 at 0x40e9c, ring-slot
marker 0x3f87b -> 0x39760 (440/440 kind-1 records carry it,
docs/re/_wip_tORBITCELL.md W3); design-window open path 0x3b837 get/create ->
0x3b860 0x39760(planet, cell) -> 0x4da32 stores the record at [win+0xab]; HULL
msg 50 -> 0x4de1a -> 0x4e63c gates (class 2 restree row 19 ds:0x74d1c, class 3
row 31 ds:0x750a0) -> 0x497a8 -> writer 0x4953a `mov [rec+0xaa],dl` (domain
assert 0x49540 `cmp dl,4`); PRESENTATION 0x3c968 `movsx ax,BYTE [esi+0xaa]`
reads the SAME byte off 0x396cc(cell). Ported: PlanetState::pendingHullClass +
Campaign::setPendingHullClass/pendingHullClassFor (campaign.h), the HULL
button's pending target and the paint arm in ui/ui.cpp, and the completion
hand-off in game/campaign.cpp; pins
rewrite/tests/test_pendinghull_t631shipinprog.cpp (5) +
test_create_colony_t631.cpp P9, suite 957/0, three mutants each killed by
exactly the pin that claims the behaviour. STILL OPEN ON THIS ROW: the class
the vendor STAMPS at human order time is UNMEASURED (C3 measured the outcome
distribution 534 class-3 / 20 class-1 of 554 kind-1 records, not the stamp);
the design GRID still cannot be filled mid-build (designHullClass resolves
through the star's orbiter — the per-ship design record OQ-019 owns, plus the
per-slot gizmo ICON art record and the per-ship select/destination widget
named above); and the DESIGN GRID cannot be filled mid-build.
CLOSED AT MEASUREMENT THIS ROW (t631-SHIPINPROG-B 2026-12-15, docs/re/
_wip_t631SHIPINPROG.md S10..S14): THE ORBITAL SPRITE ANCHOR + THE BUILD-CELL
PAINT LAW. The two named unknown helpers resolved: 0x394d8 = COST PICKER
(prices the cell's item byte; item 0x17 -> 0x396cc record -> 0x4a41c design
sum; geometry role NIL) and 0x76e30 = 256-byte FLAT PEN-TABLE FILL (pen byte
replicated x4, ecx=0x100, fill via 0x7a0c0), installed by 0x5cf77 (rep movsd
0x40 -> sticky ds:0x8308, tSELGREY F11 re-confirmed). ANCHOR LAW (FUN_0003b96c
loop 2 + FUN_0005d5a1 decompile): anchor = SLOT ORIGIN + (35,35) — x from the
accumulator +0x35c (seeded X+0x23 at 0x3c3ad), y = Y-accumulator + 0x23
(0x3c6d7/0x3c77c); the blitter composes dest = clipTop + param + scale*(L,T)
with the clip origin ADDED BACK into the corners (clip-relative params; S14).
BUILD-CELL LAW (gate 0x3c649 WORD[PL+0x52]==cell): BLIT #1 full sprite through
the flat pen table (pen 242, 150 hovered 0x3c687..0x3c694, flags=1) = SILHOUETTE
at the anchor; BLIT #2 the real sprite at the SAME anchor through a surface COPY
(0x3c619..0x3c620) with clip TOP patched to Y_slot+70-p (0x3c717), p =
WORD[PL+0x50]*70/cost (0x3c653 imul 0x46 / 0x3c67a idiv) — the clip origin and
the p-term cancel, so the ship stays anchored at the slot centre and only the
BOTTOM p PIXELS of the 70 px slot show: the ship fills the slot upward from its
keel while the ghost shows the rest. THE PORT DEFECT: ui.cpp passes
o+(70-w*0.5)/2 as the anchor, double-centring (blitShapeScaleF already applies
scale*(L,T), vendortext.cpp:226-230) — sprite centre lands at the slot's LEFT
EDGE, off by w_scaled/2 (~20 px class 0, ~39 px class 3 = the user's "wrong
place", worst for Enormous) — AND the port draws no ghost and no progress clip
(the same missing law explains t631 Planet-Screen note #2, the missing
greyed-out structure outline, since the ghost is full-scale for non-ship
items). CLOSED AT MEASUREMENT + PORTED (t631-SHIPINPROG-B2 2026-12-15): the
paint fix shipped. S15 re-verified S14's clip cancellation at BYTE level (the
blit-#2 esp-slot aliasing: 0x2d8@(E0-0x10)==0x2c8 copy dword, 0x354@(E0-0x0c)
==0x348 Y-accumulator, jmp 0x3c451 lands on the ghost's own call with the copy
at lea 0x2e4) and CORRECTED the clip shape: the patched copy is the widget's
FULL-SCREEN clip with ONLY the TOP dword written (0x3c71c), so the build clip
is a TOP-ONLY HALF-PLANE (rows >= Y_slot+70-p, x unclipped), not a 70-px slot
box. Port: orbitalBlitAnchor/orbitalBuildProgressPx/orbitalBuildPen/
orbitalBuildClip (ui/planetview.{h,cpp}) + blitShapeFlatPen (vendortext.cpp,
cache mode 5) + the ui.cpp paint arms (ship + planitem: ghost-then-clipped
real sprite at the SLOT CENTRE anchor; the planitem arm keeps its top-left
centring, pixel-identical per the t254 witness). Ghost pen 242/150-hovered
(0x3c687..0x3c694); progress p = acc*70/cost idiv-truncated, clamp [0,70]
(0x3c653/0x3c67a). Pins test_buildpaint_t631shipinprog.cpp (7 tests: anchor
all 10 slots, gate incl. completed-cell -1, idiv truncation, clamp, pen law,
clip half-plane + cancellation identity, the double-centring defect
arithmetic w/4 px drift) + the tPLN23 wiring pin updated (blit anchor moved
off the removed .record(rec) read; ghost-blit liveness guard added — mutation
M6 survived the FIRST version of that pin, fixed); suite 964/0; 6 mutants
(anchor zeroed, gate dropped, clamp removed, pen swapped, clip inverted,
ghost gated off) each killed by the named pin. NEW NAMED SEAM from S15
(t631-SHIPINPROG-B2-VIS, NOT ported): the loop's two visibility words
0x334/0x338 (0x3c344..0x3c383 per-planet: draw iff owner==player OR item 0x19
aboard; 0x3c501/0x3c53b per-cell: ship-owned-by-other override) gate BOTH
blits at 0x3c6a6/0x3c723 — on a FOREIGN planet the vendor hides enemy
structures and shows only enemy SHIPS; the port paints everything. Own-
planet play (the only view reached so far) is unaffected: 0x334==0 there.
t631-SHIPINPROG-A2 2026-12-17 CLOSED THE MID-BUILD DESIGN GRID (docs/re/
_wip_t631SHIPINPROG.md S16/S17): the design window's SUBJECT is the record at
[win+0xab] (0x3b837 get/create -> 0x4da32), which mid-build IS the kind-1
order record — place 0x49698 (ordinal>cap refuse / ==cap ADMITTED / same-id
refuse / filled++ iff 0xff), remove 0x496e4, redesign refuse+sweep 0x497da/
0x497ec, cost 0x394fd Ship leg -> 0x4a41c (hull table {70,170,240,410} +
module Industry over [0,cap) EXCLUSIVE, 0x4a3ec), and completion 0x49c14
flips the SAME record kind 1->3 (0x49cd6) so the design needs no hand-off.
PORT: PlanetState::pendingDesignSlots/Filled (per-order reset), the
place/remove/redesign laws on the queue pair, the completion hand-off onto
ShipInTransit (+designName = class name per 0x49838), pendingCostFor's Ship
leg on the record cost, and ui.cpp's five record-reading arms routed through
a designSlotsView fallback (orbiter else queue pair). Pins
test_pendingdesign_t631shipinproga2 x5, mutation 2/2, suite 1023/0. The
Ship build PRICE moved 20 -> 70..410+Industry as a direct consequence (the
planitem's 20 is the LAUNCH cost; the vendor's build tick never used it).
Row STAYS OPEN (strict-close): the stride-7 per-slot stat bytes and
[rec+0xa8] gizmo-dword identity remain unmodelled (slot-id + filled only);
the design RENAME UI ([rec+0x34] typed name) does not exist in the port
(the hand-off copies the class name per 0x49838); the AI's 0x40358
ship-TYPE model (seam W2(a)) is untouched.
tGATEOWNER 2026-12-17 (docs/re/_wip_tGATEOWNER.md F1-F7) CLOSES THE OWNER
QUESTION THE tFIXUPAUDIT F5 FLAG OPENED, AND REFUTES THE 0x600058 GATE-BYTE
ZERO-CLAIM. The gate fn 0x51cc4's msg-0x1c01 path reads at 0x52059 is byte
+0x58 of the SHIP RECORD named by STATSHIPLST's row array
[FLEETWND_rec+0xab = fn_0x56d1c("STATSHIPLST") lazy-init 0x51d32..0x51d43,
pool imm 0x2b16="STATSHIPLST" measured; row array inline at
STATSHIPLST_rec+0xc7 stride 8 = (item ptr, ordinal), count word +0x8c7;
accessor fn_0x32fa4 0x32fd1], and byte +0x58 IS THE SHIP KIND BYTE (ships.md
S76). MEASURED (scripts/tGATEOWNER_chain.py, 789 saves): [FLEETWND_rec+0xab]
== the STATSHIPLST rec (guest 0xfe7ac0) in 398/789 (0 elsewhere = lazy-init
never ran); 14 rows/save; kind byte histogram over 5572 rows {3:1592, 4:679,
5:3301} — NEVER 0; datum [item+0x59] content-verified as the parent record
(kind 3 -> planet names "Pulveran II"/"Atropos I" at datum+0x18). t315's
"gate byte guest 0x600058 == 0 in 212/212" is an ARTIFACT REPRODUCED EXACTLY:
reading member 0xfe7ac0+0xc7 WITHOUT the +0x88 correction yields 0x600000;
the corrected read yields 0x27d979 = row-0's ship record (save 41.sav). The
jump table the gate indexes is the code's INLINE template at file
0x51cb0..0x51cc4 {0x51fb5 x3, 0x51ff6, 0x52037} (measured bytes), relocated
runtime copy signature-scanned to member 0x211188 (t313's instance) — the
"system-state table file 0x3d100" label is dead. WRITER CENSUS EXTENSION:
S76 W1.5 "no other writer" is INCOMPLETE — kind-5 stores 0x22243 (fn 0x221c4,
caller 0x28f8f order iterator; sets [+0x59]=destination, transit-path copy
fn_0x49aa8 -> ship+0x9e), 0x2228f (fn 0x2225c, no direct E8 caller), 0x49a74
(fn 0x49a34 <- 0x4a33d); kind-1 stores 0x3fb3e/0x40e9c (order-time create,
corroborates t631-SHIPINPROG's 0x40e9c), kind-2 0x3ca60; live saved domain =
{3,4,5}. The resolvers 0x51fb5/0x51ff6 (DAT_43508/43504 + ring states 17/16)
are the planet/system-screen selection the port ALREADY implements by measured
geometry (statuslist.h:249-258) — the kind byte is now a named, census-able
replacement for the geometry proxy (named follow-up, not shipped this
iteration). Row STAYS OPEN (strict-close): the live msg-0xc DELIVERY witness
(t317's negative stands) and the ecx==5 SHIPDESSCREEN subcode sender
(0x51f5d leg) are unmeasured; watchpoint-on-0x600058 is DEAD per F6.3 — a
future live leg watches DAT_00043508/43504 + fn_0x33320's msg-0xc intake
instead (the t631-SHIPLISTALIGN capture can serve both).
tFLEETROWCLICK 2026-12-18 (docs/re/_wip_tFLEETROWCLICK.md F1-F6, PORTED) —
THE KIND DISPATCH IS CLOSED AND SHIPPED; THE msg-5 TRIGGER IS NOT. (1) RING
STATE 3 IS NAMED: the kind-5 resolver 0x52037 posts ring-A CODE 3 (no datum);
the ring-A consumer is the shadow-copy resolver fn_0x55df4 and ITS code table
is relocated (the file bytes at 0x41220 are garbage; the runtime operand at
0x55e86 is a GUEST-LINEAR disp32 — save 41 of t299-leg-20261104-195933 holds
0x215220, so the blob offset is operand - P0 + B, NOT static+B; the naive B+
static read yields the same garbage as the file, scripts/
tFLEETROWCLICK_ring3.py, FLEETWND-template cross-check PASSED in the same
save). Resolved arms: code 1 -> 0x55e8e SET-STATE(param), code 2 -> 0x55ebe
DAT_000660c clear, CODE 3 -> 0x55ead `mov edx,-1; call 0x57020` = POP-STATE
(fn_0x57020: depth [core+0x4754]>>16 == 0 -> return 0 at 0x5702f WITHOUT
touching state; else pop the 16-deep ring core+0x4736 and SET-STATE the popped
id). SO KIND 5 OPENS NO SCREEN — it backs out one level; ring state 3 is NOT a
screen id, which is why no kScreen* value matched it. (2) THE t317 S2 STRIP LAW
IS INVERTED (correction): fn_0x33320 0x33340 `cmp edx,ecx` with edx =
[w+0x10]-[w+0xbf] = 604 and ecx = the click X, then 0x33342 `jbe 0x333b4` — so
604 <= X goes to the PAGING branch (0x333b4 self-sends 0x191/0x192 by the click
half, the measured gutter arrow pair) and the EMIT road that posts msg-0x1c01
runs for X < 604 = THE ROW BODY. t317's "emit iff X > 604, the right-hand
28-px gutter" is backwards; its own live observation (gutter clicks arriving as
msg 8, never 0xc) corroborates the correction. The port's fleet hit-map
(arrows 606..635, rows 7..605) already matched the vendor geometry. (3) THE
ecx==5 LEG IS A MESSAGE-ID TEST, NOT A SUBCODE (correction to tGATEOWNER F7's
framing): fn_0x32664 0x32771 `movsx ecx,di` passes the MSG ID, fn_0x56ca4
forwards it (0x56cd7 `movsx edx,di` = msg to the handler, ebx = the selected
row), and the handler stores it at [esp+0x1ac] (0x51cde) while [esp+0x1b0]
holds the ROW (tGATEOWNER F1's accessor-index reading stands). So 0x51f54
`cmp ecx,5` tests the message id, and the only sender that can reach it is
fn_0x33320 with STATSHIPLST msg id == 5 (the other two 0x1c01 sites: 0x16168
direct vtable call with unconstrained ecx and no named sender; 0x35696
`xor ecx,ecx` = never 5). msg 4/5 reach the emit road UNCONDITIONALLY in-rect
(0x328e0 jbe, no +0x4f test) and are posted by the pump fn_0x54650 broadcast
sites 0x54ab2 (msg 4) / 0x54b23 (msg 5, gated [0x484e0]==-1 && [0x484d4]!=0 &&
[core+0x24da4]!=-1 on the input recorder's button-value/changed pair
0x2a7a4..0x2a7eb). WHICH PHYSICAL GESTURE msg 5 IS remains unmeasured -> D46
TRIGGER: UNKNOWN, the SHIPDESSCREEN leg (0x51f5d) is NOT ported. PORTED
(this iteration, pins test_fleetrowclick_tfleetrowclick.cpp, mutation-caught
3/3): fleetRowKindAction + fleetRowDatumStar (fleetlist.h/.cpp) + the ui.cpp
kScreenFleet row arm — kind 3 -> planet view (state 17, datum = parent
planet's star), kind 4 -> system view (state 16, datum = its star), kind 5 ->
POP one screen level (no datum, no-op at the stack bottom). Row STAYS OPEN
(strict-close): the msg-4/5/0xc delivery into fn_0x32664 is still unwitnessed
live (t317's negative stands) and msg 5's input semantics are unnamed, so the
SHIPDESSCREEN leg and the live delivery residue remain the open half.
tMSG45GESTURE 2026-12-18 (docs/re/_wip_tMSG45GESTURE.md F1..F7, PORTED) —
THE msg-4/5 GESTURE VOCABULARY IS NAMED OFFLINE AND THE msg-5 SHIPDESSCREEN
LEG IS PORTED. (1) THE STATE WORDS: [ds:0x484d0]/[ds:0x484d4] are the LEFT/
RIGHT MOUSE BUTTON STATE words — the driver sampler fn_0x650ec 0x65128..
0x65198 samples the button byte at guest 0x4f0, bit0 -> [0xa20f8] -> 0x484d0,
bit1 -> [0xa2120] -> 0x484d4 (fn_0x2a744 consumes fn_0x64f6e's out-params in
order X,X,A,B; the event arm fn_0x2a838 type-2 0x2a8a6 picks the button by
record field +0xc). [0x484dc]/[0x484e0] are the per-pass CHANGED flags
(0x2a7b5..0x2a7eb). THE t320 S2 "0x484ac is the BIOS BUTTON-HELD word" IS
REFUTED AT THE MECHANISM LEVEL: fn_0x2a5f0 is INT 16h AH=2 (KEYBOARD SHIFT
FLAGS — bit0/1 shift -> 0x484ac, bit2 ctrl -> 0x484a8, bit3 alt -> 0x484a4,
canonical BIOS bitmap in address order 0x2a611..0x2a6de); no capture in
t319..t321 ever held SHIFT, which was the missing half of the msg-0xc road.
(2) THE VOCABULARY (pump fn_0x54650 gates, F3): msg 4 = LEFT HELD (state test
only, repeats per pass — t319's 27/27 edx=4 stops); msg 5 = RIGHT PRESS EDGE
(changed-flag AND state down; release refused at 0x54af9); msg 0xc = LEFT
HELD + SHIFT latch [core+0x24da4]==-1 (latched from 0x484ac at 0x54687..
0x546af); ALT held DIVERTS to msg 0x3f1 (0x54a74, window-under-cursor via
fn_0x5be9b) and never reaches 0xc; hot-corner left-press pops the screen
(0x549e9.. fn_0x57020). NOT press/release, NOT double-click, no timer.
(3) CENSUS: every 4/5 handler pair in the payload is a JOINT arm (0x30f61,
0x328da, 0x3636f, 0x3b8f0, 0x52f65, 0x5ac82) EXCEPT fn_0x4dd50 SHIPDESSCREEN
(0x4e485 msg5 = gizmo remove, 0x4e3bb msg4 = place) — the place/remove split
corroborates left/right. (4) PORTED (pins test_fleetrightpress_tmsg45gesture,
mutation 2/2): ui.cpp fleet right-press = msg 5 — gutter arrows page (0x333b4
msg-family independent), row body WITH selection opens SHIPDESSCREEN bound to
the selected row (0x51f5d fn_0x4da1c; port bind = the row's star, the
tPLN2-5 star-binding seam), row body WITHOUT selection INERT (0x3334d),
outside-rect keeps the t407 deselect fallback (witness was the system view,
no contradiction). tPLN2-5 wiring pin open-count 2->3. Row STAYS OPEN
(strict-close): the live msg-5 broadcast delivery is still unwitnessed (the
static chain is complete per D46; a live leg at 0x54b36 stays with
t631-SHIPLISTALIGN), and the msg-0xc SHIFT road + 0x3f1 window-target
semantics are named-but-unported residues.

CLOSED (slimmed 2026-11-03: full evidence text of every row below lives in
archive/state-v2-full/2026-11-03/OPEN-QUESTIONS.md and the cited law file.
DO NOT re-open, re-derive, or re-census any of these from a fresh session —
the law-file citation is the working handle; re-treading is iteration waste.
Format identical to open rows: ID | area | question | CLOSED date+task | evidence; code site.)
OQ-003 | gam | .gam packed-entropy residue | CLOSED 2026-10-13 t181 | measured three-class disclaim scripts/r1_t181_banddiff.py (band boot-vs-played 432/2048 vs header/S-table 87-100%); docs/re/savegame.md section t181; rewrite unchanged (fresh-start-only)
OQ-004 | tables | which tables load; .cob container grammar | CLOSED 2026-10-06 06s | u32 N + N x 50B names + N x u32 offsets, ascend00 54/54 md5; RAM name table 0x250c1c 3/3 captures; pool-relative immediate law 337 sites; docs/re/datafiles.md S3-S5 (gate 3i2 scripts/cob_probe.py); no rewrite delta (reads extracted dir directly)
OQ-006 | audio | headerless sample rate | CLOSED 2026-10-07 | DEVICE rate 22050 measured (open chain PUSH 0x5622 @0x4f690 -> setter 0x6e000 stores [obj+0x3c]; default 11025 always overwritten); docs/re/audio.md 3.1; pin audio_open_rate_measured_oq006; channels documented default mono (no vendor field)
OQ-010 | rules | combat damage application | CLOSED 2026-10-14 t89 | firing order 0x4a5c1, damage design[+0x52]/[+0x4a] no hit roll (measured-negative), shield-then-hull absorb, death 0x49d2c, commit mode==1 0x25560/0x25570; docs/re/combat.md S2d..S2j; rewrite campaign.cpp attackScore/defenseScore/combatPhase + pin campaign_combat_law_oq010
OQ-012 | mapgen | size options + pps + shell position | CLOSED (a 2026-10-12, b-d 06o/06p/06q/06k) | density cycle 50/75/100/15/25; pps U{1..5}; shell position law; docs/re/mapgen.md; rewrite --stars knob + upgraded shells (rewrite site mapgen.cpp)
OQ-013 | tables | restree semantics | CLOSED 2026-10-06 | live = 66 main rows; stride 75 record map; COST LAW runtime = file_cost x (row-20) clamp 65000 reproduced 66/66 (0x4691d..0x46a15); docs/re/research.md 6; rewrite Tech::runtimeCost + 2 pinned tests
OQ-014 | tables | planitem unknowns | CLOSED 2026-10-06 | loader FUN_00037fc0 + checker FUN_0003830c; stride 0x28 record map 39/39 byte-exact; REQUIRES law avail iff req==0xFF || (req<66 && owned) -> 254 DEAD; grid C row sums = size-class cells 2650/2650; docs/re/economy.md section 4; 3 pin tests (gate 3l Trucking grep); rewrite requiresAvailable
OQ-015 | dip | DA_ template order + %token | CLOSED 2026-10-08 t12-t14 | chooser FUN_00044a44 == ACTIONS pool idx; %token census 22/22 == {%m,%y,%s,%t}; pins dip_action_chooser_law_oq015_t12/d_t13/d_t14; rewrite unchanged (trade gates -> engine build, docs/PLAN.md A7)
OQ-018 | audio | soundfx.txt pairs + VOC + theme map | CLOSED 2026-10-07 | voiceBand law 327/328 spans == disk sizes; VOC u16@25==0x0911 15/15; race->theme REFUTED (DAT_00010ba0 sole writer 0x21309); docs/re/audio.md 2.1; rewrite/src/formats/voc.cpp pins + test_audio_voice_band_law_oq018
OQ-020 | abilities | charge days for 14 charged SA_ | CLOSED 2026-10-15 t100 | cadence word WORD[0x6780+2*ability] == FILE 0x89330 zero writers (5:60 6:100 7:62 8:77 9:90 10:150 11:70 12:63 13:66 14:72 16:92 17:100 19:89 20:68); wired kCad[21] in rewrite/src/game/species.cpp abilityChargeTurns + COUNT-UP law; verify scripts/r1_t100_cad_verify.py
OQ-021 | victory | end-ctrl threshold | CLOSED 2026-11-03 t292 | LIVE presenter witness: BPLM sentinel 0028A2FB mid-pass stop 0x24274, evaluator FUN_00024a34, sel 0->5 DAT_00043510 @0x24d9f + rank 42 DAT_0004350c @0x24dab, end-ctrl.txt verbatim on screen; comparator V >= floor(2T/3)+1 MEASURED; run work/r1/t290-poke-a40-20261103-165405; docs/re/score.md S18-S20; rewrite arm campaign.cpp:2157 upgraded t291 + pins test_control_t291.cpp
OQ-022 | audio | music span-vs-check contradiction | CLOSED 2026-10-07 t8 | guard @0x59984 precedes checked call; DS:0xa200c all-zeros 10/10 saves; engine INACTIVE in captured states; docs/re/audio.md 3.4; no rewrite dependency | AUDIT 2026-12-21 tNOTATION-1-AUDIT: the all-zeros leg is STRENGTHENED, not notation-poisoned — runtime code bytes contain ZERO absolute references to 0x2e400c anywhere in [0x14bb0,0x82bb0) (scripts/tNOTATION1_field.py 0xa200c; the 3 raw u32 occurrences of that byte pattern in code sit inside instruction immediates, not disp fields), and the value is 0x0 in 20/20 saves. Closure (guard @0x59984) untouched.
OQ-023 | dip | relation-state enum semantics | CLOSED 2026-10-29 t189b | state-3 ALLIANCE event OBSERVED @t1335 (cell0i=celli0=3, att +10/+10, 68 rows, scripts/r1_t188_state3_arbiter.py RC=0); flip 631>570 = static law 0x4562f/0x45641; enum 2=WAR/1=PEACE/3=ALLIANCE; docs/re/diplomacy.md 13+16; rewrite unchanged diplomacy.cpp:227/:244; engine residual -> PLAN.md A7 | AUDIT 2026-12-21 tNOTATION-1-AUDIT: the state-3 observation and the 0x4562f/0x45641 flip law STAND, but docs/re/diplomacy.md §13's "both methods return the SAME site set" was FALSE — r1_t107_writers_full.py emits only [base+disp] SIB forms, so it missed 9 of 27 writers to +0x1c0 including 0x4562f/0x45641 themselves; the objdump leg found them. Authority is now scripts/tNOTATION1_writes.py (runtime decode, no opcode enumeration).
OQ-024 | rules | planet GOVERNOR assignment | CLOSED 2026-10-09 t45 | @0x38df0 branch pinned verbatim (item 33 -> PROS+=IND>>2, 34 -> RES+=IND>>2); [0x743b9]>>0x18 == UPOP(35) 32/32 saves; activator @0x38b26 sole trigger 0/2810; rewrite PlanetState::governor + pin campaign_governor_law_t45; docs/re/economy.md | AUDIT 2026-12-21 tNOTATION-1-AUDIT: closure STANDS re-derived from runtime code bytes — +0x54 has 23 record writes; all six 0xFF clearers (0x21f3e 0x37f93 0x38a1f 0x39296 0x3a159 0x49dd2) and the activator 0x38b26 are present (scripts/tNOTATION1_writes.py 0x54).
OQ-025 | mapgen | non-default-density position law | CLOSED 2026-10-15 t79 | shell radii fixed at every size, populations halving law (T//2+1 then halve), reproduces T=50 battery exactly; docs/re/mapgen.md; rewrite shellRadiiFor replaces i%50 wrap
OQ-026 | visibility | fogged lane/star gating | CLOSED 2026-10-29 t195 | implement+pin at the row's own bar: viewerMaskFor == FUN_00021a84 verbatim, filter == 0x2914e AND, shareLaneVision == FUN_00046354 shape; rewrite laneVis_/starLaneVis_/starSelVis_ (obj +0x16/+0x17 twins); pin campaign_visibility_law_oq026_t195; docs/re/ships.md S23 L10

- > OQ-001 .cob offsets -> formats/cob.h reader (format block cites this ledger + FINDINGS P1a)
- > OQ-002 FLIC codec -> formats/flic.h (cites docs/re/flc.md)
- > OQ-007 CP437 -> decode sites game/species.cpp, game/research.cpp, game/starstat.cpp, game/economy.cpp, game/diplomacy.cpp
- > OQ-008 loader control-flow model -> ANALYSIS-ONLY (rewrite is fresh-start-only; no loader in rewrite; spec docs/re/loader.md)
- > OQ-009 AI data side -> ANALYSIS-ONLY input to the W-B-gated diplomacy/AI build (docs/re/ai-data.md; nothing shipped reads it yet)
- > OQ-011 POINTER LAW (scripts/r1_pointer_law.py 12/12 slots, gate 3q) -> measurement instrument only, cited by capture scripts + campaign.cpp:593
- > OQ-017 .fnt codec + UI wiring -> formats/fnt.h (cites docs/re/fnt.md) + ui/ui.cpp wiring

## OQ-POPTEXT — popup text layout law (D37 item 4) — CLOSED 2026-11-29
LAW CLOSED [verified]: vendor popup text = FUN_0002fb38 flag-bit1
centre-in-box at REAL ink width, word-wrap at last space (0x2fbd4..0x2fc35),
line pitch faceH+2 (0x2fc42 `add eax,2`) = 12 logical px for the popup face;
DSL transform '_'->space '@'->newline. Pixel witness: vendor refcap
scratchpad/original-planet-screen-popup-after-clicking-non-adjacent-square.png
census (scripts/tPOPUPLAYOUT_census.py) — three ink bands, every centre
255.0 == box centre, offset +0.0, no overflow -> PASS. Full law text:
docs/re/ui-runtime.md "POPUP TEXT LAYOUT LAW"; working log
docs/re/_wip_tPOPUPLAYOUT.md.
PORT LANDED: layout.{h,cpp} popupDslTransform/popupWrap/popupCentreX/
kPopupLinePitch; ui.cpp EVENTWIN modal + square/indicator popup block +
ability dialog + popup button labels routed through real ink metrics;
pins rewrite/tests/test_poplayout_tPOPUPLAYOUT.cpp x4; suite 671/0.
EVIDENCE GATES CLOSED (2026-11-29 iteration, verdicts in
docs/re/_wip_tPOPUPLAYOUT.md P6-P7):
- MUTATION SWEEP (background + notify): M1-M6 CAUGHT 6/6, every restore
  md5-ok, post-sweep rebuild + suite 671/0 green. Script defect fixed: the
  final bare `cd rewrite` poisoned the EXIT trap's restore anchors (subshell
  fix in scripts/tPOPUPLAYOUT_mutate.sh).
- OURS-SIDE PIXEL CENSUS (scripts/tPOPUPLAYOUT_witness.sh, seed 5,
  --species 0): VERDICT PASS. Square-info popup 2 bands offsets -0.5/-1.0;
  ability dialog 4 bands -0.5/+0.0/-0.5/+0.0 (wrap-at-last-space live);
  EVENTWIN halt modal on the USER'S SCENARIO ("Construction of Factory is
  complete on Amoroso I." t15) 1 band -0.5. All |offset| <= 1.0 vs tolerance
  6, zero overflow. Choreography fixes were harness-side only (two-pop
  escape chain per tESC-1; map-only ability rail; --species 0).

## OQ-SYSSCR — system display (state 16) port fidelity (D38 item 7) — OPEN (measured slice shipped 2026-12-01; D44-7 BACKGROUND GALAXY/NEBULA PICTURES CLOSED AT MEASUREMENT + PORTED tSYS2-BG2 2026-12-09 (the missing art IS extracted/ascend01/data/nebulae.shp, nothing in rewrite/src loaded it: identity chain = batfx.txt LINE 3 "data\\nebulae.shp" -> loader 0x1ad96..0x1ae4c stores one shape-cache slot per line -> runtime cache slot 54 measured 20/20 live saves (registry law ctx ds:0x9f10c+0x7d0+id*0x32, scripts/tSYS2BG2_registry.py) -> kind-4 item producer 0x1d716..0x1d759 selects CLASS 3 (`mov ebx,3` @0x1d74a) one item per record of the 9-record world table ds:0x4348d stride 13 (count WORD ds:0x43502 == 9 in 702/702 banked saves), record byte 0 = the nebulae.shp RECORD index (0x1d754 movsx ecx,[edx]) = the table ROW index in both observed tables; PLACEMENT SHAPE LAW 702/702 saves / 2 distinct tables: sqrt(slot0^2+slot2^2) == 1000.0 EXACT all 18 records (so slot0/slot2 are the in-plane pair and SLOT 1 IS THE HEIGHT), atan2(slot2,slot0) an exact INTEGER DEGREE every one of 18 (within 0.01 deg), slot1 an exact positive INTEGER (band 52..588 — CORRECTED tSYSVIEWBANK-1 2026-12-11 to an exact NON-NEGATIVE integer over band 0..597: the table is resident in EVERY save, so the tree yields 40 distinct tables / 360 records, 23 of 40 containing a height below 52 and 7 above 588, extremes 0 and 597 both observed; PORTED, kBgNebulaHeightMin/Max 52/588 -> 0/597, pin nebring_height_band_tsysviewbank1), record order DESCENDING azimuth in both tables (1/9! each, so the sort is the law); PROJECTION 0x1c299..0x1c350 feeds the triple RAW to camera rotation 0x530b4 with NO current-star subtract (vs the object path's subtract at 0x1c43d) => the ring is WORLD-ANCHORED, rotates with yaw, does NOT translate between systems; same pinhole 0x53374 + same single focal [win+0x4e6e] as the star pass so the pinned F16 gauge (f=B*s0=766.7, Hc=H+f*tan30=438.2) applies unchanged; cull at rotated-depth<=0 (0x1c2da); APPENDED TO DISPLAY LIST A (win+0x2d3e) which frame painter 0x1d85d draws FIRST (0x1d893) BEFORE the star pass 0x1e698 (0x1d89a) => BEHIND the star dots; scale written 0x10000=1.0 EVERY frame (0x1c349) so a nebula never depth-scales, drawn at its record size centre-anchored (hotspot (-29,-35) of a 72x63 box, library metadata). HEIGHT SIGN measured by the ring's own geometry (F13, the seam-BG-3 tie-breaker the near-isotropic star triple could not break): slot1 as DEPRESSED below the plane level puts all 9 records inside the pinned visible elevation band (-5.09..-23.22 deg for the playcap table), the opposite reading puts all 9 above the horizon row H=-4.5 i.e. off-window forever — contradicted by the vendor capture which shows one. PORT: systemNebulae(seed,fc) sysview.h/.cpp + ui.cpp load of nebulae.shp + draw immediately after the BatModeWnd black fill and BEFORE the star field (the measured layer order); pins test_nebring_tsys2bg2.cpp (nebring_law_tsys2bg2 + nebring_elevation_band_tsys2bg2, 25 CHECKs), MUTATION-CAUGHT 4/4 (flipping z=-h to z=+h at sysview.cpp:541 -> 865/4 FAILED, restored 865/0); live witness scripts/tSYS2BG2_witness.sh PASS — rec 7 az 81 anchor (359,236) 105 px EXACT-palette-match of 1321 written vs CONTROL band (same record +140 px off-anchor) 0 of 1042, i.e. positional not colour-paleness, and a visual read of the frame shows the spiral-galaxy picture where none was drawn before; suite 865/0. NAMED SEAMS, row does NOT close: BG2-A the RNG that picks the 9 azimuths/heights for a NEW scenario is UNPINNABLE from the observed tables (tSYSVIEWBANK-1 2026-12-11 widened the SAMPLE from 2 tables to 40 — the ring table ds:0x4348d is resident in every save, so the tree yields 40 distinct tables / 360 records: n==9 in 400/400 dirs, radius exactly 1000.0000 in 360/360, azimuth an exact integer degree in 360/360, row byte == row index in 40/40, azimuths strictly DESCENDING-with-wrap with no duplicate in 40/40 — every shape law CONFIRMED, none refuted; the height band is CORRECTED to 0..597 (was 52..588 from two tables; 23 of 40 tables hold a height below 52, 7 above 588) and the circular azimuth gap floor is <= 12 deg (min 12, max 68 over 360 gaps), so no >= 20 deg spacing rule exists; the RNG itself still needs the generator, not more tables — CLOSED AT MEASUREMENT tNEBRNG-1 2026-12-11: the generator IS 0x22728 (transcribed docs/re/_wip_tNEBRNG1.md F1: n=9 count clamp 0x22743, TWO FUN_0007824f LCG draws per record (state ds:0x9730, next = s*0x41C64E6D+0x3039, out (s>>16)&0x7fff), az_i = (360/n)*i + (r1%30) - 15 with accumulator step q1=360/n=40 at [esp+0x20] and modulus (3*q1)/4=30 at [esp+0x1c], height = r2 % 600, row byte = i at 0x227be; REPLAYED: a full 2^32 sweep per table finds a witness seed reproducing all 40 banked tables' 9 azimuths + 9 heights EXACTLY in row order, 40/40, 720/720 integer values; floats <= 1 ULP, the residual is the vendor x87 libm not the law; scripts/tNEBRNG1_{dump_tables,seedbrute.c,brute_all.sh,replay.py}, artifacts work/tNEBRNG1_tables.jsonl + work/tNEBRNG1_seeds.txt), so the port draws the SAME generator (au::nebulaRingTable, pin nebring_generator_tnebrng1 replays all 40 witness tables, suite 910/0) — BG2-A SEED SOURCE CLOSED AS CLOCK-SEEDED AT MEASUREMENT tNEBRNG-2 2026-12-11 (docs/re/_wip_tNEBRNG2.md F1-F4): the assignment's [game+0x48a6] premise is REFUTED — exhaustive displacement census finds exactly 3 write sites (0x5454b/0x5988f/0x598c9), every one storing the CONSTANT 0 or 0xffffffff; the cited 0x54f0d site only READS the flag as a gate around srand, the seed arrives in edx from the caller; DS 0x176b6 (base DS+0x12e10 + 0x48a6) reads 0x0 in 40/40 witness saves and the witness seed DWORD + its LCG predecessor (true inv 0xEEB9EB65; the assignment's 0xB9B33993 fails round-trip) appear NOWHERE in any of the 40 Memory blobs (scripts/tNEBRNG2_seedscan.py, work/tNEBRNG2_seedscan.json — the persisted ring table never carries its seed). THE REAL SEED SOURCE: cosmos loader 0x213e0 srand(CLOCK via 0x7821c) at 0x213fc, then fopen string idx 0x98d = "cosmos.txt" (0x21412), sscanf fmt DS+0x98d+11="%s %d %s %d %s %d" (0x21472 push 0x998), third %d at [esp+0x550]: cmp 0xffffffff at 0x21489 — shipped cosmos.txt is "STARS 50 / RACES 5 / SEED -1" so the SHIPPED GAME SEEDS THE RING FROM THE DOS CLOCK; a custom cosmos.txt SEED n makes the table a pure function of n. Port already models the sentinel (main.cpp:52-53 seedExplicit, the tNAME-1 handoff law) and seeds from scenarioSeed() — faithful, no change needed; absolute azimuths vs an arbitrary vendor game remain unrecoverable BY CONSTRUCTION (clock), not by missing data; BG2-B the vendor's per-capture yaw is in no banked save (F14 as originally written claimed the window object itself was absent — CORRECTED tSYSVIEWBANK-1 2026-12-11: that was an addressing bug in tSYS2BG2_nebwin.py:124, the BatModeWnd object IS resident at ds 0xd9a89c in 786/786 readable saves across 403 dirs and its focal [win+0x4e6e] = 726.2952270507812, a game/ascend02.cob constant (14 copies, neighbourhood {0.0,1.0,35.0,FOCAL,1.0,100000.0}) — seam BG-2 CLOSED AS A VALUE; what remains absent, now across all 786 blobs, is the PROJECTED kind-4 item array: the needle test finds zero runs anywhere, so the per-capture yaw stays unrecoverable from saves and the port keeps the view's own rotation control; [win+0x4f20]/[win+0x4f22] are NOT the camera angles (elev constant 232.0035 in ALL saves incl. never-opened ones, F7); docs/re/_wip_tSYSVIEWBANK1.md F1-F10); BG2-C CLOSED AT MEASUREMENT tQ11-NEBULA-4 2026-12-23 (docs/re/_wip_tQ11NEBULA4.md F6: the gate IS a draw gate — live pair on the dbg rig, gate win+0x504a written 0 (SM D:0, read-back 0x0) vs ON (SMV b:ff ff ff ff, read-back 0xffffffff — the D:/d: expression forms for -1/0xffffffff WRITE ZERO, hdr OK is never proof, read-back verify every write), identical repaint-pulse input both windows, diff OFF-vs-ON = 1010 px ALL in one 59x72 bbox x205..264 y162..234 = one nebula item's 72x63 record footprint, ALL 1010 brighter in the ON shot (nebula pixels present ON, absent OFF at repaint); caveat: the click repaints only the clicked item's dirty rect, so stale ON pixels survive outside it — the cull acts at repaint of the item's rect, matching the static predicate 0x1a87f `cmp BYTE[esi],4 / cmp DWORD[eax+0x504a],0 / je skip` inside visibility predicate 0x1a4f8 (callers 0x1d893/0x1d8a7/0x1d92f, the frame painter); gate default 0xffffffff in 786/786 saves = vendor draws nebulae, the port's unconditional draw MATCHES the shipped default, no port change; the yaw-hold residue of this seam family: the TRIGGER is cited (windows.txt msg 50/51 -> arm 0x1b3cc hold byte win+0x4f2f -> pump 0x1b513 -> 0x1ca00 rotates win+0x4e46) but the RATE stays UNMEASURED — synthetic xsend clicks (press-only AND press+release) at the recorded BATROTLEFT rect (479,403)-(493,433) NEVER set hold bit0 (runs tQ11NEB4-222734 + 233211, rot leg 0x1ca00 zero fires, hold byte 0x00; canvas clicks DO reach the window — the button's SENDMESSAGE 50 does not follow from a raw click at its recorded rect; the window-manager hit-test/dispatch that converts a mouse release into msg 50/51 is UNREAD — static task, the STATE 1 16 gate at handler prologue 0x1b3ab [ebp+0x39]!=-1 is the candidate); entry yaw 32.0000 deg re-confirmed a third time (run 7 enter stop mat0 0.848048)); BG2-F12 NEGATIVE: the record-IDENTITY fit is NOT settled by pixel correlation on the t338 capture (best-correlation record is not unique), so record choice rests on the byte-0==row producer law, not on a pixel fit; docs/re/_wip_tSYS2BG2.md F1..F16. D44-6 ROW-CLICK BLANKS THE CONSOLE CLOSED AT MEASUREMENT + PORTED tSYS2-ROWCLICK 2026-12-09 (detail-mode button suppression is PARENT-BOUNDED not whole-rail: windows.txt puts the 8 BatModeWnd console records at y>=403 outside fn 0x16420's repaint rect and the 9 BatControlWnd records at y<=133 inside it; vendor row-click diff 0 px in both console bands, port now 0 px too, pins test_rowclick_tsys2rowclick x4, mutation 2/2, live witness PASS; the detail-header/list SARSER-THAN-VENDOR residue stays open as the tSYS2-DETAIL named-seam set — full entry below); D44-5 LANE-MARKER ART CLOSED AT MEASUREMENT + PORTED tSYS2-LANES-4 2026-12-08 (the marker at each lane's dropline end is lanes.shp REC 0 at scale16 16100..16112 centre-anchored on the projected stub — 664/664 painted px identical on BOTH visible streaks of the t338 capture, runner-up rec2 55%; the lane HIT TARGET is that sprite's bbox (0x1a44c inclusive), replacing the invented +-4 px band; msg-0x326's EFFECT remains unread (virtual dispatch, needs live RAM) and seam L1 (the port's Lane has no flag word for lane+0x23 & 3) stays open — full entry below); S2b sun-disc CLOSED + PORTED tSYSSCR-7c 2026-12-02; S3 list-row sphere CLOSED + PORTED tSYSSCR-8 2026-12-02; S3b residue R1 team-block colour CLOSED + PORTED tSYSSCR-9i 2026-12-03; R3 pip column CLOSED + PORTED tSYSSCR-9j 2026-12-03; R2 design->art-recidx CLOSED + PORTED tSYSSCR-9k 2026-12-03 (art recidx == hull class, byte3 of [rec+0xa7], 780/780 + 360/360 corpus); R4 per-ship name RE LAW CLOSED BY MEASUREMENT tSYSSCR-9L 2026-12-03 (name = rec+0x34 UNCONDITIONAL, ink ship 0xf WHITE / planet 0x13+4*T18[race], x494 y rowbase+3, witness-confirmed ship-white/planet-green split; PORT MODEL-BLOCKED — ShipInTransit carries no name datum, GAP ROW 16 = OQ-019 owns it; hull-name-always-drawn REFUTED by 13,395-row census); S3c planet-name INK RAMP CLOSED-INELIGIBLE tSYSSCR-9M 2026-12-03 (ink law MEASURED ink=0x13+4*T18[owner], 0x14c9c..0x14cbf; the INPUT T18=byte[0x12e18+494r] is a PER-GAME RANDOMISED team colour — census 642 saves/34 runs: stable within a run, six values at slot4/spec9 across runs, same-map-md5-different-colour; port constant green = game.pal[0*4+0x13] = the census value for 622/622 default-scenario player rows, tutorial blue 5 = unmodelled scenario; ships.md S73, scripts/tSYSSCR9m_t18.py) — S3b + S3c CLOSED; S2 HEADER OWNER EMBLEM CLOSED + PORTED tSYSSCR-10 2026-12-04 (fn 0x16420 tail call 0x16672 -> 0x53dd8 -> raceflag.shp rec T17[owner] translated blit at rect(474,7)+(0x8d,3)=(615,10); owner loop sole/co-owner law; name-ink law 0xf3-white-default/0x13+4*T18[owner]-override CLOSED; witness 79_crell_after.png fit 375/375 EXACT at the law dest + live port render 375/375; docs/re/_wip_tSYSSCR10.md; the t4 'runtime fixups' premise applied ONLY to the 0x28264 blob path, NOT this path); S6 RESEARCH-TREE NEW-BADGE SEAM CLOSED + PORTED tSYSSCR-12 2026-12-03 (ring frame 3 keys on the SEEN byte rec+0x4b NOT the owned byte rec+0x4a — sole reader 0x4843d; cleared for the local race by research-window msg 2 ONLY = the WINDOW-HIDE message (0x30f40/0x3cb00 parent->child hide-propagation pair; msg 3 routes to 0x47aa1 — tSYSSCR-11 'msg 2/3' wording CORRECTED); port seenTech_ + BOTH-bytes writers (completion 0x46c4d+0x46c5d, grant 0x46f5f, FreeResearch tail), steal A-ONLY, EDGE-triggered clearSeenTechFor on the research->away transition (level-clear would wipe badges acquired while away); resNodeFrame 5-param frame chain verbatim (studied+owned+unseen = frame 1, 0x4842c jumps past the 0-set); suite 741/0, mutation 5/5 CAUGHT, live witness tSYSSCR12_witness.sh PASS (k3 warm 487px -> hide-edge clear -> warm->blue 349px flip; --dbg-seen-tech hook); law docs/re/research.md S18+S19, census scripts/tSYSSCR11*.py, witness scripts/tSYSSCR12_*); D43-1 UPPER-RIGHT BUTTON-FRAME CHROME CLOSED + PORTED tSYS2-FRAME 2026-12-05 (the frame is 16battle.shp REC 10 blitted at screen (466,0) over the right rail — sharp +-1px exact fit 13445 px vs 5411 one px off; rec10 is the ONLY one of the three 174x142 records with zero paint inside the five button wells and all 8 full-width gutter rows filled (1384 px; k11/k19 907); anchor=content corner (bbox L/T=0); k10+16battle.tmp tile the rail with ZERO overlap (divider x466..473 3824/3824 union-exact); the port's invented kLane(120,120,120) viewport rect is REFUTED — zero such px on any of its four vendor edges — and REMOVED; port composite 0.4191->0.9836 exact on the rail; docs/re/_wip_tSYS2FRAME.md F1-F9, pins sysview_rail_frame*_tsys2frame with mutation proof, residual = the known dynamic MyItems emblem glyph seam); S5 SELECTION MARKER CLOSED + PORTED tSYS2-A 2026-12-05 (the "selection ring" premise was WRONG: the vendor marker is a 25x24 1-px white HOLLOW RECT centred on the selected body's lifted position, measured on the two banked row-click witness pairs; the row-click SELECT law + the 84-px row-band hit law + the object-detail-mode repaint are all measured from the same pairs — the colonised-dot ring the port drew is REFUTED by both BEFORE frames and removed; S3-detail residue = the detail-panel art-rect law unmeasured; docs/re/_wip_tSYS2A.md); S3-detail OBJECT-DETAIL PANEL CLOSED + PORTED tSYS2-DETAIL 2026-12-05 (mode byte [win+0xb9] law fn 0x16420: frame record k10 default / k11 SHIP-detail / k19 PLANET-detail at (466,0) — k19 fits BOTH row-click witnesses 1.0000, k11 fits NEITHER (ship arm = ebx==0 branch 0x14d07, static law, no ship witness = named seam); black-fill then body THEN frame (0x164ee<0x164f3); body = planets.shp rec 5*terrain+size UNSCALED centred x=474+(158-W)/2, y=7+((87-H)>>1) arith-shift (H95->3/H96->2 both MEASURED; save-RAM cross-check Crell 5*7+4=39, Vega 5*8+4=44 = the fitted records, 98.6% visible-px); header repaint: emblem rec T17[owner] MOVES (615,10)->(476,11) (rec19 375/375 EXACT both witnesses both positions), object name at (493,12) name-ink, star name/class/sun GONE; NO button faces in detail mode (row2 = k19 chrome 5394/5394 exact, row1 pure black under the transparent wells); list = build slots with planitem FLAG bit 0x4 (runtime FLAGS bit k == file FLAG-column value k; the four orbital specials), witness Vega II exactly-one-row / Crell II empty CONFIRMED; build-slot grey-state 0x39b6c + detail-row item ART + row pitch CLOSED AT MEASUREMENT + ITEM ART PORTED tSYS2-DETAIL-2 2026-12-10 (ROW PAINTER IDENTIFIED = fn 0x15428, installed by the build-slot arm 0x16aba of the BatListWnd msg-handler 0x16741 together with `mov word [list+0x8c9],0x54` @0x16ac0 = ROW PITCH 84 CLOSED FROM THE INSTALLER not from a one-row witness; ITEM ART LAW: lib = cache slot WORD ds:0x6fd80 = loader slot 30 = data\planitem.shp, RECORD INDEX == THE PLANITEM ITEM ID (0x15484/0x154b4 `mov bl/al,[esi+1]` straight as the record arg), CENTRED in the row rect by helper 0x2fed0 (content topleft = rect.xy + (rectWH - bboxWH)/2 sar-rounded, then the blit adds the record's signed bbox back) — WITNESS FIT item 28 rec28 bbox(-34,-25,34,28) 69x54 -> content corner (518,158) = the measured Vega II ink x518..586 y158..210, exact-colour fit 1.0000 vs runner-up 0.2175 (scripts/tSYS2D2_rowartfit.py); PORTED ui.cpp detail-row loop + pins test_detailart_tsys2detail2 (2 tests, MUTATION-CAUGHT 2/2, suite 895/0); GREY-STATE 0x39b6c CLOSED AS A 4-CASE ITEM PARAMETER TABLE, NOT AN AVAILABILITY TEST: items 28->(45,7,1) 29->(45,7,3) 30->(90,8,3) 17->(200,0,2), the caller 0x16bd0 tests the SECOND out-param so row mode 1 (grey) iff OUT_b != 0 AND the slot progress-seed high byte == 0 (Tractor Beam 17 b=0 NEVER grey); GREY LEG RENDERING: SAME ink 0x13+4*T18[race] as the normal leg, the sprite blit becomes the TINTED 0x5cf96 with tint dword[0x48c33]+0x700, the selection bar 0x96 is SKIPPED (0x15462 tests mode==0), and the text gains the string-table index 0 "(depleted)" — 0x21a20 IS THE GLOBAL STRING TABLE ACCESSOR (index in eax, table ptr [0x10ba8]+delta, index 0..15 read from save 60.sav runtime RAM: "(depleted)"/"(insufficient power)"/"Unknown"/"Sun %s"...; F3's first draft called it a dim-ink mapper — REFUTED same session, correction trail in _wip_tSYS2DETAIL2_F5), NAMED SEAM REMAINS: no grey row exists in any banked save or capture so the grey row's RENDERED appearance and the tint structure's contents are code-level only; docs/re/_wip_tSYS2DETAIL2.md F0-F5, scripts tSYS2D2_rowartfit/paintptr/greyingk); D43-3 SUN-AS-OBJECT MEASURED + SUN STALK PORTED tSYS2-SUN 2026-12-05 (t338 capture column census x233..239 y230..330: the sun disc carries its OWN 1-px pal144 (211,255,8) dropline — 69 pure stalk px at x236 y248..322, neighbours x233..235/237..239 hold ONLY warm disc colours; stalk foot projects through the F9 camera law to plane (-0.13,-0.11) = THE DISC CENTRE -> the sun IS an object standing on the plane centre, stalk drawn UNDER the disc (first stalk px 10 px below core row 237.4); port fix ui.cpp sun dropline fieldProject(0,0,0)->sun before the glow circles, pin sysview_sunstalk_wiring_tsys2sun mutation 2/2; THE ORBIT-PAIR HYPOTHESIS FOR PLANET FIELD POSITIONS IS REFUTED (probe6: (pair-star_xy) fits the vertical stalk bottoms with angle spread 247 deg at EVERY save of the t338 bank, no single yaw; scale 0.00594+-0.0006); the stride-39 pool ds:0x16147 (count ds:0x177d3=58, FUN_00028fc0 loop-2 kind-1 LINE items) = STAR-LANE RECORDS — 58/58 endpoints resolve to star-record addresses (record base = name-0x1c; rec0 = Vega<->Icarus, Icarus lanes also Pulveran/Willy), cached endpoint floats at +8/+0x14 are EXACT NEGATIONS in a ±1845 space (NOT the strategic ±440 space) — the lane ENDPOINT law + the ds:0x89324 mask gate (read 0x00 in 56.sav, writer 0x21aa6 dl=1<<(race|0xff)) = D43 item 4's own measurement; the per-planet FIELD position law stays an OPEN SEAM (port golden-angle spiral stays, named); docs/re/_wip_tSYS2SUN.md F1-F6 + scripts tSYS2sun_probe1..9) — row stays OPEN on S1 device faces + My^Items emblem glyph + ship-detail k11 witness + the detail-row GREY-ROW RENDERED appearance (grey LAW closed tSYS2-DETAIL-2 — tinted sprite + "(depleted)" string + no select bar — but no grey row exists in any banked save/capture, so the rendered look stays a named seam) + per-planet field-position law + star-lane work IN PROGRESS (D43-4, 2026-12-05: lane ENDPOINT law CLOSED - drawer FUN_000284bc kind-1 arm 0x285fa projects the endpoint STAR records' own xyz at [lane+0]+8/[lane+4]+8, NOT the cached +-1845 floats (58/58 negation-pairs, unused by the draw path); mask gate 0x2914e reads rec+0x20 & viewer mask at DATA-seg 0x6774 (image 0x89324 double-offset trap; 56.sav mask 0x01 admits 49/58 lanes incl all 3 Icarus lanes); lane COLOUR law read exact 0x29bb0..0x29c95 (depth band c from (depthA+depthB)*ds:0xfd4; mode [wnd+0x58a] init 0 @0x26e03, key-toggle 0/-1 @0x27b29: mode -1 & w21!=0 -> race ramp 0x10+4*T18, mode -1 & w21==0 -> 0x30+c, mode 0 -> 0x68+c, mode 0 & BYTE[lane+0x23]&1 -> RED 0x70+(c>>1)); red-flag writer 0x247f7 (ship-in-lane fn 0x2446c sets +0x23|=1 + starA/B+0x18|=1; SEAM G3 CLOSED AS NONEXISTENT tSYS2LANES-5 2026-12-10: exhaustive 32-bit byte sweep (scripts/tSYS2LANES5_bytesweep.py, mod=01 disp8+SIB+disp32, overlapping word/dword displacements 0x20..0x23) finds NO clear of bit0 anywhere in code [0x14bb0,0x82bb0) — and the F4 activity semantic is REFUTED by census (scripts/tSYS2LANES5_census2.py, 33 campaign banks turns 1086..1255 + tutorial bank t645): bit0 set on EXACTLY lanes with index >= star-count WORD ds:0x16145 (=50 campaign / 56-lane tutorial flags 50..55), zero transitions across 170 turns — an INDEX-STRUCTURAL flag (tail entries of the lane array), not a transit flag; the t338 eight-cluster red-ramp pixel census matches the eight flagged lanes; the 0x2525e turn-advance loop clears the WORD at lane+0x21 = bytes +0x21/+0x22 only (little-endian), NOT +0x23 — that is the +0x21 visibility clear site; tail-lane identity SEAM G3b CLOSED AT MEASUREMENT tSYS2LANES-6 2026-12-10: the tail lanes are the INTER-CLUSTER CONNECTOR EDGES appended by the map-build group pass — static law: map build 0x234a4 (caller 0x22714) memsets the lane pool 0x168c = 148x0x27 bytes and zeroes count DS+0x177d3, the generator 0x23e00 appends per-cluster lanes, then the group-connection pass 0x2446c (single caller 0x23513 in the same build loop) calls find-or-create 0x21ad8 -> allocator 0x24834 (append at count*0x27, 148-cap guard cmp 0x94, adjacency-matrix guard [game+0x32ddb+ia*100+ib] so NO duplicate edge is ever created) and sets `or byte [lane+0x23],1` at 0x247f7 on every lane IT creates (creation-provenance bit, never cleared — tSYS2LANES-5 sweep); the earlier 'no disp32 writer of ds:0x177d3' was an absolute-scan artifact — writers use [ebp+0x49c3], ebp=game base DS+0x12e10 (0x234bf zero, 0x248b4 append-inc, 0x26176 save-LOAD restores count+records); MEASURED (scripts/tSYS2LANES6_conn.py): t338 head graph 50 lanes = 7 components/47 stars, tail 8 lanes 0/8 redundant (each joins two different components), head+tail = exactly 1 component; tutorial bank-t273 41.sav: 6 components + 6 tail edges 0/6 redundant -> 1 component; the flag == 'added to merge star groups into one connected galaxy' across two independent maps; G3c CLOSED same task: the 5 unresolved endpoints are EMPTY star-array slots -1/-2 below index 0 (all-zero records; key law corrected to name_addr = endpoint_ptr - 0x1c, the tSYS2LANES5_census2 key mismatched by 2H; phantom set identical in all 34 banks: campaign lanes 0A/25B/41B->slot -2, 1A/34B->slot -1, tutorial 0A->-2,1A->-1; NOT tail-lane related — all tail endpoints resolve to named stars); lane+0x20 mask NOT flag-related (same value families flagged vs unflagged, allocator zeroes it at 0x248ab, visibility writer 0x273b6 sets it per viewer); docs/re/_wip_tSYS2LANES6.md F1-F7; SEAM L1 CLOSED AT MEASUREMENT + PORTED tSYS2LANES-7 2026-12-10 (the flag is modelled: game::Lane::connector set by a union-find merge pass appended LAST in the port's lane build, mirroring the vendor's generator-then-group-pass order, connectors form the array tail like the 34-bank census; MEASURED the two lane-depth constants t399 left [unverified] from banked saves 50-54.sav under the pointer law: ds:0xfd4 = f32 0.5 (u32 0x3f000000, so lane depth item+0xd = (zA+zB)*0.5 = the endpoint MIDPOINT) and ds:0x105e = f32 -1500.0 (0xc4bb8000, the camera-centring bias) — with the 0x29bd5 ladder re-read from work/r331_disasm.txt (cmp/jle pairs so d==220 -> band 1 and d==0 -> band 4; ecx pre-set 7 at 0x29bca so d<=-220 -> 7); PORTED the cosmos lane colour law 0x29c2f..0x29c92 (mode 0: idx = 0x68+c blue ramp, 0x29c81 connector override idx = 0x70+(c>>1) RED ramp; game.pal MEASURED 0x68..0x6f = (0,5,20)..(37,53,63), 0x70..0x73 = (18,0,0)/(24,0,0)/(30,0,0)/(35,0,0)) replacing the flat kLane(120,120,120) port default — WITNESS scratchpad/galaxymap-original.png carries a pure pal-0x70 lane line x224..269 y70..74 (17 px) and grey 120 only at chrome edges (5 px), so the ramp family is the vendor look, not the grey; the hover 'Red Link' overwrite 0x1dd33/0x1dd45 and the lanes.shp record selector lane+0x23&3 (0x1d612, 56.sav census {0:50,1:8}) both now key off the flag; pins test_laneconn_tsys2lanes7 x3 (merge-set/tail/no-dup/completion/mean-degree over 25 seeds, the band ladder at every threshold, the hover arms + ui.cpp wiring), MUTATION-CAUGHT 4/4 (flag never set; ramp ignores flag; hover always 'Star Lane'; ladder 220 off-by-one), suite 898/0; COLLATERAL: the vendor-shaped topology (clusters + bridges) makes the control-victory flood branch-prunable again — test_control_t291's seed 2026 now floods V=11 behind a bridge-adjacent hostile home (was seed-insensitive under the old spanning-tree-first build because it had NO bridges), 12-seed sweep V=11/33/51/50/56/55/58/52/16/54/52/48, test moved to seed 2 (V=51) with the wiring pin unchanged; docs/re/_wip_tSYS2LANES7.md F1-F4; NAMED residue: the vendor's per-star lane-cap table 0x88f76/0x63c6 is not ported (connectors bypass the per-type degree cap), and the vendor's -1500 depth bias vs the port's kStandoff=1760 is a camera-offset mapping, not a law); MEASURED 56.sav w21=1 22/58, b23=1 8/58, race0 colourIdx=0 green ramp - NO race ramp contains pal144, so the t338 yellow streaks (564 px pure pal144) are NOT the 0x29bb0 lane renderer; line-drawer 0x5bf71 caller survey (10 sites): the 0x1a5xx/0x1b3xx/0x1e3xx family passes colour from item fields +0x27/0x29/0x2b = stalk-family painter; seam G1 CLOSED BY MEASUREMENT 2026-12-05 round 2: THE STREAKS ARE SYSTEM-VIEW tQ11-NEBULA-2 2026-12-23 RIG MEASUREMENTS (docs/re/_wip_tQ11NEBULA2.md F1-F8, scripts/tQ11NEB2_session.py + tQ11NEB2_records.py): SYSTEM-VIEW ENTRY on the dbg rig achieved (fleet-list scroll word win+0x8cd read directly at a break + gutter clicks -> row 13 state-4 click (200,415) -> dispatch 0x51ff6 SET-STATE 16; the hover-warp re-fire route is DEAD 3 attempts 0 fires); ENTRY CAMERA MEASURED win+0x4e46 det 1.0 = YAW 32.0000 DEG EXACT + PITCH asin(m21)=atan(1/3)=18.4349 deg, m01 exactly 0 — the FIRST non-identity camera ever witnessed, so a banked save's identity matrix is a NEVER-ENTERED window shell and BG2-B's 'yaw unrecoverable from saves' is REFINED (saves cannot show a used camera, not merely a rotated one); YAW TRIGGER CLOSED STATICALLY = BATROTLEFT/BATROTRIGHT windows.txt msg 50/51 -> hold byte win+0x4f2f bits0/1 -> pump msg 0x3a..0x4b arm 0x1b513 -> 0x1ca00 rotates win+0x4e46 in place (BATZOOMIN/OUT 54/55 = bits2/3 -> 0x1ce68 +-10), NOT a keypress (the 'F7 yaw' in older prose was a FINDING label, D46 TRIGGER now cited); D44 PLANET FIELD-POSITION LAW CLOSED AT RENDER LEVEL AT MEASUREMENT tQ11-NEBULA-3 2026-12-23 (docs/re/_wip_tQ11NEBULA3.md F1-CORRECTION/F2/F3 — the tQ11-NEBULA-2 NEGATIVE below it was an OFFSET ERROR, kept for the trail: F1 read the item projected words at +0x29/+0x2b; the painter stores x WORD [item+0x27] (0x1c571), y WORD [item+0x29] (0x1c57c), depth FLOAT [item+0x2f] (0x1c587)). THE LAW: the planet's painted field position is the PLANET RECORD'S OWN world triple fed RAW (no star-subtract — the camera target subtracted at 0x1c43d is the viewed star at the system origin, witnessed: the star item projects at EXACTLY the pinhole centre 229,232 with depth EXACTLY win+0x4f1a) through the view matrix win+0x4e46 (0x53324) and the pinhole 0x53374 (f=win+0x4e6e, centres win+0x4f20>>16 X / win+0x4f22>>16 Y, depth out = z + win+0x4f1a); the triple member is SELECTED by BIT 0 of the item flags byte item+0x33 (0x1c607 `and al,0x1`: SET -> rec+0x08 triple 0x1c613, CLEAR -> rec+0x14 triple 0x1c63c — the two members are exact negations, the bit picks the sign; NOT bit 0x10 as NEBULA-2 F1 claimed, the 0x10 test at 0x1c37a is a different branch). WITNESS (same paint instant, banked W3 items + W4 window dump tP9SHIPGONE-20261222-145312 + autosave 46.sav B=0x1bf4d8): rec 0x258195 via +0x08 arm -> pred (96.85,376.84) depth 7731.968 vs painted (98,377) depth 7731.97; rec 0x2589f6 via +0x14 arm -> pred (335.03,64.38) depth 8219.714 vs painted (335,65) depth 8219.71 — sub-pixel on both, depth exact to printed digits, the residual is the two-stop dump skew. OPEN RESIDUE: the POPULATION law (what writes the planet record's +0x08/+0x14 pair and sets flags33 bit0) and the kind-2 SHIP arm — THE +0x9e MISSED-ALL-13 NEGATIVE IS ITSELF REFUTED (tQ11-SHIPARM 2026-12-23, docs/re/_wip_tQ11BODYLIFT.md W2: the miss was the +0x88 linear->blob addressing error, the arm FITS 13/13 with depth exact) and the cache-vs-authoritative question is CLOSED AT MEASUREMENT tQ11-SHIPARM-1 (docs/re/_wip_tQ11SHIPARM.md W1/W1b, instruments scripts/tQ11SHIPARM_cache.py + tQ11SHIPARM_savelegs.py + tQ11SHIPARM_place.py): rec+0x9e/+0xa2/+0xa6 is the AUTHORITATIVE world-frame position, NOT a painter cache — (i) runtime-byte census: 36 record writers of the triple in obj0 code, ZERO inside the paint region [0x1a000,0x1f000), while the paint region READS it 7x (0x1a00f/0x1a017/0x1a020 copy the triple to window scratch [edi+0x4f8c] then 0x1a039 add ebx,0x9e -> call 0x17694 which walks the stride-0x35 item array matching [eax+1]==rec ptr; 0x1c6a9/0x1c6b6/0x1c6c3 stage [[esi+1]]+0x9e.. into the projection scratch [esp+0xb8/c0]); (ii) all 13 banked kind-2 ship triples are exact multiples of 32 on x, y AND z (the S68 quantizer stamp) — a view-space cache cannot be world-32-aligned; (iii) the yaw-32 scratch capture's post-paint save is byte-identical to the never-painted live save at the same turn (26/26 slots, state+triple). The ARRIVAL placement law is also read off runtime bytes (FUN_00021f58 tail 0x21f77..0x2202f): on state 5->4 the triple := lane endpoint ([lane+0x08] if edi==[lane], else [lane+0x14]) + (LCG%200 on X, [0x242aee] = -200.0 on Y, LCG%200 on Z) through the quantizer 0x49aa8; the 13 witnesses sit outside that band because they have been WALKING since arrival (0x4a89c/0x4a8af). PORTED tQ11-SHIPARM-PORT 2026-12-23 (docs/re/_wip_tQ11SHIPARMPORT.md W0-W5): ShipInTransit now CARRIES the triple (posX/posY/posZ, the +0x9e analog; save v3), systemShipObjects projects it through the pinned field affine with y consumed as Yw DIRECTLY (z-arg (0.125*zoom - y)/160; W0 fit: 3 witness ships screen <=1px, depth EXACT 0.00 at the capture camera zs = record/7453.4917), the golden-angle scatter sysShipLayout + kSysShipRadiusMin/Max/LiftRatio are DELETED (lift/r NOT constant 1.262..1.777 across the 13 — W1), the arrival seed 0x21f58 tail is ported on an isolated shipPosLcg_ stream (x,z = snap(LCG%200) in {0..192} NON-NEGATIVE (the idiv dividend (state>>16)&0x7fff is non-negative — sar fills 0), y = q(-200) = -192 EXACT, S68 ties-away; endpoint-frame residue W4(a): seeded at the star origin), pins shipfield_triple_witness_pin_tq11shiparmport + shipfield_arrival_seed_band_tq11shiparmport (suite 1111/0); RESIDUES W4: the lane-endpoint triple's frame is UNMEASURED (lane pool read at ds:0x16147 with the obj1 mapping gave count 641 != 58 — resolve lane records via each star's name+0x10 sub-struct next time, NOT a flat stride walk) and the aggregate model has NO in-system walk so seeded ships HOLD at the seed (per-ship walk = OQ-019). The 0x7414 kind jump table is NOT flat-decodable from the payload (no 8-dword code-range table exists in the file; arms identified by disasm reachability + the fit instead — do not re-try); port change (golden-angle spiral -> record triple) is a SEPARATE task. [SUPERSEDED NEGATIVE, kept as the trail: the kind-3 planet records' +0x08/+0x14 mirrored triple does NOT reproduce the painter's outputs — WRONG, offset error above]; BG2-C pair INVALID (view rotated between shots; dbg SM D:0xffffffff read back 0x0 — use D:-1) so the gate stays a named seam with a valid protocol written; row STAYS OPEN. [tQ11-YAWTRIG 2026-12-24: the yaw-hold TRIGGER->PREDICATE chain CLOSED statically + gate state MEASURED (docs/re/_wip_tQ11YAWTRIG.md F1-F8, ships.md S78): INT33 left-edge sets [ds:0x484dc]=-1 -> pump 0x54981 gate -> fn_0x56b5c msg-4 broadcast gate [w+0x35]!=0 (0x56c1a) -> generic widget msg-4 arm fn_0x30e0e rect-test -> 0x30ecb fn_0x56ca4 targeted post of [w+0x45]=50 to parent slot -> BatModeWnd 0x1b3cc TOGGLES win+0x4f2f bit0 PER PRESS (toggle, not hold; msg 51 bit1 0x1b417). S58(3a) child-skip law INVERTED at bytes 0x56c3a..0x56c49 (msg>2 DELIVERS to children; [w+0x35] is the real gate); msg 0xe is the child-reaching activator (gate exemption 0x56c2f + arm 0x30dbb sets [w+0x35]=-1), posted to the whole new group at group-open 0x5548c, msg 2 deactivates at close. MEASURED save 49.sav: live BATROTLEFT record lin 0xfe5b80 [rec+0x45]=50 [rec+0x63]=0x3f vtable slot2=/fn_0x336b4 CONFIRMED, [rec+0x35]=0 INACTIVE (a SYSTEMS sitting) -> the NEBULA-4 rig clicks hit the 0x56c1a skip, not a wrong rect. NOTATION TRAP: ctor [w+0xa7]=0x5c40 is a CLASS INDEX (live vptr 0x247cb8), not a file-offset vtable. YAW RATE still UNMEASURED (rig recipe now stated: active bat group + single press in (479,403)-(493,433), bank win+0x4e46 per pump pass) — row stays open on rate. [tQ11-PLANETPOS-VERIFY 2026-12-23: the NEBULA-3 witness recs 0x258195/0x2589f6 were a KIND MISLABEL (stride-39 mirrored triples = lane stubs, tSYS2LANES); the REAL kind-1 planet records (stride 123, name +0x24, x@+0x00 z@+0x08 y=0) REPRODUCE the W3 painter words 3/3 with depth EXACT (docs/re/_wip_tQ11PLANETPOS.md W1/W5) — render law CLOSED (record triple through the field camera at camera height, port form verified == obs+(7,7)); POPULATION generator still TRIGGER: UNKNOWN (census 50 systems/145 planets, radius monotone, gap 1.957..2.200 cells/system — port synthesises from its own seed, named seam); port task queued as NEXT.] [tP10-LANE-FRAME 2026-12-24: seam G2's AXIS half is MEASURED — the
system-view height axis is the star/lane triple's y, not its z (stub plane
fractions under the y-height reading match the probe5/F15 solved streaks
0.871/0.952 with 0/58 stubs below 0.3, while the z-height reading gives 6/58
below 0.3 and NO candidate for the right streak; docs/re/_wip_tP10LANEFRAME.md
F1; consistent with planet rec y==0-on-plane tQ11-PLANETPOS and ship y-as-Yw
depth-exact tQ11-SHIPARM-1). AND THE PLAYTEST-10 SUN-OVERLAY FAULT (system
items a/c: 'sun art superimposed over red link art', 'a star lane right in
the middle of the system on the x and y axes') IS A PORT DATA-LAYER ARTIFACT,
CLOSED AT MEASUREMENT + FIXED: the vendor star triple lies EXACTLY on the
shell SPHERE (|v| == shell radius 50/50 stars of 56.sav, max dev 4.87e-05,
scripts/tP10LANE_stubframe.py) while the port placed xy at full shell radius
with an INDEPENDENT uniform z (cylinder) — 9.5% of cylinder-law lanes have
plane fraction < 0.322 (below the vendor's measured 58/58 floor) vs 5.2%
under the sphere law, and the near-vertical tail (pf<0.11, dropline through
the sun column) drops 3.09% -> 0.62% (F5 census, 75k Monte-Carlo lanes +
11285 real port lanes). PORT: mapgen star placement = r*unit-vector (z keeps
the same splitmix64 draw, xy radius = sqrt(r^2-z^2); rng_ stream untouched,
gate 3l byte-identity intact); pins updated to the 3D-radius shell law
(test_mapgen 3D shell + density ladder 3D classification, cam3d_t399 |z|
bound; control_end_to_end_flood_wins_t291 seed 1 V 60->23 under the new
topology, pin moved to seed 7 V=60, re-swept
rewrite/tests/probe_t291seed_tP10.cpp); suite 1115/0, gate green. LIVE
WITNESS scripts/tP10LANE_witness.sh (seed 5): sun stalk x236 rows 252..322
zero overlap with the disc rows 141..241, lane droplines off-axis x181/x266,
the t728 fault (pal114 px x227 y207..215 under the disc) does not reproduce.
HONEST LIMITS: (i) the fix is DATA-LAW — EXISTING saves carry the old
cylinder star triples (camsave stores st.z), so the playtester's day-1254
save keeps its fault until re-created; (ii) the sun disc's own size seam CLOSED + PORTED
tP10-SUNSIZE 2026-12-26 (docs/re/_wip_tP10SUNSIZE.md F1-F7: the vendor field
sun is suns.shp rec [star sunType] blitted at the field sprite scale 0.25 —
measured warm extent 18x19 px on the t338 capture vs rec 12's 76x77 content
(x0.25 = 19x19); the port's flat 12-px glow rings are REPLACED by the sprite
blit (same statusSunSelector the header disc uses), hover hit-shape follows
the drawn sprite bbox, fallback r9 disc only when suns.shp is absent; live
witness tP10SUNSIZE_witness.sh: 50 distinct colours in the port's sun
neighbourhood (fallback draws 3), warm bbox 23x23 for rec 8's 107x107 content;
residual named in F7: the vendor blitter's sub-pixel dither PHASE is
unrecovered — offline resample models fit even the byte-verified header-disc
case only 26.4%, so pixel identity is NOT claimed, size/record/placement is);
(iii) the
F3 vendor dropline gate (no line when stub |p| >= R/2 = win+0x4f2a*ds:0x49e,
ds:0x49e MEASURED 0.5 from 56.sav DS pool, R/2 = 2223.37 units = 13.9 cells)
is INERT at the port's fixed kLaneStubCells=13 (2080 units) — documented,
not ported; the SCALE half of seam G2 stays open.
  [tQ11-PLANETPOS PORTED + POPULATION LAW CLOSED AT MEASUREMENT 2026-12-23
  (docs/re/_wip_tQ11PLANETPOS.md W6/W7/W7b/W8; census
  scripts/tQ11PLANETPOS_poolcensus.py, 332 saves / 17390 systems / 50290 planet
  records). THE POPULATION LAW IS NOT A GENERATOR, IT IS A LOOKUP TABLE: for
  each (family, planet-count) cell the ENTIRE 332-save corpus contains exactly
  THREE distinct (radius, azimuth) sequences, and ONE GAME uses ONE of the
  three for every system of every family. FAMILY = first-planet radius, exactly
  three values 544.0/672.0/896.0 (18.69/51.90/29.42 % of 1081 systems over 21
  fingerprint-distinct games); RADIUS depends on (family,count) only (spread
  across the three sets <= 0.058 units = 0.0004 field cells); AZIMUTH carries
  the set difference; set A is equiangular (n=4 gaps exactly {90,90,90,90}),
  sets B/C irregular, all carried verbatim. Radius strictly increases with
  orbit index in 17390/17390 systems (the earlier "2 inversions" was an
  unpack bug: struct.unpack_from('<ff',rec,0) reads +0x00/+0x04, and +0x04 is
  the float's zero padding — it collapsed every azimuth to 0/180; corrected in
  the census script). THE SET IS CHOSEN AT GAME CREATION AND IS NOT A FUNCTION
  OF THE STAR-NAME/COUNT SEED (W7b: capture dirs sharing one galaxy fingerprint
  use different sets; within one dir the set never changes across its 20
  saves). STILL TRIGGER: UNKNOWN — WHICH of the three sets a game gets, and
  what makes a system 544 vs 672 vs 896; the corpus is re-saves of a handful of
  games so it cannot estimate those weights, and the port draws both uniformly
  / over the measured family mix from its own seed (named seam, not vendor
  law). PORTED: kPlanetFieldRadiiUnits/kPlanetFieldAzimuthDeg in
  rewrite/src/game/mapgen.h (generated from work/r1/tQ11_layout_table.json),
  Planet::fx/fz filled from the table in generate(), and
  ui/sysview.cpp systemOrbits() projects (fx/160, fz/160) through the field
  camera instead of the golden-angle spiral — orbitAngle/orbitRadius are now
  DEAD for planets (kGoldenAngle stays live for SHIP placement, which has no
  position datum). Pins rewrite/tests/test_planetlayout_tq11planetpos.cpp
  (5 tests: table-is-the-measured-table, positions-come-only-from-the-table +
  one-set-per-galaxy, golden-angle-spiral-gone, determinism, projects-inside-
  BatModeWnd), suite 1108/0. BODY LIFT CONTRADICTION CLOSED AT MEASUREMENT
  tQ11-BODYLIFT 2026-12-23 (docs/re/_wip_tQ11BODYLIFT.md W0/W1, instrument
  scripts/tQ11BODYLIFT_rows.py): CAMERA HEIGHT WINS, tSYSZOOM F7's fixed
  kBodyLiftCells=2.5 IS REFUTED for planets. The three kind-1 items of the
  banked tP9SHIPGONE W3 paint dump (work/r1/tP9SHIPGONE-20261222-145312,
  items 3/4/5 = Atropos I/II/III, WORD y @item+0x29, depth FLOAT @+0x2f,
  record ptr @+1 -> save blob linear+0x88, stride-123 record x@+0x00 z@+0x08
  name@+0x24) draw at rows 216/258/234; the CAMERA-HEIGHT projection of their
  own record triples gives 215/258/234 (<=1 px, subpixel floor) AND the depth
  word is exact on all three (8012.57/6726.38/7398.75), which is what makes
  the row a discriminator rather than a mis-read record; the 2.5-cell lift
  gives 257/307/279 = 41..49 px off. F7's premise was a category error twice
  over: (i) row 239 is the camera-height row ONLY at the world origin (F5's own
  sun result), so "284 is 45 px below 239" measured DEPTH not height — Atropos
  I draws 23 px ABOVE 239; (ii) its (287,284) witness is the port's own retired
  fit-gauge click coordinate (test_sysfield_tsysscr2.cpp:99-103,
  _wip_tSYSSCR2.md:225), never a vendor row. ACTIONS LANDED: kBodyLiftCells
  DELETED from ui/sysview.h (no src/ consumer remained); F7 amended in place
  with the refutation + why (arms (a)/(c) and the sun's law-(b) assignment
  untouched — lane stubs really are zoom-free, 0x1c607); pin
  test_planetlayout_tq11planetpos.cpp P6 pins the camera-height rows AND a
  >25 px minimum miss for the 2.5-cell lift so it cannot be quietly restored;
  test_sysfield_tsysscr2 re-pinned (284,285)->(285,239) camera-height row,
  test_sysdepth_tp9sysdepth1 + test_syszoomlaw_t631syszoom re-pointed at
  sysSunHeightCells / a plane point (the latter's Y=0 probe was itself a latent
  bug — a Y=0 point is zoom-INVARIANT per F2, so its b.y<a.y check could never
  have held; now Y=3). Suite 1109/0. INSTRUMENT TRAP worth keeping: the
  stride-123 planet table stores names as "Name I\0" then BARE "II\0"/"III\0"
  continuations, so anchoring the table on the longest regex name-chain starts
  6 records EARLY (0x26d103 = Vega I's NAME field, not its record base) and
  mis-keys every row; anchor on name@rec+0x24 AND a finite rec+0x00 triple
  (145/145 records, 20/20 capture saves). Row STAYS OPEN on the pre-existing
  residues above (planet POPULATION generator TRIGGER: UNKNOWN, BG2-B/C, the
  grey-row rendered appearance, ship-detail k11 witness, S1 device faces).]
LANE LINES — producer 0x1d60c builds kind-3 items straight from the lane
pointer table (ds:0x43504+0x2c, 8-byte endpoint-pair records, xyz at +8: the
same endpoint-star law as the cosmos drawer), frame updater fn 0x1bfa4
projects BOTH endpoint stars (0x53324/0x53374 -> item +0x25/+0x27 first end,
+0x29/+0x2b second end when [item+0x23]!=0, 0x1c571/0x1c57c/0x1c85a) and sets
item+0x1f by the depth test (source z vs cam-z plane [esp+0x108]: >= ->
0xffffffff else 0, 0x1c9a7..0x1c9e8), renderer fn 0x1a4f8 draws EVERY item a
1-px line in 0x90=pal144 when +0x1f!=0 else 0x72=pal114 (0x1a52f..0x1a56d);
the lane flag word (lane+0x23 bits0-1) reaches the config-982 named-colour
table (wnd+0x19c6, resolved by fn 0x1fe20 palette-name strcmp) into item+5/7
which gates sprite/label ONLY — the renderer never feeds item+5 to the line
colour, so NO RED PATH EXISTS in the system-view family: red enemy links are
cosmos-map (0x29bb0) only; docs/re/_wip_tSYS2LANES.md F8-F12,
scripts tSYS2lanes_probe1..3); D43-4 ROUND 3 PORTED 2026-12-06 (tSYS2-LANES-P:
the round-2 "lane lines between endpoint stars" premise is SUPERSEDED BY
MEASUREMENT — the kind-3 updater arm 0x1c607 reads the lane record's OWN
CACHED TRIPLE (+8/+c/+10 iff lane+0 == current star, slot bit set at 0x1d662;
else +0x14/18/1c) — probe4: that triple IS unit(B-A)*(25/22*|B-A|+2000),
parallel 58/58 cos=1.00000 lstsq-resid 2e-4 — and 0x1c7b4 draws the line from
the projected stub to (stub.x, PLANE, stub.z): a VERTICAL DROPLINE to the
camera plane, colour pal144 iff stub.y-plane >= 0 (0x1c9a7) else pal114
(0x1a525/0x1a531); probe5 inverts the two t338 streaks through the F9 camera
as droplines: feet (-7.13,10.14)/(11.33,7.44) cells, heights +7.10/+4.34
ABOVE the plane (both pal144 — matches the all-pal144 streak census; zero
pal114 px in the field), top-end fit err 2.98/3.29 px. PORT:
systemLaneDrops (ui/sysview.cpp) draws per visible lane (laneVisibleTo = the
F3 mask gate) a dropline stub->plane-foot, stub = lane direction at
kLaneStubCells=13 (probe5 solved radii 12.58/13.55), pal144/pal114 by the
height test, drawn BEFORE the sun/stalk pass; pins
sysview_lanes_law_tsys2lanesp + sysview_lanes_wiring_tsys2lanesp, mutation
3/3 CAUGHT (drop z-component, drop visibility gate, paint-order swap), suite
784/0. OPEN SEAMS G2 (the strategic->field scale/axis map: probe6 refutes any
single rotation+uniform scale into the F9 camera, spread 2.64 — port uses
fixed 13-cell radius + strategic-z->height, NAMED not hidden) and G3b (WHAT the
structurally-flagged tail lanes index>=star-count ARE; G3-the-clear-site CLOSED
AS NONEXISTENT tSYS2LANES-5, see above) and G4 (msg-0x326 terminal handler =
vtable slot 2 of the lane child object, helper 0x56ca4 measured tSYS2LANES-5,
needs a live system-view RAM capture) — row stays OPEN); D43-5 SYSTEM ROTATE/ZOOM
HOLD LAW CLOSED + PORTED tSYS2-ROTATE 2026-12-06 (the dials were ported with
the COSMOS dialLatch toggle law — WRONG WINDOW. BatModeWnd msg 50/51/54/55
handler 0x1b3ab is a HOLD state machine on dword wnd+0x4f2f (bit0 rot-active,
bit1 rot-dir, bit2 zoom-active, bit3 zoom-dir; init 0 @0x1b05d): press table
0x1b3c7..0x1b4e1 verbatim — same-direction press-while-active clears ONLY the
ACTIVE bit (0x1b3e1 and cl,0xfd / 0x1b42c and dh,0xfe / 0x1b478 and ah,0xf7 /
0x1b4bc and cl,0xfb — the dir bit PERSISTS, so a re-press of the other button
after a stop resumes the STOPPED direction), opposite-direction press FLIPS
the dir bit (motion continues), idle press sets act|dir; the interval-0 pump
msg 58 (registered at window init 0x1b041) applies ONE STEP PER PASS at
0x1b513 while the bits are set — spin edx = bit1?+2:-2 iff bit0 (fn 0x1ca00
fild x ds:0x9f108 speed scalar init 1.0 @0x3580f -> yaw add 0x206a0), zoom
edx = bit3?+10:-10 iff bit2 clamped +-50 (f32 ds:0x4e0/0x4e4) x 0.01 (ds:0x4e8)
x speed -> factor 1+-0.1 on the CAMERA-TO-PLANE DISTANCE scalar wnd+0x4f16
(the same field the tSYS2-LANES plane law reads; bigger = farther -> the
port's screen-scale zs takes 1/factor; NOT the cosmos kZoomStep 1.25); the
press tail 0x1b4e6 arms a ONE-SHOT release msg 59 through deferred queue
0x5669c whose handler 0x1b578 does state &= ~mask UNCONDITIONALLY (mask 3
rotate / 0xc zoom) -> motion STOPS on button release; a RIGHT-button press
does NOT arm the release (cmp [esp+0x10],4) = the continuous mode help.txt
batspin documents verbatim. Port: sysHoldPress/sysHoldRelease/sysHoldSpinDir/
sysHoldZoomFactor in ui/sysview.h wired at ui.cpp press/release/pump legs
(sysHold mirrors wnd+0x4f2f, sysHoldBtn the armed axis mask); pins
test_sysviewhold_tsys2rotate P1-P4 (press table verbatim incl. the
dir-bit-persists stop, release mask law, pump decoders incl. speed scaling,
live wiring grep incl. the old sysLatch names GONE), suite 788/0; law doc
docs/re/_wip_tSYS2ROTATE.md F1-F5; SEAMS: spin-sign->screen mapping rides the
unmeasured systemCam convention (G2, port preserves its own mapping), zoom
clamp bounds wnd+0x4f1a/0x4e6e runtime-computed (named), game-speed scalar
unmodelled); D43-6 DECORATIVE BACKGROUND ART CLOSED AT MEASUREMENT + PORTED
tSYS2-BG 2026-12-06 (the background IS THE GALAXY'S OTHER STARS drawn as
cos_star.shp dots, NOT a nebula bitmap: state-16 frame painter 0x1d85d calls
fn 0x1e698 as LAYER 3 (after fill, before object lists); iterates ALL T
stars (0x1e7e8) with the all-zero cull 0x53018 removing the viewpoint star
(probe2: 250/250 viewpoints cull exactly 1); rotates (star-current) by the
camera 3x3 0x530b4 and projects via 0x53374 WITHOUT the object pass's camera
subtract 0x53324 -> both screen axes are PURE RATIOS: ROTATES WITH YAW,
NEVER ZOOMS (grep-proof: fn body reads yaw pair 0x4f20/0x4f22, ZERO reads of
zoom scalars 0x4f16/0x4f1a); sprite = 4*star-type + class (0x1e97b/0x1e786;
star-block WORD+0 = type, census 0..12 over 5 saves x 50 stars), class
ladder on |rel| 220/440/660 (0x1e98a -440.0; census 2730/4970/3810/740 all
four live); sprite library cos_star.shp (windows.txt:208 STAR_SHAPES; 55
recs, first 52 = 13 types x 4 classes: 4x4/2x2/dims-zero = the t200 law
already shipped for the new-game preview); NO visibility gate (F12: iterates
all T, known or not). PORT systemBackground (ui/sysview.{h,cpp}) wired after
the field fill before the grid (vendor layer order), cos_star.shp blit
4*type+class with tint fallback; gauge seam BG-2 (vendor focal [win+0x4e6e]
has NO writer in the image, so probe4's "ZERO hits in 20 state-16 saves" was
the only route to it - THAT SCAN WAS BUGGED: tSYS2BG2_nebwin.py:124 indexed its
u32 candidate view as a byte view (base = int(c)-CAP_OFF instead of 4*c), so it
read the wrong bytes and mistook zeros for absence. CORRECTED tSYSVIEWBANK-1
2026-12-11: the BatModeWnd window object IS resident at ds 0xd9a89c in 786/786
readable saves over 403 dirs (magic 0x12345678 at +0, class-name string
"BatModeWnd" at +0x20, cap 0x80 at +0x1d2e, gate 0xffffffff at +0x504a) and
THE FOCAL IS MEASURED THERE: [win+0x4e6e] = 726.2952270507812 in 639 saves
(0.0 in the 147 whose view was never initialised, all of which also carry the
round default yaw 0xe50000 = 229.0000). The value is a GAME-FILE CONSTANT, not
a runtime computation: float bits 0x443592e5 occur 14x in game/ascend02.cob
(0x529de, 0x54400, 0x5fed1, 0x618f3, 0x7c407, 0x7de29, 0x8ff0a, 0x9192c,
0xa3e3f, 0xa5861, 0xbb858, 0xbd27a, 0xc8d4b, 0xca76d), each inside the same
record whose float neighbours are 0.0, 1.0, 35.0, FOCAL, 1.0, 100000.0. The
RESIDUE that keeps this seam open: 726.2952/766.7 = 0.947300, and the port's
pinned F16 gauge (f = B*s0 = 15831.7*0.04843 = 766.7, principal row H+f*tan30
= 438.2) reproduces the PINNED VISIBLE BAND, so the two focals are different
quantities and the factor between them is UNMEASURED — the port keeps
f = B*s0 because the band pin depends on it; docs/re/_wip_tSYSVIEWBANK1.md
F1/F5/F6. NOTE [win+0x4f20]/[win+0x4f22] are NOT the camera yaw/elev (elev is
the constant 15204581 = 232.0035 in ALL 786 saves including never-opened ones,
far outside the pinned band -32.5..-0.65; yaw spans only 0.66 deg) — F7, do not
port them; seam BG-3 the
vendor axis map (G2) unmeasured, port uses its x,y=plane z=height map;
probe3 (t338 capture dot census) INCONCLUSIVE - the blobs were text
artifacts, so the capture-side corroboration of WHICH half-field shows
stays open. Pins bgstars_law/cull_law_tsys2bg (viewpoint-never-in-own-field,
window clip, 4*type+class ladder, zs-invariance = the D43-6 datum, yaw moves
the field, determinism); mutation depth-gate CAUGHT 7x, yaw-removal CAUGHT,
viewpoint-cull removal an honest EQUIVALENT mutant (zero vector fails the
depth gate anyway - documented in code); suite 790/0; law doc
docs/re/_wip_tSYS2BG.md F1-F16, probes scripts/tSYS2bg_probe1..4)
CLOSED BY MEASUREMENT (cited, pinned): the state-16 chrome backdrop IS
16battle.TMP rec0 (640x480; geometry EXACT vs the t338 capture at
frame/divider/console 10,090 px, palette bit-replication (v<<2)|(v>>4) EXACT
31 idx/21,389 px — docs/re/_wip_tSYSSCR1.md F3/F4/F5); ALL 17 console-face
SHAPEFRAME identities confirmed by exact-colour fit (k7 bbox (3,1)/k8 (2,1)
close the t410 "off-parity" — F9/F13); wide-row COMPOSITE k9-frame-under-
content 0.849/0.902 (F18); toggle well swap 242->80 ON (BUTTONSTATE 1, F9);
field BLACK + grid pal97 + stalks pal144 (F10/F13); header name pal19@(515,10)
+ class white@(515,19), class names static.txt 178..190 (F12/F15); object-mode
wide faces k7/k9 over the W/S/Z/I row (rect algebra F11); TWO-CLICK select
law (planet.txt info01) shipped. Witness scripts/tSYSSCR1_witness.sh 17/17
PASS on the live port render; pins in test_sysview_t410; suite 701/0.
STAYS OPEN (seams, honest): S1 device-mode faces k12..k15 (needs a
ship-selected vendor capture — the port has no ship model, t256c) + the
dynamic My^Items emblem glyph (composite residual); S2 header owner emblem —
CLOSED BY MEASUREMENT + PORTED tSYSSCR-10 2026-12-04 (the t4 "runtime fixups,
static census cannot close" premise was about the 0x28264 BLOB emblem path —
the HEADER emblem is a DIFFERENT path: fn 0x16420 tail 0x16672 -> 0x53dd8 ->
raceflag.shp rec T17[owner] translated blit at (615,10), fully readable
offline; docs/re/_wip_tSYSSCR10.md F1-F7); S2b header sun-disc draw law — CLOSED BY MEASUREMENT
tSYSSCR-7b + PORTED+PINNED tSYSSCR-7c 2026-12-02 (history: suns.shp native fit FAILED,
F16; tSYSSCR-3 census + tSYSSCR-4 NARROWING, docs/re/_wip_tSYSSCR4.md F0-F10):
the disc is MEASURED as a dithered radial ramp — 14x14 at x482..496 y15..28,
adjacent-index PAIRS from {82..87}/{113..119}/{228..233} + core 15/87 (F2).
The tSYSSCR-3 "record-at-scale REFUTED" claim is WEAKENED: its ramp-map model
was single-value-per-source-index, which caps any dithered sprite at ~50% (its
49.7% best IS that cap); a top-2-pair re-score (scripts/tSYSSCR4_sundither.py)
tops suns k12 s=0.18 pair 0.808/top1 0.541 nsrc 28 — suggestive, not closure.
The named glow-routine lead is REFUTED: call pair 0x2840f/0x28419 is the DIAL
ORIENTATION WRITER (radian factor [0x9f108], matrix [win+0x14e], world-Y/X
rotations 0x53584/0x53554 — the tNGS-named fn), NOT a sun lift (F0). No
windows.txt window covers the disc rect (F5); the paint fn's only table-capable
blit is the EMBLEM path (F8: slot word [lib+0x6fd44+4*(race+1)], lib ptr
[0x4846a+4*race], table 0x48c44 / installed 0x4a233 when slot==-1, blit
0x2837d via FUN_0005d5a1 which takes a TRANSLATION TABLE when flag bit0 set —
FUN_0005cf96 path; all slot/table globals are runtime fixups = ZERO in the
restored image, so a static census CANNOT close it). tSYSSCR-5 DEBUGGER-WITNESS
RUN (2026-12-01, docs/re/_wip_tSYSSCR5.md F5-F10) REFUTES the attribution:
7-leg armed session (control leg 0x28ec2 DAT_43504 writer FIRED 2x — view
entry + forced repaint via star re-click + dial keys; core=normal, BPLIST
verified, detector proven by raw-pty census) while ALL FIVE blit/paint legs
(0x2837d, 0x283cd, 0x26eda, 0x2cdcc, 0x26b8f-entry) stayed ZERO on both
attempts — the 0x26b34..0x28e6e blob IS live (ctrl hit is inside it) but its
blit branches are NOT taken on view entry/repaint; STATIC: zero direct
call/jmp into those sites, blob entered ONLY via pointer dispatch (60 absolute
pointers into it; entry 0x26b34 referenced from data-seg 0x88604 = live
0x247a54); the "256-byte table 0x48c44" is actually a 640x480 GIF87a image in
data-seg whose pixels at the disc rect are {248,251,252,253} NOT the disc ramp
(GIF check script scripts/tSYSSCR5_gifcheck.py); slot table
[0x6fd44+2i] is IDENTITY (save-state + live both). tSYSSCR-6 DISPATCHER
WITNESS RUN (2026-12-01, docs/re/_wip_tSYSSCR6.md F0-F7, scripts/
tSYSSCR6_session.py): EMPIRICAL msg->arm map for blob entry 0x26b34 — msg
0x3b pump -> arm3b 0x27a18 (15x, ret0 0x56cdd); view-entry PAINT MSG IS dx=8:
entry -> arm_lo 0x27dca -> dx==8 sub-block 0x2773e (FIRED every view-entry,
win=COSMOSWnd, screen diff 94712); ctrl 0x28ec2 msg=0x1 1x/entry. THE
DISPATCHER ANSWER IS NO: with painter 0x284bc, slot3 0x27e80, emblloop
0x28264, arm1a 0x271da, sub6/subc, tail 0x28bd8 ALL ARMED, 3 independent
view-entries fired ONLY sub8+ctrl — no in-blob blit runs under msg=paint, so
per the named lead the disc is NOT painted by this blob's painter/emblem
paths. The msg-8 sub-block calls ONLY 0x5bf71 (line prim), 0x55208 and tail
0x28bd8; tail 0x28bd8 (gate [win+0xd4]==-1, rect clip via [win+0xbb]) calls
ONLY out-of-blob primitives 0x5a1e4 x2 + 0x2fb38 x2 — NEXT LEAD (named):
disassemble 0x5a1e4/0x2fb38 and witness them at view entry; if the disc draws
through them the t3 glow-routine lead is confirmed at primitive level and the
disc rect comes from the [win+0xbb] clip struct, NOT a shp record.
tSYSSCR-7 (2026-12-02, docs/re/_wip_tSYSSCR7.md F0-F10, run
dbg-tSYSSCR7-a1) REFUTED the named 0x5a1e4/0x2fb38 lead statically (0x5a1e4 =
guarded no-op with ecx=0 as both call sites pass it; 0x2fb38 = the TEXT
primitive; F0/F3) AND pivoted to the DECISIVE instrument: a BPLM
framebuffer-write watchpoint on the visible surface (rect block data:0x4850c
-> surface 0x28a4f8 -> pixels 0x2f2af8, 640x480 'DATA\VESA480.DLL'; pointer
law member=linear+0x88 re-verified). MEASURED (a1, rc=0): mapidle 40 s ZERO
writes to pixel (489,21); view entry (star click, diff 94712) = 5 WRITES by
0x5cf5c (RLE-copy blitter FN 0x5ceb0, NEW — not in the t5 caller census),
0x5dde9 (FN 0x5d5a1 SCALED TABLE BLITTER, translation tables
[ebx*4+0x8b008]/[ebx*4+0x8458]) and 0x5e940 (solid fill). LIVE SURFACE STRIP
post-entry: THE DISC CORE {87,15} SITS AT SURFACE (487..488,28) — screen->
surface offset (-2,-7) — so the watched pixel was the CHROME BAND 7 rows
above the core: the three writers name the header-band paint, NOT yet the
disc core itself. .tmp winmgr frames REFUTED for the disc (F6: 1starmap.tmp
decodes 640x480 exact-RLE, disc rect fully transparent). S2b NARROWED to:
which of {0x5ceb0 RLE, 0x5d5a1 table-scaled, 0x5e940 fill} writes core pixel
surface-(487,28) and with what source record. NEXT = a2 RUN READY (script
patched: watch pixel (487,28), fire-line regex fixed, esp code-chain +
[ebp+8] blit-struct dumps): command in _wip F10.
tSYSSCR-7b (2026-12-02, docs/re/_wip_tSYSSCR7.md F11-F16, runs
dbg-tSYSSCR7b-a1 + dbg-tSYSSCR7b2-a1 rc=0) CLOSED S2b BY MEASUREMENT: the
header sun disc is suns.shp RECORD [WORD star+0x0] (star-record sun-type
index, census 15 stars all <13 = record count; Vega=11) drawn by FN 0x5d5a1
(scaled blitter, scale pair 0x3333 = 0.2/0.2 FIXED-POINT) at call site
0x165b3 INSIDE WINDOW PROC 0x16420 msg-0x1c01 paint (fill 0x5e940 @0x1646a
-> backdrop record blit 0x5caac @0x1650e -> SUN BLIT 0x165b3 LAST WRITER,
BPLM fire chain at the core pixel fill(0)->backdrop(200)->blit(87 FINAL),
2/2 repaint cycles identical, fire EIP 0x5ddb3 = store 'mov [edi+1],bl' ->
written pixel = EDI+1 = surface (487,15) = the armed core); record table =
suns.shp IN RAM at 0x3bbb24 (magic '1.10' count 13, rec-11 first 4096 B
byte-identical to the file, rec offsets == FILE offsets); SRC PIXELS RAW —
0x8458/0x8b008 are SUB-PIXEL STEP-DELTA TABLES added to esi (disasm
0x5dda2/0x5ddbd), NOT palette maps: the t3/t4 'sprite behind a translation
table' hypothesis is DEAD and the captured source row matches
walk_rows_FIX(suns.shp rec11) row10 cols29..56 EXACTLY (9,10,11,11,12,11,12,
238,87,87,15x8,87,238,12,11,11,10,9,8,173,173,6,176) — FIRST TRUE CORPUS
SPRITE MATCH; the 'dither' = subsample phase at scale 0.2 (F16). Record
selected via lib mgr [0x9f10c] slot [win+0x19c8] (0x1fc34 entry stride 13
dwords); dest rect {474,7,632,37} surface coords (screen = surface+(2,7),
F12 OFFSET CORRECTION: a1's (-2,-7) reading was a strip-label bug, a1 labels
were +13 rows); core measured at surface (487,15) = screen (489,22) ~ t338
(489.5,21.5). RESIDUALS (named, non-gating): (i) the dest-origin arithmetic
inside 0x5d5a1 (rect+record-subrect) is NOT derived to a formula — measured
landing core=(rect.x0+13, rect.y0+8) matches neither naive corner nor centre;
(ii) THE PORT SHIPS NO CODE for this seam yet — closure is of the LAW (which
record, which blit, raw copy, 0.2 scale, draw order), the port-side sun-disc
paint is follow-on build work. BPLM HARNESS LAWS: fire EIP = insn AFTER the
store (add the store's displacement to EDI); return addr = the code-range
dword in the esp+0x140 scan (CODE = linear [0x1d4000,0x242000), file=v-P0);
artifact rule old==00 only when arm-time value nonzero; mapidle noise writer
0x4fa7d once/session at the core pixel (role unestablished, pre-entry).
tSYSSCR-7c (2026-12-02) PORTED + PINNED + WITNESSED the S2b law: sysview.h
sysSunDiscAnchor() + ui.cpp header paint blitShapeScaleF(suns lib 7,
statusSunSelector(star.type), anchor, 0.2) AFTER backdrop BEFORE text; the
F16 dest-origin RESIDUAL RESOLVED offline (docs/re/_wip_tSYSSCR7.md F17):
every suns k>=1 record carries canvas header (149,149,75,75) and the signed
bbox is canvas-relative ANCHOR coords — the vendor lands the anchor at
rect.origin + scale*75 ((489,22) surface = screen (491,29)) and the content
at anchor + scale*(L,T); rec11 core src (37,10) lands screen (489,22) == the
BPLM-armed core EXACTLY, blob surface x480..496 y13..30 vs measured
482..496/13..29 (edge cols sample transparent padding). Pins
test_sundisc_tsysscr7.cpp x4 (rec11 row-10 fire row byte-exact via decode;
canvas quad 11/11 records + clip-rect containment; anchor/geometry constants
+ selector domain; ui.cpp statement-anchored wiring) — 709/0 suite;
MUTATION-VERIFIED 4/4 CAUGHT (drop-blit, scale-1.0, record-0, anchor-shift;
restore md5-verified, after-restore 709/0). RUNTIME WITNESS
scripts/tSYSSCR7c_witness.sh VERDICT PASS (seed 5 home star Amoroso = suns
rec 8, log 'ui sysview sun rec 8 anchor 491,29 scale 0.2'; dest box
(480,18) 21x21; 349/349 opaque pixels == decoded-rec8 SDL-nearest downsample
through game.pal bit-replication; header text regression intact). RESIDUAL
(named, non-gating): the anchor law is a FIT to the measured Vega landing
+ the file-verified canvas quad, not a read of 0x5d5a1's origin arithmetic
(0x5d5cd..0x5dd00 unread); every suns record provably lands inside the clip
rect so the fit is exact where it matters.
S3 list-row sphere art — CLOSED BY MEASUREMENT + PORTED + PINNED +
WITNESSED tSYSSCR-8 2026-12-02 (history: tSYSSCR1 F16 native fit FAILED;
tSYSSCR-3 named the 0x2cdcc 1/3-scale site — THAT SITE IS REFUTED FOR LIST
ROWS: it never fired (tSYSSCR-5 F8 + tSYSSCR-8 a4 run); the REAL painter is
fn 0x14bc0 (system-view list row, called from the 0x16420 window-proc
msg-0x1c01 repaint chain — same proc as the sun disc): fill 0x96 -> planets
lib slot [0x6fd7e] -> rec 5*[pl+0x16]+[pl+0x14] -> centering helper 0x2fed0
-> UNSCALED blit 0x5caac @0x14c70 (BPLM fire dbg-tSYSSCR8-a4 ve#1: eip in
the 0x5d5a1-family blitter, stack table 0x3d79bc + file-off 0x7d42 =
planets.shp rec 11 EXACTLY, esi source row == decoded rec-11 content row 11
cols 17..28 BYTE-EXACT, dest cursor == surface (542,177)). LAW (docs/re/
_wip_tSYSSCR8.md F7..F14): row rect {525,166+84i,562,203+84i} (fire stack
esp+0x74..0x80 == t338 blob bbox EXACT); content top-left = rect origin +
off, off = trunc-toward-zero half of (37 - rec dim) per axis (0x2ff3f form);
SIZE VARIATION = THE RECORD BBOX (24/38/52/70-72/95-96 px quads, per-record
+-1/2 deviations real), NOT a scale. WITNESS: t338 OFFLINE row0 rec11
(terr2 size1) @ (525,166) 0/1175 opaque-px mismatch + row2 rec31 @ (525,334)
0/1119; LIVE PORT scripts/tSYSSCR8_witness.sh PASS (seed 5 row0 rec 37
size2 52px dest (518,159) = law value, 2048/2048 = 1.000 px exact, name-text
regression intact); pins tests/test_rowplanet_tsysscr8.cpp, suite 713/0.
RESIDUAL (S3b, non-gating): t338 row 1 fits NO record at its law dest
(best 386/443 noise) — the row-1 blob carries OVERLAY chrome drawn AFTER
the sphere by the same fn (ship-row arm 0x14d07 at 0x14d07, owner-race pip
0x53dd8 mode 2 gated [pl+0x57]!=0xff): the ship/pip overlay identities are
a separate seam, the sphere law stands on rows 0/2 exact.
S3b PROGRESS tSYSSCR-9 (2026-12-02, PARTIAL — row stays open): static read
CLOSED the library question (docs/re/_wip_tSYSSCR8.md F20/F21: [0x6fd60+2r] =
per-race SMSHIP/DKSHIP registry ids (r0..6 SMSHIP19/02/11/00/09/05/06, tPF4
P6 confirmed from live save RAM bank-t377); [0x6fd84]=raceflag.shp (owner
pip); [0x6fd8a]=shipicon.shp (own-row ship-column pips, 5-px pitch, cap 10)).
BPLM rig tSYSSCR9_session.py LANDED a real fire chain on row 1 (tSYSSCR9c-a1,
rc=0) but the ARM PIXEL (571,261) turned out to be INSIDE THE ROW-1 SPHERE
FOOTPRINT: all 4 blit fires = eip 0x5ccf9 chain 0x14c75->0x32c2f->0x32aa2,
esi row EXACT-matches planets.shp rec44 file@135359 rec-off 2407 (decoder
self-tested on t8 rec11 ground truth) — i.e. row-1 sphere = rec44, the
0x14c75 sphere chain RECONFIRMED on row 1; the overlay chrome was NOT under
the arm. F25/F26 ship-box prediction x496..591 WRONG (= big-record reach).
OPERATIONAL LAWS BANKED (F28/F29): the title Return-to-Current-Game click
(318,333) silently lands on the Play-Tutorial menu when Xvfb is STALE (stale
pointer grab; orange<0.2 + ring checks both pass on the trap) — ALWAYS kill
leftover Xvfb :96 + /tmp/.X96-lock or use a fresh display; entry gate =
star_candidates>0 after enter_campaign. NEXT ARM RULE: arm OUTSIDE row-1
sphere footprint (x496..592 y243..294): sliver x500..523 y250..287 or pip
strip zone; decode rig scripts/tSYSSCR9_decode.py proven (file-verbatim
match). Run artifacts work/r1/dbg-tSYSSCR9c-a1-20261202-161353.
S3b PROGRESS tSYSSCR-9B (2026-12-02, HONEST NEGATIVE — row stays open):
multi-arm BPLM run dbg-tSYSSCR9d-a1 (rig scripts/tSYSSCR9b_session.py, fresh
Xvfb :98, entry gate 23 candidates, rc=0): 3 arms OUTSIDE the rec44 opaque
mask (surf (585,281)/(581,296)/(505,291)) ALL fired, ALL on the SPHERE chain
0x14c75->0x32c2f->0x32aa2 eip 0x5cccf/0x5ccf9/0x5ccfb, esi 256B EXACT-match
planets.shp rec44 (file@137936/138784/139261) — and TWO full repaint cycles
showed EXACTLY clear(0x5ea0d)+sphere per arm, NO SECOND WRITE: zero chrome
chains (0x14f28 ship raw-blit, 0x53dd8/0x53e58 pip, 0x2fb38 text, shipicon
column) fired anywhere. MASK LAW CORRECTION (F34, decisive): the 0x5caac RLE
blitter PAINTS RUN PIXELS (rep stosb/stosd, no pen-transparency test — pen-0
runs paint pen-0) and skips ONLY C==1 skip-tokens, so the blitted footprint =
stream extent MINUS SKIP GAPS, not the opaque-pixel mask; the t338 row-1 blob
"overflow" x500..591 y245..310 IS SPHERE PAINT (rec44 skip-gap interior), so
arming outside the opaque mask was the WRONG test — chrome paints OVER the
sphere and would fire as a SECOND fire per cycle. THE NEGATIVE STANDS ON THE
CHAIN TEST: the ship-row arm + pip + shipicon column are GATE-CLOSED in this
save state for the clicked star's row 1 (0x14d3a own/contact gate, [pl+0x57]
pip gate, 0x4a96c ship-count>0). STATE REQUIREMENT NAMED: a save whose
clicked star lists a planet with docked ships ([pl+0x88]>0 AND own-race or
0x4aa84 contact) — read [pl+0x57]/[pl+0x88]/[pl+0xa7] from ring-save RAM via
the pointer law BEFORE arming; arm INSIDE the sphere footprint and classify
by CHAIN MARKER (chrome = a second per-cycle fire), not pixel position.
Rig bugs fixed (F33): FIRE_RE address token after colon; live-strip dump
KeyError. F31/F32/F33/F34: docs/re/_wip_tSYSSCR8.md.
S3b PROGRESS tSYSSCR-9C (2026-12-03, STRUCTURE CORRECTION + t9d RE-CAUSE —
row stays open): offline census scripts/tSYSSCR9c_census.py (run dbg-
tSYSSCR9d-a1 slot 46) + FIRE12 stack decode pin the fn-0x14bc0 ROW OBJECT as
GRID-RECORD-ROOTED (base = NAME-0x24; FIRE12 stack holds 0x26d0d2 = Vega II
grid base, terrain/size (4,8) -> sphere rec 5*size+terr = 44 == the t9d
banked fire record EXACT — the clicked star IS VEGA k=0; frame-slot math
+/-0x10 ambiguous, BPX-provable t9D). CENSUS (F35): all 5 Vega rows owner=0 =
current race (byte ds+0x82bb0+0x7458e=0), pip byte [row+0x57]=0x00 (gate OPEN
per the 0x14c81 !=0xff test); the +0x88/+0xa7 gate fields CROSS the 123-B
stride (open anomaly F36(2): vendor reads cross-stride OR row obj is a larger
struct embedding the record — t9D esi dump settles). THE t9d ZERO-CHROME
NEGATIVE IS NOT PROVEN GATE CLOSURE (F36(3)): fn 0x14bc0's single caller
0x164ee picks the arm via mode byte [ebp+0xb9] (mode2 ebx=0 -> SHIP ARM at
0x14d07; mode3 ebx=-1 -> SPHERE ARM) — t9d saw ONLY sphere-arm chains, so the
MODE-2 CALL EITHER NEVER RAN IN THE WATCH WINDOW OR THE 0x5cf96 TRANSLATED
BLIT EVADED THE PIXEL ARMS (visibility untested). F34's "gates closed in this
save state" DOWNGRADED to unproven. NEXT t9D (no pixel arms): BPX
0x14d07/0x14f28/0x53dd8/0x53e58 during Vega view entry + repaint; on the
0x14d07 hit dump esi+0x00..0xb0 + mode path. F38: 0x4a96c ship-count fn =
clamp((turn[ds:0x12e10] - [obj+0x52])/100, 0, 10) (AGE-based, not a docked-
ship list). F35/F36/F37/F38: docs/re/_wip_tSYSSCR8.md.
S3b PROGRESS tSYSSCR-9D (2026-12-03, BPX RUN, DECISIVE x3 — row stays open
with the trigger question ANSWERED-SHIFTED): rig scripts/tSYSSCR9d_session.py
(legs fn_entry 0x14bc0/mode_gate 0x164ba/ship_arm 0x14d07/raw_blit 0x14f28/
pip_call 0x53dd8; HL-marker stop detection + stuck-guard BREAK after the a1
freeze law F40: caller+callee dual-arming 0x53dd8+0x53e58 froze the guest on
an UNDETECTABLE stop — FirePat token floor). 3/3 identical runs (dbg-
tSYSSCR9dB-a1/-a2/-a3, viewentry_diff 94712 = t9d EXACT): fn_entry FIRED 3x
ebx=0x80000000 (edi sign SET = SPHERE arm every paint; chain 0x32aa2<-0x88820
<-0x168b9 vtable row-painter loop `call [esi+0x8fa]`); pip_call FIRED from
0x14c9c = THE SPHERE-ARM PIP SITE with esi=0x26d057 = VEGA I GRID BASE
(name@+0x24 "Vega I" live; +0x14 (1,2)->rec 11 = F35 row-0 EXACT) — F36(2)
SETTLED: ROW OBJECT IS THE GRID RECORD, the [esi+0x88]/[+0xa7] reads ARE
CROSS-STRIDE (live +0xa7=0x00490049 = next record's name bytes), pip gate
OPEN and FIRING (t9d's zero-pip was pixel geometry, NOT gates); SHIP ARM
0x14d07 + raw_blit 0x14f28 + mode_gate 0x164ba ZERO across all 3 attempts =
THE SHIP-ROW ARM NEVER RUNS ON SYSTEM-VIEW ENTRY/REPAINT (F36(3) resolves to
"the mode-2 call never ran"; F34's gate-closure reading stays superseded).
SECOND 0x53dd8 CALLER MEASURED: 0x1d944 fn 0x1d85a map-side pip painter
(esi=heap window obj, same [ebp+0xb7] mode family). STATIC (t9E recon):
writers of byte[reg+0xb9]=2 EXACTLY TWO (0x15b1e, 0x15f35); fn 0x16420 has
ZERO E8 callers (vtable-dispatched). NEXT t9E: BPX 0x15b1e/0x15f35/0x16420
entry across view entry + in-view row click + FLEET open to name the
ship-row-chrome trigger. F39-F42: docs/re/_wip_tSYSSCR8.md.
S3b PROGRESS tSYSSCR-9E (2026-12-03, BPX RUN 3/3 + STATIC DECODE — THE
SHIP/SPHERE ROW CHOICE IS A PER-ROW TABLE WORD SET AT VIEW ENTRY, NOT A CLICK;
ROW STAYS OPEN, TRIGGER RE-NAMED): rig scripts/tSYSSCR9e_session.py (legs
w_b9_15b1e/w_b9_15f35/fn16420@0x1642a/fn_entry/ship_arm; drivers view-entry,
IN-VIEW ROW CLICK (543,268 Vega-II row rect), pulses; 3/3 identical verdicts
dbg-tSYSSCR9eA-a1/-a2/-a3, viewentry_diff 94712 = t9d EXACT). NEGATIVE x3:
BOTH [ebp+0xb9]=2 writers ZERO and ship_arm ZERO under view-entry+row-click —
THE F43 ROW-CLICK HYPOTHESIS IS REFUTED (the msg-4 hit-test writer 0x15f35
belongs to another window class's msg pump; fn 0x16420 ran mode 1 on entry and
mode 3 later, NEVER 2). POSITIVE x3: the row click DID repaint fn 0x14bc0 via
a SECOND vtable chain (ret 0x33299<-0x32922<-0x56cdd, ebx=0x80000001 = SPHERE
arm) and the screen changed 32449 px — vision-confirmed the click SELECTED the
row and opened the "Orbital Missile Base" detail panel, a DIFFERENT paint path.
THE MECHANISM (F46 static, capstone-verified): fn 0x32d1c = row-LIST INSERT
(table list+0xc7+8*idx {record, mode}, count [list+0x8c7]); fn 0x32ee0 =
per-row MODE SETTER ([list+0xcb+8*idx]); the VIEW-ENTRY POPULATION LOOP (fn
with ret 0x168b9 = t9d's fn_entry caller) inserts OWN SHIPS ([rec+0x58]==4 &&
[rec+0x54]>>16==race, 0x167fe-0x1683d) with mode ebx SIGN CLEAR = SHIP-ROW,
and OWN-RACE PLANETS ([0x43504]+0x46+4i, byte+0x57==race, 0x1683f-0x1688b)
with mode ebx = 0x80000000|idx = SPHERE-ROW; the vtable painter 0x33293 reads
ebx=[esi+idx*8+0xcb] per row -> fn 0x14bc0's `test edi,0x80000000/je 0x14d07`
arm split (F25) IS THIS TABLE. LIVE CONFIRMATION: t9d ebx=0x80000000 = Vega I
(planet idx 0), t9E ebx=0x80000001 = Vega II (idx 1) — EVERY fired row was a
PLANET row because THE CLICKED STAR VEGA HAS NO OWN SHIPS; the ship arm is
STRUCTURALLY UNREACHABLE there (t338's witness row "Icarus II" is a HOME-STAR
ship row). NEXT t9F: enter ICARUS system view (pip ~238,282, excluded from
star_candidates by the d_ic<50 law) armed fn_entry+ship_arm+raw_blit — ship
rows exist there by construction; expect ship_arm FIRE with esi = SHIP record
(type-4, resolves the F36(2) cross-stride anomaly: planet rows pass PLANET
records). F45/F46: docs/re/_wip_tSYSSCR8.md.
S3b PROGRESS tSYSSCR-9F (2026-12-03, BPX RUN 2/2 + OFFLINE CENSUS — THE ICARUS
PREMISE IS REFUTED: ICARUS HAS NO OWN SHIPS EITHER; THE TRUE SHIP-ROW WITNESS
IS THE CRELL SYSTEM; AND THE SIGN-CLEAR MODE WRITER IS A THIRD SITE, THE
BUILD-SLOT ARM — ROW STAYS OPEN, WITNESS RE-NAMED TO CRELL): rig
scripts/tSYSSCR9f_session.py (legs fn_entry/ship_arm/mode_setter 0x32ee0
entry-ABI capstone-verified esi=eax list/ecx=edx idx/edi=ebx mode BEFORE any
write; Icarus pip (238,282) DIRECT click; runs dbg-tSYSSCR9fA-a2/-a3 2/2
IDENTICAL, a1 BREAK-lottery; entry PROVEN diff 94504 + oracle DAT_43504
'Icarus'). LIVE (F48): fn_entry fired ebx=0x80000001 edx=0x26fe77 = ICARUS
PLANET[1] (name@+0x24 'Icarus II') — THE t338 'ICARUS II' ROW IS A PLANET ROW,
NOT A SHIP ROW; mode_setter ve#0 ebx=0x80000000 idx=0 chain ret 0x1688b =
LOOP-B FIRST PLANET (F46 LOOP-B FIRST LIVE CONFIRMATION); THE IN-VIEW ROW
CLICK FIRED mode_setter ebx=0x0 SIGN-CLEAR idx=1 chain ret 0x16c12 = A THIRD
WRITER inside fn 0x16741's [esi+0xb9]-1 jump-table MODE-2 ARM (gated
[esi+0xab]==2 0x16ae5): the 0x16b2b loop inserts the SELECTED RECORD's
BUILD-SLOT ARRAY [edi+0x10] (count [edi+0x1a], entry flag [+2]&1, item byte
[+1]*0x28 planitem FLAGS 0x73e46 &4) with mode 0|1 SIGN CLEAR — F45's 'other
window class' guess SUPERSEDED (the 0x15b1e/0x15f35 pair stays another class).
ship_arm ZERO: LOOP A inserted NOTHING at Icarus + no fn 0x14bc0 repaint
banked AFTER the mode-0 write. OFFLINE (F49, a3 slot 46.sav, pointer law):
SHIP TABLE = ds:0x3a095 stride 0x162 (fn 0x22304: bound [0x43489]>>16=30,
invalid [r+0x54]>>16==0xffff, per-system match [r+0x59]==star ptr, owner
=[r+0x54]>>16); CENSUS 30 valid = kind4 x3 / kind5 x23 / kind3 x4; THE THREE
SHIPS: rec1 owner RACE1 @Vernunft, rec13 owner RACE1 @Atropos, rec33 @0x3ce37
owner RACE 0 (PLAYER) design 0 @CRELL 0x256945 (star k=36, colonized 2,
planets 0x270159/0x2701d4). ICARUS kind-4 count = ZERO -> ship_arm
structurally unreachable there too; THE NATURAL SHIP-ROW WITNESS = THE CRELL
SYSTEM VIEW. NEXT t9G: CRELL pip battery (star_candidates pips + oracle name
check 'Crell') armed fn_entry/ship_arm/mode_setter — EXPECT LOOP A
mode_setter SIGN-CLEAR + fn_entry ebx sign-clear + ship_arm FIRE esi=ship
record; second leg: repaint AFTER the row click to test the build-slot
mode-0 row against the ship arm. F48/F49: docs/re/_wip_tSYSSCR8.md.
S3b PROGRESS tSYSSCR-9G (2026-12-03, BPX RUN rc=0 FIRST ATTEMPT — THE SHIP
ARM 0x14d07 IS WITNESSED FIRING AT THE CRELL VIEW ENTRY WITH esi = THE
PLAYER SHIP RECORD; ROW STAYS OPEN (PORT PENDING), WITNESS CLOSED): rig
scripts/tSYSSCR9g_session.py (legs fn_entry/ship_arm/mode_setter; NEW
leg-free ORACLE-SCAN pip identification — star_candidates nearest-first +
autosave-oracle DAT_43504 name per entry, 15 stars named in ~2.5 min, CRELL
PIP = (377,124) candidate #19, entry PROVEN diff 94740 + oracle 'Crell'
0x256945 before/after; rest-camera projection pip-ID REFUTED offline first,
1/24 match, camera not at rest — F50a in docs/re/_wip_tSYSSCR9g.md). LIVE
(dbg-tSYSSCR9gA-a1-20261203-021902, F50 in _wip_tSYSSCR8.md): mode_setter
ebx=0x0 SIGN-CLEAR idx=0 chain ret 0x1683d = LOOP A SHIP-ROW SETTER FIRST
LIVE CONFIRMATION (caller edi still holds the ship record 0x27ee37);
ship_arm 0x14d07 FIRED with esi=0x27ee37 chain ret 0x32c2f<-0x32aa2<-
0x168b9 = the SAME painter loop ship call-site; esi VERIFIED OFFLINE =
ship-table rec33 (member 0x27eebf = base 0x27c11d + 33*0x162; [+0x54]>>16=0
=race ds:0x7458e=0, [+0x58]=4, [+0x59]=0x256945 Crell, design [+0x10]=12,
[+0x88]=1>0 OWN-row gate, [+0x8c]=[+0x98]=0x28, [+0xa7] byte3=3 = F25
SHIP-ART RECORD INDEX, T17[race]=byte[0x12e17]=19 -> team block +0x600
branch); planet row idx1 = Crell II 0x2701d4 (ebx=0x80000001 both paints).
RACE-BYTE RIG BUG FIXED (rig read P0+0x7458E code-seg garbage; ds datum =
B+0x82bb0+0x7458e=0 — is_ship_record TRUE by the F46 gate, verified offline
on the run's own autosave 52.sav). pty_census ship_arm=0 = RE-ARM LOTTERY
lower bound (F48 note; BP 0160:1D4157 armed REQ 8, BREAK landed ON it).
NEXT: PORT the ship-row chrome arm per F25 (own-row translated blit 0x5cf96,
team block [0x48c33]+0x600, recidx=byte3([rec+0xa7])=3 via 0x2fed0, pip
0x53dd8 mode2 ebx4 ecx=race, name text, shipicon column slot [0x6fd8a]) +
pins + witness; F48 build-slot mode-0 repaint question demoted non-gating.
S3b PROGRESS tSYSSCR-9H (2026-12-03, OFFLINE PORT + PINS + LIVE RENDER
WITNESS — THE SHIP-ROW ARM IS PORTED; S3b STAYS OPEN, THREE NAMED RESIDUES):
PORTED into ui/sysview.h + ui.cpp system-view row loop (t8 pattern): (a) MODE
LAW sysRowIsShip = test sign / je 0x14d07 (mode>=0 -> SHIP arm; -1 sign-SET
paints the planet row per the t9F live ebx=0xffffffff repaint) — capstone
re-verified 0x14bf2; (b) POPULATION LAW systemRowList = LOOP A own-ships
first then LOOP B own-race planets (F46, live CRELL [ship idx0, Crell II
idx1]); the port's DATA PATH is the t256c GAP-ROW-16 seam (a fleet entry
with from==star && owner==player is the ONLY at-star ship state — no invented
per-ship state, OQ-019 owns it); (c) TEAM-BLOCK SELECTOR sysShipBlit
(0x14dbb..0x14f05 capstone-verified byte-by-byte this iteration: !own->RAW,
[+0x88]<=0->+0x1600, [+0x8c]*4>=[+0x98]&&[+0x8c]>=5 -> T17==0?+0x300:
T17==0xd?RAW:+0x600, else +0x800; witness rec33 (1,0x28,0x28,T17=19) -> +0x600
= the live 0x14e06 fallthrough); (d) T17 TABLE byte[0x12e17+494*r] 21 values
(F22 stride correction, F24 4-save unanimous); (e) DEST LAW = the SAME
0x2fed0 centering as the planet row (sysShipRowDest, kSysShipArtRecIdx=3 =
rec33's [rec+0xa7]>>24). PINS test_rowship_tsysscr9h.cpp (6 tests: mode-law
truth table, own-gate 0x14d3a truth table, block-selector incl. the strict
0x14e19 jl boundary c8c*4>=c98, T17 table, dest law 145x65->(471,152)/(471,
320), row-list law on the seed-2024 fixture incl. ships-first + from!=star +
non-player-star cases); MUTATION-VERIFIED 3/3 (mode >0 vs >=0, own-gate && vs
||, dest W/H swap each broke exactly its own pin); suite 720/0 (t8's
rowplanet_paint_wiring pin updated for the row-index rewire — its literal
'row0 sphere' log string became 'row%d sphere'). WITNESS
scripts/tSYSSCR9h_witness.sh PASS 8/8 on the LIVE port render (seed 5 + the
new --dbg-fleet-home hook = witness-only instrumentation, the --dbg-res
precedent, since the transit-only fleet model has no at-star ship): log
'ui sysview row0 ship art smship19 rec 3 dest 471,152 145x65', RAW smship19
rec3 matches the render 5967/5967 opaque px (1.000) at the law dest, planet
row shifted to row 1 (name band y231 green 89 px), row-0 name band empty.
GEOMETRY WITNESS vs the VENDOR (scripts/tSYSSCR9h_rowfit.py on
dbg-tSYSSCR9gA-a1 79_crell_after.png, F53/F54 in docs/re/_wip_tSYSSCR8.md):
the vendor ship-art blob LEFT EDGE x471 == 525+off(145) EXACT, band
y325..393 == law dest row 2 (166+168-14=320) clipped by the list interior
y393; a whole-list-interior dx/dy consensus scan put the law dest at the
GLOBAL MAXIMUM (0.2515 vs next-best 0.124). THE VENDOR SCREENSHOT ALSO
CORRECTS F50's ROW ORDER: 79_crell_after shows THREE rows Crell I / Crell II
/ 'Escutcheon B'+ship+shipicon pip column (the ship in band idx 2, name band
y315..322 == 147+84*2), i.e. the grab is a POST-SCROLL/repaint state, not the
entry-paint [ship idx0, Crell II idx1] the mode trace recorded — the DEST LAW
is row-index-parametric so it holds either way; the row INDEX is not pinned
by the screenshot. NAMED RESIDUES (S3b stays OPEN under strict-close): (R1)
TEAM-BLOCK COLOUR — the vendor own-row path translates through
[0x48c33]+block (RUNTIME heap, zero in every banked save, tPF3 F6); no
per-index mapping is recoverable from the witness (best consensus 0.25 at the
law dest, per-src modal mapping NOT a permutation — the hull ramp 32..35
raw-identity is only 26/2344 px), so the PORT DRAWS RAW ART and the colour
path stays a seam; (R2) design->art-recidx mapping UNDECODED ([rec+0xa7]>>24
is per-ship game data; rec33 design 12 -> art 3; port carries the witness
CONSTANT 3, does NOT invent a mapping); (R3) SHIPCOLUMN PIP COLUMN
NOT DRAWN — the pip origin is built INSIDE 0x53e58 (x-form uncited at this
call site, F24 correction) and the extracted shipicon.shp holds 12 records
while the blit rec is 0x11 (lib-internal id); constants pinned (pitch 5
0x14fd5, cap 10 0x14fdd, slot [0x6fd8a]=35) drawing deferred; (R4) the
vendor's SECOND name text (0x2fb38 desc 0x7d382 y=[esp+0x60]+0x34 = the
witness 'Escutcheon B' band) needs a per-ship NAME the port does not carry
(GAP ROW 16). S5 SELECTION MARKER CLOSED + PORTED tSYS2-A 2026-12-05 (the
uncited "ring" was WRONG — the vendor marker is a 25x24 px 1-px PURE-WHITE
HOLLOW RECTANGLE centred on the selected body's floating position, measured on
TWO independent banked row-click witness pairs offline (t9G gB CRELL
79_crell_after->81_row_after box (279,204)-(303,227); t9E a1 VEGA
11_ve_after->13_row_after box (231,203)-(255,226)); top/bottom rows full 25 px,
sides 1 px, fill 0.14-0.16, ZERO such px in either BEFORE frame, painted UNDER
the body art (VEGA bottom row 15/25 px — sphere overpaints); anchor = lifted
dot centre (blob-centre vs box-centre +1/+1 CRELL, -2/-2.5 VEGA; the
stalk-column-centre hypothesis REFUTED — coincides in x only). ROW-CLICK LAW
same witnesses: click band i = [142+84i,142+84(i+1)) inside BatListWnd
(witness clicks (543,250)/(543,268) both band 1 = the banked fn_entry edx
row-1 record Crell II / Vega II); the click selects via fn 0x16741's mode-2 arm
(live chain fn_entry ebx=0x80000001 THEN mode_setter 0x16c0d ebx=0x0 idx=1,
F48) and repaints the panel into OBJECT-DETAIL mode (header object name+art,
console Pass/Auto faces cleared, list -> the selected record's build slots —
VEGA after = one "Orbital Missile Base" row, CRELL after = pure black 39190/
39190 interior px, Crell II having no orbital slots). The tSYSSCR-1
colonised-dot RING the port drew is REFUTED by both BEFORE frames (no ring on
any body at entry) and REMOVED. Port sysSelBox/sysRowHit + ui.cpp wiring, pins
test_sysview_tsys2a x3 + wiring pin, mutation 5/5 CAUGHT, suite 779/0, GATE 0.
Law docs/re/_wip_tSYS2A.md F1-F6, tools scripts/tSYS2a_rowclick_measure{2,3,4,5}
.py + tSYS2a_windows16.py. RESIDUE (S3-detail, still open): the detail-mode
panel repaint (header object-art rect law + the build-slot row list) is
MEASURED-ONLY at bbox level, its art-rect law unmeasured — NOT ported. the LEFT-FIELD
perspective-plane camera model CLOSED tSYSSCR-2 (measured: square grid on a
tilted pinhole, H=-4.50 B=15831.7 DC=48.60 R=13.98 s0=0.04843, 27/27 ladder
rows exact, grid-pixel F1 0.812 vs t338, field exact 88.1->95.1%, disc band
92.3%; docs/re/_wip_tSYSSCR2.md F1-F9, pins test_sysfield_tsysscr2.cpp;
residual seam S10: rim-antialias band ~7% of disc-band px; the sun-disc
scale law it named was since CLOSED by tSYSSCR-7b/7c above). Law text: docs/re/_wip_tSYSSCR1.md
F0-F20; port law ui/sysview.h header.

S3b PROGRESS tSYSSCR-9I (2026-12-03, OFFLINE FIT + PORT + WITNESS + PINS —
RESIDUE R1 TEAM-BLOCK COLOUR CLOSED BY MEASUREMENT): THE t9H PREMISE "RUNTIME
heap, zero in every banked save" IS REFUTED — the [ds:0x48c33] block family is
READABLE from every banked save at base 0xfcdc7c (pointer law: base u32 at
linear 0x242000+0x48c33+H, H = the BDA-signature slot, surface-descriptor
639/479/640/480 self-check; scripts/tSELGREY_block21.py read it first,
tSYSSCR9i_gen_teamblock.py generates cited tables from it), and block +0x600 is
BYTE-IDENTICAL across 30 run dirs / 602 saves (sha1-prefix 77caee3d03e7) =
boot-static law data. LAW (capstone, work/ascend_restored.bin): the selector
0x14dbb..0x14f05 pushes [0x48c33]+OFF to installer 0x5cf77 (esi:=arg,
edi:=ds:0x8308, ecx=0x40, rep movsd = INSTALL 256 B), then blit 0x5cf96 reads
0x5d1c1 mov al,[eax+0x8308] — screen := TABLE[source], DIRECTION VERIFIED in
bytes. FIT vs the t9G witness (dbg-tSYSSCR9gA-a1/79_crell_after.png,
scripts/tSYSSCR9i_blockfit.py + _discriminate.py): block +0x600 reproduces
5111/6744 = 0.7579 of the ship-row pixels at the law dest (471,320) — vs 0.0427
raw, 0.043 identity, 0.043 +0x1600, 0.061 +0x300, 0.000 +0x800; the model scan
peaks EXACTLY at the law dest; masked agreement with the post-blit painters
(name text + green race-pip ramp idx16-19 x483-492 y325-335, 186 px, and the
y336-345 1-px-offset repaint band = 0.853 at dx+1) EXCLUDED = 0.9455 >= 0.90
PORT BAR. PORT: rewrite/src/ui/teamblock_law.h (generator-emitted cited tables
+0x300/+0x600/+0x800/+0x1600 + sha256 provenance; +0x800 sha c987d6c0...374f
MATCHES rampfill_law.h idx8 independently generated = cross-validation) +
blitShapeIndexed (vendortext.cpp, cache mode 4 keyed by block offset,
ui_internal.h decl) + sysShipBlitBlockOffset (sysview.h: 0x14dc8:+0x1600 /
0x14e24:+0x800 / 0x14e66:+0x300 / 0x14ecc:+0x600, Raw->0 untranslated) +
ui.cpp ship row wired through it. WITNESS scripts/tSYSSCR9i_witness.sh PASS
14/14: translated render game.pal[BLOCK6[src]] 5967/5967 = 1.000 at the law
dest, NEGATIVE CONTROL raw 306/5967 = 0.051; tSYSSCR9h_witness.sh REWIRED (it
had pinned the now-refuted raw-draw law) to re-read block +0x600 FROM A BANKED
SAVE BY THE POINTER LAW (independent of the embedded table) and assert
translated paint 5967/5967 = 1.000 — PASS. PINS test_teamblock_tsysscr9i.cpp
(5 tests, suite 725/0): selector->offset law, four tables distinct +
Raw/unknown->nullptr, block600 measured bytes (head 24, t[74]=34 t[75]=35
t[33]=249 t[34]=32 — hull ramp COLLAPSES, distinct==123), sha256 handle
(block600 ed0496ac...539271), witness selector args + T17 boundaries;
MUTATION-VERIFIED 3/3 (offset swap breaks exactly the offset pins, table-byte
corruption breaks exactly the byte pin, ui.cpp wiring swap to raw blitShape
breaks the live witness VERDICT). tPF6-CPU cache pin updated to five consult
sites. Law text docs/re/_wip_tSYSSCR9i.md F1-F6. S3b REMAINING RESIDUES: R2
design->art-recidx mapping (port carries witness constant 3), R3 shipicon pip
column (pip origin built inside 0x53e58, x-form uncited at this call site), R4
per-ship name (GAP ROW 16). [t9J UPDATE: R3 CLOSED BY MEASUREMENT — the
'0x11 rec' premise was an arg-slot misread; see the t9J block below.]

S3b PROGRESS tSYSSCR-9J (2026-12-03, STATIC BYTE-TRACE + SAVE READ +
OFFLINE FIT + PORT + PINS — RESIDUE R3 (SHIPCOLUMN PIP COLUMN) CLOSED BY
MEASUREMENT): the R3 premise was WRONG in both of its halves. (a) 'rec 0x11'
was NEVER a record id: callee 0x53e58 prologue (3 push + sub esp,4) puts
arg1 at [E+4] = the PUSHED 0x11 = Y, X in ecx (=edi), REC in saved ebx (=0)
— the F20 'lib-internal rec 0x11' reading was an arg-slot misread;
shipicon.shp rec 0 (8x7, indices {16,17,19} only) IS the pip glyph (F12).
(b) the pip origin is NOT 'built inside 0x53e58 with an uncited x-form': the
CALLER 0x14f81..0x14ffc builds everything — edi0=0x12 pitch add edi,5 AFTER
the ecx=edi read (0x14fd5), Y=0x11 constant, count = 0x4a96c(rec) =
clamp((turn[ds:0x12e10] - [rec+0x52]) idiv 100, 0, 10) (loop bound 0x14ff8 +
cap 0x14fdd), ship-row-only gate 0x14fa9. OWNER FLAG 0x53dd8 pushes
(race, 4): Y=4, X=2, REC = byte[0x12e17+494*race] = T17[race] (same table as
the team-block selector; race0 -> rec19) — the flag draws on EVERY row incl.
planet rows (planet arm 0x14c97 calls the same helper). TEMPLATE: race arg =
sar16 of arg1 high half = CONSTANT at both call sites (0x11/4) -> sar16 = 0
-> c = byte[0x12e18] = 0 -> template buf[16..19]={16,17,18,19} identity; the
0x7d37e template deref is a POINTER whose target is 256/256 identity in the
banked save (F10b) — pip/flag paints are RAW, matching the witness (flag
f2->242 observed untranslated). WITNESS FIT (dbg-tSYSSCR9gA-a1/
79_crell_after.png): raceflag rec19 fits 375/375 = 1.000 at (477, 147+84*row)
rows 0/1/2; shipicon rec0 fits 0.824 at (492,328) row 2 ONLY (other rows
0.000 = ship-row gate), pitch slot (497,328) fits 0.000 -> count 1; SAVE
CROSS-CHECK: 60.sav rec33 [rec+0x52]=970, turn 1086 -> clamp((1086-970)/100)
= 1 = the witnessed pip count EXACTLY (F8). Name text first column x494
(flag occupies 477..491) — the t8/t9h/t9i witness name bands shifted 477 ->
494 accordingly, all three witnesses re-run PASS (t9i fit 0.978 -> 0.997 with
the vendor-order flag overlay masked). PORT: sysview.h law block
(kSysShipFlagX=477, kSysShipPipX0=492, pitch 5, cap 10, sysShipPipCount,
sysShipT17), ShipInTransit.birthTurn (vendor [rec+0x52] analogue, set =
launch turn at campaign.cpp fleet_.push_back), ui.cpp paints flag both arms
+ pip loop + name-x 477->494. PINS test_shippip_tsysscr9j.cpp 5 tests,
mutation-verified 3/3 (cap 10->9 kills 4, pip-rec 0->1 kills 1, name-x
494->477 kills 3); suite 730/0. WITNESSES t8/t9h/t9i all PASS post-change
(t9i 5837/5852 = 0.997). Law text docs/re/_wip_tSYSSCR9j.md F0-F13. S3b
REMAINING RESIDUES: R2 design->art-recidx mapping (port carries witness
constant 3), R4 per-ship name (GAP ROW 16).

S3b PROGRESS tSYSSCR-9K (2026-12-03, OFFLINE READ + CORPUS CROSS-VALIDATION —
RESIDUE R2 design->art-recidx CLOSED BY MEASUREMENT; THE "design 12 -> art 3"
PREMISE WAS A FIELD MISREAD): THE ART RECIDX IS THE HULL SIZE CLASS, NOT an
opaque design mapping. CODE LAW (capstone work/ascend_restored.bin, ship-row
arm 0x14d07): 0x14d7a `mov ebx,[rec+0xa7]` + 0x14d84 `sar ebx,0x18` feed the
0x2fed0 centering recidx ARG DIRECTLY — byte3 of [rec+0xa7] IS the art record
index, read straight off the ship record (t9G F25 re-verified verbatim). MEANING
(byte3 == hull class, ships.md S18 t184 law RE-VERIFIED this iteration): cap
[rec+0x15a] == u16_live(0x6842 + 2*hull) holds 780/780 kind-4 rows across 5
banked save dirs (scripts/tSYSSCR9k_crossval.py; cap table live [5,10,15,25],
hull histogram {1:580,2:20,3:180}); AI-ship names at rec+0x34 == hull-name
table DAT_00078484 + hull*0x14 ('Small','Medium','Large','Enormous', zeros at
hull 4+ = exactly 4 classes) hold 360/360 non-player rows. DOMAIN: every
smship*.shp lib holds EXACTLY 4 records with monotonically growing dims
(smship19 rec1 96x42 / rec2 116x59 / rec3 145x65 — rec3 = the t9H witness blob
at (471,320)) — art domain == hull domain == 0..3. THE 'design [+0x10]=12'
label (t9G) was a FIELD MISREAD: [+0x10] = HULL POINTS (t184 recalc law
[ship+0x10] := hull base [+0x14]; rec33 hp=12, rec1 hp=2, rec31 hp=6); hp does
NOT determine hull (hp6 -> hull1 rec7 AND hull2 rec31), so hull is a design-
RECORD attribute copied into the ship at build, and byte3 is per-ship SAVE
state (rec7 0x1c48400 hull1 vs rec8 0x3c48000 hull3 share low-24 design ptr
with DIFFERENT byte3 across saves). FIT BAR MET (>=1 further ship): hull-3
ships 'Stradivarian' rec0, 'Excelsior B' rec5, 'Enterprise B' rec8,
'Guarnarian' rec10, 'Stainer' rec14, 'Guandagnini' rec28, 'Gofriller' rec34;
hull-2 'Ignatz B' rec31; hull-1 AI 'Medium' + player-named 'Adirondack',
'Erebor', 'Escutcheon', 'Sparrowhawk', 'Ipshitz', 'Ichor', 'Aztec',
'Erchamion', 'Ignatz' — art recidx reproducible from save byte3 for EVERY
kind-4 ship in every bank. NO vendor design->art TABLE exists to hunt (the low-
24 design pointer is runtime heap, zero in every save member at value+0x88; the
build caller 0x40358 derives the class from race-class datums 0x747d6/0x74d1c/
0x750a0, NOT a table — R2 was NEVER a decode, the byte is IN the save). PORT:
sysview.h sysShipArtRec(hullClass) (domain 0..3, out->-1 never-invent),
ShipInTransit.hullClass (paint-side datum like birthTurn, default 3 = witness
rec33 'Escutcheon B' hull 3), SysRow.shipHull threaded, ui.cpp draws via
sysShipArtRec(sr.shipHull) not the constant (kSysShipArtRecIdx kept as the
DEFAULT constant). PINS test_shipart_tsysscr9k.cpp 3 tests, mutation-verified
3/3 (scripts/tSYSSCR9k_mutate.sh: M1 artrec->constant3 CAUGHT, M2 draw-arg->
constant CAUGHT after tightening the pin to statement form 'arec =
sysShipArtRec(sr.shipHull)' — tPF-10 comment-match trap re-hit and fixed, M3
row-list drops hullClass CAUGHT); suite 733/0. WITNESSES t8/t9h/t9i all PASS
post-change (default hull 3 keeps the witness pixel-identical: t9h 5837/5967,
t9i 5837/5852=0.997). Law text docs/re/_wip_tSYSSCR9k.md F0-F7. S3b REMAINING
RESIDUE: R4 per-ship NAME only (vendor 0x2fb38 desc 0x7d382 needs per-ship name
state = GAP ROW 16 = OQ-019 territory, BLOCKED on the game-state model NOT on
RE). R2 CLOSED, R3 CLOSED (t9j), R1 CLOSED (t9i).

S3b PROGRESS tSYSSCR-9L (2026-12-03, OFFLINE BYTE-TRACE + SAVE CENSUS +
WITNESS PIXELS — RESIDUE R4 PER-SHIP NAME LAW CLOSED BY MEASUREMENT; PORT
MODEL-BLOCKED, no code delta): THE NAME LAW (docs/re/_wip_tSYSSCR9l.md F2-F7,
esp-tracked disasm scripts/tSYSSCR9l_esp.py): ship-row name call 0x14f51..
0x14f7c = 0x2fb38(eax=desc 0x7d382, edx=0x12 X-ANCHOR 18, ebx=7 Y-ANCHOR,
ecx=RECPTR+0x34 NAME STRING, pushes FLAGS 0 / INK 0xf / SCREEN 0xff / BOUND
0); the t9J 'y=[esp+0x60]+0x34' was an ARG-SLOT MISREAD ([esp+0x60] = recptr
slot, +0x34 = the name FIELD OFFSET on the string arg). NAME SOURCE: rec+
0x34 UNCONDITIONAL (no designed-flag branch, no hull-name-table read at paint
time); CENSUS 13,395 owner<20 rows x 17 banks: NEVER empty (player kind4 3025
custom names, AI kind4 2397 hull-names = the t9K BUILD-time law, kind5 cargo
named) — 'hull name always drawn' REFUTED. INK LAW WITNESS-CONFIRMED
(79_crell_after.png): SHIP names ink 0xf = palette 15 = WHITE (row2 94 white
px x>=494, ZERO green); PLANET names ink 0x13+4*T18[race] (0x14c7d/0x14cbf,
race0 -> 0x13 = palette 19 = (0,170,81) green, rows 0/1 61/72 px exact).
GEOMETRY: name first-ink x494 BOTH arms (box.x0 476 + X anchor 18 — the t9J
x494 CONFIRMED), y band rowbase+3..+9 (box.y0 rowbase-4 + Y anchor 7; t9J
band y315..322 was 3 rows low — flag rows); wrap = box width, greedy last-
space, pitch face-height+2 (0x2fc42); paint order art->flag->NAME->pips
(t9J F13 unchanged). PORT DECISION = MODEL-BLOCKED (the assignment's named
honest-negative branch): the law needs the per-ship CUSTOM name = GAP ROW 16
(OQ-019); drawing hullClass->'Enormous' on player rows would CONTRADICT the
witness ('Escutcheon B' white at row2). ui.cpp ship-row seam comment cited
to the law; no behaviour change (suite 733/0 unchanged, no pins added — the
law has no port-side behaviour to pin yet). NEW NAMED RESIDUE S3c: planet-
row name ink = race ramp 0x13+4*T18[race] (port draws constant green =
race-0-correct; T18 run-variable per t9J census — porting needs the save-
read T18 path). tools: scripts/tSYSSCR9l_esp.py (esp-tracked disassembler
for arg-slot re-audits).

S3c CLOSED-INELIGIBLE tSYSSCR-9M (2026-12-03, OFFLINE CENSUS — THE PLANET-ROW
NAME INK RAMP LAW IS MEASURED, ITS INPUT IS A PER-GAME RANDOM DATUM, THE PORT
CONSTANT IS THE CENSUS-CORRECT VALUE): ink law re-verified in bytes (0x14c9c..
0x14cbf: al=byte[247*owner*2+0x12e18], ink=al*4+0x13; owner 0xff -> 0xf3
DEFAULT = pal243 WHITE). CENSUS scripts/tSYSSCR9m_t18.py (642 saves / 34 banked
runs / 0 undecodable, pointer-law read at B+0x82bb0+0x12e16, read path
validated byte+0==row-index 642/642): T18 STABLE WITHIN every run (0 internal
disagreements over 20 saves x 34 runs), RUN-VARIABLE across runs — slot 4 is
specnum 9 in EVERY run (byte+1) yet holds SIX values {1,2,3,4,5,6}; seven banks
with the IDENTICAL star-name grid (md5 e2b1e53f, 960 B at guest 0x255bc5+H)
carry slot4 = 5,3,4,1,3,4,1 (same map, different colour). Writer census: 36
refs to 0x12e18 ALL reads; the only 0x12e1x write is BYTE ds:0x12e17 at 0x52ccc
(current-race mirror, not the colour byte) — T18 enters via the scenario load
above the static image => NEW-GAME TEAM-COLOUR ASSIGNMENT (randomiser itself =
named unclosed sub-question, not needed for this verdict). VERDICT: the ramp is
NOT portable as data (the census vector 0,1,6,2,?,0,0 is not a law and is not
even stable at slot 4 — inventing it is forbidden); the port's constant
kSysNameGreen (0,170,81) = game.pal[0*4+0x13] IS the census value for the
player slot in 622/622 DEFAULT-scenario saves (player slot = race 0,
byte[0x7458e]=0 in every banked run); the only non-zero player value (5 = pal
0x27 (36,117,207) blue) belongs to the TUTORIAL scenario (bank-t273-
tutorial645) which the port does not model. NO PORT CHANGE, nothing to pin;
the t9L 'T18 run-variable, needs the save-read path' open question is ANSWERED
and closes INELIGIBLE. Law text docs/re/ships.md S73 + docs/re/_wip_tSYSSCR9m.md
F1-F5. REMAINING OQ-SYSSCR seams: S1 device-mode faces k12..k15 + My^Items
emblem glyph, S5 selection ring — user-capture-gated (need vendor captures
the offline corpus does not contain). S2 header owner emblem CLOSED + PORTED
tSYSSCR-10 (the t4 runtime-fixup premise applied to the 0x28264 blob path
only; the header emblem path 0x16672 was fully readable offline).
tSYSSCR-10 (2026-12-04, docs/re/_wip_tSYSSCR10.md F1-F7, offline, no
capture): THE HEADER OWNER EMBLEM IS fn 0x16420's OWN TAIL CALL, not the
0x28264 blob path t4 chased (which is why the t5 armed-zero at 0x2837d was
consistent all along). OWNER LOOP 0x165b8..0x16633 (hexdump-verified):
mask = byte[star+0x14] (t248 OR-mask); skip absent races ([0x12e19+0x1ee*r]
==-1); ACCEPT idx iff mask==(1<<idx) (sole owner) OR (race-rec ptr
[0x12e1d+0x1ee*r]==star AND mask&(1<<idx)); no owner -> NO EMBLEM (0x1663a)
AND name ink stays 0xf3 WHITE. EMBLEM = call 0x53dd8(rect{474,7,632,37},
X=0x8d=141, race, Y=3) -> raceflag.shp (lib slot word[0x6fd84], SAME lib +
T17 table as the t9J row flags) rec T17[race]=byte[0x12e17+494*race],
TRANSLATED blit 0x5cf96 through TABLE[0x10..0x13]=(c-3,c-2,c-1,c),
c=0x13+4*T18[race]; race 0 (T18=0, t9M census 622/622) -> IDENTITY on the
glyph indices 16..19 -> RAW blit exact. DEST = rect origin+(X,Y) = (615,10)
SCREEN (0x5d02b/0x5d034 add [ebp+0x14]/[ebp+0x18]; flag-record bbox L=T=0).
WITNESS: raceflag rec19 identity fits dbg-tSYSSCR9gA-a1/79_crell_after.png
375/375 opaque px EXACT at (615,10), glyph bbox x615..629 y10..34 = 15x25
EXACT, sweep max (next 0.560 at +-1px; scripts/tSYSSCR10_flagfit.py); save
60.sav Crell owner-mask 0x1 sole race 0 -> rec T17[0]=19 (pointer law,
star grid ds 0x13bc5). BONUS LAW: header NAME ink = 0xf3 white DEFAULT
(0x165b8), overridden to 0x13+4*T18[owner] ONLY when an owner was found
(0x16669) — the tSYSSCR1-F12 pal19 name fit is now DERIVED, and the port's
always-green name was WRONG for unowned stars. PORT: sysview.h
kSysHeaderEmblemX/Y + sysHeaderEmblemRec + sysHeaderNameInk; ui.cpp header
draws raceflagLib rec erec at (615,10) before the name text, name ink via
the law; pins test_sysheader_tsysscr10.cpp x4 mutation-verified 3/3
(scripts/tSYSSCR10_mutate.sh); live witness scripts/tSYSSCR10_witness.sh
PASS 375/375=1.000 + green name band; regressions t8 2048/2048 + t9i 0.997
PASS; suite 737/0. AI-team ink = the t9M ineligible seam (census vector
REFUTED; port models census-default race-0).


S4 FIELD PLANET ART — CLOSED AT MEASUREMENT tSYS2PLANETART 2026-12-07 (the
field painter's art law is measured end to end; PORT NOT YET DONE, it is the
next assignment). REFUTED THE INHERITED LEAD: fn 0x2c150..0x2ceb0 (tSYSSCR-8
"loop B", named by the prior assignment as the field-painter candidate) HAS NO
ENTRY POINT — zero E8 rel32 calls and zero u32 pointers (raw or P0=0x1bf450
relative) to 0x2c150/0x2c156/0x2c385 anywhere in work/ascend_restored.bin
(scripts/tSYS2PLANET_xref.py, tSYS2PLANET_xref2.py); the pointers landing in
that range are mid-function or relocation noise below code start 0x14bb0. THE
FIELD PAINTER IS THE DISPLAY-LIST RENDERER fn 0x1a4f8 (list win+0x1d36, called
0x1d92f), shape arm 0x1a6d8..0x1a707; branch read CORRECTED (0x1a5b3 cmp BYTE
[item],8 / JNZ 0x1a6d8 => kind 8 falls through to the leader lines, 0x1a6d8 is
the NON-kind-8 shape arm; tSYS2LANES F8 had it backwards). LAW: slotfile = the
batfx.txt name-table index (entry 0 = "data\planets.shp"); the sysview window
loads all 81 names at 0x1ad37..0x1aef6 storing WORD[wnd+0x19c6+2*i] (0x1ae4c),
count -> [wnd+0x1a8e] (0x1ade9); slot = WORD[wnd+0x19c6+2*slotfile] (helper
0x1ce1c read 0x1ce4d, bounds-checked against the NAME COUNT 0x1ce2a — so the
index is the FILE index, every planet shares the one planets.shp slot); 0xffff =
NO ART (renderer skip gate 0x1a5a3); record = 5*WORD[planet+0x16](TYPE) +
WORD[planet+0x14](SIZE) assert <55 at 0x1d4db — and planets.shp IS the matching
11 TYPE x 5 SIZE grid (all 55 records decoded: content px cycle 24/38/52/71/95
with period 5), independent confirmation of the t427 selector at a 4th site;
scale = clamp(round(16384.0*zoom/z), 32768.0, 131072.0) -> 16.16 in [0.5,2.0]
(updater 0x1bfa4 0x1c5a3..0x1c77d -> DWORD[item+0xf], FLOAT[item+0xb]=1.0 set
0x1a281); blit 0x5d5a1(surface, 0x1fc34(mgr 0x9f10c,slot), rec, x, y, 0, 0x48c44,
0, SX=SY, flags) with x=WORD[item+0x25]>>16 y=WORD[item+0x27]>>16; placement =
anchor + bbox(L,T)*scale (tA1 F2) with bbox halves cached to item+0x13/15/17/19
by 0x1a270 via 0x5e14d. 0x48c44 CONFIRMED the GIF87a surface descriptor (as
data it is code bytes) — re-confirming t5's refutation of the palette-table
reading. THE SUN/star item is built by the SAME helper one loop earlier (kind 0,
parent [0x43504], same slot table): one seam covers body and star art.
HONEST NEGATIVE (row does NOT close the WHICH-RECORD question): the offline
pixel fit does not identify the witness body's (type,size) — best exact-RGB over
all 55 records x scale 0.20..2.04 is 3.7% (rec11 @0.52) and palette-INDEX match
>90% miss, on dbg-tSYSSCR9gB-a1/79_crell_after.png (blob chroma bbox
(280,205)-(301,225), 175 px, all 175 exact 6-bit game.pal colours under the
(v<<2)|(v>>4) law). Caveats that keep this from refuting the law: the chroma
mask kept 175 of a ~360-px disc (dark half under threshold) so the compare was
PARTIAL, and silhouette IoU CANNOT discriminate (all 11 types are the same disc
outline at 5 sizes — every size-matched candidate ~0.48 IoU / 0.92 coverage).
ALSO NEGATIVE: the 25x24 selection box is NOT rec20/rec50 (both 25x24 but SOLID;
the box is hollow, fill 94/600 — consistent with tSYS2-A S5's drawn rect).
Un-read helper if a shading stage is ever suspected: fn 0x5bf71, called from
0x1a4f8 at 0x1a56d/0x1a66c/0x1a6a5/0x1a6ce (one per kind arm). docs/re/
_wip_tSYS2PLANETART.md F0..F9 + scripts/tSYS2PLANET_{xref,xref2,producer,
builder,dump_builder,fieldstores,fieldfit}.py.

D44 SYSTEM ITEM 1 "THE PLANETS HAVE NO ART" CLOSED AT MEASUREMENT + PORTED
2026-12-08 tSYS2-PLANET-ART. THE PIXEL FIT WAS THE BLOCKER AND IT IS NOW
POSITIVE — the earlier 3.7% negative (above) was a SCALE-RANGE artefact, not a
record-identity problem: the effective field scale is 0.25, OUTSIDE the probed
[0.45,2.05]. Three measurements moved it (all in docs/re/_wip_tSYS2PLANETART.md
F10..F12): (a) the 55-record size ladder is content 24/38/52/71/95 px period-5
(all 55 bboxes decoded, tA1 bbox-diff law rewrite/src/formats/shp.cpp:165-183 —
the earlier naive-header read said 11/18/25/35/47 and that was WRONG); (b) the
updater's clamp [0.5,2.0] at 0x1c5a3 is real but the renderer applies a PER-ITEM
MULTIPLIER after it — FMUL [ESI+0xb] at 0x1c767 — so sub-0.5 effective scale is
legal (16384 = 0.25 in 16.16); (c) refitting the witness blob at scale 0.20..0.40
makes rec 39 a STANDOUT at 39.8% exact-RGB vs 21.3% for the runner-up, and 39 =
5*7+4 = Crell II's (terrain 7, size 4) — the same record the tSYS2-DETAIL panel
fit independently from save RAM. RECORD LAW: planets.shp rec 5*TYPE+SIZE, TYPE =
[planet+0x16] (11 rows), SIZE = [planet+0x14] (5 cols), bounds <55 asserted
0x1d4db. The per-orbit (row,size) pair is drawn PER RECORD at world-gen: rng%5
size then rng%11 row (0x23a86/0x23a97), with the HOME planet's pair overridden
from its own record WITHOUT consuming draws (0x23ab4..0x23af1). PORT: rewrite/
src/game/campaign.{h,cpp} orbitArtRecord(star,orbit) + seedOrbitArt() on a NEW
isolated orbitArtLcg_ stream (display-only — no gameplay reader, no existing
stream advances, so gate 3l byte-identity holds by construction; the tSYSSCR-18
colonTerrain_ table CANNOT be the source, it skips home stars); rewrite/src/ui/
ui.cpp field painter now blits blitShapeScaleF(kLibs[4], orbitArtRecord(...),
pos, sysFieldSpriteScale(zs)) INSTEAD of the owner-coloured filledCircle, with
the measured paint order kept (box under body, stalk under body) and the disc
kept ONLY for the active-build marker (renderer 0x1a732 gates the disc on the
active-build fn 0x39a00) and as the no-art fallback (vendor 0xffff skip 0x1a5a3);
rewrite/src/ui/sysview.h kFieldSpriteUnitScale 0.25 / ceiling 2.0 / NO FLOOR.
PINS rewrite/tests/test_planetart_tsys2pa.cpp (4 tests, suite 844->848, 0
failed, zero warnings; mutation: scale 0.25->0.5 kills 7 checks, selector +1
kills 284). RESIDUES KEPT OPEN, named: R1 the fit is 39.8% not exact — the
vendor sub-1.0 resampler (and/or unread fn 0x5bf71, one call per kind arm from
renderer 0x1a4f8) is not nearest-on-content, the port uses nearest; R3 the SUN
gets art by the same law one loop earlier (kind-0 item, F4) — NOT ported,
queued; R4 fn 0x5bf71 unread. Row STAYS OPEN on the pre-existing named seams
(S1 device faces, My^Items emblem glyph, ship-detail k11 witness, detail-row
item art/grey-state, per-planet field-position law, star lanes).
D44-4 HOVER POPUP CLOSED AT MEASUREMENT tSYS2-HOVER + PORTED tSYS2-HOVER-PORT
2026-12-08 — PORTION CLOSED, ROW STAYS OPEN ON NAMED SEAMS ONLY (the row's
other seams are untouched): the popup is static.txt ids
3..10 (getter law aicode.md S2h) built by fn 0x1d7dc kind table image 0x1d840
{0 sun 0x1d989 'Sun %s', 1 planet 0x1db4f 'Planet %s' + '\nOwned by %s' ONLY
when the owner byte != 0xff (0x1db76 je-tail = the unowned-witness arm), ink
0x13+4*T18[owner] else 0xf3, 2 ship 0x1dc1b, 3 lane 0x1dcfd 'Star Lane'
OVERWRITTEN by 'Red Link' on (lane+0x23)&1 with ' to <star>' appended ONLY
when the chosen endpoint star is visible (0x1dd9a gate skips only the
appendage — the bare 'Star Lane'/'Red Link' witness is this arm)}, drawn by
the text drawer 0x2fb38 at FIXED (win.x1-200, win.y1-30) = (265,442) for
BatModeWnd, left-aligned, NO FRAME staged anywhere (the 'popup' is bare text
on the field), no-hover skips the staging entirely (0x1d984). HOVER HIT-TEST
fn 0x1bdb4 -> 0x1a3b8 on the PAINTED display list (win+0x1d36, the same base
the renderer 0x1a4f8 paints) iterated BACKWARD (topmost wins), RECT arm
inclusive scale*bbox+projected point, kind 4 never hoverable, [win+0xaf]
item / [win+0xb7] mode, text builder re-run on EVERY hover msg (0x1bb1a);
windows.txt state 16 has NO tooltip window class. SEAMS: H1 hit-bbox scale
constant at image offset 0x3a5 below the restored obj0 base (unreadable
offline — port uses its drawn sprite rect); H2 ship hover text (kind-2 arm
draws the (250,10) POWER/MOVES/INTEGRITY line, OQ-019 name gap); H4 the lane
red flag (ship-in-lane state) has no port model field. PORT SHIPPED
tSYS2-HOVER-PORT 2026-12-08: sysHoverHit/sysHoverText pure fns
(ui/sysview.{h,cpp}) + ui.cpp motion leg (re-hit every SDL_MOUSEMOTION in
kBatModeWnd, vendor 0x1bb1a per-event re-run) + draw leg at the cited FIXED
anchor (kBatModeWnd.x1-200, y1-30) = (265,442), line 2 +kPopupLinePitch,
left-aligned, no frame; ink 0xf3 white / 0x13 owned-planet; the invented
'[yours]/[other]/[neutral]' line at (x0+6,y1-34) REMOVED (F8: no vendor
counterpart there); lane ' to <far star>' gated on starSelectableBy(far) (the
0x1dd9a endpoint-star +0x17 twin = OQ-026 starSelVis_ map); lane band +-4 px
= SEAM H1 declared; 'Red Link' never emitted (SEAM H4); ships draw nothing
(SEAM H2). Pins sysview_hover_{text,hit,wiring}_tsys2hover, suite 851/0,
mutation 3/3 caught (lane-gate, unowned-no-line2, backward/topmost iteration).
docs/re/_wip_tSYS2HOVER.md F10. Lane CLICK targets stay queue row
tSYS2-LANES (hover is hit-detection + text only).

tSYS2-LANES-2 2026-12-08 — NO CLOSE, HONEST NEGATIVE, row STAYS OPEN. The D44
item-5 premise "there is nothing at the end of the lines to click" is NOT
explained by a lane sprite: the disassembly really does carry a kind-3 shape
blit (renderer 0x1a4f8 arm 0x1a6d8, gate WORD[item+5]!=0xffff, shape slot
item+7, scale dword item+0xf) and lanes.shp really IS batfx table index 2 with
4 records (rec0 58x58 canvas, recs1-3 118x119 content by the bbox-difference
dims law, exact-span RLE walk 11151/11151, 9149/9149, 9951/9951 —
scripts/tSYS2LANES2_lanesshp.py), BUT PIXEL EVIDENCE REFUTES the "sprite at the
dropline's top end" placement: the t338 capture is a true palettised frame (203
distinct screen colours, 203/203 exactly in game.pal at (v<<2)|(v>>4)), so
palette-index provenance is a hard test, and NO record of ANY of the four
system-view sprite libraries covers the 27 foreground indices of the 28x29 disc
at probe5's solved streak top (141,170) — lanes.shp best rec2 26/27 and only
**21.6% exact-index agreement** at the size-matched scale 0.250 over 686 painted
px (rec1 2.1%, rec3 0.5%); suns.shp best 14/27, nebulae.shp 24/27, planets.shp
26/27, none covering (scripts/tSYS2LANES2_witness5.py; witness4's footprint
metric is USELESS for sprite ID - near-black background makes a sparse mask
agree with anything, lanes 0.86 AND nebulae 0.75 both "pass"). Also measured:
the item-array initialiser 0x1d39c..0x1d482 clears lane+0x33 for every lane
each pass (stride 0x35, count [edi+0x1d2e]) so lane+0x33 is PER-FRAME state, and
the FIRST item of that array is built kind 6 with its shape slot FORCED to
0xffff = deliberately spriteless (0x1d3d8/0x1d3e1) — the leading candidate
explanation of the pixel negative, and the next probe (read the 0x1d434/0x1d460
call sites' item kinds + the 0x1ce1c shape-slot assignment for the lane kind).
The click law is banked and unrefuted: kind-3 click -> 0x1baea sends msg 0x326
with ecx=4 and push [item+1] (the lane record) to [win+0xab]+0x41 (0x56ca4);
what 0x326 DOES is unread, so NO lane-click behaviour can be ported yet.
docs/re/_wip_tSYS2LANES.md F17 (lanes.shp = batfx idx 2), F18 (blit arm +
hit-rect law, placement claim REFUTED by F19), F19 (the pixel negative + the
0x1d39c lead).

tSYS2-LANES-3 2026-12-08 — NO CLOSE, but the assignment's premise is REFUTED and
the row's next probe is now NAMED. Read (A) (the item builder's shape-slot
assignment) answers the question that was asked and reverses its premise: the
kind-3 LANE ITEM IS NOT SPRITELESS. Builder 0x1ce1c is an accessor — class in
EBX, record in CX, slot = WORD[obj+0x19c6 + 2*class] (0x1ce4d) — and 0x1a270
stores WORD[item+5]=slot (0x1a318) and DWORD[item+7]=record (0x1a321); the lane
call site 0x1d638 passes CLASS 2 with record = lane+0x23 & 3 (0x1d612..0x1d627).
The class->library map is batfx.txt's line order read through config key 1000
(loader 0x1ae05..0x1ae5f: 982 parses the COUNT, 1000 each NAME — corrects F12),
line 2 = data\lanes.shp, which has exactly 4 records = the selector's domain.
F19's "deliberately spriteless" lead was an INDEXING ERROR: the forced
WORD[item+5]=0xffff at 0x1d3e1 belongs to item[0] (kind 6), which never reaches
the builder; esi advances +0x35 at 0x1d3f0 and 0x1d406, so the builder call at
0x1d434 acts on item[2] (the kind-0 star, class 1 = suns.shp, record
WORD[system+0]). Cross-check that pins the mapping independently: the planet call
site 0x1d460 passes class 0 with record 5*TYPE+SIZE (0x1d4cf/0x1d4d4, bound <0x37)
— the builder side re-derives the CLOSED tSYS2-PLANETART record law.
NOTHING IN THE PRODUCER/UPDATER SKIPS THE BLIT: gate = item+0x33 bit3, bit2, then
slot==0xffff (0x1a575/0x1a585/0x1a5a7); writes to [reg+0x33] in 0x1a000..0x1e000
are only 0x1d3b8 (clear all), 0x1d52f (clear bit0), 0x1d662 (set bit0) and the
producer tail &= 0xfb; scope caveat — 23 `or BYTE [reg+0x33],N` sites exist at
0x178c7..0x19f1f (t429: batmode.cpp window, same offset, different class), so
this is a producer/updater-scope finding, not a whole-image law. Scale is not an
excuse either: the only item+0xf writers in range are 0x1c349 (=0x10000) and
0x1c77d (clamp(dist)*[item+0xb]) and the kind-3 arm 0x1c607 flows into the
latter. F19's PIXEL MEASUREMENT STANDS (no lanes/suns/nebulae/planets record
covers the disc's 27 fg indices at scale 0.250) — what is refuted is its
INTERPRETATION. Three named untested holes carry the row forward: P1 lanes.shp
rec0 (the 58x58 canvas) was never tested although lane+0x23&3==0 selects it;
P2 the witness fixed scale at a guessed 0.25 instead of the measured
distance-dependent law; P3 the blit anchors at the PROJECTED STUB POINT
WORD[item+0x25/0x27]>>16, which per F14's dropline geometry may be the streak's
BOTTOM end, not the top end the witness solved for. Read (B) msg 0x326 = VIRTUAL
DISPATCH, no static handler: 0x56ca4 resolves [0x7a35c + edx*12 + 4] (edx = the
caller's [[win+0xab]+0x41], NOT the ecx arity) and calls vtable slot 2
([target+0xa7]+8); the target table is runtime-registered by name (0x3aaf9..
0x3ab1f loop -> 0x56ce4 name-match walk, 0x400-entry bound) and the 4-byte
literal 0x326 appears at exactly 7 sites with ZERO jump tables, so the EFFECT
needs a live-RAM read — do not guess a lane-click behaviour. The click CONTRACT
is portable: gate on click-mode [win+0xb7] in {2,3}, clear it, send msg 0x326
arity 4 with the lane record, then rebuild (0x1d39c) + repaint (0x1d7dc); the
sibling planet leg 0x1ba71 sends the SAME msg with arity 2, so 0x326 is a generic
map-object message discriminated by arity. docs/re/_wip_tSYS2LANES-F20.md
(builder/slot law + dispatch law) and _wip_tSYS2LANES-F21.md (gate law + the
three holes). REFUTED-ROUTES tSYS2LANES-2 entry AMENDED (the footprint-match ban
stands; the "spriteless by design" inference is withdrawn).

tSYS2-LANES-4 2026-12-08 — D44 ITEM 5 ART HALF **CLOSED AT MEASUREMENT +
PORTED**. The lane marker at the end of the dropline is MEASURED, not inferred:
lanes.shp RECORD 0 at scale16 16100..16112 (0.2457), CENTRE-ANCHORED on the
lane's projected stub point, reproduces the on-screen marker with **664 of 664
painted pixels at identical palette indices** — runner-up rec2 55.0%, rec1 2.7%,
rec3 0.8% — and the match is UNIQUE (exactly four scale16 values reach 1.0,
only phase 0.0, only one placement) and REPRODUCES ON THE SECOND STREAK (right
disc x383..412 y189..218, same scale band, 664/664).
scripts/tSYS2LANES4_witness8.py; the F21 three-parameter re-test, and all three
of its predictions were right:
 (P1 THE RECORD) F19's loader silently DROPPED rec0: its k==0 branch used the
    REFUTED raw-u32-pair dims law, so `p == e` failed and rec0 never entered the
    tested set ("lanes.shp 3 decodable recs"). Under the SHIPPED header law
    (rewrite/src/formats/shp.cpp:161-183 — for k==0 the RLE stream starts at
    rec+0x08 and the bbox quad sits at stream-0x10 == rec-0x08, the spare final
    directory slot that tsz = 8*(count+1) leaves over) rec0 walks 10276/10276
    BYTES EXACT as 118x118 content at bbox L-59 T-59 R58 B58, 10949 opaque px,
    52 indices, blue family, NO pal218 (scripts/tSYS2LANES4_rec0.py). AND the
    live save SELECTS it: lane+0x23 & 3 over all 58 lanes of 56.sav is
    {0: 50, 1: 8} and all three viewer-admitted Icarus lanes (lane0->Vega,
    lane22->Pulveran, lane33->Willy) are lane+0x23 == 0x00 -> REC 0. The
    records F19 tested were the wrong records.
 (P2 THE SCALE) the F11 law 16384*zoom/z is right; the measured value here is
    0.2457 (= zoom/z 0.9829 for this capture), and F19's FIXED 0.25 renders
    30x30 where the vendor drew 29x29, which alone destroys an exact-index
    match. The measured value is a BAND (round(118*s) is constant across
    16100..16112) — the exact zoom/z ratio is not separable from it.
 (P3 THE POSITION) probe5's solved "streak top" (141,170) is 15 px INSIDE the
    line. Measured from the capture with palette index 0 as the only background:
    the marker is a SOLID 30x30 disc at x125..154 y125..154 (672 non-bg px of
    900) and the pal-144 dropline's FIRST pixel is (141,155) — the disc's bottom
    row abuts the line, so the anchor is the disc CENTRE (139.5,139.5), which is
    the projected stub (F14/F20 CONFIRMED). F19 searched y 150..190 and never
    covered the sprite. F19's earlier "29.7% coverage, so dithered" reading was
    witness2's luminance-threshold background class swallowing the marker's own
    dark shading.
PORT (ui.cpp + ui/sysview.{h,cpp}): lanes.shp loaded as its own library (its
batfx line index 2 is not in the screenShapeLib name table that bounds
libFor()); the lane-dropline draw loop blits rec kLaneShapeRecord (=0, the
measured live selector) at ld.top (the projected stub) with
sysFieldSpriteScale — the same item+0xf scale law the planets use; and the lane
HIT TARGET becomes the sprite bbox (renderer RECT arm 0x1a44c inclusive about
the projected point), replacing the invented +-4 px band, which survives only
as the no-lanes.shp fallback. Pins lanesprite_{rec0_identity,measured_scale,
hit_rect,noart_fallback,wiring}_tsys2lanes4, suite 857/0.
STILL OPEN ON THIS ROW: (a) the msg-0x326 EFFECT (the click's behaviour) is
unread — virtual dispatch, needs live RAM (F20 sec 7 unchanged); (b) SEAM L1
CLOSED tSYS2LANES-7 2026-12-10 — the port's game::Lane CARRIES the flag now
(Lane::connector, set by the union-find merge pass at map build; see the
tSYS2LANES-6/7 entry above), so lane+0x23 & 3 has a port analogue and the
system-view marker selects rec 1 for connectors; the bit0 semantic seam G4 is
CLOSED too (tSYS2LANES-5/6: creation provenance, not transit); (c) seam G2
(the full 3D system-camera fit) unchanged; NAMED RESIDUE tSYS2LANES-7
CLOSED AT MEASUREMENT + PORTED tSYS2LANES-8 2026-12-10: the "two cap tables
0x88f76/0x63c6" are ONE WORD table (0x88f76-0x82bb0==0x63c6 — the image vs
data-segment windows on the same table, pointer-law relation); VALUES
MEASURED {6,6,6,6,4,4,4,4,4,4,3,3,3} (13 entries; RAM WORDs at DS+0x63c6
byte-identical to the exe image in 643 banked saves,
scripts/tSYS2LANES8_measure4.py); INDEX = star record +0x00 (record base =
name-0x1c), domain 0..12 measured over 32150 star samples == the 13 starstat
types (tier-aligned: means 2.57-2.62->cap 6, 2.05-2.20->4, 1.62-2.04->3; the
index IDENTITY is tier-consistent inference, the cap BINDING is measured:
per-class observed max degree never exceeds the table and saturates it —
class 9 at 4 in 623 samples, class 11 at 3 in 2532); THE CAP BINDS EVERYWHERE
(0x21b2c/0x21b45 refuse at count==cap in find-or-create, 0x23e96/0x23f1b skip
saturated candidates in the generator, 0x24558/0x24590 select bridge members
by REMAINING SLACK in the group pass — the tSYS2LANES-7 premise "connectors
bypass the cap" is REFUTED; no-slack group = vendor assert 0x2a428(0x614,
0xc4a)); [star+0x44] IS the creation counter == live pool degree (0 violations
/ 32150 stars under the CORRECTED endpoint key record=endpoint+H per the
pointer-value law — the tSYS2LANES6 key name=endpoint-0x1c was off by 0xC0,
which is also what produced its phantom-slot story: the phantom endpoints are
the first stars' lanes, G3c RESOLVED); PORTED laneClassCap + cap-gated greedy
+ cap-gated connector pass + the MEASURED HEAD LAW (generator emits exactly
n_stars head lanes — census law flag==index>=n_stars, 50/50 in both unique
vendor maps, so vendor total mean degree = 2+2*conn/n = 2.32/2.24; the old
2.225 band was the starstat lanes-COLUMN mean, heads only); pins
lane_class_cap_table_tsys2lanes8 + lane_class_cap_binds_generated_galaxies_
tsys2lanes8, MUTATION-CAUGHT 4/4 (gate off-by-one 81 fails, connector-bypass
44, table value 3, head-target 3), suite 900/0; docs/re/_wip_tSYS2LANES8.md
F1-F6b; REMAINING NAMED SEAM: the vendor head graph is per-CLUSTER (7
components, connector count 8/6) while the port head is distance-greedy
(conn 9-18) — the cluster generator itself is a separate law; and the lane-
depth bias mapping (vendor ds:0x105e = -1500 camera-centring vs the port's
kStandoff 1760) is a mapping, not a law — the LADDER SHAPE is ported exactly.
docs/re/_wip_tSYS2LANES-F21.md F22 (rec0 decode law + the loader artifact),
F23 (the live selector + the true marker position), F24 (the 664/664 match).

tSYS2-LANES-9 2026-12-10 — THE GENERATOR'S ACCEPTANCE LAW **CLOSED AT
MEASUREMENT + PORTED**; its cluster-structure framing **CLOSED AS A NON-
QUESTION**; and two tSYS2LANES-6/8 claims about the head law and the tail
**REFUTED**. docs/re/_wip_tSYS2LANES9.md F1-F4, scripts/tSYS2LANES9_sim.py +
_tie.py + _tie2.py + _metric.py + _flag.py.
  THE LAW (F1 static 0x23e00..0x24015 read end-to-end, F2 measured): the
generator is ONE GLOBAL PASS in star-index order (caller 0x234a4 calls it once
after zeroing the lane pool at 0x234b5; group builder 0x24018 and connector
pass 0x2446c run AFTER at 0x2350c/0x23513) — for each star A: skip A entirely
if count[A]==cap[class[A]] (0x23e96); scan B in index order skipping B if a
lane A-B exists (adjacency matrix game+0x32ddb, diagonal pre-set 0x23e3a) or
count[B]==cap[class[B]] (0x23f1b); score d = TRUNC(sqrt(dx^2+dy^2+dz^2))
(0x76da0 sqrt + 0x76e08 frndint with control-word high byte 0x1f -> bits
8..11 = 0b1111 -> PC=11 extended, RC=0b11 TRUNCATE TOWARD ZERO); accept on
STRICT d<best (0x23fbc `jle` -> LOWEST STAR INDEX WINS TIES), initial best
5000 = a real distance ceiling (0x23ea0, unexercised by either vendor map ->
static-only reading); create A-best via find-or-create 0x21ad8 -> 0x24834
(148-lane pool cap cmp 0x94). NO RNG, NO distance sort, NO cluster input.
  MEASURED 100/100 (scripts/tSYS2LANES9_sim.py): the transcription reproduces
BOTH unique vendor maps' head-edge sets EXACTLY — 50/50
bank-play-20261111/49.sav and 50/50 bank-t273-tutorial645/48.sav — INCLUDING
the pool creation ORDER edge-for-edge and the head component count (6 on both
maps, matching). THE TRUNCATION IS THE DECISIVE VARIABLE
(scripts/tSYS2LANES9_metric.py, 100 picks): truncate 100/100;
round-to-nearest-even 99/100; raw float 99/100; squared 99/100; manhattan-3D
83/100; chebyshev-3D 83/100; 2D-xy 33/100 (z is REAL). The single divergence
under every non-trunc metric is campaign Oslo (idx 25): Mukwonago 218.411569
vs Vega 218.873133 truncate to a 218/218 TIE that the strict `jle` breaks
toward the lower-index Vega, which is the edge the save contains. TIE-BREAK
DIRECTION MEASURED, not assumed: flipping to >= scores 98/100. Falsified
alternatives for that divergence: position drift (star idx/x/y/z/class tuples
byte-identical across all 20 campaign-bank saves, max drift 0.0), cap
saturation at Oslo's turn (Mukwonago class 5 cap 4 held count 2 — admissible),
pool-order-is-not-creation-order (head lanes occupy pool slots 0..n-1 in
exactly the generator's creation order: 50 distinct first-endpoints over 50
edges, every star exactly once).
  "THE CLUSTER STRUCTURE" IS AN EMERGENT OUTCOME, NOT A LAW TO FIND: 6
components on both vendor maps is what mutual-nearest-picks produces
(A->B and B->A form a 2-cycle component); tSYS2LANES-8's guess was right and
is now measured. tSYS2LANES-6's "7 components" was computed under the
off-by-0xC0 key and is superseded (corrected count 6, both maps).
  REFUTED tSYS2LANES-6 F4 / tSYS2LANES-8 F4 "THE TAIL IS THE MERGE SET,
0/8 AND 0/6 REDUNDANT" (F3, scripts/tSYS2LANES9_flag.py, flag byte lane+0x23
bit0 read directly): the flag law itself reconfirms (flagged indices are
EXACTLY index>=n_stars: campaign 50..57, tutorial 50..55), but the campaign
head has 6 components needing 5 merges while its tail has 8 edges -> 5 merges
+ 3 REDUNDANT cycle-closers (Phoebe-Willy, Philadelphia-Shlupp,
Vernunft-Atropos); the tutorial tail 6 edges -> 5 merges + 1 cycle-closer
(Sarsaparilla-Icarus). The old figure was arithmetically impossible and tSYS2
LANES-8's "the numbers survived the key fix" was true of the graph but the
NUMBER carried was already wrong. So the vendor's group pass adds
(components-1) merges PLUS extra redundant links, and THE LAW SELECTING THOSE
EXTRAS IS UNMEASURED — that is the new named seam (0x2446c's own
nearest-member selection 0x245b9..0x24697), and it is what the port's
merge-only Kruskal tail does not model.
  REFUTED tSYS2LANES-8 F6b "THE HEAD LAW IS head == n_stars EXACTLY": that was
an observation on two maps, not the law. The law is AT MOST ONE head lane per
star (0x23e96 skips a capped A outright, 0x23fd5 an A with no admissible
candidate), so head <= n_stars; the vendor maps land head == n because no
vendor star was capped at its own turn. Port over 200 seeds: head 47..50 (mean
49.77), head components mean 5.92 (vendor 6), connectors mean 4.92 (vendor 8/6
of which 5 merges each), mean degree 2.187 vs the vendor's measured 2.32/2.24
— the residual gap is the unmeasured redundant-link law, NOT a head defect.
  PORTED: rewrite/src/game/mapgen.cpp head pass = the transcribed loop
(star-index order, adjacency matrix, both cap gates, distTrunc3 = truncated
3-D distance, strict < tie-break, 5000 ceiling kept verbatim); the old
distance-sorted cap-capped greedy head is GONE. The connector pass keeps its
2-D Kruskal form (its vendor analogue 0x2446c selection law is the unmeasured
seam, so no unmeasured metric was substituted). Pins
test_laneconn_tsys2lanes9.cpp (lane_head_pass_is_the_vendor_nearest_neighbour_
law_tsys2lanes9 replays the vendor loop against 25 port seeds and requires the
head set to match EDGE-FOR-EDGE, with a tie-counter guard so the tie-break
half cannot pass vacuously; lane_head_pass_adds_at_most_one_lane_per_star_
tsys2lanes9 pins head <= n and requires head < n to actually occur),
MUTATION-CAUGHT 4/4: metric round-to-nearest instead of truncate -> 6 fails,
tie-break >= instead of < -> 10 fails, A-side cap gate removed -> 36 fails,
2-D metric -> 34 fails. RE-PINNED to the corrected law:
test_laneconn_tsys2lanes7 check (2) relabelled as a PORT invariant (the vendor
tail is NOT merge-only), check (6) and lane_class_cap_binds_generated_galaxies
headN == n -> headN <= n with a measured floor of n-4, mean-degree identity
2*(head+conn)/n; test_mapgen galaxy_invariants band 2.2.. -> 2.05..2.45
(measured port mean 2.187). Suite 902/0.

 tSYS2-LANES-10 2026-12-11 — THE GROUP/CONNECTOR PASS 0x2446c CLOSED AT
 MEASUREMENT + PORTED: the redundant tail links tSYS2LANES-9 named as the
 open seam are now REPRODUCED EDGE-FOR-EDGE AND IN CREATION ORDER on both
 vendor maps. docs/re/_wip_tSYS2LANES10.md F1-F7, scripts/tSYS2LANES10_sim.py
 (+ tSYS2LANES10_state.py, probe_tsys2lanes10_port.cpp).
   THE LAW (F4, static 0x234a4/0x24018/0x241fc/0x2446c read end-to-end; F5,
 measured): the caller 0x234a4 runs the group pass REPEATEDLY until the lane
 graph is ONE COMPONENT. The loop counter is NOT a parameter: 0x30701+0x26d0
 == 0x32dd1, so the group builder's memset at 0x2402f zeroes the group-count
 WORD itself and 0x24070 incs it per flood root; the caller's `mov WORD
 [ecx+0x32dd1],2` at 0x234cd only FORCES the first entry, and the test at
 0x234d6 re-reads the rebuilt count every iteration (the tSYS2LANES-10 first
 reading of 0x32dcf>>16 as a pass counter was WRONG and is corrected in
 _wip F1b/F4a). ONE PASS emits EXACTLY n_groups lanes (outer loop i =
 0..n_groups-1, create at 0x244dc..0x247dd unconditional) — NOT n_groups-1 —
 which is mechanically WHY the tail contains cycle-closers: the adjacency
 matrix game+0x32ddb is memset only by the head generator (0x23e1b) and never
 inside the loop, so a later group in the SAME pass can close a cycle an
 earlier group opened. Per group i: SOURCE = max-slack (cap[class]-deg) member
 (0x24590/0x24597, best starts 0 so slack must be > 0, 0x2458a `jle` -> FIRST
 member wins ties); HUB GROUP = argmin over j!=i of TRUNC(sqrt(|pos(SOURCE) -
 centroid(j)|^2)) (0x245ff..0x24687, centroid = float32 sum in member order *
 (1/count) at 0x240e5..0x2419b; hub distance uses the SOURCE MEMBER's
 position, not group i's centroid); TARGET = argmin over the HUB group's
 members in MEMBER ORDER of the same truncated distance to the source,
 skipping already-adjacent (0x246e4) and ZERO-SLACK (0x2479c `je`) members,
 first wins ties; create via the capped 0x21ad8 (refuses at cap either side,
 148-lane pool cap 0x2485f), flag lane+0x23 |= 1 (0x247f7). Groups =
 components of the CURRENT graph, group index = flood discovery order over
 star-index order, member order = DFS pre-order of 0x241fc over lane slots in
 CREATION order. `[ecx+0x190]` is the hub group's MEMBER COUNT, not a
 threshold (closes the _wip F1 open question).
   MEASURED (scripts/tSYS2LANES10_sim.py replays the law on the vendor head
 edges of both bank maps): campaign 49.sav tail 8/8 EXACT set AND creation
 order (pass 1: 6 groups -> Oslo-Mukwonago, Vernunft-Buntrusol,
 Smorgasbord-Zilker, Phoebe-Willy, Feculon-Sarsaparilla, Philadelphia-Shlupp
 [2 of these 6 already close cycles]; pass 2: 2 groups -> Corncob-Millitrin,
 Vernunft-Atropos [1 closer]); tutorial 48.sav tail 6/6 EXACT set AND order
 (single pass of 6 groups; Sarsaparilla-Icarus the closer). The K=2/K=1 pass
 counts are EMERGENT from the loop, not parameters. MUTATION BATTERY (F6):
 breaking any of {hub-by-centroid, max-slack source, source-position hub
 distance, zero-slack target skip, n_groups-per-pass, the repeat loop} breaks
 reproduction on at least one map; the tie-break directions (target/hub
 first-vs-last-wins), the 0x246e4 adjacency skip, and trunc-vs-round on the
 TAIL metric have NO witness in these 14 edges — kept as transcription
 fidelity, NOT citable as measured.
   PORTED: rewrite/src/game/mapgen.cpp connector pass REPLACED — the merge-only
 Kruskal completion is gone; the transcribed pass runs (groups in flood order,
 members in DFS pre-order over creation-order slots, max-slack source,
 centroid hub, nearest non-adjacent non-full hub member, capped create, loop
 until one component; distance = float32-difference truncated 3-D,
 distTrunc3f). Measured on the port over 200 seeds x 50 stars
 (scripts/probe_tsys2lanes10_port.cpp): tail mean 6.54 (was 4.92 merge-only;
 vendor maps 8 and 6), redundant tail edges mean 1.62 (vendor 3 and 1), mean
 degree 2.252 (was 2.187; vendor 2.32/2.24), head mean 49.77 unchanged, 0
 duplicate lanes, 0 disconnected galaxies. Pins:
 tests/test_laneconn_tsys2lanes10.cpp
 (lane_connector_tail_carries_cycle_closers_tsys2lanes10 — at least one seed's
 tail MUST contain a cycle-closer, a merge-only implementation FAILS it:
 mutation-verified by skipping cycle-closing edges -> seeds_with_closers == 0
 -> FAIL, revert -> pass; plus tail >= headComps-1, cap law per star,
 connectedness; lane_connector_pass_is_deterministic_tsys2lanes10);
 test_laneconn_tsys2lanes7 check (2) RE-ANCHORED from the refuted merge-only
 invariant to nConn >= headComps-1 (its own comment predicted this
 re-anchoring). Suite 904/0.
   RESIDUE (row stays OPEN): vendor exactness is TWO maps (14 tail edges) —
 a third map with a different pass count K would be the next witness; the
 tie-break clauses above are unmeasured; the group builder's assert paths
 (no-slack group 0x245a4, no-hub 0x2469d, no-target 0x247c0, 100-member group
 0x2443c, 24-group cap 0x2440c) are release-logged no-ops never exercised on
 the two maps, ported as `continue` guards.

 tSYS2-LANES-11 2026-12-11 — CONNECTOR PASS LAW WITNESSED ON 40 INDEPENDENT
 MAPS; ALL FOUR UNWITNESSED CLAUSES MEASURED (offline replay, scripts/
 tSYS2LANES11_replay.py + tSYS2LANES11_dense.py, docs/re/_wip_tSYS2LANES11.md
 F1-F6). The bank-*/r1sav-* dirs named by the task hold only TWO distinct star
 layouts (623+20 saves of the same two maps — F1), but the whole work/ tree
 holds 40+ distinct vendor maps (F1b sampled census 1169 saves/403 dirs; the
 r1deep/r1ad/r1size/r1dens capture series each generated their OWN map, all
 size options of OQ-012(a): n=15/25/50/75/100). find_star_names' 61-name cap
 (r1_star_table.py k>60) had hidden the dense maps — cap raised in the replay
 script, records validated idx==k & cls<13 & |xyz|<5000 (100/100 valid on the
 n=100 maps; head-lane counts 73..75 on n=75 honour head<=n, t9 law).
 REPLAY: 40/40 distinct maps reproduce the actual tail EXACTLY as a SET AND IN
 CREATION ORDER (K=1 x22, K=2 x18, none >2; every map carries >=1 cycle-closer
 — 1x28, 3x10, 4x2). MUTATION BATTERY — ALL FOUR tSYS2LANES-10 residues
 CLOSED: C1 target-tie FIRST-WINS MEASURED (last-wins breaks 50-star map
 de78386ca079 where the tie fires); C2 hub-group-tie FIRST-WINS MEASURED (tie
 fires on the 75-star map work/r1/RESCUE-sessionA-t478/41.sav, last-wins swaps
 Bob--Philadelphia -> Bob--Rhovid, breaks set-equality); C3 adjacency skip
 0x246e4 MEASURED (removing it breaks 355749d0a941 where it fires; fires 8x
 across the corpus); C4 tail metric TRUNC-vs-round MEASURED (round-half-up
 changes a mid-pass argmin on the same 75-star map, Chippendale picks Pendulon
 over Ribulon, breaks set-equality — tail truncation matches the head metric's
 t9-F2 truncation). Provenance note: the C2/C4 witness map's dir is named
 RESCUE (rescued session); the lane graph is intact (clean flag split, 0
 dropped lanes) and the law reproduces it edge-for-edge, which is itself the
 evidence mapgen generated it. No rewrite delta (the port already transcribes
 the law; no code change this iteration). RESIDUE (row stays OPEN): the group
 builder's assert paths (no-slack group 0x245a4, no-hub 0x2469d, no-target
 0x247c0, 100-member group 0x2443c, 24-group cap 0x2440c) fire on NONE of the
 40 maps — unwitnessed by construction on vendor maps, ported as `continue`
 guards.


D44 ITEM 6 (row click blanks ALL right-rail button art) — **CONSOLE-HALF
CLOSED AT MEASUREMENT + PORTED** tSYS2-ROWCLICK 2026-12-09; the row's
"navigates nowhere" half is EXPLAINED by the same measurement (the console was
invisible, so the buttons the user reached for were gone — the row-click SELECT
law itself was already ported at tSYS2-A and is witnessed working). docs/re/
_wip_tSYS2ROWCLICK.md F1..F8.
  MEASURED (banked vendor witness pair work/r1/dbg-tSYSSCR9gA-a1-20261203-
  021902/79_crell_after.png -> 81_row_after.png, a real vendor row click on
  Crell II; per-band changed px over x466..639, re-measured this iteration):
  hdr 0-49 6146 | row1 55-85 5194 | row2 103-133 4885 | list 142-394 16286 |
  gap 395-402 0 | row4 403-433 0 | row5 442-472 0, and the console face art
  survives byte-identical (non-bg px 13746 before == 13746 after over
  y395..473). THE VENDOR NEVER BLANKS THE CONSOLE. The port lost 3844 px
  (row4) + 3131 px (row5) to the (16,16,24) backdrop — reproduced live
  (scripts/tSYS2ROWCLICK_witness.sh, /tmp/trowclick) before the fix.
  THE LAW (F5b): the discriminator is the windows.txt PARENT, not a pixel
  threshold. extracted/ascend00/windows.txt ln 1193..1420 splits the 17
  state-16 console records EXACTLY along the measured boundary: PARENT
  BatModeWnd (the FIELD window, rect 7,7-465,472) owns TOGGRID 557,403-587,433,
  BATROTLEFT 479,403-493,433, BATROTRIGHT 494,403-509,433, BATZOOMIN
  518,403-548,418, BATZOOMOUT 518,419-548,433, TOGELEV 596,403-626,433,
  RECENTER 596,442-626,472, ABANDON 479,442-548,472 (8 records, all y0>=403);
  PARENT BatControlWnd (the rail window whose FRAME the detail repaint
  replaces; its own rect is 0,0-0,0 parent-only) owns Pass 479,55-522,85,
  Repeat 531,55-574,85, Auto 583,55-626,85, My^Items 479,103-548,133,
  Other^Items 557,103-626,133, W 479,103-509,133, S 518,103-548,133,
  Z 557,103-587,133, I 596,103-626,133 (9 records, all y1<=133). CAUSE:
  fn 0x16420's mode!=0 detail repaint covers the BatControlWnd frame region
  (body rect {466,0,639,94} + the k19 frame record 174x141 at (466,0),
  _wip_tSYS2DETAIL F6/F13) and BatModeWnd is a window it never touches.
  PORT (ui/sysview.h SysCtlParent + the verbatim `parent` field on every
  kSysCtl entry + sysCtlSuppressedInDetail(); ui/sysview.cpp the 17 PARENT
  values; ui.cpp the button-face loop gates on the PARENT predicate instead of
  the whole-rail `!sysDetail` loop condition that caused the defect). PINS
  rewrite/tests/test_rowclick_tsys2rowclick.cpp x4 (table-vs-hand-table, the
  partition law with the 8/9 census + the y-band corollary, a windows.txt
  parse pinning each record's NAME+PARENT+rect triple, and a wiring pin that
  fails if the whole-rail gate returns). MUTATION PROOF 2/2 CAUGHT: predicate
  -> `return true` = 17 failed checks over 3 tests; the original loop gate
  restored = the wiring pin fails both arms. Suite 861/0. LIVE WITNESS PASS
  (scripts/tSYS2ROWCLICK_witness.sh /tmp/trowclick4): console bands 0 changed
  px and 5394->5394 face px each (the vendor's numbers), the upper-rail detail
  laws still fire (row1 5220 vs vendor 5194, row2 4881 vs 4885), and clicking
  BATROTLEFT after a row click moves the camera (yaw 0.00 -> 0.03).
  STILL OPEN ON THIS HALF (F8, NOT closed): the port's detail-mode HEADER and
  LIST bands are SARSER than the vendor's — non-black px y0..49 port 2912 vs
  vendor 5654, y55..85 port 835 vs 3071 (same bboxes), list changed px 1605 vs
  16286 — because the detail body disc/emblem/object-name repaint and the
  build-slot row ART are the pre-existing tSYS2-DETAIL named seams (detail-row
  item art, the 0x39b6c grey state, the emblem-box owner ramp, detail row
  pitch). Pre-existing, not a regression from this fix, and out of scope for
  item 6; it is the same named-seam list already open on this row.

- SEAM BG-2 (the vendor focal) CLOSED AT MEASUREMENT + PORTED tSYS2FOCAL-1
  2026-12-11, and the background gauge CORRECTED (docs/re/_wip_tSYS2FOCAL1.md
  F1-F9; scripts/tSYS2FOCAL1_cob.py, tSYS2FOCAL1_win.py, tSYS2FOCAL1_pitch.py).
  THE FOCAL IS A SHIPPED VIEWPORT-FOV CONSTANT, NOT A FITTED GAUGE:
  [win+0x4e6e] = 726.2952270507812 is BIT-EXACTLY float32(229 / tan(35.0deg/2))
  — 229 = half the BatModeWnd width (the window's own head words rect
  7,7,465,472 read out of the save: 465-7 = 458 = 2*229), and 35.0 is the float
  immediately BEFORE it in the vendor record; 14 copies in ascend02.cob, TWO
  PER TSV BLOB in all seven (battle/beginnew/galactic/planet/ship/species/
  tutintro — so NO per-resolution/per-view focal law exists, the assignment's
  per-resolution hypothesis is an honest NEGATIVE), all 14 the same value,
  neighbourhood {…,1.0, 35.0, FOCAL, 1.0, 100000.0, …}. THE WRITER IS THE
  RECORD COPY: the save's window block holds that record's float lattice at the
  SAME relative offsets (rotation pair 0.948683/-0.316228 at win+0x4e56..6a =
  (3,1)/sqrt(10), FOV at +0x4e6a, focal at +0x4e6e, 1.0, 1e5), which is why no
  `mov [reg+0x4e6e]` literal exists anywhere in the image (12 refs, all reads).
  THE PORT'S F16 GAUGE WAS THE WRONG QUANTITY AND THE WRONG TILT: 0x53374 is
  decoded verbatim (out = round(f*coord/depth + 0.5) + centre, ONE f for both
  axes, centre = sar16[win+0x4f20/0x4f22] = the RECT CENTRE (229,232) -> screen
  principal point (236,239), both passes), and the window's OWN camera vector
  [win+0x4f02/06/0a] = (0, 0.3162277, 0.9486833), |v| = 1.0000000, atan2 =
  18.434948 deg = atan(1/3) — the camera tilt is 18.43 deg, NOT the 30 deg the
  port's seam-S7 assumption used. The 0.94726 ratio the assignment asked about
  IS cos(atan(1/3)) = 0.948683: the port's fitted B*s0 = 766.7293 equals
  f/cos(tilt) to 0.15% (726.2952*1.0059), and the plane row law y = H + B/(DC+Y)
  is TILT-INDEPENDENT (the -C and +h*tan t terms cancel at z=0, F13(b)), which
  is why the t338 grid fit could never see the tilt error — it hid inside the
  one free parameter (kSunLiftCells 5.4 -> 5.60 re-solves the same sun row
  237.4 at the true tilt). CROSS-CHECK THE MEASURED TRIPLE AGAINST THE CAPTURE
  (the decisive evidence, independent of the record): with f = 726.2952, tilt
  atan(1/3), principal row 239, the horizon (elevation 0) lands at row
  239 - f*tan(atan(1/3)) = -3.10 vs the horizon the t338 capture fit produced
  from grid pixels on its own, H = -4.50 (_wip_tSYSSCR2.md F9, 27/27 ladder
  rows exact) — 1.4 px AGREEMENT, where the old triple (f=766.73, tilt 30,
  Hc = 438.2) hit -4.5 only BY CONSTRUCTION (Hc was DEFINED as H + f*tan30, no
  predictive content). PORTED: systemBackground + systemNebulae now use the
  measured triple (focal 726.2952271, principal point rect-origin + (229,232),
  sin/cos = 1/sqrt(10), 3/sqrt(10)); pins bgstars_law/cull_law_tsys2bg +
  nebring_elevation_band updated to the measured tilt and band (rows 7..472 ->
  elevations -0.72..-36.22, all nine ring records still inside), nebring golden
  positions re-anchored (rec6 (44,83)->(64,68), rec7 (238,201)->(236,168) — the
  x-shift 238->236 IS the measured principal column); suite 905/0. The object
  pass (fieldProject, the capture-fitted grid law H/B/DC/R/s0) is UNTOUCHED:
  its fit is independent and still reproduces 27/27 ladder rows; what changed
  is the BACKGROUND pass, which had no capture witness and was using the
  fitted B*s0 as if it were the vendor focal. RESIDUE (named, row stays OPEN):
  the object pass still uses the FITTED gauge (H=-4.5/B=15831.7/DC=48.60/
  R=13.98/s0=0.04843, F9) rather than the vendor's camera record; re-fitting
  the object pass at tilt atan(1/3) (h = cos30/s0 -> h = cos(t)/s0 = 19.589,
  kSunLiftCells 5.4 -> 5.60) is a SEPARATE measured change with its own
  tSYSSCR2 witness obligations — NOT done this iteration, and the F9 grid fit
  remains the authority for the object pass until it is redone.
  RESIDUE TESTED, FIT KEPT, NAMED SEAM RENAMED FOCAL-3 — tSYS2FOCAL-2
  2026-12-11 (docs/re/_wip_tSYS2FOCAL2.md F1-F5; scripts/tSYS2FOCAL2_joint.py,
  tSYS2FOCAL2_diag.py modes A/B/C/D; offline against
  work/r1/dbg-t338-20261107-224027/10_state16_screen.png, NO new capture).
  THE JOINT PREDICTION IS FALSIFIED AS A REPLACEMENT: baseline reproduced
  (F9 F1 = 0.8121 vs recorded 0.8123; free-5 hill-climb from F9 reaches only
  0.8130, so F9 SITS AT THE METRIC'S OPTIMUM); the assignment's naive
  record-derived gauge (H=-3.10, B=f*h/cos t=15808.0, DC=44.81) scores
  F1 = 0.4208, and its derivation contains an ALGEBRA ERROR — the perspective
  row law row(Y) = p - f*tan t + f*h*sec^2 t/(D + h*tan t + Y) gives
  B = f*h/cos^2(t) = 16663.2, NOT f*h/cos(t) (the assignment's 15808.0 is the
  value implied by s0 = cos t/h); and its D = 38.28 was F9's standoff computed
  AT THE 30-DEG ASSUMPTION — at the measured tilt the same fit implies
  D = 42.03 (D is a SCENE parameter the camera record does not pin). Re-solving
  the fit at the MEASURED tilt with the corrected algebra (f, tilt, principal
  row 239 pinned; h, D, R free) reaches best F1 = 0.7522 at h=19.4980
  D=41.9997 R=13.986 (ladder 24/27) — WORSE than the fit's 0.8121, so per the
  assignment's own rule THE FIT IS KEPT and fieldProject is UNCHANGED; freeing
  the principal row too reaches 0.8048 at p=237.491 (ladder 26/27), still
  below. WHAT THE FIT ALREADY AGREES WITH (measured this iteration): the fit's
  implied tilt through the identity sin t = (p-H)/(B*s0) at p=239 is
  asin(243.5/766.7293) = 18.518 deg = 0.083 deg from the measured atan(1/3),
  and B*s0*cos t = 727.383 vs the measured focal 726.2952271 (0.150%) — the
  tilt and the focal are NOT the disagreement. THE DISAGREEMENT IS THE
  PRINCIPAL POINT: the DRAWN GRID is anchored at column 238 (per-row blue-run
  midpoints over 145 rows median 238.0, the central spine column 238 holds the
  most blue of any column 121 px vs 108 for 237; shifting cx 238->236 alone
  costs F1 0.8121 -> 0.6714) and at row ~237.4-237.6 (H is integer-quantised
  sensitive: +-0.5 px on H alone drops F1 to 0.40/0.20), while the 0x53374
  centre-adds give (236, 239). So (236,239) is the principal point of the
  PROJECTION ROUTINE 0x53374 (verified for the BACKGROUND pass, which uses it
  and is pinned) and the t338 GRID is drawn through an origin ~2 px right /
  ~1.5 px up of it — either the grid pass adds a different origin word or the
  captured grid is not centred on the camera axis. NAMED SEAM FOCAL-3 (needs
  Ghidra on the object/grid pass's add sites 0x1e26b/0x1e275 — which words it
  adds — or a capture whose grid centre is witnessed). PINNED regardless of the
  port decision: test_focalpin_tsys2focal2.cpp (bg_gauge_is_the_measured_triple
  — every systemBackground dot re-derived from the record triple bit-exactly,
  MUTATION-VERIFIED: focal 726.2952271 -> 766.7293 breaks it, 21 failed
  restored 0; focal_identity_object_gauge_vs_record — B*s0*cos t vs the
  measured focal to 0.2%, the fit's implied tilt within 0.15 deg of atan(1/3),
  and the fitted H/B/DC/s0 themselves so no edit moves the horizon without
  re-scoring the t338 mask); suite 907/0.
  FOCAL-3 ANSWERED — THE GRID HAS NO ORIGIN PATH OF ITS OWN, AND THE RECORD
  CAMERA BEATS THE FIT — tSYS2FOCAL-3 2026-12-11 (docs/re/_wip_tSYS2FOCAL3.md
  F1-F6; scripts/tSYS2FOCAL3_grid_sim.py + scripts/tSYS2FOCAL3_score.py; static
  disasm of work/r331_disasm.txt + save reads, NO new capture). THE GRID DRAWER
  IS FUN_0001df1c (sole caller: the state-16 frame painter 0x1d85d at 0x1d905,
  gated by TOGGRID [win+0x503a] and suppressed while rotating [win+0x4f2f]&1 —
  the tSYS2BG F1/F3 gate). PREMISE REFUTED: all FOUR of its 0x53374 projection
  calls (0x1e294, 0x1e2dc, 0x1e5a2, 0x1e5ea) push sar16[win+0x4f20] and
  sar16[win+0x4f22] plus focal [win+0x4e6e] — THE SAME words as the background
  star pass (0x1e924/0x1e936); an exhaustive read/write census over the whole
  image finds readers at 0x1bb79/0x1bb88, 0x1c2ec/0x1c2f6, 0x1c544/0x1c54e,
  0x1c82d/0x1c837, 0x1c92a/0x1c934, 0x1cc00, the four grid sites, the star pass
  and 0x1f48e/0x1f49b/0x1f4aa, and WRITERS ONLY at 0x1cf3a/0x1cf4c/0x1cf5e and
  0x1eee6/0x1eef4 — THERE IS NO THIRD ORIGIN PATH. THE WORDS ARE WHOLE-PIXEL
  RECT HALF-EXTENTS, NOT 16.16: the writer computes WORD[+0x4f22]=(right-left),
  then OVERWRITES the low half with (right-left)>>1 and WORD[+0x4f24] =
  (bottom-top)>>1, and every reader does `sar eax,0x10`, which extracts the
  word at +0x4f22/+0x4f24 — for rect (7,7,465,472) that is (229,232) -> screen
  (236,239) after the line renderer 0x5bf71 adds the clip origin (0x5c006..
  0x5c015 adds [rect+4]/[rect+8] = 7,7). THE +2 COLUMNS IS THE GRID LATTICE'S
  OWN HALF-CELL OFFSET IN WORLD SPACE, not an origin add: the lattice is
  start = 32*((round(R*0.03125)+2)>>1)+16 with step ds:0x65a = -32 over
  N = round(R*0.03125)+2 lines (R = [win+0x4f2a]; constants read out of a SAVE
  at their ds addresses: 0x64a=0.03125, 0x64e=0.00625, 0x65a=-32.0), so at the
  live R=4446.74 the lattice spans x in [-2224,+2256] with CENTRE +16 WORLD
  UNITS = HALF A CELL, which projects to +1 px far / +2 px near — exactly the
  measured column-238 anchor (scripts/tSYS2FOCAL3_grid_sim.py). LATTICE LAW:
  cell 32 world units, MAJOR every 5th line (idiv 5 @0x1e2e9, 160=5*32) colour
  97, MINOR colour 104 ONLY while R < ds:0x83202=960.0 else ebx=-1 and the draw
  is SKIPPED (0x1e056/0x1e302/0x1e313) — at the live R only majors draw; TWO
  chord families (0x1e0b7 fixes x=32k and chords z=+-sqrt((R/2)^2-x^2), 0x1e3c3
  fixes z and chords x), plane y = [win+0x4f16]*ds:0x83206(0.125) + [win+
  0x1d22], world centre triple [win+0x1d1e/+0x1d22/+0x1d26] = 0,0,0 in every
  banked save. MEASUREMENT: projecting the 29 majors through the SAVE RECORD'S
  OWN affine [win+0x4e86] (rows (1,0,0|0)(0,.9486833,-.3162278|.0000665)(0,
  .3162278,.9486833|7051.629) -> tilt atan2(.3162278,.9486833) = atan(1/3)
  EXACT) + 0x53374 + (236,239) reproduces the t338 LADDER 27/27 rows with mean
  delta +0.000 px and NO unmatched measured row (253,257,261,266,...,428,440),
  and spine spacing matches to mean |delta| 0.39 px. RENDERING BOTH chord
  families majors-only + rim from the RECORD ALONE (zero fitted parameters)
  scores F1 = 0.8374 on the SAME mask metric as scripts/tSYSSCR2_fidelity.py
  (13536 drawn px vs 13723 vendor px, 11413 intersect) — ABOVE the F9 fit's
  0.8121 and FOCAL-2's record-pinned mode-A 0.7522; the residual 2310 vendor px
  are the ANTIALIASING ramp rows between ladder lines (0x5bf71 is a ramped
  line, the render is 1-px Bresenham). WHY FOCAL-2's mode A lost: its
  parametrised gauge row(Y)=H+B/(DC+Y) fits the LADDER ONLY and hardcodes the
  column anchor at 238 with a fitted s0, so its (h,D,R) is a ladder-only
  compromise — THE CAMERA WAS NEVER WRONG, THE FIT WAS A WORSE MODEL OF THE
  GRID. PORT DECISION: the assignment's step-2 antecedent ("IF the grid's
  origin words are found and DIFFER") is FALSE, so fieldProject is NOT touched
  this iteration; the record-camera grid law is BANKED as the measured model
  and the port's fit-gauge grid (ui.cpp:5071, fieldRowY/fieldChord) is now
  KNOWN to be a worse model of the same lines — NAMED SEAM FOCAL-4 (port the
  record lattice: majors-only chord families at cell 32 / every-5th, R =
  [win+0x4f2a], plane y = zoom*0.125, origin (236,239), then the 0x5bf71 AA
  ramp for the last 2310 px). NOTE the object ITEM pass is a DIFFERENT window:
  it pushes sar16[win+0x574]/[win+0x576] + [win+0x102] (0x2859a/0x285a4/
  0x285bb), so BatModeWnd's (236,239) governs the GRID and the BACKGROUND STAR
  PASS only.
  FOCAL-4 CLOSED AT MEASUREMENT + PORTED — tSYS2FOCAL-4 2026-12-11
  (docs/re/_wip_tSYS2FOCAL4.md F1-F6; scripts/tSYS2FOCAL4_score.py; static
  disasm FUN_0001df1c + save reads, NO new capture). THE FIT-GAUGE GRID IS
  REPLACED BY THE VENDOR LATTICE TRANSCRIPTION. CORRECTIONS TO FOCAL-3'S
  TRANSCRIPTION (re-read of 0x1dfa3..0x1e034 with the stack-slot trace): the
  running-x SEED is [esp+0xa0] = 32*((round(R*0.03125)+2)>>1)+16 (0x1dfaf
  (N>>1)/0x1dfb6 shl5/0x1dfc5 +0x10), NOT the 32*((R*0.00625 round))+16 first
  drafted — the two coincide at the record R (2256) but not generally; the
  CAP slot [esp+0xc8] = 160*((round(R*0.00625)+2)>>1)+16 minus 160 while over
  seed (0x1dfff..0x1e034); the idiv-5 MAJOR test (0x1e2e9) subtracts the
  equality-LATCH anchor [esp+0xcc] (latched at 0x1e0ca when loopvar == cap,
  pre-set -1 at 0x1e041/48) — at the record R seed == cap so anchor = 0 and
  the phase is k%5==0, the 27/27 ladder phase. ds constants RE-VERIFIED from
  a save under the OQ-011 pointer law WITH the obj1 segment shift (payload
  offsets >= 0x82bb0 need -0x82bb0; 960.0 found at member 0x2426da =
  base+(0x83202-0x82bb0)): 0x64a=0.03125, 0x64e=0.00625, 0x65a=-32.0,
  0x83202=960.0, 0x83206=0.125. CAMERA RECORD (identical in 60/60 banked
  saves): affine [win+0x4e86] rows (1,0,0|0)(0,.9486833,-.3162278|.0000665)
  (0,.3162278,.9486833|zoom), focal [win+0x4e6e]=726.2952271, centre
  (236,239), plane y=zoom*0.125, R=4446.7402, zoom=7051.6289. SEAM FOCAL-4a
  stays OPEN: every banked save holds the SAME zoom, so R/zoom=0.630598 is a
  ONE-POINT measurement and the vendor R-recompute writer 0x1cd9e..0x1ce0f
  (composes R from [win+0x4f26]=0.0 through ds:0x8843c*0.5*zoom*2) cannot
  produce 4446.7402 from 0 — the dial's R path is unmeasured; the port scales
  zoom and R together as 1/zs. PORT LANDED: fieldGridLines() sysview.h/.cpp
  (verbatim law, header cites every address), ui.cpp gridOn block replaces
  the fieldRowY/fieldChord fit drawing inside the existing field clip
  (ui.cpp:2856); majors pal97, minors game.pal[104] via chromePaletteArgb
  (0x1dfe9) gated R<960; fieldProject/fit gauge UNTOUCHED (object pass rides
  the 0x2859a window-record path, different origin words). VALIDATION: port
  render scores F1 0.8235 on tSYSSCR2_fidelity.py's own metric vs the t338
  mask (13658 port px / 13723 vendor px / 11274 intersect) vs the fit gauge's
  0.8121; the ladder at x=238+-1 reproduces the 27 measured rows 253..440
  with max |delta| = 0 px; pins sysfield_lattice_rows_tsys2focal4 +
  sysfield_lattice_gate_and_zoom_tsys2focal4, suite 909/0; witness
  tSYSSCR1_witness.sh PASS 20/20. SEAM FOCAL-4b CLOSED AS NONEXISTENT
  tSYS2FOCAL-5 2026-12-11 (the ~2450-px residual is NOT an antialiasing ramp:
  0x5bf71 mode 0 — the mode BOTH grid call sites 0x1e318..0x1e34f / 0x1e626..
  0x1e65d pass — writes the colour byte VERBATIM (0x5c4b8 mov [edi],al), no
  blend/table/neighbour px; mode 1 is a 256-entry palette-MAPPING xlat keyed
  on the DESTINATION pixel (0x5c4e9 xlat ds:[ebx], ebx = the colour ARG), mode
  >1 a per-pixel callback 0x5c537; the only fractional arithmetic is the
  fixed-point Bresenham step itself (0x5c07b..0x5c08a minor*2^32/minor-major
  div, round-half-up clipped start 0x5c199..0x5c244, carry-accumulate 0x5c4bc)
  — docs/re/_wip_tSYS2FOCAL5.md F1. RESIDUAL RE-ATTRIBUTED AT MEASUREMENT
  (scripts/tSYS2FOCAL5_gapcensus.py): 1707/2310 missed px are EXACTLY palette
  97 and 1695 of those sit <=1 px from a line the render already draws, 603
  are NOT pal97 at all ((20,52,117)/(24,48,109)/(20,56,93)/(56,77,109)/
  (105,154,203)=pal213 — lane-ramp/nebula scene art inside
  tSYSSCR2_fidelity.py's is_blue mask, which over-collects). On a
  GRID-COLOUR-ONLY mask (12971 px) the record render scores 0.8499 and THE
  PORT'S LIVE SHOT 0.8418 (draws 13339 grid px > the vendor's 12971 — nothing
  under-drawn). NO RASTERIZER CONVENTION CLOSES THE REST
  (scripts/tSYS2FOCAL5_rasterizer.py: bresenham/halfup 0.8499, python-round
  0.8503, a full transcription of the vendor 0x5c455 accumulator 0.8412, floor
  0.8410, ceil 0.7782; a float32 replay of 0x53374 changes NOTHING 0.8499) —
  the per-chord residual drifts 0 -> +1..+2 px toward the FAR end of each
  constant-x chord (k=90..135 profile), the signature of sub-pixel ENDPOINT
  error growing with depth = SEAM FOCAL-4a (the R/zoom composition, capture-
  blocked), not renderer law; a forward|reversed double-draw moves F1 only
  0.8499->0.8502, rejected. NO PORT CHANGE (nothing to port), no CHANGELOG
  line. REMAINING GRID SEAMS unchanged: FOCAL-4a (capture-blocked) and the
  minors gate FOCAL-4b-minors (ds:0x83202=960.0 shut at the saved zoom,
  capture-blocked).
  tQ11-NEBULA-1 2026-12-22 (rig capture attempts 1-4 + LIVE WITNESS from the
  tP9SHIPGONE W3 paint dump work/r1/tP9SHIPGONE-20261222-145312
  MEM_W3_PAINT#0_WIN_*.BIN, live BatModeWnd at 0xFDC89C during a paint pass,
  same RESUME.GAM turn-1086 scenario; law docs/re/_wip_tQ11NEBULA1.md):
  LIVE CONFIRMS the BG2-B producer law — the display list (win+0x1d2a =
  0xfe18f0, stride 0x35, count win+0x1d32 = 30, kinds {6:1,255:1,0:1,1:3,
  3:2,2:13,4:9}) carries the NINE kind-4 items with record pointers
  0x28548d + 0xd*i = ds:0x4348d + 13*i CONSECUTIVE records 0..8 of the world
  table (pointers, not copies); gate win+0x504a = 0xffffffff LIVE at paint
  (BG2-C: the OFF state remains unwitnessed — the rig's SM-write OFF witness
  still needs a system-view entry, see NEXT ACTION); LIVE CAMERA STATE at
  fresh view entry: matrix win+0x4e46 = yaw 0 EXACT + tilt atan(1/3) =
  18.4350 deg (0.948683 = 3/sqrt(10), -0.316228 = -1/sqrt(10)), sources
  win+0x4eea and win+0x56e identical, [win+0x4f20..0x4f26] words
  (17686,229,232,35) — the 232.0035 F7 constant live; focal 726.2952 live.
  D44 NEGATIVE: win+0x4f80 position table rows 0..40 are ALL ZEROS while the
  view paints 30 items — the table is NOT the paint-time per-item position
  source (the corpus nonzero rows are stale or consumed elsewhere); the
  painter consumes the item records themselves (kind-3 planet recptrs
  0x258195/0x2589f6 live). ENTRY LAWS MEASURED THE HARD WAY (4 rig runs):
  fleet-row click at scroll=0 does NOT enter the system view (the state-4
  row is index 7 of 16 — tP9SHIPGONE W1 had to scroll to 5 before clicking
  y=309); green-annulus star-pip clicks SELECT but NEVER enter a system view
  (6 pips x 2 passes, all diffs <= 384 px); the only measured entry is the
  scrolled kind-4 fleet-row click (dispatch 0x51ff6 -> SET-STATE 16).
  scripts/tQ11NEB_session.py stands ready with the leg set (0x1c290 item
  dispatch + matrix-provenance legs 0x1cb51/0x1cc34/0x1d2fe); NEXT: W1-style
  scroll-then-click entry. BG2-B yaw-at-capture, BG2-C gate-OFF witness and
  the D44 planet-record source all REMAIN OPEN.


## OQ-PLNSCR — planet-screen D43 items (user defect list D43 planet group) — OPEN (item 1 Abandon CLOSED AT MEASUREMENT + PORTED tPLN2-1 2026-12-06; item 2 hover+ghost CLOSED tPLN2-2; item 3 orbital ship art CLOSED tPLN2-3, its SHAPE-LIB KEY PARTLY REFUTED and RE-CLOSED AT MEASUREMENT + PORTED tSYS2-SHIPART 2026-12-09 — the D44-8 REPEAT report ("the orbital 'ship' project still shows Orbital Missile Base art", scratchpad/t575-build-notes.txt item 6/8) was caused by the port indexing the race ship-lib array by SPECIES ID instead of OWNER: WORD[ds:0x6fd60+2*i]'s index is the OWNER, measured 642 banked saves / 2 lineages (roster [19,2,11,0,9] -> slots smship19/02/11/00/09; roster [20,4,18,0,9] -> smship20/04/18/00/09 — the slot CONTENT FOLLOWS THE ROSTER, so kShipShapeFile (19,2,11,0,9,5,6) is one game's roster baked in as a constant, not a vendor permutation; owner law yes 10/no 0, specnum law yes 0/no 10; scripts/tSYS2SHIPART_owner_arbiter.py). The user's OWN live game (work/r1/playcap/save, 39 saves, turn 1086) has roster [19,2,11,0,9]: player = owner 0 / species 19, so the pre-fix lookup was smshipLibs[19] on a 7-element array, the `spec < 7` guard failed and the draw fell through to planitem record 23 = the missile-base icon — the repeat report reproduced arithmetically from the user's save. Fix: the lib array is now LOADED owner-keyed from Campaign::speciesRoster() and all three ship-art sites index by owner (ui.cpp load ~:578, orbital arm ~:3850, ghost arm ~:3893, planet build-list row ~:4040); pins test_rowart_tpf4.cpp rewritten (the old pin pinned the REFUTED specnum law) + behavioural pin ship_shape_uses_the_live_roster_tsys2shipart; mutation 3/3 CAUGHT (scripts/tSYS2SHIPART_mutate.sh); suite 863/0; docs/re/_wip_tSYS2SHIPART.md S1..S8. RESIDUE tORBIT-CELL CLOSED AT MEASUREMENT + PORTED 2026-12-11 (docs/re/_wip_tORBITCELL.md F1..F5), AND THE SEAM AS HYPOTHESISED IS REFUTED. THE HYPOTHESIS WAS UNREACHABLE: orbiters_ has exactly ONE producer (campaign.cpp:1893, the build-completion tail — grep orbiters_.push_back = 1 hit in src), so the port has NO arrival route that could leave orbitCell==-1; the fall-through the seam predicted cannot happen. THE REAL DEFECT WAS THE OTHER DIRECTION, AND IT IS MEASURED: the vendor's cell<->ship binding is a FIELD OF THE PLANET'S ORBIT SLOT (word2 high byte = ship record index; getter 0x396cc 0x396f2 `sar 8 / and 0x7f`, setter 0x39760 0x397fa/0x39806, asserted ORBITAL-ONLY at 0x39780), and EVERY release is CELL-KEYED — leave-orbit 0x49d30 reads the cell (0x49d6a), ASSERTS it resolves back to this ship (0x49d8d 0x396cc + 0x49d92 cmp, reporter 0x297@0x8517f) then frees THAT cell (0x49de0); abandon 0x3d856->0x3d862->0x3d867 does the same before the death handler. The port freed the FIRST item-23 entry (shipLeaveOrbit) and erased the FIRST orbiter at the star (abandonCell). MEASURED (scripts/tORBITCELL1_vendor_binding.py, 240 saves): kind-3 back-link 1360 FOUND / 0 MISSING, kind-1 (under construction) 440 / 0, item-23 slots with NO marker 0 of 1720, and marker!=0 with word2 bit0 set == 1280 == the kind-3 count while bit0 clear == 440 == the kind-1 count. MULTI-ORBITER PLANETS ARE REAL: work/r1/playcap/save/41.sav (the user's own turn-1086 game) planet member 0x26f095 hosts orbiters at cells 73/75/76 (markers 25/3/31), so the port's first-match release was wrong on the user's own save. FIX: both releases are now cell-keyed (campaign.cpp shipLeaveOrbit ~:2437, abandonCell ~:2386); pins test_orbitcell_torbitcell.cpp P1/P2/P3, mutation 3/3 CAUGHT (scripts/tORBITCELL_mutate.sh), suite 913/0. ALSO MEASURED, closing the F1 open question: item 23's runtime FLAGS word is 0x0000, so the completion block's constant-marker write 0x3927a/0x3928b is gated off by `and al,0x8 / je 0x39290` and NEVER clobbers a ship marker. STILL OPEN IN THIS ROW: (a) the TIMING half CLOSED AT MEASUREMENT + PORTED tORBIT-CELL-B 2026-12-12 (docs/re/_wip_tORBITCELL.md F6/F6b/F7): the vendor writes the slot's ITEM BYTE (byte1, occupancy) at ORDER time 0x38b1b (item 35 excluded, 0x38b16) while the ACTIVE bit (word2 bit0) is set only at completion 0x3917a; income recalc 0x38ba4 gates on bit0 (0x38ca4/0x38cb8) and skips item 0x17 outright (0x38c07), so a mid-build build pays NOTHING while the paint arm 0x3c8f6 (byte1 only) draws it. Port: cellItemOccupied = ACTIVE UNION pending pair; completion honours the ORDERED ring cell (0x3913d/0x3917a — the picker is the cell-less fallback only); orderProject gained the writer veto 0x38a72 (ACTIVE cell refuses unless item 35 non-automated 0x38a81/0x38a99; checker 0x3830c rule G exits LEGAL there — UI offers, writer refuses); abandonCell cancels a mid-build cell (0x389be byte1, inactive leg 0x38a05/0x38a13, MPOP gate 0x389f2 bit0-only); popup/planet-window name+abandon paths read the occupancy view (0x3df4c/0x3d506). Fixture re-keys the veto forced (orders onto own-ACTIVE cells were vendor-ILLEGAL states the old port accepted): tplace1 terrain seeds red 33->6, green 33->26, blue 2024->2 (writer-legal frontier sweep tests/probe_torbitcellb_seeds.cpp); abandon queue-cancel test re-staged to a cell holding only the queued item. Pins queued_ship_occupies.../ordered_ring_cell_survives.../writer_vetoes_active_cell..._torbitcellb; suite 916/0. Named residues NOT ported: queue-REPLACE 0x38a9f (port refuses at 0x388e2 first), AI selector arms pendingCell -1 (vendor 0x3f7dd allocates at order time), kind-1 record kill on mid-build abandon 0x38ab7->0x49d2c (no mid-build record exists, seam W2(a)). (b) hull-class BYTE[ship+0xaa] FOR NON-HUMAN HULLS CLOSED AT MEASUREMENT + PORTED tORBIT-CELL-C 2026-12-12 (docs/re/_wip_tORBITCELLC.md C1..C5 + F3; scripts/tORBITCELLC_hullclass.py, 667 saves / 21626 live ship records / 3 rosters): +0xaa IS the hull class for EVERY owner — +0xaa == byte3(u32[rec+0xa7]) 0 mismatches and cap[rec+0x15a] == u16[0x6844+2*class] 0 mismatches over all 21626 records (cap table live (5,10,15,25) 667/667; the ships.md ~:649 cap law re-verified on the SHIP POOL, previously only the design table), corroborated independently by the rec+0x34 class NAME (0x49534's copy from DAT_00078484+class*0x14, which 0x4956f skips only for the player's own designs). CLASS 0 OCCURS ON ZERO RECORDS of any owner (domain observed {1,2,3}). THE ANSWER: AI-owned records are class 1 in 9811/9811 (owners 1..4, species 2/9/10/11/13/20, kinds 1/4/5; rec+0x34 "Medium" 9811/9811) while the human's span {1,2,3} = 5643/627/5445 — the STATE.md alternative "constant 0 on all AI records" is REFUTED. Human attribution is MEASURED not assumed: BYTE ds:0x7458e == 0 in 667/667 and the writer compares it against [rec+0x54]>>16 (owner hi-16) at 0x4957b. CAUSE IS STATIC, NOT PER-SHIP: the production builder 0x40358 (sole caller 0x3f86d) derives the class by counting which of BYTE3[ds:0x747d6/0x74d1c/0x750a0] carry bit BYTE[type+0] (0x40388..0x403c3), refuses 0 (0x403cb) and >=4 (0x403e4), and hands the count to the +0xaa writer 0x49534 (`mov BYTE[eax+0xaa],dl` + assert dl<4 @0x49540); measured mask triples (15,3,1) x627 -> t0=3,t1=2,t2=1,t3=1, and (31,0,0)/(7,0,0) which map EVERY type to 1 — those two banks hold ONLY class-1 records (300 and 60). PORT DEFECT CLOSED: both creation sites left hullClass at the struct default 3 (the tSYSSCR-9k PLAYER witness 'Escutcheon B' rec3) for every owner, so AI ships painted the Enormous record where the vendor paints Medium; campaign.h gains ShipInTransit::kVendorAiHullClass = 1 and BOTH creation sites (build-completion tail campaign.cpp ~:1893, aggregate launch ~:2760) set it plus the class NAME for non-player owners; the mid-build paint arm (ui.cpp ~4189, literal 3) is UNCHANGED because the port's AI never queues item 23 (scorer loops id<22, aiOrbitalBuildPick returns orbital structures only) so a pending-ship cell is always the human's, and human kind-1 records are class 3 in 534/554. Pins test_hullclass_torbitcellc.cpp x3, suite 919/0, mutation scripts/tORBITCELLC_mutate.sh 4/4 CAUGHT (M3 caught by the SOURCE pin only — the completion-tail leg is unreachable until seam W2(a) gives the AI a ship order; named, not papered). RESIDUES: R1 the fleet-window ROW art index CLOSED AT MEASUREMENT + PORTED 2026-12-12 tFLEETROW-1 (docs/re/_wip_tFLEETROW1.md F0-F7; scripts/tFLEETROW1_dims.py, scripts/tFLEETROW1_rows.py, scripts/tFLEETROW1_mutate.sh 5/5 CAUGHT; suite 922/0): THE STATE.md PREMISE WAS STALE — the drawer was already located AND live-witnessed by t434/t434b (fn 0x50d12, art arm 0x50d39..0x50d49, live stop 0x50d49 run dbg-t434b2-a1), and the re-read settles it: `push 0x32(y) / mov edx,[esi+0xa7] / push 0x41(x) / sar edx,0x18 / push edx / call 0x5caac` — THE PUSHED RECORD INDEX IS BYTE3([rec+0xa7]) == THE HULL CLASS, the same quantity C1 measured as +0xaa (21626/21626), so the fixed kFleetArtRecord=1 was wrong on the human's 6072 class-2/3 records exactly as R1 said; the lib is the VIEWER's own race lib for EVERY row (slot global WORD ds:0x895c2, NO owner index — the fleet window is a per-race list, census 0x40ec0 takes the race byte; payload byte-identical smship19.shp t434b F6), so there is NO owner keying on this arm unlike the orbital arm 0x3c936. THE REAL DEFECT WAS BIGGER THAN THE CONSTANT: 0x5caac composes origin = arg + dest_struct + THE RECORD'S OWN SIGNED BBOX CORNER (5caac.c:58-64, live struct[+4]=8/+8]=47), so t434b's constants 27/rowTop+19 were the class-1 composition FOLDED SHUT (65+8-46, 50+47-26) — every other class has different L/T (all 21 libs: L -25..-78, T -6..-55), so a per-class index drawn at 27/19 would still have put classes 0/2/3 at the class-1 corner. Port: fleetRowArtRecord(hullClass) clamp 0..3 + kFleetArtAnchorX 73 / kFleetArtAnchorDy 45 + per-record L/T at the draw site; pins test_fleetrowart_tfleetrow1.cpp x3 (index law incl. clamp, anchor+L/T composition against the vendor libs incl. the class-1 witness 27/19 and the class-3 x=-4, source pin on the draw site); mutation M1 constant-1 8 checks / M2 clamp 2 / M3 folded origin 2 / M4 raw 0x41 4 / M5 raw 0x32 4, md5 restore verified. t434b's SIZE RESIDUAL ALSO CLOSES: its "record dims 49x15 != ink 95x42" was the (R,B) half of the signed bbox quad read as a u16 pair — the bbox-DIFF dims are 96x42 and the t253 ink measures x27..121 y rowTop+19..+60 on rows 0/1/2, i.e. the record extent at the composed class-1 origin. RESIDUE R1b CLOSED AT MEASUREMENT + PORTED 2026-12-12 tFLEETROW-2-CLIP (docs/re/_wip_tFLEETROW2.md F1/F2/F3): the t434b dest struct DECODES as the CLIP RECT — the banked 24-byte dump MEM_ARTSSHIPS#1_002E8974.BIN is [pixptr,8,47,603,152,625] and FUN_0005caac's prologue (work/combat_decomp/5caac.c:33-49) reads [1]/[2] as clip x0/y0 (clamped >=0) and [3]/[4] as x1/y1 (clamped to surface dims; the empty-intersection -2 return is a RECT test), the row walk stopping at clipY1 (5caac.c:105) making the bounds INCLUSIVE: band 8..603 x 47..152 = 596x106, height == the t253 row pitch exactly, so bands tile. INDEPENDENTLY CONFIRMED by user screenshots of the original (Large + Enormous hulls flush at guest x 8.2, straight vertical cut at the frame inner edge calibrated 7.5, zero art left of the frame; class-1 rows start 31..45 unclipped — work/r1/fleetrow_verdict.py over scratchpad/tFLEETROW-*-Shot-*.png). The composed class-2/3 origins (x 7 / -4 race 19) DO overhang and the vendor TRIMS at x=8 — bite census scripts/tFLEETROW2_clipbite.py over 21 libs: x-clipped class 0/1/2/3 = 0/3/9/20 libs, y-clipped (top<47) 0/1/2/5. PORT: ui.cpp fleet draw site wraps the blit in SDL_RenderSetClipRect(fleetRowArtClip(row)) (fleetlist.h kFleetArtClipX0/X1/Y0/Y1 = 8/603/47/152, per-row y += 106); origin math UNCHANGED (no clamp/shift — F2 forbids it; mutation M5 pins that fix shape dead). Pins test_fleetrowclip_tfleetrow2clip.cpp x4 incl a software-renderer PIXEL test (class-3 race-19 art at composed x=-4 through the clip: zero ink x<8, ink AT 8, band-bounded; non-vacuity check on the source ink columns; ABSOLUTE expected bounds — a self-referential P3 let mutant M1 survive, lesson banked F3d); mutation scripts/tFLEETROW2CLIP_mutate.sh 5/5 CAUGHT; suite 926/0. SDL software-clip semantics verified inclusive by scratch probe first. NAMED RESIDUE CLOSED ON THE PORT PATH AT MEASUREMENT 2026-12-12 tFLEETROW-2-ROW2 (docs/re/_wip_tFLEETROW2.md F9/F10; scripts/tFLEETROW2_fleet_witness.py --rows 2 --species 20 exit 0, run /tmp/tfr2row2, 260 s / ~835 turns; scripts/tFLEETROW2_fleet_census.py --row 0/--row 1): the driver now orders a SECOND Ship (cells 46 then 47, two 'build complete star 13 item 23 ... owner 0' lines) and the Ships window logs 'ui fleet select row 0' THEN 'ui fleet select row 1' — fleetRows() array order puts the second orbiter at visible row 1 exactly as fleetlist.cpp:23-31 predicts, and vendorShipLegAllowed 1+1-1+1=2>0 confirms a second ship is orderable with one already in orbiters(). SPECIES 20 IS THE DECISIVE WITNESS (predicted BEFORE the run from the declared rec-3 bbox + the 73/97 origin law): class-3 art composes at x 2..145 y 41..151, so on row 1 it composes at y 147..257 and the shifted band top 153 CUTS 6 PX OF REAL INK — falsifiable in both directions, not merely consistent. MEASURED (differential shots: fleet-empty vs fleet-open = row 0; fleet-open vs fleet-2row = row 1): ROW 0 ink left 8 (33 px ON the edge) top 47 right 145 bottom 151 = TRIMMED FLUSH 6 px at x=8 AND 6 px at y=47 (the double bite species 19/18 could not give alone); ROW 1 ink left 8 (33 px ON the edge) top EXACTLY 153 right 145 bottom 257 = TRIMMED FLUSH AT 47+106*1. THREE FALSIFIERS ALL NEGATIVE: (A) a FIXED band 47..152 would leave row-1 ink straddling y 147..152 — 0 changed px there; (B) row 0 repainted when row 1 appears — 0 changed px inside 47..152 x<159; (C) no clip at all would paint past 258 — 0 px at y 259..270. THE KILLER: row 1's full ink mask IS row 0's mask shifted BY EXACTLY +106, px-for-px (6966 px each, symmetric difference EMPTY, text band y158..173 x15..400 excluded symmetrically from both). THE PORT'S fleetRowArtClip(row) = y [47+106i,152+106i] x [8,603] IS MEASURED ON TWO LIVE PLAYER-BUILT ROWS, not inferred. VENDOR-SIDE MULTI-ROW EVIDENCE OBTAINED RIG-FREE (tFLEETROW-2-ROW2 F11, scripts/tFLEETROW2_vendor_rowcensus.py on the banked user grabs scratchpad/tFLEETROW-Shot-A.png / -Large-Shot-B.png, 4 fleet rows each): the vendor's row pitch MEASURED 148 image px = 106.3 guest px (sy derived 1.3917, 0.3% error) across rows 0..3, per-row art-top offsets uniform (+22.7..+23.7 / +6.5..+7.9), and the x=8 clip cut holds on EVERY row (Shot B class-3 art flush at guest x 8.2 on rows 0-3). THE VENDOR-SIDE PER-ROW BAND (the last named seam on R1b, previously "the y-clip BITE is unwitnessed — needs species 3/9/16/18/20 in vendor row >= 1, an R1 dosbox capture") IS CLOSED AT MEASUREMENT 2026-12-13 tFLEETROW-BITE BY CODE READING — the pixel witness is UNNECESSARY and the rig capture is DROPPED (docs/re/_wip_tFLEETROW2.md F12/F12b/F12c): the code that WRITES the per-row clip rect is read end to end — the fleet widget writes its OWN row pitch at 0x51d72 (`mov word [widget+0x8c9],0x6a` = 106) and registers the t434b-live-witnessed row-art blit 0x50d10 as its row callback at widget+0x8fa via FUN_00033458 (sole writer of that slot, 0x51d86); the generic list row-loop FUN_00032a00 builds the blit rect on the STACK per row (0x32a1b pixptr=[w+4], 0x32a0b x0=[w+8]+1=8, 0x32a13 y0=[w+0xc]+1=47, 0x32a21 x1=[w+0x10]-1=603) and AFTER each callback advances it by the pitch (0x32aa2 y0_next = y1+1, y1 = y0+pitch-1 from 0x32a57/0x32a67/0x32a69), clamped to the widget bottom (0x32a6e y1=min(y1,[w+0x14]-1)); the callback passes the rect via EAX=ESP at 0x32a9a/0x32a9c `CALL [ESI+0x8fa]`. The banked t434b live dump MEM_ARTSSHIPS#1_002E8974.BIN [0x28a4f8,8,47,603,152,625] IS row 0 of exactly this stack frame (0x2e8974 - base 0x1bf4d8 = 0x12949c > payload size — never file-backed), which is why it read as a constant. LAW (vendor, cited): row i art clip = x [8,603] y [47+106i, min(152+106i, widgetBottom-1)] INCLUSIVE — the band top DOES cut art on rows >= 1, so the port's fleetRowArtClip(row) (fleetlist.h:237) is the vendor law and the falsifier in the assignment resolves the OTHER way (no port change). The dynamic-pitch escape is shut: widget+0x8f6 (the loop's optional pitch callback, read at 0x32a5x/0x33213) has exactly ONE writer in the payload, a store of ZERO (0x32620), and its setter FUN_00033460 has ZERO call sites — the pitch is always the static word. NAMED NON-DEFECT: the vendor clamps the LAST visible row's y1 to widget bottom-1; the port does not clamp, and for the 4 visible rows max y1 = 152+3*106 = 470 < 471 = STATSHIPLST Y1 472 - 1, so the clamp never bites in a 4-row page (computed from windows.txt STATSHIPLST Y0 46/Y1 472 + the cited loop law). THE DEAD-WITNESS BLOCK IS CLEARED AND R1b IS WITNESSED ON A PLAYER-BUILT ROW (tFLEETROW-2-WITNESS 2026-12-12, docs/re/_wip_tFLEETROW2.md F5-F8): scripts/t407_fleetlist_witness.sh's premise "NEXTTURN 277 and the player has a ship" died with tHUMANBUILD-1 (d533a104, campaign.cpp:2127 `if (!aiPick) continue;`) — a passive bot never queues, and 382 probe turns showed owners 1..6 completing 21-27 builds while owner 0 completed ZERO. scripts/tFLEETROW2_fleet_witness.py REPLACES it by driving the player's own clicks end to end and exits 0 (seed 5 species 19, ~818 turns, 244 s wall): Laboratory -> tech row 0 -> Shipyard -> tech row 1 -> Ship, logged as "build complete star 13 item 2 / 22 / 23 cell .. owner 0" then "ui fleet select row 0". THE BUILD ORDER IS FORCED BY A MEASURED INCOME LAW, NOT BY TASTE (F6): the player's home world earns ZERO RES — colonyChannel (campaign.cpp:93-104) grants kColonyIncomeGrant 1.0 on the COMPRESSED IND channel ONLY ("the uncompressed RES channel has NO grant: home worlds have acc 0 and +0x46 == 0 on 157/157 homes"), measured 89 UI turns owner 0 bucket 0 add 0 EVERY turn while owners 1..6 accrued 15..29 — so tech row 0 (cost 50) can NEVER complete from a cold start and the W1 plan (research first) was unreachable. Laboratory (planitem idx 2, IND 0 RES 1 COST 50 REQ 255) is the ONLY tech-free RES producer, is offered at turn 0 ("ui planlist opts n=5 [0,1,2,20,21]"), and completes in exactly 50 turns at the compressed IND grant of 1/turn; owner 0's bucket then reads 2/turn and prog climbs 2/turn to cost 50. TWO DIAGNOSTICS THAT LOOK ALIKE AND ARE NOT: no "dbg-res ... owner 0" line AT ALL = the study topic is UNSET (the idle leg continues BEFORE the print, campaign.cpp:2581-2586, mayPick = (o != kPlayer) || autoResearch_, autoResearch_ default false at campaign.h:1543 with NO setter call in src — the vendor's self-managed toggle DAT_0x764ae remains a NAMED UNWIRED SEAM); owner-0 lines present with bucket 0 = topic set, no RES producer built. THE CLIP LAW NOW MEASURES IDENTICALLY ON THE PLAYER-BUILT ROW AND ON THE INSTRUMENTED ROW (fleet-empty.png vs fleet-open.png differential, 7920 changed px, bbox x 8..481): art ink left 8 / top 57 / right 140 / bottom 119 against the composed class-3 box x -4..140 y 55..119 — 12 px TRIMMED FLUSH AT x=8 with 41 px sitting EXACTLY ON x=8, nothing above band top 47 or below 152, right/bottom landing exactly on the composed edges (no over-clip); species 18 (the one class-3 lib of 21 whose art does NOT overhang x) is the NEGATIVE CONTROL and reports left 18 with ZERO px at x=8 while its composed top 42 is trimmed flush at 47, so the y-clip is witnessed on its own and the census is falsifiable in both directions. Six reusable witness laws came out of the driver (F8 D1-D6): NEXTTURNCONT 594,67 lies INSIDE the planet screen's PLBUILD panel rect 463,8-632,106 so pumping with the planet view up toggles the project list forever and advances ZERO turns; Escape at the MAP screen QUITS THE CAMPAIGN TO THE TITLE (ui quit cause=escape-key-at-bottom) so to_map() must Escape one press at a time re-reading the app's own "ui screen A -> B" line; PLBUILD is a TOGGLE (ui.cpp:2286) whose state is cleared SILENTLY on screen change (ui.cpp:1175/1714/2538 log nothing) so open/close line-counting CANNOT know it — probe instead; a PLANLIST row click only PICKS (ui.cpp:1980) and the order lands on the next CELL click onto a cell touching an ACTIVE one (planetview.cpp:381-387), so a campaign's FIRST order must target a neighbour of "ui planet home-cb cell N"; rejection clears the pick so every attempt re-picks; the tile-centre law is x = 410+col*34-ROW*34 and dropping the row term makes every click land on one cell. R2 the tier-mask law needs a ship-TYPE model (seam W2(a)). R3 class 0 exists in the cap table and all 21 art libs but on no live record in 667 saves — unwitnessed, not refuted. item 4 Xeno Dig ruins gate CLOSED tPLN2-4; item 5 Ship->design screen CLOSED AT MEASUREMENT + PORTED tPLN2-5 2026-12-06; item 6 Automate button CLOSED AT MEASUREMENT + PORTED tPLN2-6 2026-12-07) item 2 REPEAT (t631 Planet note #2, scratchpad/t631-build-notes.txt:22 "a greyed-out structure outline isn't always displayed when a project has been queued. (Might be related to project cancellation...)" CLOSED AT MEASUREMENT + PORTED t631-GHOSTOUTLINE 2026-12-15 (docs/re/_wip_t631GHOSTOUTLINE.md F1-F5; static disassembly of the vendor's SURFACE paint loop + port-side pins incl. a differential pixel witness; NO live vendor capture). THE DEFECT WAS A MISSING ARM, NOT A CANCEL BUG: t631-SHIPINPROG-B2 ported the ORBITAL ring's build arm and its LANDED block claimed note #2 closed, but the vendor's SURFACE tile loop (FUN_0003b96c loop 1) has its OWN build arm the port never had — selector 0x3c8b0 resolves the cell's BYTE1 (the ORDER-time occupancy byte written 0x38b1b, so a queued build resolves its shape for its whole construction window), gate 0x3bf34 `cmp WORD[ds:0x43508+0x52], cell` admits ONLY the queue cell, and inside: p = WORD[PL+0x50]*0x22/cost (0x3bf67/0x3bf89 signed idiv; 0x22 = 34 = the SURFACE cell height, NOT the orbital pitch 0x46=70), flat pen 242 / 150 hovered (0x3bf9b..0x3bfba, 0x76e30 table + 0x5cf77 install), GHOST blit 0x3bff7 at the cell's TOP VERTEX, then the real sprite through a descriptor whose clip TOP is patched to y_top+0x22-p (0x3c019/0x3c023) with the y-param y_top-clipTop (0x3c09e) so the anchor cancels and the sprite FILLS UPWARD FROM THE CELL FLOOR. The port's surface pass iterated ps.items = the ACTIVE set only, so a queued surface structure painted NOTHING — before AND after a cancel, which is why the user suspected the cancel path. THE CANCEL LEG IS CLEAN: abandonCell cancels the queue when pendingCell == the abandoned cell (0x38a13) and a re-queue re-arms (0x38b12), pinned on the port. THE "ISN'T ALWAYS" HALF IS LAWFUL AND THE FLAG IS NOW MEASURED, CORRECTING AN EARLIER DRAFT: the cell-less bit is VALUE 0x2 (0x38b05 `and al,0x2` / 0x38b0c skips the +0x52 store), NOT flag POSITION 2 — census of extracted/ascend00/planitem.txt (packFlags economy.cpp:101) gives EXACTLY FIVE items with value bit 0x2 (31 Alien Hospitality, 32 Interstellar Trucking, 33 Endless Party, 34 Scientist Takeover, 37 Lush Growth Bomb) and NO surface structure 0..21; Tractor Beam 17 / Orbital Docks 24 / Orbital Cloaker 25 / Orbital Missile Base 28 / Whoppers 29-30 carry value 4 = POSITION 2 and are NOT cell-less. So an ordinary Factory/Agriplot/Laboratory queue ALWAYS ghosts in the vendor and NEVER ghosted in the port. NAMED SEAM, MEASURED NOT ASSUMED: the arm's 0x61770 diamond call does NOT clip the shape blits — a census of all 177 references to the polygon-clip globals 0x8468/6c/70/74/8c/90/0x8b0c0/0x8b040/0x8b050 lands ONLY in the 0x61770..0x647c0 polygon-fill family, ZERO inside the shape blitters 0x5cf96..0x5d5a0 (0x5cf96 reads only its param_1 descriptor's own rect clip, work/combat_decomp/5cf96.c:39-56), and blit #1 uses the AMBIENT descriptor 0x4850c unpatched; so the port clips ONLY blit #2 to the progress half-plane and leaves the ghost unclipped. The hover-grey table-21 install (0x3c03e/0x3c0e7) stays the named seam it already was on the orbital arm. PORT: planetview.{h,cpp} surfaceBuildProgressPx (gate + p = acc*34/cost clamped [0,34]) and surfaceBuildClip; ui.cpp's surface structure pass factored into paintStructureArt(cell,item) running ghost-then-clipped-real when the gate admits the cell, plus a queued-cell pass painting cellItemOccupied's record (the byte1 view) since ps.items is ACTIVE-only. Pins test_ghostoutline_t631.cpp x7; MUTATION-KILLED 2/2 (`false &&` on the ghost blit kills the liveness pin; 34->70 pitch swap fails 4); PIXEL WITNESS planitem.shp rec 0 at anchor (300,200) p=17: real-blit-only measures ZERO ink above fillTop 217, ghost+real measures ink > 0 there, with source-ink non-vacuity; suite 986/0.)

t631-RUINART (t631 Planet note #3, scratchpad/t631-build-notes.txt:24 "No art
shown for xenoarcheological ruins structure on planet") CLOSED AT MEASUREMENT +
PORTED 2026-12-16 (docs/re/_wip_t631RUINART.md F1..F8; pins
rewrite/tests/test_ruinart_t631.cpp x7 incl. a differential pixel witness;
mutation scripts/t631RUINART_mutate.py 6/6 KILLED; suite 993/0). THE ASSIGNMENT'S
PREMISE WAS WRONG AND F1 SHUTS IT: planitem.shp record 39 IS the ruins art (68x50,
signed bbox L=-34 T=-16 R=33 B=33, 1675 written palette px in the terrain band),
not an "empty tile" marker; record 38 is the Xeno Dig STRUCTURE (planitem.txt item
38, REQ 6). THE PAINT PREDICATE READ AT BYTES (F5, D46 roles): the vendor SURFACE
tile loop FUN_0003b96c decides per cell at 0x3bed1 (byte1 != 0xff -> art) /
0x3bee4 (`and al,0x8` on byte0 = the class byte) / 0x3beeb (`je 0x3c148` = empty
non-ruins skips art via the hover arm), then selector FUN_0003c8b0 answers byte1
(0x3c903) or RECORD 39 (0x3c910 `mov WORD[ecx],0x27`) for an EMPTY cell whose
class byte carries bit 3 — the same ruins bit world-gen sets at 0x37f4d, rule D
0x38519 refuses builds on, and popup getter 88 titles "Xenoarcheological Ruins".
TRIGGER = the per-frame repaint loop 0x3bb85 (ruins are pure terrain state, no
order/item/research needed); the ghost-path selectors 0x3c409/0x3d06d resolve the
PICKED item byte 0x3c87c and never 39, so the ruins bit does NOT veto the ghost
(F6). Z-ORDER (F4): sprites span the full 68 px diamond width, so paint order
matters and the vendor's loop is ASCENDING CELL INDEX (+4 per slot, 0x3bb85) —
which means the fix is not an extra pass but replacing the port's item-list loop
with ONE ascending per-cell loop through the new selector
ascend::ui::surfaceArtRecord(occupiedItem, cellClass) (planetview.{h,cpp},
verbatim 0x3c8b0 arms; byte1 = the port's cellItemOccupied view). The
t631-GHOSTOUTLINE queued-cell pass is SUBSUMED by the loop (byte1 includes the
pending pair; gate 0x3bf34 keys on the CELL) and its P6 liveness pin was
retargeted. ORBITAL RING CANNOT SHOW RUINS: 0x3c614 shares the selector but
world-gen forces ring classes to 1, bit3 CLEAR (campaign.cpp cls.assign(cells+10,
1); tPLN2-6 census 5790/5790) — no ring arm needed. HONEST NEGATIVE, ROW STAYS
OPEN: no live vendor capture of a ruins tile exists (the law rests on the byte
predicate chain + port-side pixel witness), and the ruins BIT's world-gen writer
0x37f4d is cited from prior tPLN2-4 reading, not re-measured this iteration.D43 ITEM 1 ABANDON HALF CLOSED [verified, tPLN2-1 2026-12-06]: the popup msg
id map was RE-MEASURED byte-exact (fn 0x3d2fe dispatch 0x3d343..0x3d377:
0x33 Cancel->0x3daae, 0x34 CreateColony->0x3d828, 0x35 ABANDON->0x3d84c,
0x36 Build->0x3dae2, 0x37 LeaveOrbit->0x3d8b0, 0x38 Refit->0x3d8f9, 0x39
Invade->0x3d93d, 0x3a Automate->0x3da8e; the earlier P3 band read was off by
one leg and is corrected in docs/re/_wip_tPLN2-1.md P4). THE ABANDON LAW
(0x3d84c -> fn 0x38840 mode 1, 0x389be..0x38a37): empty cell -> silent no-op;
ship cell -> ship death handler 0x49d2c FIRST (combat.md:98/230 identity,
internals = SEAM A1); REFUSAL is SINGLE and SILENT — signext(MPOP item row
byte +3) > WORD[rec+0x4a](cap) - WORD[rec+0x42](pop) AND slot-active bit0 ->
recalc + return 0, NOTHING changes (P7: MPOP not UPOP — 0x389d6 loads row
dword +0/sar 24 vs the build leg 0x38916 loading +4); else slot byte := 0xff,
word := 0, and if the build-queue cell WORD[+0x52] == this cell then +0x52 :=
0xffff AND +0x54 := 0xff (the queued project dies WITH the cell); the popup
dismisses UNCONDITIONALLY after the call (parent msg 0x32). PORT LANDED:
Campaign::abandonCell + ui.cpp kPbAbandon wiring (was "refused (no model)");
pins rewrite/tests/test_abandon_tpln2.cpp x5, suite 795/0, mutation 4/4
CAUGHT (refusal-gate, queue-cancel, ship-scuttle, empty-no-op; the first
empty-no-op mutant was UB not semantic and was re-run clean). D43-1 TEXT HALF
MEASURED (P8): fn 0x3db80 SQUARE case draws square-type/owner/max-pop lines
and names the STRUCTURE ONLY inside the "Automated <name> on <type> Square"
line (getter 0x394d8 item-name at 0x3e08f) — a NON-automated structure is NOT
named by the vendor popup: the defect text's "describe the STRUCTURE" premise
is REFUTED for the non-automated case; text-painter y-ladder + getter
0x56/0x57/0x58 runtime strings = named seams. D43 ITEM 2 HOVER+GHOST CLOSED
AT MEASUREMENT + PORTED tPLN2-2 2026-12-06 (docs/re/_wip_tPLN2-2.md T1..T8):
the tile grid is the PLANETALLOC window TYPE 7 (class vtable 0x5e1c, msg
handler 0x3aa08, paint 0x3b96c — NOT the PLSQUARE popup); msg 7 hover writes
+0xac via hit-test 0x3a880 with the foreign-planet guard (survives only in
Create-Colony mode +0xab==5 or on own ship cells); PAINT LAW per hovered EMPTY
cell: no-pick -> pal-150 full-corner OUTLINE (0x3be53) + pal-150 diamond FILL
gated on checker 0x3830c(cell,0xff)==-1 (0x3c2f3, fill colour word 0x960000 at
0x3c274); pick-pending -> the item's OWN planitem sprite PLAIN blit (0x3c176..
0x3c1ab, NO tint parameter — the "greyed-out outline" IS the outline-style
planitem glyph art), gates mutually exclusive on +0xab==0xff; hover FROZEN
while a child popup owns (+0x35 gate 0x3abb2). PORT: planetSurfaceHover helper
+ paint block replacing the t418b white click-diamond (which was a
click-pinned approximation of exactly this hover law); suite 800/0 incl. pins
hover_*_tpln2 x5; mutation 3/3 CAUGHT (guard, ghost-gate, empty-gate; the
RockMismatch veto leg is SEED-DEPENDENT — seed 2024 home planet has no empty
rock cell, Terraforming-on-non-barren is the deterministic veto leg). SEAMS
TPLN2-2a occupied-hover surface swap 0x3c033, TPLN2-2c ellipse-vs-lattice hit
constants, TPLN2-2d ship-owner hover exemption. D43 ITEM 3 ORBITAL SHIP ART
CLOSED AT MEASUREMENT + PORTED tPLN2-3 2026-12-06, CORRECTED BY tSYS2-SHIPART
2026-12-09: the cell->ship-record resolution, the RECORD = BYTE[ship+0xaa] hull
class law and the half-scale 0x3c632 law all STAND; what was WRONG is the shape
LIB KEY — "[ship+0x54]>>16 = SPECNUM" is REFUTED, that field is the OWNER and
WORD[ds:0x6fd60+2*owner] holds the OWNER's race lib (the slot table's content
follows the game's roster; 642 saves / 2 lineages,
scripts/tSYS2SHIPART_owner_arbiter.py; docs/re/_wip_tSYS2SHIPART.md S2). The
169/169 corpus could not distinguish the two keys because it is ONE lineage
whose player is owner 0 with species 19, where both readings resolve to
smship19. (docs/re/_wip_tPLN2-3.md T1/T2 and docs/re/_wip_tPF4.md P6 still
carry the superseded "specnum"/"PERMUTATION" wording — read them with this
correction.)
The tPLN2-3 text as written: the tPF-4 claim "0x3c8b0 has NO item-23 branch" was
a PARTIAL READ —
the branch EXISTS at 0x3c91a (orbital-slot producer: ship via cell word+2
index 0x3c929, lib = WORD[ds:0x6fd60+2*specnum] smship permutation, RECORD =
BYTE[ship+0xaa] hull class asserted <4 at 0x3c94e, caller half-scale 0x3c632);
MEASURED 169/169 kind-3 orbiters across 34 banked saves parent-match an
item-23 orbital cell, hull histogram {1:106,2:7,3:56} all in 0..3
(scripts/tPLN23_orbital_ship_probe.py); TPF4-B CLOSED (the "sub-table" is the
cell array indexed by the cell — occupied selector == item byte, so planitem
was right for all NON-Ship items). PORT: ShipInTransit.orbitCell stamped at
build completion (cell word+2 analog), orbitalShipForCell + orbitalGhostVisible
(planetview.{h,cpp}); ui.cpp orbital loop: ship slot -> smshipLibs[specnum]
record hullClass at 0.5 scale, ghost arm (0x3c3c3, previously UNPORTED) draws
the pending item plain (Ship -> race smship rec 0 half scale via 0x3c84c
0x3c88e/0x3c3ec); pins test_orbitalship_tpln23 x4, suite 804/0, mutation 8/8
CAUGHT (md5-verified restore). SEAMS: build-progress text overlay 0x3c637
(string 0x4850c) unported; under-construction ship cell falls back to planitem
rec 23 until the completion stamp (W2(a)); 0x3c8b0 empty-cell generic-39 leg
serves other callers only. ROW STAYS OPEN on D43 planet
items 4-5 (Xeno Dig offered orbital instead of planet-gated-on-ruins; Ship
pick should open the SHIPBUILDER) + Automate button (no governor-set order
model, still refused) + SEAM A1 (0x49d2c internals) + popup-text seams named
above.
D43 ITEM 4 XENO DIG RUINS GATE CLOSED AT MEASUREMENT + PORTED tPLN2-4
2026-12-06 (docs/re/_wip_tPLN2-4.md T1..T6; planitem row 38 "0 0 0 0 1 50 6
0": REQ 6, FLAG 0). THE VENDOR LAW: there is NO dig-specific list filter —
the build list (fn 0x3aa0a msg-0x33 fill 0x3b76a, loop 0..0x26 skip 5) IS
checker 0x3830c(planet, item, armed cell widget+0xae), and the checker's
slot-cap exit 0x3843a (bx >= WORD[rec+0x1a]=surf+10) runs rules A..G for RING
slot indices TOO. RULE C 0x384db GUARD `cmp dl,0x1e / ja 0x38519`: items > 30
SKIP the surface/orbital XOR — dig (38) is NOT forced orbital by rule C (the
"item >= 22 -> ORBITAL" reading holds ONLY for items <= 30). RULE D 0x38519
IS the ruins gate and RUNS ON RING SLOTS: veto iff (slot byte0 & 8) != (item
== 38) over the SAME stride-4 slot array [planet+0x10]+0x88. MEASURED
(scripts/tPLN24_dig_offer.py, 48 saves / 579 owned planets / 5790 ring
slots): ring byte0 == class 1 bit3-CLEAR 5790/5790, so rule D VETOES dig on
EVERY orbital slot and is a no-op for every other item there; surface byte0
hist {0:7346,1:12466,2:2473,3:2041,4:2646,8:3,9:51,10:3,12:4}, 61/579 owned
planets carry a ruins cell; DIRECT WITNESS: the only 3 item-38 records in the
corpus (t340-shieldc slot 62 of a 73-cell planet) sit on byte0==9 (class 1 +
RUINS bit) on a SURFACE slot. Cell-less list open (bx=0xffff, PLBUILD
param1==1 law 0x3b70d) skips rules A..G entirely — dig shows on the
REQUIRES(6)+free-pop legs alone, ruins or not (vendor parity, port mirrors
it). RULE G adjacency applies to dig (exemptions 0x385f6/0x385ff are items
5/35 only). Ruins-bit writer 0x37f77 (1/7 planet draw) = the port's
campaign.cpp cls[..]|=8 draw, unchanged. PORT FIX (planetview.cpp
placementBlock): the rule-D block was guarded `cell < surf` ("ring slots
skip, T36 class-1 == dig-equal" — WRONG per the 5790/5790 census: bit3-clear
!= item==38 is a VETO); guard widened to the whole slot array, rule D now
runs on ring slots exactly as the vendor. Pins test_diggate_tpln24.cpp x4
(dig legal on ruins surface w/ rule-G neighbour + vetoed on every non-ruins
surface cell; dig RockMismatch on ALL 10 ring slots; non-dig items unchanged
— Orbital Docks ring pass, Factory ring = SurfaceVsRing, Factory on ruins =
RockMismatch; list-level arms: cell-less shows dig, ring-armed hides it,
ruins-armed shows it), suite 808/0 (804 baseline + 4), mutation 4/4 CAUGHT
(scripts/tPLN24_mutate.py: M1 ring-skip-restored = the defect 11 fail, M2
rule-D-deleted 21, M3 inverted 53, M4 rule-C-deleted 33; md5-verified
restore). SEAMS (named, unchanged scope): the cell-less PLBUILD open showing
dig without a ruins cell is VENDOR behaviour (slot-cap exit skips rules A..G)
— the port mirrors it; completion tail already places dig on the ruins cell
and grants free tech (t203, unchanged). D43 ITEM 5 SHIP PICK OPENS THE SHIP DESIGN SCREEN CLOSED AT MEASUREMENT +
PORTED tPLN2-5 2026-12-06 (docs/re/_wip_tPLN2-5.md T1..T11): the vendor chain
is byte-cited — row-pick arm 0x3b44a (`cmp BYTE [w+0xab],0x17` after checker
0x3830c returns AVAILABLE, stores the armed cell at w+0xb0), popup-close tail
0x3b4ab sends msg 0x34, handler 0x3b80d gets/creates the orbital ship record
(0x39760) and SHOWS window NAME "SHIPDESSCREEN" (0x56d1c, string 0x84aa8;
windows.txt ln867 TYPE 8 STATE "1 8" rect 7,114-476,472). The CELL-LESS leg
0x3b3d6 NEVER arms (it never touches w+0xb0) — picking Ship with no cell
armed does NOT open the designer. w+0xb0 is written at exactly three sites
(0x3b324, 0x3b453, 0x3b871), so these are the ONLY builder opens from the
planet screen. PORT: kScreenShipDesign=8 + openShipDesign on both armed order
legs (never the cell-less leg), seven windows.txt tabs drawn from
8shipdes.shp recs 1..7 (width census 30/69/30/30/30/30/30 == tab rects file
order, T10), GIZLIST rows at witness-measured y89 pitch 64 via the t264
category law, Escape closes. Suite 813/0 (+5 tests incl. static wiring pins
that the cell-less leg stays closed). NAMED SEAMS: per-row gizmo icon art
record indices, equipped-slot column, per-ship design STATE (OQ-019 — the
port shows the tab's category list, no design model yet); no live-game
witness of the opened screen yet (geometry from windows.txt + t253 witness).
D43 ITEM 6 AUTOMATE BUTTON CLOSED AT MEASUREMENT + PORTED tPLN2-6
2026-12-07 [verified, docs/re/_wip_tPLN26.md A1..A17]: the earlier
"governor-set order" guess is REFUTED — the vendor AUTOMATE IS A QUEUED BUILD
ORDER, not a governor write. Handler 0x3da8e calls fn 0x38840 MODE 2
(0x38a38..0x38a99): gate = the GENERIC BUILD CHECKER 0x3830c(world, cell, 35)
== -1, then the tail 0x38a9f..0x38b89 queues world +0x52 = cell / +0x54 = 35
and the popup dismisses UNCONDITIONALLY (refusal silent, 0x38b92). Checker
RULE F 0x38576..0x385b5: cell must be ACTIVE (byte1 != 0xff), not carry Ship,
and NOT ALREADY AUTOMATED (state-word bit1); rules A/B/D/E apply as for
Build; pop headroom 0x383b3 pops - [0x4c] + UPOP(queued) >= UPOP(35). THE
AUTOMATED FLAG IS SET AT BUILD COMPLETION (0x3920d `or word[rec+2],2`), NOT
at press time, and is CLEARED only by Abandon's destroy (0x38a09 word:=0);
the recalc (0x38ba4..0x38f68 scan) NEVER READS bit1 — display + refusal only
(A14). COST: the completion-cost picker 0x394d8 prices from the QUEUE CELL'S
item byte (0x394f1), tripling ONLY when THAT byte is 35 (0x39545) — the x3 is
keyed on the CELL, not the order item (A12); a cell-less queue returns 0xffff
= never completes (A13, seam S4). POPUP TEXT (0x3df4c fallthrough): a cell
carrying an item shows ONE line "Automated " (static 0x54) + item name +
" on %s Square" (0x55) when the cell is bit1-set and surface; orbital cells
drop the suffix (0x3dffc). PORT: Campaign::automateCell + cellAutomated
parallel vector + completion leg + pendingCostFor cell-operand + RULE F gate
in placementBlock + popup text + kPbAutomate dispatch; pins
test_automate_tpln26.cpp 6 tests, mutation 4/4 KILLED (M1 RULE F gate, M2
active-cell gate, M3 completion leg, M4 cost operand), suite 838/0. NAMED
SEAMS: mode-0 immediate-place shape for item 35 (0x388e2 writes byte1+word2
at order time, the port queues; A16 seam S4), cell-less-queue 0xffff
never-completes (A13), owner-race FLAG rule A unexercised (Automation FLAG=0,
no witness). ROW STAYS OPEN on SEAM A1 (0x49d2c internals) + popup-text seams
named above.

t631-PLANET-POPUP (user report 2026-12-13 Planet-1, scratchpad/t631-build-notes.txt
line 20: "In the popup from clicking one of the production boxes at the top, the OK
button is missing, and clicking that empty space, while it does correctly close the
popup, selects something on the planet screen under the popup. The popop is also not
centered on the screen as it should be, but appears to be drawn relative to the
production box that was clicked.") -- ALL THREE DEFECTS CLOSED AT MEASUREMENT + PORTED
2026-12-15 (law docs/re/_wip_t631PRODBOXPOPUP.md W1..W11; probes
scripts/tPRODBOX_rect1.py / caller1 / ptr1 / addrbase1 / btn1 / btn2 / class1 / class2 /
class3 / modal1; pins rewrite/tests/test_prodboxpopup_t631.cpp x4, MUTATION-CAUGHT 3/3;
suite 979/0). THE POPUP IS NOT A WINDOW -- it is the PLSQUARE CLASS'S PAINT SLOT: the
builder is 0x3db7c, slot +4 of class descriptor file 0x88a00 (msg slot 0x3d2fc), which is
why a disp32 census finds ZERO call sites for it (a paint slot is dispatched, never
called; the earlier "0 call sites of 0x3db80" was ALSO the wrong entry -- the prologue is
push ebx/ecx/esi/edi at 0x3db7c, 0x3db80 is mid-function). TRIGGER CHAIN (roles per D46):
TRIGGER = the TYPE-29 panel child's windows.txt SENDMESSAGE 50 (PLRES/PLIND/PLPRO/PLPOP,
SENDPARAM1 = the panel key 0/1/2/4) -> PREDICATE+RESOLVER = parent PLANETALLOC msg-50 arm
0x3b6a4 (edx = [PLSQUARE+0x41], posts msg 50 to PLSQUARE) then 0x3b6d3 posts msg 1 ->
PRESENTATION = PLSQUARE paint slot 0x3db7c jump table (imm 0x28fb8 = 0x3db68 - 0x14bb0,
code-segment-relative) cases 0x3dc61/0x3dd17/0x3ddc0/0x3de5a keyed on the stored key.
(a) OK BUTTON: msg-1 button leg 0x3d3ae tests the stored key and takes 0x3d6c1 for EVERY
key != 3, which arms exactly ONE button with NO predicate -- rect x 160..479 y 337..367
(0x3d6c9/0x3d6d0/0x3d6da/0x3d6e4), label getter(30) "OK" (0x3d6eb), send-id 51 (0x3d71a).
The port's "no buttons here" for indicator popups was an invention; the port now sets
planetPopupIds = {kPbCancel} on the msg-50 arm (popupButtonText 0x3d684 already renders a
1-element array as "OK"). (b) MODALITY: the popup window's own mouse arms CONSUME -- msg
4/5 at 0x3d800 returns eax=-1 unconditionally, msg 6/7 at 0x3d7e0/0x3d7b5 repaint +
eax=-1 while the popup-up flags [win+0x35]/[win+0x39]/[win+0x3d] are set (msg 1 sets them
0x3d3a1/0x3d3a7, msg 2 clears 0x3d75e/0x3d765), and the parent's hover/click arm 0x3ac02
early-returns while they are set; a click OUTSIDE the frame reaches PLANETALLOC's click
arm 0x3af0c, which tests the same flags (0x3af0f/0x3af1c/0x3af40), posts the msg-2
teardown and jumps to the SHARED TAIL 0x3b36a (a hover refresh) instead of the cell-select
leg at 0x3af60 -- so click-outside closes the popup and selects NOTHING. The port fell
through to the tile-select arms in every case: that IS the reported select-through. Port:
new arm before tile-select in ui.cpp -- inside-frame-off-button = consume with no state
change, outside-frame = teardown only, panel clicks still fall through (a panel click is
the panel's own SENDMESSAGE 50, which is how clicking a different box swaps the popup).
(c) RECT: the builder reads its rect from THE WINDOW RECORD IT PAINTS (0x3dbe5 [win+8]+0xa,
0x3dbf9 [win+0xc]+0xa, 0x3dc10 [win+8]+0x145, 0x3dc2a [win+0xc]+0xcf) and that window is
PLSQUARE -- nothing in the builder reads the clicked panel's record, so the popup CANNOT
move with the panel. PLSQUARE X0 152 Y0 120 (windows.txt:1523) -> content 162,130..477,327,
frame 152,120..487,375 == PLSQUARE's own rect == help.shp k0 extents 336x256. THE USER'S
"SHOULD BE CENTERED" PREMISE IS SATISFIED BY THE ANCHOR ITSELF, not by a centring rule:
152 left margin == 152 right margin on 640 (exact horizontal centring), 120 top vs 104
bottom -- so the fix is the ANCHOR and no screen-centring code is wanted (the NEXT
ACTION's premise conflict resolves this way). PIXEL PROOF INDEPENDENT OF THE DISASSEMBLY
(W10): decoding help.shp rec0 with the project's own codec law (scripts/r1_shp_decode_law.py
parse + row walk) gives 336x256 whose row profile is fully opaque EXCEPT rows 217..247
(16 opaque px, the border stubs, against 336 elsewhere) -- the button-band cut-out tPF-2d D8
recorded; origin y0 + 217 = band top. PLSQUARE y0=120 -> 337..367, EXACTLY the band the
vendor writes (rec+8 0x151, rec+0x10 0x16f at 0x3d623/0x3d62c); the clicked-panel origins
the port was using give 224..254 (PLRES), 240..270 (PLIND), 356..386 (PLPRO), 372..402
(PLPOP) -- none lands on 337..367. The user's own vendor grabs agree: popup frame border at
x 152..487 in scratchpad/original-planet-screen-popup-after-clicking-non-adjacent-square.png.
PORT: planetPopupRect = indicatorPopupRect(kPlSquareRect) for every panel; flag renamed
planetSquarePopup -> planetPopupOpen (it is the port analog of [win+0x35]/[win+0x39], not a
square-popup-only flag). HONEST NEGATIVES, ROW STAYS OPEN: the WM msg-ids for 2/4/5/6/7 are
still unidentified (the dispatcher calling 0x56ca4 with ebx in 4..7 was not found),
[win+0x3d]'s writer is unfound, and the (b) port is CODE-VERIFIED ONLY -- no live vendor
capture shows a click-outside-the-frame click, so the consume-vs-teardown split rests on the
disassembly rather than a pixel witness.

## OQ-RESEARCH — research D43 items (user defect list D43 research group) — OPEN (item 1 completion-notice + idle research CLOSED AT MEASUREMENT + PORTED tRES2-1 2026-12-06, its NOTICE-BUTTON GEOMETRY RESIDUE CLOSED AT MEASUREMENT + PIXEL-CONFIRMED + PORTED tEVENTBTN 2026-12-13 (docs/re/_wip_tEVENTBTN.md W1..W12): the notice dialog's buttons are NOT the windows.txt EVENTBUTTON0/1 rects 70,320-180,345 / 275,320-385,345 — EVENTWIN's paint slot is a bare `jmp 0x34a04`, the same layout pass tABILS1 found for ABILITYWIN, so both dialogs lay their buttons as EQUAL COLUMNS of a paint-time band, and BOTH dialogs' window rect is what the shared help-dialog opener 0x33f40 WRITES at 0x33fa6..0x33fef (X0 = 0x50 map-screen class / 0x98 otherwise, Y0 = 0x78, X1 = X0+0x14f, Y1 = Y0+0xff -> 80,120-415,375), not the table row 60,100-395,355. PIXEL-PROVEN on the scale-1.0 vendor grab work/r1/t298-run2-swallowed-popup/_raw_11_popup.png (content box img 80..719 x 100..579 = guest 640x480 1:1; scripts/tEVENTBTN_pixlaw.py + tEVENTBTN_pixbar.py): frame lines at guest x 80.5/408.5 y 120.5/369.5 (runtime rect 0.5 px, table row 20 px out), button bar ONE continuous dark run guest x 87..407 rows 337..367 (predicted band 88..407 / 337..367 — the static rects' predicted 95-px gap at x 180..275 is ABSENT), label ink centroids 167.0/327.0 vs predicted equal-half centres 167.5/327.0 (static rects predict 125/330, 42 px out on button 1), body-text left ink 101 = win.x0+0xf(95)+6 inset (the table row would put the box at 75, nothing measures left of 101). tABILS1's own scaled witnesses are PROVABLY BLIND to the anchor (algebra W9: fitting the frame lines to X0=H gives ox = fL - H*sx, so a label at guest c lands at fL + c*sx — H cancels); they confirm the equal-half SPLIT (predicted img 245.7/474.0 vs measured 245.0/477.0) and nothing else. The one-button case the task asked for is settled by the same law: ONE `button` record arms ONE child so the 0x34b02 divisor is 1 and the OK takes the WHOLE band 88..407 (centre 247.5) — the port's static OK rect centred at 330, ~83 px right of the vendor. PORTED: layout.h kHelpDialogWin + bandX0/X1/Y0/Y1(Rect) + buttonBandEdges(Rect,armed) (the idiv split), noticeButtons() returns band COLUMNS, ui.cpp's notice hit rects now come from the SAME noticeButtons() call as the drawn wells (paint and hit can no longer disagree), the notice body anchor is window-relative `nw.y0 + 120` (was hard-coded 220 = 100+120 off the dead row), and kAbilityWin moved to the runtime rect 80,120-415,375 (0x37b14 calls the same 0x33f40 at 0x37b5e and NOTHING before the paint proc 0x37cf8 rewrites +8/+c/+10/+14 — measured 0 writes; ABILITYWIN's own anchor is CODE-verified, no absolute-scale vendor grab of that modal exists — the 640x480 ability PNGs in work/r1 are OUR port's renders, work/r1/loop/ability-open.png and its t413_grading_page.py:95 copy). Pins retargeted in test_speciesmenu_t409 / test_researchnotice_tres21 / test_abilityfire_tres23 / test_abilitygate_tabiluse; suite 926/0. NAMED SEAM CLOSED AT MEASUREMENT 2026-12-13 tRIGASK (docs/re/_wip_tRIGASK.md W3/W4/W7): [0x7e582] (the X0 mode switch at 0x33fa6) has 28 readers and ZERO writers inside 0x14bb0..0x82bb0 (mode set outside the payload module), BUT the X0=152 non-map class is now WITNESSED AND PORTED: the user's own vendor screenshot scratchpad/original-planet-screen-popup-after-clicking-non-adjacent-square.png (Blue Square popup, planet screen, DOSBox chrome = absolute scale; content box img 5..505/17..397 = guest 640x480) measures the dialog frame at guest x 150.7..486.1 y 117.8..373.5 — X0=152 (=0x98), width 335.4 == the X0+0x14f law, bevel deltas matching the EVENTWIN witness; the companion adjacent-click screenshot repeats the geometry. The port ALREADY draws this rect on the planet path (ui.cpp:2274 Rect{152,120,487,375}), so both classes are pixel-confirmed and no code change is warranted; the absolute-scale ABILITY-modal witness also landed the same way (scratchpad/Chamachies-special-ability-ready.png, user-supplied 2026-12-12: frame guest 77.9..412.6 x 120.7..374.3 == kHelpDialogWin within ~2 px, button-band label centroids 167.5/330 vs predicted 167.75/327.25 — W11's code-verified-only seam upgraded to pixel-verified)); item 2 tree connector lines CLOSED AT MEASUREMENT + PORTED tRES2-2 2026-12-06; item 3 Chamachi human ability-fire path CLOSED AT MEASUREMENT + PORTED tRES23 2026-12-07, its last residue S1 CLOSED AT MEASUREMENT + PIXEL-CONFIRMED + PORTED tABILS1 2026-12-13; the "%s Scien*ist Report" SPEAKER-NAME placeholder CLOSED AT MEASUREMENT + PORTED t631-POPUPTEXT 2026-12-15 (docs/re/_wip_t631POPUPTEXT.md — the speaker is the player's RACE NAME: 0x74590 + 20*specnum, cited per handler at 0x2ac25/0x2ac80/0x2b2c0/0x2b321) — the row now carries only the two residues named at the end of the tRES2-1 block below (event22's planet-word source, event21's two-block paging))
D43 ITEM 1 "COMPLETIONS SOMETIMES NOTIFY NOT AT ALL, AND RESEARCH THEN SITS
IDLE" CLOSED AT MEASUREMENT + PORTED tRES2-1 2026-12-06
(docs/re/_wip_tRES2-1.md T1..T11). THE DEFECT WAS NOT THE IDLE QUEUE: the
idle leg is vendor law — completion sets the target word to 0xffff at
0x46c67 with NO re-pick for the human (the picker 0x40018 runs for the player
row only when ds:0x10ba4 != 0 OR DAT_0x764ae == -1, and ds:0x10ba4 == 0 in
317/317 banked saves, scripts/tRES21_eventflag.py), so the queue staying
empty until the player clicks a disk is FAITHFUL. The reported silence was TWO
NOTICES THE PORT NEVER POSTED, plus a third defect that would have hidden any
notice that did post:
(1) RUINS-DISCOVERY GRANT NOTICE. FUN_00046e84 (free-tech grant, sole caller
    0x39173 = the Xeno Dig completion tail) posts RING TOPIC 0x16 at 0x46f8e
    (eax 0x7a35c, ebx = picked row, ecx = the dig PLANET RECORD — caller
    stashes esi in ebx at 0x39162, callee saves it 0x46e98, posts it 0x46f8e),
    PLAYER-GATED 0x46f71/0x46f77 cmp BYTE ds:0x7458e. Text = help.txt
    2533..2551 event22 "%s Science Report: Excavation and analysis of ruins on
    %s has led to the discovery of %s!" buttons Go^to^Research(msg 1)+OK(0).
    The port posted "granted free tech <name>" with topic=-1/star=-1 and the
    ui drain admits only star>=0 || topic>=0 => NO MODAL EVER. The old port
    comment "vendor event text unrecovered" is REFUTED — the text is in
    extracted/ascend00/help.txt. PORT: freeTechGrantFor(owner, digStar) posts
    topic 22 + event22 text + star = the dig star.
(2) FIRST-SHIP-READY NOTICE (topic 0x15 = help.txt 2935..2950 event21, ONE
    button OK). FUN_0x46cac is called at 0x46c96 after EVERY player research
    completion (inside the 0x46c80 player gate): once-ever latch on state
    dword +0x1d6e (test 0x46cb2, set 0xffffffff 0x46cdf AFTER the post), gate
    FUN_0x46cf0 returns -1 only when ALL FOUR ownership dwords [rec+0x47],
    +0x92, +0xdd, +0x128 (restree stride 0x4b => ROWS 0,1,2,3 = Orbital
    Structures / Interplanetary Exploration / Tonklin Diary / Spacetime
    Surfing — exactly the "generators, engines, and star lane drives" set
    event21's own text names) carry bit 1<<race; post 0x46cda edx=0x15,
    ebx=ecx=0 (no planet payload). THE PORT HAD NO EQUIVALENT AT ALL.
    PORT: Campaign::maybePostFirstShipNotice called from the player-only
    completion leg.
(3) EVENTWIN BUTTON/GOTO LAW (pump FUN_0x55ae8, edi = goto msg type, 0 = none,
    0x55d9c test ebx,ebx/je skips it): topic 0 -> 0x14 (0x55bae) RESEARCH;
    topic 22 -> 0x14 via 0x55d12 cmp ecx,0x16 WHOSE FLAGS SURVIVE THE
    UNCONDITIONAL jmp 0x55d69 into je 0x55bae; topic 21 falls through to
    0x55d69 with edi=0 = NO GOTO (which is why event21's help block has only
    an OK button); topics 1/2/15/16/17/18 -> 0x11 PLANET. The port titled the
    left button "Go to Research" for topic 0 ONLY and sent every other topic
    to the planet view — a DEAD button for topics 21/22 (star -1). PORT:
    ui/layout.h noticeButtons(topic)/noticeGoto(topic), consumed by ui.cpp.
PINS tests/test_researchnotice_tres21.cpp x4 (visible topic-22 grant notice
with event22 text + dig star; AI grant posts nothing 0x46f77; event21 fires
exactly once on the 4th drive row, NOT on three of four (0x46cf0 all-four
gate), never re-posts (0x1d6e latch); the button/goto table incl. the static
EVENTWIN wells windows.txt 2204..2233). SUITE 817/0 (813 baseline + 4; one
pre-existing wiring pin reseated — it grepped ui.cpp for the button literal,
which now lives in layout.h). MUTATION 5/5 CAUGHT (scripts/tRES21_mutate.py:
M1 grant notice invisible again = the defect, M2 first-ship call removed =
the defect, M3 all-four gate weakened to any-one, M4 latch removed, M5
button/goto law reverted; md5-verified restore). RING-POST CENSUS (all 19
call 0x55a60 sites, edx=topic): 390f7 0x19, 39136 1, 393a4 0xf, 3a492 0xd,
3e763 0xb, 3e815 0x18, 3e9ee 0x17, 41c17 0x10, 44823 2, 4612a 0x14, 46233 9,
46c8f 0, 46cda 0x15, 46f8e 0x16, 499e0 0x10, 49cce 0x12, 4b8d3 0xc, 55ef7
0x13, 55fb6 0x13 — ported: 0, 1, 0x15, 0x16; the other 11 topics are a
SEPARATE unported-notice row, NOT this one. NAMED SEAMS (unchanged scope):
THE "player" RACE-WORD PLACEHOLDER IS CLOSED AT MEASUREMENT + PORTED
(t631-POPUPTEXT 2026-12-15, docs/re/_wip_t631POPUPTEXT.md F1/F2): the vendor's
first %s in every "%s Scien*ist Report" popup IS THE PLAYER'S RACE NAME, and
the chain is now cited per handler in the EVENTWIN topic dispatcher 0x2ab04
(jmp table linear 0x15eec == file 0x2aa9c, 26 entries — entry 0 -> 0x2ac25,
21 -> 0x2b2c0, 22 -> 0x2ac80, 25 -> 0x2b321): topic 0 0x2ac27..0x2ac4f builds
the name pointer byte[0x7458e] (player dip row) -> 247*r ->
byte[0x12e17 + 2*247r] (the row's SPECNUM, writer 0x3e6bc / income-law
S-TSYSSCR20/21) -> 20*n + 0x74590 (the 20-byte-stride RACE NAME table ==
kRaceNames, tROSTERREADOUT F1 byte-exact) and pushes it at 0x2ac54 as arg1;
the SECOND %s is the dispatcher's own eax (0x2abf3..0x2ac19 = 75*rec.arg2 +
0x74746 = the restree row NAME pointer, _wip_tSYSSCR11) pushed at 0x2ac2d.
Topic 22 pushes (race, planet arg3+0x24, tech) = help.txt:2536 order; topics
21 (0x2b2c2..0x2b2e9) and 25 (0x2b323..0x2b34a) push ONLY the race name —
help.txt:2936/2996 have one %s each. CENSUS: `mov bl/dl,[0x7458e]` occurs at
EXACTLY 0x2ac27 and 0x2ac82 in 0x2ac25..0x2b380, and `add eax,0x74590` at
0x2ac4f/0x2acae/0x2af33/0x2afdd/0x2b0ee/0x2b140/0x2b201/0x2b2e9/0x2b34a — no
handler in the family formats the speaker any other way, and NO handler has a
human/species-less special case (the vendor always has a specnum: 81/81 corpus
combos resolve, tROSTERREADOUT F1(c)). PORT: Campaign::playerRaceName()
(campaign.h, specOf_[0] -> kRaceNames, the tSYSSCR-21 index-0 identity) now
supplies arg1 at all four sites (event00 campaign.cpp:2806, event22 :1135,
event21 :1170, event25 :1835); the port-only playerSpecies==-1 human case has
NO vendor reading so it keeps the documented "player" token rather than
inventing "Humanity" (honest negative, pinned). Pins
rewrite/tests/test_popuptext_t631popuptext.cpp (5 tests: roster-index identity
over all 21 specnums, event00 exact-string equality for two different species,
the human fallback token, event22 + event21 arg1, and statement-anchored
wiring: zero "player Scien* Report" literals left + 4 playerRaceName() call
sites + the accessor's index law). MUTATION-KILLED: arg1 -> literal "player"
(6 fails), index specOf_[0] -> specOf_[1] (27 fails), human fallback "player"
-> "Humanity" (3 fails). Suite 969/0. STILL OPEN ON THIS ROW: event22's planet
word is formatted from the dig star via colonisedOrbit() rather than a
planet-record pointer, and event21's help block is TWO blocks (text + newpage +
text) joined with the '@' paragraph DSL into one modal instead of paging.

D43 ITEM 2 "TREE CONNECTOR LINES VANISH AS THE CIRCLES SCROLL OFF + SPURIOUS
STRAIGHT-DOWN LINES TOUCHING THE TOP OF THE CIRCLE" CLOSED AT MEASUREMENT +
PORTED tRES2-2 2026-12-06. ONE CAUSE, TWO SYMPTOMS. THE VENDOR LAW
(docs/re/_wip_tRES22.md T1..T5; raw capstone work/tRES22_edge.asm,
tRES22_proj.asm, tRES22_line.asm; law docs/re/research.md S21): (a) the
research edge loop 0x48275..0x48383 gates ONLY on the 0x46d3c DRAW SCOPE
(outer 0x48566 + per-prereq 0x48298) — there is NO on-screen visibility gate
on either endpoint, so an ancestor scrolled above the window KEEPS its line;
(b) THE PROJECTED WORD IS SIGNED: 0x53374 stores 16 bits (0x533b4 `mov
word[ebx],ax` after the 235/240 centre add 0x533cb) and EVERY consumer reads
it back with a dword load two bytes below the array + `sar 16` (draw path
0x48327/0x4832f, node blit 0x48496..0x484a5, hit sub 0x474fd/0x47503 vs the
signed mouse dwords ds:0x484ec/0x484f0) — a node above the window is a
NEGATIVE coordinate at the line primitive (worked example: world Y=0 at
camera posY=100, vZ=150 -> -556, NOT +64980); (c) the line primitive 0x5bf71
clips PER PIXEL to the window rect (rect arg = window struct +4, RESWIN
7,46-476,472 from windows.txt; clamps 0x5bf94..0x5bfe7; its ONLY reject
0x5bffb tests rect degeneracy, NEVER the segment; raw endpoints kept at
0x5c006..0x5c015). THE PORT DEFECT: researchview.cpp read the word UNSIGNED
(uint16_t(v&0xffff)) so y=-556 became +64980 -> the ancestor endpoint landed
far BELOW and the segment ran straight DOWN out of the child's top (symptom
2), while an invented `!centres[pr].visible` skip dropped the line that
should run up through the top edge (symptom 1). PORT: resVendorWord =
int16_t(v&0xffff) at both projection sites; edge gates legal&&legal via
resPrereqEdge (0x48566 && 0x48298, no visibility skip); endpoints (this.x,
this.y-27)->(prereq.x, prereq.y+27) from 0x48353/0x48334; the existing RESWIN
clip {7,46,470,427} is the vendor window clip (SDL2 2.32.4
RenderDrawLineBresenham SDL_render.c:2852..2872 pre-clips only the viewport
bbox, then rasterises under renderer->clip_rect — the vendor's per-pixel
behaviour). PINS tests/test_researchedge_tres22.cpp x5 (signed word with the
-556 worked example; endpoint + gate law; clip law incl. rect-degeneracy-only
reject; the scrolled-line-survives regression; wiring greps). MUTATION 5/5
CAUGHT (scripts/tRES22_mutate.py; M4 note: adding `hi<0||lo>479` to the clip
reject SURVIVED as a TRUE EQUIVALENT mutant — after the clamps it can never
fire — replaced by the clamp-removal mutant). SUITE 822/0 (817 baseline + 5;
test_starttech_tpf8's wiring pin reseated from the refuted `.visible` grep to
the measured legal&&legal gate).

D43 ITEM 3 "THE CHAMACHI ABILITY (finish current project in one day) DOES
NOT WORK" CLOSED AT MEASUREMENT + PORTED tRES23 2026-12-07 (docs/re/
ability-fire-tres23.md F1..F11). THE DEFECT WAS STRUCTURAL, NOT NUMERIC: the port had
the ability BODY (0x4414e, t256) but NO HUMAN FIRE PATH — ui.cpp opened the
ABILITYWIN panel and every inside click dismissed it, while the port's own
auto-fire stood in for a vendor path the vendor does not have for the human.
MEASURED (raw capstone work/tRES23_opener.asm, work/tRES23_handler.asm):
(a) FUN_00043b50 has EXACTLY THREE callers image-wide (E8-rel32 scan):
0x37baf + 0x37cb1 (both inside the ABILITYWIN msg handler 0x37b6c, whose
class-record slot is file 0x8893c) and 0x3eb3c (the turn loop). (b) THE TURN
LOOP NEVER FIRES THE PLAYER: 0x3e7cf/0x3e7db/0x3e7df increments row+0x19e for
EVERY ability row INCLUDING the player's, then 0x3eb22 `cmp dh,[0x7458e]`
skips the player row unless the autoplay toggle dword [0x10ba4] == -1 —
measured 0 in 317/317 banked saves (scripts/tRES21_eventflag.py) — and what
the player row gets at EXACT equality 0x3e803 instead is ring event TOPIC 24
(0x3e807 call 0x55a60 edx=0x18) = help.txt 2982..2991 "Your species has
amassed enough energy to use its special ability." (ONE button OK msg 0, no
goto). (c) THE HUMAN FIRE IS THE DIALOG CONFIRM LEG: handler 0x37b6c dispatch
on msg/param1 — msg in [1,0x32] -> 0x37bab QUERY (`edx=0` probe: the body's
0x43b93 leg returns the readiness verdict and runs NO effect/touches NO
counter; not-ready rebuilds the "%d day%s" line with static.txt 0x1c/0x1d
plural, ready sets window byte +0xccb=2 at 0x37bb9, sole reference in the
image); msg 50 && param1 1 -> 0x37cad FIRE (`edx=1, call 0x43b50`) then
sprintf("abres%02d")+0x33f40 SWAPS the panel to the result block; anything
else -> 0x33ff8 generic dismiss. windows.txt ln2152-2185 ABILBUTTON0/1
SENDMESSAGE 50 SENDPARAM1 0 = the full-rect dismiss backdrop; the help-block
buttons carry msg 1 (Use^Ability) / msg 0 (Cancel/OK). (d) THE GATE IS THE
BODY'S OWN: 0x43b7c `cmp cad,[row+0x19e] / jg 0x44017` — not-ready returns 0
touching NOTHING; the ready leg pre-stores 0 at 0x441c9 and EVERY case exits
through 0x4400a `mov [row+0x19e],temp`, so A FIRE CONSUMES THE CHARGE EVEN
WHEN THE BODY NO-OPS (FreeResearch's empty-queue leg 0x44165 jumps straight
to 0x4400a) and the confirm leg IGNORES the return value — an unready press
shows the same "Done." panel (abres19 help.txt 2449..2463) and wastes the
charge. (e) pool->file delta 0x82bb0 (cadence table 0x6780 -> file 0x89330):
0x1c8f="abil%02d", 0x1ca1="abres%02d", 0x1cab/0x1c98="help.txt"; the jump
table 0x2ef60 -> file 0x43b10 lists the 16 case bodies incl. FreeResearch
0x4414e. PORT: Campaign::fireAbilityFor (gate 0x43b7c -> body -> reset
0x4400a) + the body switch extracted verbatim to abilityBodyFor + abilityPhase
player leg counts-up-never-fires + topic-24 readiness notice at exact
equality; ui.cpp routes the DRAWN button face's msg (Use^Ability -> fire +
abresNN result-panel swap; any other inside click -> dismiss; outside inert),
result panels parsed by loadAbilityResultPanels (census 14 == the charged
indices {5..14,16,17,19,20}), the "%d day%s" line draws only while NOT ready
(0x37bc5 rebuilds it on that branch only). PINS tests/
test_abilityfire_tres23.cpp x10 (counts-never-fires; notice once at turn 89
verbatim; not-ready fire touches nothing; ready fire completes the QUEUED row
+ consumes; EMPTY-QUEUE FIRE STILL CONSUMES; AI rows still auto-fire; abres
census + abres19 verbatim; button-hit routing; topic-24 one-OK-no-goto;
wiring greps) — SUITE 822->832/0; MUTATION 6/6 CAUGHT scripts/
tRES23_mutate.py md5-verified restore. RESIDUES (named, row stays OPEN): S1
the vendor's per-button split of the ABILBUTTON0/1 full rect is still
unmapped (the port hits the drawn faces) — CLOSED AT MEASUREMENT 2026-12-13
tABILS1, see the S1 block below (layout pass 0x34a04, called only from the
ABILITYWIN paint slot 0x37cf8); S5 what the ready-state window byte
+0xccb=2 paints is unmapped (CLOSED tABIL-USE — it is the charge-line record's
TYPE byte, 0x37bb9 writes 2 = draw-nothing on the READY leg); F11 THE VENDOR'S
FreeResearch sets progress:=cost and the COMPLETION (owned/seen bytes +
target clear + event00) runs on the NEXT research tick 0x46c4d/0x46c5d/
0x46c67/0x46c8f — CLOSED tABILEVENT 2026-12-07: the port now defers exactly
like the vendor (body writes ONLY progress := cost; the tick completes and
posts the notice), D44 item 2 fixed, docs/re/_wip_tABILEVENT.md W1..W6; and
the window library's msg->param1 forwarding SITE — CLOSED AT MEASUREMENT
tMSGPARAM1 2026-12-13 (docs/re/_wip_tMSGPARAM1.md W1..W7, rig-free static):
the forwarding site is the generic router's msg 4/5 arm 0x30e0e, which loads
the widget record's SENDMESSAGE WORD [w+0x45] at 0x30e35, SENDPARAM1 DWORD
[w+0x47] at 0x30e32 and SENDPARAM2 DWORD [w+0x4b] at 0x30e3f (each 999 =
substitute the live click coordinate, 0x30e42/0x30e4b/0x30e5a), then posts
parent-direct 0x30ecb (0x56ca4) or queues 0x30e8d (0x56ad4, 10-byte record msg
WORD +0x422c / param1 DWORD +0x422e / param2 +0x4232, drained at 0x55e02..
0x55e5a); BOTH delivery legs call the window proc's vtable [w+0xa7] slot +8 as
eax=window, edx=msg, ebx=PARAM1, ecx=param2 (direct 0x56cd7; queue drain
0x56c60..0x56c74), which is the ebx ABILITYWIN's 0x37c9c `cmp ebx,1` FIRE test
reads. The field map is pinned by the windows.txt parser's own scan ORDER
(0x57e7e -> +0x45, 0x57e98 -> +0x47, 0x57eb2 -> +0x4b, 0x57ecc -> +0x4f,
0x57f06 -> +0x6d) plus the format strings (HELPINDEX alone scans '%s %s'
because it takes a name), and cross-checked on PLBUILD: windows.txt SENDPARAM1
1 reaches `cmp dword [ebp-0x14],1` at 0x3b707 (the handler's spilled param1)
and forces cell -1, and the paint key 0x3cc15 reads the same +0x47. COROLLARY
CORRECTION: docs/re/audio.md §6.9 step 1's field order was wrong by one slot
(SENDPARAM1 is +0x47, not +0x4b; +0x4b is SENDPARAM2, +0x4f is HELPINDEX) —
corrected in place; t437's SOUNDCHANNEL +0x59 conclusion is unaffected. NO
PORT DELTA: the rewrite already treats SENDPARAM1 as the widget command id
(rewrite/src/ui/boot.h param1, planetwin.h paintKey from +0x47 with the two
remaps, pinned by test_planetwin_t276).

SEAM S1 CLOSED AT MEASUREMENT 2026-12-13 tABILS1 (law
docs/re/_wip_tABILS1.md W1..W9). tMSGPARAM1 W8 was right that the TABLE cannot
split the rect and wrong that the split is therefore not a child-rect
property: it IS a child-rect property, written at PAINT TIME. The site, named:
layout pass 0x34a04 (split loop 0x34a7d..0x34b1d, equal-column `idiv` at
0x34b02), reached from exactly one caller image-wide — 0x37cff, the first call
of the ABILITYWIN paint proc 0x37cf8, which is the +0xc slot of the class
vtable at restored 0x8893c/0x88940 (u32 scan of work/ascend_restored.bin; the
generic dialog vtable 0x888a4/0x888a8 holds the msg proc 0x33ff8 + the same
layout pass, so ABILITYWIN's paint slot CHAINS into generic dialog paint).
End-to-end chain (W9): each `button` record becomes a child window (loader
0x3443a) that the loader arms with msg 14 at 0x34489; msg 14 lands in the
generic msg proc's unplace arm 0x336b4 -> 0x30dbb `mov [child+0x35],-1`, the
"no column yet" marker the layout pass filters on; 0x34a04 then writes that
child's X0/Y0/X1/Y1 (+8/+0xc/+0x10/+0x14, audio.md §6.9 field order) as an
EQUAL COLUMN of the band x X0+8..X0+327, y Y0+217..Y0+247; and the click router
0x30e0e hit-tests THOSE EXACT FIELDS (`cmp ebx,[eax+8]`/`+0x10`,
`cmp ecx,[eax+0xc]`/`[esi+0x14]`) before posting that record's own
SENDMESSAGE +0x45 / SENDPARAM1 +0x47. Hiding a child (WM 0x56ca4 mode 2 ->
0x30d63 `mov [w+0x35],0`) DISARMS its slot, so a hidden button takes NO column
and the survivor takes the whole band — this CORRECTS tABIL-USE-2's "slot
reserved, survivor does not slide". `BPOS`/`BL`/`BR` loader positioning is
REFUTED for this dialog: help.txt uses `BPOS` zero times (W1). PORTED:
abilitylaw.h now splits the band into equal columns and drops hidden children
from the split; ui.cpp's draw loop uses the same band; test pins updated;
mutation check scripts/tABILS1_mutate.py M1 (band inset) and M2 (reserved-slot
regression) both go RED, suite 926/0. PIXEL-CONFIRMED 2026-12-13 on the two
banked user witnesses (scripts/tABILS1_pixlaw.py, calibration fit from the
dialog's own frame lines so the label centres are pure predictions): READY
(both buttons armed) label centres measure guest 147.0 and 309.1 against the
predicted equal-column centres 147.5 / 307.0 (deltas -0.52 / +2.07 guest px);
CHARGING (child[0] hidden) the single OK label measures guest 228.3 against the
whole-band prediction 227.5 (+0.80), which REFUTES the superseded reserved-slot
reading by ~80 image px and refutes the port's old text-width left-packing law
(the first label is CENTRED in column 1, guest 119.8..174.2, not left-packed at
the band start). Caveat: these are the only two captured states of this dialog
and the y-band was located per-image rather than predicted (DOSBox scaling is
anisotropic); the x-law is what the pixels confirm.

## OQ-RESPANE — research right-hand pane (t631 batch, scratchpad/t631-build-notes.txt "Research screen" notes 1 and 2) — CLOSED
(the row did not exist until t631-RSHOVER 2026-12-16 — t631-RSART landed its
presentation half with no ledger row, which is how Research-1 sat open with no
owner for a cycle; opening it here and closing both notes on the citations
below.)

NOTE 2 "Technology art and the art for unlocked project items are missing from
the technology information in the right pane" — CLOSED AT MEASUREMENT + PORTED
t631-RSART 2026-12-16 (docs/re/_wip_t631RSART.md F1..F11, LANDED block
2026-12-16): the vendor's info-pane painter is INSIDE the research-window draw
fn at 0x486c0..0x48dc1 (LIVE bytes, save 46 B=0x1bf4d8, member = linear + 0x88;
the restored image differs at 116 bytes in 0x48380..0x48d00 — F11), so the pane
is not a separate widget. PANE ROW = hover word[win+0x9db] if set else the
studied row (0x4862b..0x4865f); the 'Current Project:' header and the days line
draw ONLY when pane-row == studied (cmp/jne 0x486ab); the ART draws in BOTH arms
— which is why note 1 falls out of note 2's paint rather than needing its own
feature. Tech disc restree.shp (slot WORD[0x2b1d82] = slot 31, slot table
measured live 0x6fd60+2i) record[pane-row] UNSCALED through 0x5caac; status ring
resring.shp on the SAME resNodeFrame frame law as the tree (0x487bb..0x48840);
Allows-item art per planitem, item 23 -> the race smship lib. Ported and
witnessed on the port (F9: hover row 2 while row 0 is studied -> pane shows row
2's art + name + Allows, header/days absent, selection unchanged).

NOTE 1 "Hovering over a circle should momentarily display information about
that technology in the right-hand frame (without selecting it)" — CLOSED AT
MEASUREMENT 2026-12-16 t631-RSHOVER, NO PORT CHANGE (docs/re/_wip_t631RSHOVER.md
F1/F1b/F2/F4; the presentation half is note 2's above, so this row closes on the
D46 TRIGGER half, which was the UNKNOWN the RSART LANDED block banked).
TRIGGER: the research-window msg dispatch (live handler 0x47614..0x47e00,
save 46 bytes, scripts/t631RSHOVER_disasm.py — the restored image differs by 186
bytes in this range, so the restored disassembly is NOT citable here) takes the
hover arms from the WM MOUSE ROUTER's per-routing-pass delivery (0x56890.., msg
ids 7/6/8) plus the button msg 4/5 and msg-3 arms; the MAIN LOOP re-delivers per
pass via its msg-4/5 broadcast (0x5470e..0x547f8 / 0x54ac5..0x54b60), which is
what makes the preview "momentary" without any timer — F1b CORRECTS an earlier
draft of this row that attributed per-pass delivery to the window router.
PREDICATE: hit-test helper 0x47478 (±25 px disc box) behind legality gate
0x46d3c. RESOLVER: on-change store 0x47548, miss leg stores 0xffff at 0x47533,
init clear 0x476f2. The commit arm 0x47d99 RE-HITS 0x47478 and READS the word —
hover-then-commit, never hover-AS-commit — which is the "(without selecting it)"
half at the state level, and the port's setStudy-on-click-only already matches
it. F2 PORT WIRING AUDIT: every vendor hover edge has a port edge with
equal-or-superset delivery and identical inputs, so no code change is warranted;
the row closes on the cited chain plus the F9 witness, NOT on a default.
GUARD (the thing RSART owed and did not ship): tests/test_hoverpane_t631rshover
.cpp, 5 tests, suite 998/0 — pane-row precedence, the header/days gate vs the
ungated art leg, a WRITER CENSUS of every `resSel =` store in ui.cpp (5
assignments: init, 2 hover legs, click re-hit, clear — a 6th writer of any other
shape fails the build, which is what makes a future "latch the hover on click"
regression a compile-time failure instead of a silent behaviour change), the
click-order law, and a no-latch assertion. MUTATION-CAUGHT 3/3 (M1 click-arm
latch -> 3 checks; M2 precedence inverted -> 2 checks; M3 art leg gated on
studied-only -> fails), ui.cpp md5-verified restored
acc4cc70b1815e1ed937fb174f8797fa. NAMED RESIDUES, neither able to change a hover
VALUE: R1 the msg-3 (0x47aa1) sub-dispatch arms that also re-hit were not
individually attributed (12 sites, ECX role un-banked) — all refresh paths
calling the same 0x47478 with the same inputs; R2 the router's msg-8 item-level
target semantics are read from the router body only, and the reswin has no item
array ([win+0x69]==0 path 0x568f2), so it cannot alter this law.

## OQ-ABILUI — ability-dialog D44 items (user defect list D44 "General", scratchpad/t575-build-notes.txt) — CLOSED (item 1 Use-button-while-charging CLOSED AT MEASUREMENT + PORTED AS THE VENDOR LAW tABIL-USE-2 2026-12-08, superseding the tABIL-USE deviation close; item 2 ability-completion notice CLOSED AT MEASUREMENT + PORTED tABILEVENT 2026-12-07)
CORRECTION 2026-12-15 t631-ABILCHARGE (law docs/re/_wip_t631ABILCHARGE.md
W1..W11 — READ THIS FIRST; it SUPERSEDES the WHEN-clause of the tABIL-USE-2
correction below, and it is the answer to the user's t631 note General-3):
THE COLLAPSE IS AN OPEN-TIME STATE, NOT A PRESS-LATCHED ONE. The TRIGGER is the
window-realize routine: the message pump opens ABILITYWIN at 0x56010 (call
0x37b14, the help-block loader) and its VERY NEXT statement 0x5601e..0x56029
calls 0x5526c, which UNCONDITIONALLY dispatches msg id 1 to the window's own
handler slot (0x553e5 `mov edx,1` / `call dword [window+0xa7 + 8]`, ahead of the
child layout loop at 0x55410..0x55438). msg 1 IS the handler's readiness leg
(0x37b90 `cmp dx,1` / 0x37b9a `jbe 0x37bab` -> probe 0x43b50 with edx=0, gate
0x43b7c `cmp WORD[0x6780+2*ab], [race+0x19e] / jg not-ready`), so the hide-
child[0] + relabel-child[1]-"OK" resolver 0x37bc5 runs BEFORE THE FIRST PAINT.
THREE INDEPENDENT PROOFS: (1) msg 1 is the generic REFRESH message — the generic
dialog handler 0x33ff8's own msg-1 leg 0x34033 is `mov [w+0x35],-1 / mov
[w+0x39],-1 / call [vt+0xc]` = invalidate+repaint, which ABILITYWIN overrides
with the probe; (2) A BUTTON PRESS CANNOT DELIVER msg 1 AT ALL — a help.txt
`msg N` is stored at child+0x47 by the block loader (0x3450f) and posted as
PARAM1 of the windows.txt SENDMESSAGE 50 (0x2f326..0x2f32c `mov ebx,[esi+0x47]`
/ `mov edx,[esi+0x43]>>16` / call 0x56ad4 = the GLOBAL queue poster), and 50 is
the handler's FIRE leg 0x37b9c/0x37c9c; a census of every `call [reg+8]`
msg-handler dispatch (58 sites) and every 0x56ca4 sender (56 sites) finds msg id
1 passed at exactly two places, 0x3b6d3 and 0x3b7ed, BOTH inside 0x3aa0a which
is the PLANLIST/PLSQUARE handler (window-name lookups 'PLANLIST' pool 0x84a40 /
'PLSQUARE' 0x84a49 at its head) — not the ability dialog; (3) the countdown
buffer window+0xcd0 has exactly FOUR sites = TWO in-place sprintf+strcpy
formatters (0x37c13/0x37c29 the msg-1 leg; 0x3b28f/0x3b2b5 the PLANLIST
handler), and NEITHER the block loader 0x34148 nor the painter 0x34a04 formats
a text record — so a first paint before msg 1 would show help.txt's LITERAL
template "It will take %d day%s ...", while the user's capture shows "23 days".
So the user was right and the tABIL-USE-2 WHEN-clause was wrong: the vendor
opens a charging ability dialog ALREADY COLLAPSED (one centred OK + formatted
countdown). The rest of tABIL-USE-2 STANDS unchanged (child-per-button loader,
hide-child[0]/relabel-child[1] resolver, static id 0x1e "OK", the armed-child
band pass 0x34aad..0x34b1d that makes one armed child fill the band).
PORT (rewrite/src/ui/abilitylaw.h abilityCollapsedAtOpen(buttons, charge,
cadence) + ui.cpp open site): the collapse is COMPUTED AT OPEN from readiness
(the vendor's open-time msg-1 dispatch), not latched by a press and not
hard-cleared; a charging open shows one full-band "OK" and any press is the
0x33ff8 dismiss, a ready open shows both block titles with no countdown line.
Pins test_abilitygate_tabiluse.cpp +2 new (t631_abilcharge_collapse_is_computed_
at_open, t631_abilcharge_open_state_tracks_the_campaign_charge) + rewritten
wiring pins; suite 975/0; MUTATION 3/3 CAUGHT (predicate always-ready 18 fails,
open-site reverted to hard-clear 6 fails, open-site arguments constantised 2
fails). RESIDUES (named, not claimed): the msg 200 (0xc8) and the fourth
dispatch 0x55406 in the 0x5526c realize sequence route to the generic handler
and their semantics are not needed here; whether msg 1 also arrives on later
refresh ticks while a dialog stays open (e.g. turn advance with the dialog up)
is UNMEASURED — the port law needs only the open-time evaluation.
CORRECTION 2026-12-08 tABIL-USE-2 (law docs/re/_wip_tABILUSE2.md W1..W6 — the
mechanism below stands; its "the OPEN path never probes, so a dialog opened
while charging shows BOTH bars / the collapse is reached by PRESSING Use"
conclusion is REFUTED by the t631-ABILCHARGE correction above).
THE VENDOR LAW IS A STATE MACHINE, MEASURED: the help-block child loader
creates ONE CHILD WINDOW per `button` record ('BUTTON' 0x845a1 advances the
child index 0x3443a; 'TITLE' 0x845b7 sprintf's child+0x20 at 0x344a4; 'MSG'
0x845c3 writes child+0x47 at 0x3450f) — so help abil19's `Use^Ability msg 1`
/ `Cancel msg 0` ARE children [0]/[1] of [window+0x67] (alloc 0x30c5a, append
0x30c8a). The msg-1 QUERY leg 0x37bab probes readiness (0x43b50 edx=0); the
NOT-ready leg 0x37bc5..0x37c77 HIDES child[0] (WM 0x56ca4 mode 2 on
child[0]+0x41) and strcpy's static id 0x1e "OK" into child[1]+0x20 (the
survivor's TITLE slot) and rebuilds the countdown, then repaints 0x37c78 —
exactly the witness scratchpad/chamachies-special-ability-charging.png (ONE
bar reading OK, no Use face). The READY leg 0x37bb9 touches no button. The
OPEN path 0x37b14 NEVER probes, so a dialog opened while charging shows BOTH
bars with their block titles; the collapse is reached by PRESSING Use. PORT
(rewrite/src/ui/abilitylaw.h + ui.cpp): abilityCollapsed session flag — set by
a not-ready Use press, cleared on every open; while collapsed the msg==1 face
is not drawn (slot reserved — the vendor hides a child, the survivor does not
slide), the survivor's LABEL is "OK" (abilityFaceLabel, a label change never a
msg change), and every press dismisses without firing or showing the abresNN
result; a READY Use press still fires (residual seam, recorded not guessed:
the msg-50-param1-1 fire sender is unmapped — windows.txt gives BOTH
ABILBUTTONs SENDMESSAGE 50 SENDPARAM1 0 and the helpwin `msg` keyword writes
child+0x47 with no param keyword; the port keeps the Use face as the ready fire
control). abilityFaceVisible relabelled from DEVIATION to VENDOR LAW keyed on
the collapse state, not raw readiness. Pins test_abilitygate_tabiluse.cpp
rewritten to the state machine (visibility = collapse not readiness, survivor
label "OK" msg unchanged, hit law collapsed-fire-slot = dismiss never fire,
table untouched, wiring pins both draw+hit run abilityCollapsed); mutation
3/3 caught (visibility-always-visible, label-never-relabelled, hit-arg
hardcoded). Suite 852/0.
D44 ITEM 1 "THE SPECIAL ABILITY SCREEN SHOULDN'T EXPOSE A 'USE' BUTTON WHILE
THE ABILITY IS CHARGING" — CLOSED AT MEASUREMENT + PORTED AS A CITED
DEVIATION 2026-12-07 tABIL-USE (law docs/re/_wip_tABILUSE.md W1..W6;
SUPERSEDED by the tABIL-USE-2 correction above — the record-array/painter
findings W1..W4 STAND, the "vendor exposes Use while charging" conclusion
holds only for the OPEN state). THE
REPORT'S PREMISE IS NOT THE VENDOR'S BEHAVIOUR, AND THAT IS THE FINDING: the
vendor DOES expose the Use^Ability face while the ability charges, and lets an
unready press fire anyway. MEASURED (work/ascend_restored.bin):
(a) THE DIALOG IS A PARSED RECORD ARRAY, NOT FIXED LAYOUT. The block loader
    FUN_00034148 builds 10 records of stride 0x1b at window-record+0xc95
    (`local_58 = local_24 + 0xc95` at 0x342d0-ish; the zero-init loop
    0x34155..0x34168 zeroes [obj+0xcac + 0x1b*k] k=0..9, i.e. record field
    +0x17; 0x10e/0x1b == 10 EXACTLY). Record layout from the loader's own
    writes: +0 TYPE byte (0 = text block, 1 = button block), +1/+3 shorts,
    +5 text pointer, +9 short, +0xb style ptr, +0xf flag word (|=1/2/0x10/0x20
    from the keyword table), +0x13/+0x15 position shorts, +0x17 next-link
    (0x349ce writes -1 and bumps obj+0xdab).
(b) THE PAINTER'S TYPE DISPATCH IS THE SUPPRESSION MECHANISM. FUN_00034a04
    (0x34a04..0x34d18) walks the array (`ADD EBP,0xc95` 0x34bcd, advance
    `ADD EBP,0x1b` 0x34cec, bound obj+0xda3 0x34bdd/0x34cf0) and branches on
    the TYPE byte: 0x34bfb `MOV AH,byte ptr [EBP]`; AH==0 -> TEXT draw
    (0x34c02..0x34c43, x=WORD[rec+0x13] y=WORD[rec+0x15], text [rec+5], font
    table 0x6fd44, CALL 0x5caac); AH==1 -> BUTTON draw (0x34c48..0x34ccc:
    flag word [rec+0xf] bit1 selects the centring branch, rec+5 text, rec+9,
    rec+0x11/+0x13 into a 20-byte draw struct, CALL 0x2fb38 — THE BUTTON PATH
    TAKES NO STATE/DISABLED OPERAND OF ANY KIND); AH==2 -> 0x34cce
    `CMP AH,2 / JZ 0x34ce4` = DRAW NOTHING and fall into the loop tail, which
    advances the cursor anyway (a suppressed record KEEPS ITS SLOT — records
    carry absolute coords, so nothing slides); any other type -> 0x34cd3 CALL
    0x2a438 EDX=0x1afd = the parse trap, so 2 is an intended first-class value.
(c) THE ONLY TYPE-BYTE WRITE IN THE IMAGE IS ON THE CHARGE-LINE RECORD, AND IT
    FIRES WHEN THE ABILITY IS READY. 0x37bb9 `MOV byte ptr [EBP+0xccb],2`
    inside the ABILITYWIN handler 0x37b6c. scripts/tABILUSE_recscan.py proves
    uniqueness TWO ways: the disp32 `cb 0c 00 00` has exactly ONE hit
    image-wide (0x37bbb), and only THREE stride-0x1b walks exist near the
    array (0x34176 the loader, 0x34ba1/0x34cec the painter) — none of which
    writes a type byte. 0xccb == 0xc95 + 2*27 == records[2].TYPE, and the same
    handler sprintf's the countdown into obj+0xcd0 == records[2]+5 == THAT
    RECORD'S TEXT POINTER (0x37c15/0x37c2b) — vendor-attested record identity.
    For a charged ability block records[2] IS the third text block, help.txt
    abilNN "It will take %d day%s to amass the energy needed to use your
    ability." (abil19 = extracted/ascend00/help.txt 2434..2437; the census is
    14 of 21 abil blocks carry it == exactly the 14 with a msg-1 Use^Ability
    button, and the 7 passives carry neither). The write sits on the READY leg
    of the 0x43b50 probe (0x37bb4 `CMP EAX,-1 / JNZ 0x37bc5`: -1 = not-ready
    -> rebuild the line from static.txt 0x1c ""/0x1d "s" with the day count
    WORD[0x6780+2*ab] - [rec+0x19e]; READY -> set type 2, repaint). SO THE
    VENDOR HIDES THE COUNTDOWN WHEN READY AND SHOWS IT WHILE CHARGING — THE
    OPPOSITE OF HIDING THE BUTTON.
(d) NO READINESS GATE EXISTS ON EITHER PATH. The rail press 0x55ffb looks the
    window up by name (0x85975 "ABILITYWIN" via 0x56d1c) and calls the opener
    0x37b14 with no readiness test anywhere on that path (the gates at
    0x55fcb/0x55fd8 test [EBP+0x48a6]/[EBP+0x48aa], a different branch). The
    FIRE arm 0x37c9c `CMP EBX,1 / JZ 0x37cad` calls `edx=1, call 0x43b50` and
    IGNORES the return (0x37cb6..0x37cef goes straight to sprintf("abres%02d")
    + 0x33f40), so an unready press consumes nothing (0x43b82 returns before
    any write) yet STILL swaps in the abresNN "Done." panel. THAT LIE TO THE
    PLAYER IS WHAT D44 ITEM 1 REPORTED, now reproduced from code rather than
    inferred. The button msg fields ARE msg 50's param1 (help.txt abil19
    2439..2445 `title Use^Ability / msg 1` + `title Cancel / msg 0`; dispatch
    0x37b90/0x37b9c/0x37c9c) — the bare msg==1 arm at 0x37b9a is the
    panel-prime leg that builds the charge line, not the button.
PORT (a CITED DEVIATION, the vendor's own mechanism, NOT an invented grey-out):
ui/abilitylaw.h gains `abilityIsReady(charge,cadence) == !(cadence > charge)`
(the 0x43b7c gate inverted) and `abilityFaceVisible(button,ready) ==
ready || button.msg != 1`, plus `abilityButtonHitReady(...)` = the existing hit
law with the predicate applied INSIDE the walk so a hidden face still consumes
its slot (0x34ce4 semantics) and a click on it returns -1 = the vendor's
ABILBUTTON0/1 msg-50-param1-0 full-rect dismiss (windows.txt ln2152-2185) — no
new click semantics. ui.cpp: the draw loop skips an invisible face but still
advances `bx += w + 10` (Cancel does NOT slide into the hidden Use slot), and
the click path calls abilityButtonHitReady so draw and hit cannot drift. The
parsed table is UNTOUCHED (panelForIndex still returns Use+Cancel verbatim),
the vendor's own charge-line cue is UNTOUCHED (draws only while not ready), and
no greyed variant was invented because the vendor's button draw path has no
disabled operand to grey. Net player-visible effect: while charging the dialog
shows the countdown and Cancel only, and the misleading "Done." panel can no
longer appear from an ungated click; when ready, Use draws and fires exactly as
tRES23 pinned. PINS tests/test_abilitygate_tabiluse.cpp x6 (ready predicate =
the gate inverted incl. the cadence-0 passive case, which satisfies the gate
harmlessly because the 7 passive blocks carry only `OK msg 0`; fire face hidden
while charging / Cancel never hidden / result-panel OK never hidden; hit on the
hidden face -> -1 dismiss while Cancel stays at its own slot in BOTH states;
parsed table still carries both buttons + the 14-charged/14-charge-line census;
an unready fireAbilityFor still consumes nothing 0x43b82; wiring pins that BOTH
the draw loop and the hit law consult the predicate). SUITE 838->844, 0 FAILED,
zero compiler warnings. SEAM S5 IN THE OQ-RESEARCH ROW IS CLOSED BY (b)+(c)
(seam S1 the per-button split of the ABILBUTTON full rect, and F11 the
tick-exact FreeResearch completion, stay open).

D44 ITEM 2 "THERE IS NO EVENT POPUP THE NEXT DAY AFTER USING THE CHAMACHIES
SPECIAL ABILITY, NOTIFYING THAT THE RESEARCH IS DONE" — CLOSED AT MEASUREMENT
+ PORTED 2026-12-07 tABILEVENT (law docs/re/_wip_tABILEVENT.md W1..W6). THE
REPORT WAS EXACT AND THE CAUSE WAS THE OQ-RESEARCH F11 RESIDUE, NOW MEASURED
CLOSED AT THE INSTRUCTION LEVEL (Ghidra on work/ascend_restored.bin):
(a) THE ABILITY BODY IS EIGHT INSTRUCTIONS AND WRITES ONE WORD. 0x4414e..
    0x44189: read target WORD[0x76492+2r], `jz 0x4400a` on 0xffff (empty queue
    -> exit, charge still consumed), compute 75*t, read the restree RUNTIME
    cost WORD[0x74744+75*t+0x3e], and `mov [0x764a0+2r],ax` = PROGRESS :=
    COST. NO owned byte, NO seen byte, NO target clear, NO event post. The
    old port reading ("completes at the fire site", t256) is SUPERSEDED.
(b) THE COMPLETION IS THE ORDINARY RESEARCH TICK. FUN_00046aec (sole caller
    0x2502f in the turn resolver FUN_00024f24): completion tail 0x46c4d owned
    |= 1<<race, 0x46c5d seen |= 1<<race, 0x46c67 target := 0xffff, 0x46c75
    progress := 0, player gate 0x46c7e, then 0x46c8f posts RING TOPIC 0 =
    help.txt event00 "%s Science Report: Our researchers have discovered %s."
    (Go^to^Research msg 1 + OK msg 0) and 0x46c96 calls the topic-0x15
    first-ship hook. THE NOTICE HAS ONE POSTER IMAGE-WIDE, AND IT IS ON THE
    TICK — an ability that completed inline could never show it. THE POPUP IS
    "THE NEXT DAY" BECAUSE THE TICK IS WHAT DELIVERS IT.
(c) ORDERING MEASURED, NOT ASSUMED: in FUN_00024f24 the research tick call at
    0x2502f runs BEFORE the per-race ability leg (0x25083/0x250a5 -> 0x3e6e0
    -> 0x3ea54 -> 0x3eb3c), and the human fires from the dialog BETWEEN turns,
    so fire -> next tick -> completion + notice == exactly one day later.
PORT: FreeResearch body is now what 0x4414e is — `techProgress[o] = cost` and
NOTHING ELSE (campaign.cpp; no owned/seen write, no target clear, no inline
completion event). The existing researchPhase completion leg (0x46c4d/4b/67/
0x75 analog, tRESEARCH-EVENT) does the completion and posts the topic-0 event00
notice behind the player gate on the NEXT tick; the abres19 "Done. Your
research will be complete in one day." panel the confirm leg already swaps in
(tABIL-USE) remains the fire-time feedback, so nothing new is said at the fire
site. RECONCILED PINS: tres23_ready_fire_* rewritten to assert the DEFERRED
shape (fire: not owned, not seen, target intact, progress == cost, ZERO topic-0
notices; one advance later: owned + seen + exactly ONE topic-0 notice naming
the tech at turn fire+1); t256 species pin now expects the tick's completion
line; the tSYSSCR-12 seenTech-writer census drops 3->2 (0x4414e is NOT a
rec+0x4b writer — W1 refutes the "0x4414e-tail pair" note in research.md S19 /
ships.md S75, both corrected). SEEN-BYTE VISIBLE EFFECT: the research-tree NEW
badge (frame 3) now appears for an ability-completed tech exactly like a
normal completion — previously the inline write set it at the fire, same tick,
which was right by accident and is now right by law. SUITE 844/0 zero
warnings; MUTATION 4/4 CAUGHT scripts/tABILEVENT_mutate.py (M1 inline
completion restored, M2 progress write dropped, M3 target cleared at the fire
site, M4 notice leg dropped), md5-verified restore
(25f281543dd1a47c7e5349b258d0f5b6). RESIDUE (named, player-invisible): the
port runs abilityPhase BEFORE researchPhase inside one advance(), so an AI-row
FreeResearch completes one tick earlier than the vendor's tick-then-ability
order; notices are player-gated (0x46c7e) so nothing observable differs —
do NOT reorder without re-measuring the ForcePeace/BlockStarLanes-vs-combat
order documented in docs/re/abilities.md "Turn order".

## OQ-EVQ — EVENT POPUP SEQUENCING (t631 batch, user report 2026-12-13) — OPEN
(ported at measurement; the row stays open on the ONE residue named at the
end — no live witness of a held popup exists, so the hold itself is inferred
from a measured gate plus the user's report, not observed. The second residue
that used to be listed here — EP-6's Escape input edge — CLOSED at measurement
2026-12-18 tEVQ-ESCAPE, see the paragraph marked with that tag below.)

THE QUESTION: when several events land the same day the vendor shows ONE
popup, and the next popup does not appear until the player has RETURNED TO
THE GALAXY SCREEN. The rewrite showed the next popup on top of whatever
screen was up (reported: planet-project popup -> "Go to Planet" -> the
research popup painted over the planet screen).

CLOSED AT MEASUREMENT + PORTED t631-POPUPQUEUE 2026-12-15 — THE VENDOR HAS
NO POPUP SCHEDULER; IT POLLS THREE PREDICATES AND THE POPUP RUNS INSIDE THE
POLL. Full derivation docs/re/_wip_t631popupqueue.md W0..W4 + the surface's
first flow map docs/re/flowmap-eventpopup.md (rows EP-1..EP-8, one per player
action, D46-role-tagged). All addresses payload-relative in
work/ascend_restored.bin (base-0), capstone via scripts/t399_disasm.py under
/home/hrethric/tools/revenv/bin/python.

(1) THE GATE (PREDICATE role). FUN_00055ae8 (ring-B event pump) has EXACTLY
ONE rel32 caller, 0x54b74 inside the core-state pump FUN_00054650, guarded by
0x54b51 `cmp word [core+0x475a],0` (ring non-empty), 0x54b5b/0x54b61/0x54b64
`[core+0x4226]>>16 == 1`, and 0x54b69 `[core+0x489e] == 0`. The high u16 of
core+0x4226 IS THE CURRENT STATE ID (core+0x4228; t337 S56 ships.md: the low
u16 is the distinct-group count, and only 0x56f66 SET-STATE / 0x570c2 clear
touch the high half; MEASURED histogram {0:122, 1:236, 16:5, 17:174} over 537
saves). 1 = galaxy map, so planet 17 / system 16 / research 20 all FAIL the
test and the pump is never called: the record simply waits. [core+0x489e] is
the NESTED-MODAL-PUMP flag — exhaustive disp32 census (18 occurrences in the
image): arming store UNIQUE at 0x555ac (=-1, first instruction of the nested
pump loop 0x5558c behind the assert 0x55592 that it was clear), disarming
stores 0x5450a / 0x54a26 / 0x54ecb / 0x56324 (all =0).

(2) ONE POPUP AT A TIME IS THE SAME TEST, NOT A SECOND RULE. The popup RUNS
INSIDE the pump call: 0x55b80 calls the modal runner FUN_0005526c (which
asserts 0x489e clear at 0x5527d and at 0x553f3 calls the nested pump loop
FUN_0005558c — 0x5558c's sole caller), so while a dialog is up, 0x489e == -1
and 0x54b69 refuses the next record. The ABILITYWIN runner reaches the same
0x5526c (0x56010 opener -> 0x56029), which is why one-modal-at-a-time is a
property of the runner, not of the event popup.

(3) ONE RECORD PER PASS. The pump reads ONE record (read cursor
[core+0x475a]>>16 -> core+0x475e + rdc*10 at 0x55b46) and advances it ONCE at
0x55d6f; there is no inner drain loop and the caller calls it once per pass
(FUN_00054650's only two callers: 0x217b3 in the main game loop 0x20fd4, whose
own caller 0x7b817 sits in the program-entry trampoline 0x7b7d7; and 0x555f9
inside the nested pump 0x5558c).

(4) NO RE-QUEUE AND NO REPLACE (the task's explicit question). The cursor
advance 0x55d6f happens BEFORE the goto is posted at 0x55da3..0x55dac
(FUN_00056ad4 ring-A CODE 1, param = the arm edi), and the ring-A resolver's
code-1 arm 0x55e8e..0x55ea3 calls SET-STATE FUN_00056e10 with that param
(t337 S56 law; t338 witnessed SET-STATE edx=0x10 live). Poster layout
verified raw 0x56ad4..0x56b5a: word CODE at +0x422c+idx*10, dword PARAM at
+0x422e, dword ecx at +0x4232, index inc +0x44ac (assert <0x20 at 0x56ae9).
So a popup opened FROM a popup button consumes its record and switches state;
the remainder of the queue then fails the state gate. Nothing re-queues.

(5) THE BUTTON DECIDES WHETHER TO GO (refines tRES2-1's goto law, which read
the type tree alone). The runner's return value IS the dispatch argument
(0x55b8a call 0x5526c -> 0x55b8f [esp+8] := eax), and the pump tests it at
0x55ba1 `test eax,eax / je 0x55d6f` (null arm = no dispatch) and again at
0x55c44 / 0x55c46 / 0x55d25 (`cmp [esp+8],1` / `2`). help.txt labels the
buttons "Go^to^Planet / Go^to^Research msg 1" and "OK msg 0" (tRES2-1), so
OK dismisses with NO state switch and only the msg-1 button arms 0x11 planet /
0x14 research. The TYPE still chooses the destination (0x55bae / 0x55bb8 /
0x55bc7 arms) — type chooses WHERE, the button chooses WHETHER.

(6) RING CAP 32. The post fn FUN_00055a60 REFUSES at depth 32: 0x55a66
`ds:0x10ba4 == -1` -> return 0, and 0x55a7f `cmp edx,0x20` (write cursor
hi word) -> return 0 WITHOUT storing (0x55a84..0x55a8a). With (1) holding
records on a non-map screen the cap is now reachable.

(7) THE CONT-ADVANCE HALT IS THIS GATE MINUS THE STATE TERM (which is why the
user saw the halt working and the popup misplaced — the port had one of the
three legs). 0x54b79..0x54ba3 posts msg 7 (NEXTTURN) gated on ring-B EMPTY
(0x54b82) AND no modal pump (0x54b8f) with NO state term, so continuous
advance halts for a pending event on ANY screen while the popup itself paints
only on the map. The port's tHALT-1 halt (`contMode && !noticeQueue.empty()`)
already matches and needed NO change.

PORT (rewrite/src/ui/layout.h + ui.cpp): the pure law
`eventPumpOpen(stateId, ringNonEmpty, modalPumpArmed)` = P1 & P2 & P3, and
`kEventRingCap = 32`. ui.cpp's `const bool noticeUp = !noticeQueue.empty()`
becomes a lambda calling the law with the live `screen` and `abilityOpen`,
called at all four use sites (three input legs + the paint), and the notice
drain admits at most 32. SECOND DEFECT FIXED BY THE SAME CHANGE (found while
reading, latent UB, no witness needed to state it): the old value was
computed BEFORE the SDL drain, so dismissing the LAST notice with a click in
the same pass left noticeUp true and the paint at ui.cpp:6941 dereferenced
noticeQueue.front() on an EMPTY std::vector. A witness line
`ui notice held t<d> pending=<n> screen=<state>` logs the hold edge once per
hold (change-only; the vendor's hold is silent).

PINS rewrite/tests/test_popupqueue_t631.cpp x4 (the gate over all eight Screen
ids + 0 + -1; the modal/empty legs; cap 32 + the refuse-to-store model;
statement-anchored wiring incl. the NEGATIVE pin that the old `const bool`
snapshot is gone and >= 4 `noticeUp()` call sites). SUITE 973/0 (969 baseline
+ 4). MUTATION 4/4 CAUGHT (layout.h state term dropped = 13 failures; modal
term dropped = 2; drain cap removed = 1; the old snapshot-before-drain shape
restored = 1, caught by the wiring pin's shape check — HONEST LIMIT: there is
no headless UI driver that clicks mid-drain, so the same-pass-hide behaviour
is pinned by SOURCE SHAPE, not behaviourally). md5-verified restore
(layout.h 577587121e2301e4b6ae75f3ddbb428f, ui.cpp 8bbc6ae9bac8e9d0485697bc2ef69f31).
Gate green (scripts/gate.sh "ALL CHECKS PASS (milestone=6)", input-surface
audit DEAD AFFORDANCES 0 / UNACCOUNTED 0, both at baseline).

STILL OPEN ON THIS ROW (the honest negative, and the reason the row does not
close): NO LIVE WITNESS OF A HELD POPUP. What is measured is the GATE (the
three predicates, the unique arming store, the one-record-per-pass cursor,
the consume-before-post order, the 32 cap) and the state-identity half (t337's
537-save histogram). "The vendor visibly waits on the planet screen" is
INFERRED from that gate plus the user's own report of the original — a capture
of the vendor holding a popup while sitting on the planet screen would upgrade
EP-2 from [verified gate]+[inferred behaviour] to witnessed. Two further
UNKNOWNs are named on the flow map rather than filled in: ~~EP-6's input edge~~
**CLOSED tEVQ-ESCAPE 2026-12-18 — the Escape edge is now traced end to end at
bytes, and it CONFIRMS the port instead of changing it.** TRIGGER: BIOS scan
code 1 (NOT ASCII 0x1b — the only `cmp reg,0x1b` in the image is 0x576d8, a
windows.txt record bound) stored to `ds:0x484c4` by the INT-16h reader
`FUN_0002a5f0` (0x2a721 `sar eax,8` -> 0x2a72a, pending flag `[0x484a0]=-1` at
0x2a724) or the DOSBox record path `FUN_0002a838` kind 3 (0x2a91d/0x2a92d);
consumed by the core pump `FUN_00054650` at Gate A 0x54823 (`[0x484a0]==-1`)
then Gate B 0x54939/0x54943/0x5494a — **Gate B requires `[0x484a4]==-1` and
ESCAPE IS THE ONE KEY EXPLICITLY EXEMPTED** (that word is derived from the INT
16h AH=02 shift byte bit 3 at 0x2a658..0x2a66f, i.e. ALT [inferred, BIOS
semantics, not vendor-named]) — then the dispatcher's SOLE call site 0x54951 ->
`FUN_00054d18` (head 0x54d1f `mov ax,[0x484c4]`) -> tree 0x54faf/0x54ff1 ->
ESC arm 0x54e96. PREDICATE: `[core+0x489e] != 0` picks the disarm leg, `== 0`
picks the screen-pop leg 0x54eb7 -> `FUN_00057020`, state 0x11 makes ESC inert
(0x54ea8). EFFECT: 0x54ecb/0x54ed5 zero `[core+0x489e]`/`[core+0x48a2]`, so the
nested pump's own guard B 0x555d1 `cmp edi,-1` fails, `FUN_0005558c` exits at
0x55624, and the modal runner `FUN_0005526c` RETURNS `[ebp+0x48a2]` = 0 (tail
0x554b2/0x554c5) — which is the OK button's value, so pump 0x55ba1
`test eax,eax / je 0x55d6f` takes the null-arm path: record consumed, no goto,
same screen. **Escape on an EVENTWIN popup is therefore the OK button, not a
fifth outcome.** ONE edge serves every runner-hosted modal (the arm tests only
the generic flag whose sole arming store is 0x555ac): the runner's 9 call sites
are 0x1bf32, 0x27c1e + 0x59a8d (HELPWINDOW/"help.txt" 0x83abc/0x86128), 0x548f7
(info%02d 0x8586a), 0x54e09, 0x5573b, 0x55a0c, 0x55b8a (EVENTWIN), 0x56029
(ABILITYWIN, whose opener 0x56015 first refuses when a modal is already armed).
Escape does NOT clear the separate latch `[core+0x48aa]` (20 refs, armed
0x54911/0x59990/0x59a96 — it gates the help/info arm 0x54ee7). PORT: no change
ships — ui.cpp:1306 claims Escape only while `noticeUp()` (the `eventPumpOpen`
lambda = P1&P2&P3, the vendor's `[core+0x489e]` test), ui.cpp:1375 -> `doEscape`
is the pop leg, and `doEscape` checks `abilityOpen` first (modal precedence =
0x54e96's test order); a HELD notice is not `noticeUp()` so Escape pops the
screen, which is also the vendor's behaviour (a held record arms nothing).
Derivation `docs/re/_wip_tEVQESCAPE.md` P1..P8; new tool
`scripts/tEVQESCAPE_xref3.py` (byte-scan + anchored decode — a naive linear
capstone sweep of [0x14bb0,0x82bb0) silently MISSES refs, measured: 0 hits for
`[ecx+0x489e]` vs 18 anchored). New queue candidate tALTGATE-1 (Gate B's 11
global hotkey arms vs the port's map keys) — **WORKED 2026-12-18: all 13 arms
enumerated and named, Gate B PROVEN an ALT-HELD gate (the `[inferred]` ALT note
above is CONFIRMED, not inverted); carried forward as its own row OQ-ALTCHORD
below, which stays OPEN on the port deltas**). Remaining UNKNOWN on this row: the semantics of `ds:0x10ba4`, the guard
at 0x55b80 on running the modal runner at all (its two store sites are
0x21aa0/0x52cc6 per aicode.md S7.3; the "run the dialog only for the local
race" reading is BY ANALOGY to the SPLIT LAW, not measured for this surface).


## OQ-ALTCHORD — the vendor's ALT-chord hotkey table and the port's key surface (tALTGATE-1, opened 2026-12-18) — OPEN (the TABLE IS CLOSED AT MEASUREMENT: all 13 arms enumerated and named, Gate B proven an ALT-HELD gate; legs (c) CLOSED and (d) CLOSED-AND-SHIPPED tALTCHORD-M/X 2026-12-29, leg (a) CLOSED AND SHIPPED tALTCHORD-G + tALTCHORDG-PORT 2026-12-29 (Alt-G IS the vendor's scr%03d.gif screenshot key and the port now writes it — tALTCHORDG-PORT block at the end of this section); legs (b),(e) stay open; leg (f) CLOSED AND SHIPPED tALTCHORD-F 2026-12-29)

MEASURED THIS ITERATION (docs/re/_wip_tALTGATE1.md F1..F5, static disassembly
of `work/ascend_restored.bin` + `extracted/ascend00/windows.txt` + 20 banked
saves): the global hotkey dispatcher `FUN_00054d18` (sole caller 0x54951) is an
**ALT-CHORD TABLE**, not a plain-letter hotkey table. Gate B `0x54939 cmp
-1,[0x484a4]` passes ONLY WHILE ALT IS HELD — `[0x484a4]` is -1 when ALT is
held and 0 when released, derived at 0x2a658..0x2a66f (`mov edx,eax` then `xor
dh,ah` zeroes DH because 0x2a5f6 pre-set DH=AH; `and dl,8` isolates BIOS shift
bit 3; ZF comes from `and edx,0xffff`, so `sete dl; dec edx` = HELD -1 /
RELEASED 0), MEASURED `0x0` in 20/20 idle banked saves (scripts/r319_gate_read.py
addressing law), and corroborated by the vendor's OWN labels: the title buttons
are `Alt-L` (LOAD, windows.txt:129), `Alt-S` (SAVE, :149), `Alt-X` (EXITTODOS,
:170). ESCAPE is the one exempted key (0x54943/0x5494a), which is why Escape
works without the chord. A claimed chord returns 0 and SUPPRESSES the msg-3
broadcast (0x54956); without ALT every non-ESC key falls straight to msg 3.
TREE (bounds make the set exact — 13 arms, nothing in between): {1, 0x11, 0x12,
0x13, 0x19, 0x1f, 0x20, 0x21, 0x22, 0x26, 0x2d, 0x31, 0x32}, epilogues 0x55016
(claimed) / 0x54ead (unclaimed -> msg 3). SHIPPED (non-debug) arms and their
EFFECTS: Alt-S 0x1f 0x54d74 -> SET-STATE `0x56e10(core, edx=2)` = the SAVE
screen (state-2 members LOADLIST+LOADSCREEN; the title SAVE button routes the
SAME param 2), gated `([core+0x4226]>>16)!=8` = suppressed while the
ship-design screen is up; Alt-L 0x26 0x54d9c -> SET-STATE edx=4 = the LOAD
screen (title LOAD `SENDPARAM1 4`); Alt-X 0x2d 0x54dc7 -> `mov [0x660c],0`
clears the pump loop guard (readers 0x217d5, 0x5561b) = EXIT; Alt-M 0x32
0x54e16 -> `not [0x78863]` = AUDIO_OBJ(0x78638)+0x22b, the word the pump's music
selector 0x54cd9 branches on (start 0x4fa54, whose own 0x4fa5c refuses once it
is -1 / stop 0x4f9bc) = MUSIC ON/OFF, measured 0 (=on) 20/20 saves. DEBUG-ONLY
arms (all behind `[0x10ba0]==-1` = the `nougat.lf` debug file, measured 0 in
266/277 ordinary saves): 0x11 W, 0x12 E, 0x20 D, 0x21 F, and the R/P
WINEVENT.BIN record/playback pair 0x54ee7/0x54f41 — DEAD IN SHIPPED PLAY, do
not port. STILL OPEN after tALTCHORD-X (strict-close — legs (c) and (d) are now
CLOSED with cited measurement and shipped code, see below):
(a) **CLOSED AT MEASUREMENT tALTCHORD-G 2026-12-29 — Alt-G IS THE VENDOR'S
SCREENSHOT KEY** (docs/re/_wip_tALTCHORDG.md F1-F12; flowmap-keyboard.md Alt-G
row). The old "the `+0x2eec` 0/-1 pair, reader 0x1fc43" framing was the seam,
not the effect: an exhaustive census (0x2eec > 0x7fff so NO disp8/disp16 can
encode it, hence every access carries the literal bytes `ec 2e 00 00`; whole
code-span scan finds EXACTLY THREE sites (instruction starts 0x1f898 the -1
store, 0x1fc43 THE ONLY READER, 0x20088 the 0 store; a naive back-decode adds a
PHANTOM at 0x1fc44, the cmp re-decoded one byte late) leaving ONE reader,
0x1fc43, and it is an ASSERT:
`cmp dword [eax+0x2eec],0 / jne 0x1df0ad` past `mov ebx,0xa2 / mov edx,
DS+0x2754 ("..\shipgiz.cpp") / xor eax,eax / call 0x1e9878` (the reporter that
prints file+line when eax==0), and BOTH legs converge on 0x1df0ad — so the flag
selects which assertion fires and gates NO behaviour. The EFFECT is the arm's
MIDDLE callee: TRIGGER Gate B 0x54939 (ALT held, upstream of the tree, live on
every screen) -> dispatcher 0x54d18 -> 2nd level 0x54f90 `cmp ax,0x22 / je
0x2142b9` (sc 0x22 = 'G'; NO predicate inside the arm, like Alt-M/Alt-X) ->
RESOLVER fn 0x1f52f8 (payload 0x35ea8) WRITES `scr%03d.gif` — name template
DS+0x1b8f read byte-for-byte ("GIF87a\0scr%03d.gif\0"), counter DS+0x2b21e0
read at 0x36048 BEFORE the write and incremented at 0x360cd AFTER it, so the
first press is scr000.gif; a GIF87a 640x480 image of the video surface at
obj+0x2ee4 (GCT scaled `imul 0xff / idiv 0x3f` = the VGA DAC 0..63 -> 0..255
conversion at 0x35fe3..0x3600d), written through the DOS int-21 file API
(0x236fb6 carries `mov ah,0x42/int 0x21`, sibling 0x236c16 `mov ah,0x3e/int
0x21`). PREDICATE `cmp edx,0x9a6e8 / jl skip` on the surface's ALLOCATION SIZE
(obj+0x2ee8), measured 0xc2f2c0 = 12,776,128 in save 51.sav, so it PASSES in a
live game. OBJECT BASE, arithmetic closed with no free parameter: core =
0x2bc35c (the immediate 161 `mov eax,0x2bc35c` sites pass to the ship-gizmo
accessors), so the arm's `lea ebx,[ecx+0x24db0]` = 0x2e110c and `[ecx+0x27c94]`
/ `[ecx+0x27c98]` land EXACTLY on ebx+0x2ee4 / ebx+0x2ee8 — the same two fields
the gizmo allocator writes at 0x1f8f7/0x1f927. SOLE-CALLER PROOF that this is
the vendor's ONLY screenshot route: fn 0x35ea8 has exactly ONE caller in the
whole code span (0x54e82, this arm) and its GIF-header writer 0x1f51e8 has ZERO
E8 callers. NOT PORTED THIS ITERATION (named, specced, queued): the vendor dumps
its Mode-X INDEX PLANE plus the DAC-scaled GCT, while the port renders ARGB8888
with no index plane, so a frame->256-colour quantisation is required and the
vendor supplies no basis for one — inventing it would be the D46 error in
pixel form. Spec for the port (arm shape, filename/counter law, header bytes,
and the quantisation delta to be named at the call site) is in
_wip_tALTCHORDG.md F8/F9/F11.
(b) Alt-N 0x31 (0x54e24
 -> `not [0x7884b]` = AUDIO_OBJ+0x213) — whole-image anchored census finds NO
in-payload reader beyond the toggle and the save/restore pair 0x597cc/0x59838,
so it is a persisted option whose effect is UNNAMED (the "sound-effects toggle"
guess is NOT cited and was NOT ported); (c) **CLOSED AT MEASUREMENT
tALTCHORD-X 2026-12-29** — the teardown past the loop exit is TRACED END TO END
(docs/re/_wip_tALTCHORDX.md F1-F5): clearing the guard makes the pump fall
through 0x217de..0x2180b to ascend.cfg save `0x59810@0x217e3` -> **resume.gam
write `0x53fe8@0x217ef`** (the filename immediate `0x2429ea` reads "resume.gam"
at DS+0x9ea and is referenced NOWHERE else in the code; fn 0x53fe8 serialises
the turn counter [0x254e10], the per-race arrays at 0x254c29/0x254c2a/0x254fd3
stride 0x1ee, and the player's race index [0x2b658e], then writes via the int-21
AH=0x40 writer 0x20c48) -> file-blob close `0x20778@0x217fb` (`[+0x110]==-1`
open-state flag, flush 0x209b0, handle release 0x2a50c) -> `ret` -> caller
0x7b817 -> 0x780ba -> the fn-pointer table DS+0x9724/+0x9728 -> tail-jump
0x785d8 -> **`mov ah,0x4c / int 0x21` @0x785eb**, which the whole-code census
(scripts/tALTCHORDX_exitscan.py: 74 int-0x21 sites, exactly ONE preceded by a
0x4C AX/AH loader; the five int-0x20 PSP sites are elsewhere) shows is the
image's ONLY DOS terminate. So Alt-X is SAVE-THEN-TERMINATE, not an eject, and
the pump's return IS process exit. PREDICATE FINDING (corrects this
iteration's first reading): the six arms that gate
`[0x252ba0]==-1` (0x54d5c/0x54dd7/0x54df2/0x54e32/0x54ef4/0x54f4f, whole-span
displacement census) are exactly the DEBUG arms W/E/D/F/R/P — runtime 0x252ba0 ==
DS+0x10ba0 is the already-named `nougat.lf` flag (0 = off in 266/277 ordinary
saves), so the guard marks the DEAD arms; the SHIPPED arms carry no such gate
(Alt-M 0x54e16 / Alt-N 0x54e24 / Alt-G 0x54e69 carry none; Alt-S 0x54d74 /
Alt-L 0x54d9c carry only the screen predicate `[core+0x4226]>>16 != 8`).
Alt-X is therefore unconditionally live on every screen. NAMED PORT DELTA: the
port's whole ALT chain sits behind `!abilityOpen` (t409 modal model) where the
vendor's Alt-X arm has NO predicate — kept as-is rather than carving a
chord-level exception, and named here; (d) **CLOSED AND SHIPPED** — the Alt-M HALF by tALTCHORD-M 2026-12-29
(the persistence half is named: `[0x78863]` is dword 1 of the 12-byte
`ascend.cfg`, READ once at boot by fn 0x5979c (caller 0x216c4) and WRITTEN once
at loop-exit by fn 0x59810 (caller 0x217e3), never on the keypress — see
docs/re/_wip_tALTCHORDM.md F1-F11 for the transfer syscalls that prove direction
and the four-run runtime witness), and the ALT-X HALF by tALTCHORD-X
2026-12-29: the campaign rail now carries Alt-X as a PROCESS EXIT (ui.cpp
KMOD_ALT chain, law helper `ascend::ui::altChordExit` in ui.h), which is what
leg (c)'s trace licenses — `quitCause="alt-x-quit"`, `quit=true`, and
`toTitle` STAYS FALSE so the process ends instead of ejecting (Escape's leg,
tESC-1). Runtime witness scripts/tALTCHORDX_witness.sh A1-A5: Alt-X on the
campaign map exits the process with cause `alt-x-quit`, prints no "ui to
title", writes ascend.cfg (12 bytes) on the way out, and the Escape control
still ejects with the process alive; 5 pins
tests/test_altchordx_taltchordx.cpp, 4-mutation kill (eject-instead-of-exit,
widened predicate, no-op chord, dropped modal guard). NAMED UNPORTED DELTAS:
no resume.gam snapshot on the port's exit (the port has no cited writer for
that format — REFUTED-ROUTES: the vendor RESUME.GAM lacks the reference
metadata; supply-your-own slots only) and the DOS `int 21/AH=4C` terminate
becomes returning from main()
(e) the port's RETURN/SPACE next-turn (ui.cpp:1372) has NO
vendor basis on the map screen — ENTER(0x1c)/SPACE(0x39) are absent from the
global tree (fall through 0x55001 -> 0x54ead) and the ONLY vendor ENTER/SPACE
arm is K5 BatModeWnd's msg-3 tree 0x1afe1 -> 0x1af65 (`[ebp+0x5036] = -1`,
effect UNNAMED, state 16 = the system view); COSMOSWnd (state 1) has no
ENTER/SPACE arm, so the vendor's map-screen next-turn is the NEXTTURN BUTTON.
Removing a shipped convenience key is a USER call, so it is named, not changed;
(f) **CLOSED AND SHIPPED tALTCHORD-F 2026-12-29** — the port's `!KMOD_ALT`
gate on the '-'/=' pump-scale keys was a PORT INVENTION, not vendor law: the
13-arm ALT table has no 0x0c/0x0d arm (dispatcher 0x54d18 falls through
0x54d25 -> 0x54faf -> 0x54ff1 -> 0x5500b `mov eax,0xffffffff / ret` =
UNCLAIMED), so Gate B's `cmp eax,-1 / jne 0x5497b` at 0x54956 does NOT jump and
the ALT-held path falls into the SAME msg-3 broadcast (0x5495b, edx=3,
ecx=scancode) the bare-key path reaches at 0x5494d; the six pump arms read only
the global DS+0x9f108 and its four constants, never an ALT-state operand. Full
chain, witnesses and mutation kills in the tALTCHORD-F block below. CORRECTED THIS ITERATION: the port comment at
ui.cpp:1462-1467 calls Alt-L/Alt-S "convenience, not vendor law" — that is
WRONG, they ARE vendor law (same state ids as the title buttons); and
flowmap-keyboard.md F0's "every key goes to the dispatcher" was FALSE.

### tALTCHORDG-PORT 2026-12-29 — LEG (a) IS SHIPPED: Alt-G now writes scrNNN.gif
LEG (a) STATUS: CLOSED AND SHIPPED. The measurement is docs/re/_wip_tALTCHORDG.md
F0-F13; the code half is that file's P1-P6 section. Nothing about leg (a) stays
open: the TRIGGER->PREDICATE->RESOLVER chain terminates in a file write, so D46
licensed the port, and the one thing the vendor could not give us (the
frame->256-colour mapping, since the port has no Mode-X index plane and no VGA
DAC) is a NAMED DELTA, not a seam filled with a guess.
WHAT SHIPPED (rewrite/src/formats/gif.{h,cpp} gifEncodeFrame/gifCubePalette/
gifQuantiseArgb/gifEncodeFile + rewrite/src/ui/ui.{h,cpp}): the vendor's header
byte order byte-for-byte ("GIF87a" memcpy 0x35fa1; u16 0x280/0x1e0 0x35fba/
0x35fc3; packed 0x87 0x35fcc; bg 0xff 0x35fd1; reserved 0 0x35fd8; 768-byte GCT
0x35fe3..0x3600d; separator+descriptor 0x3600f..0x36038; min-code-size 8 0x35db6;
255-byte sub-blocks 0x35c02; terminator 0x35e6b; trailer 0x3605e), the vendor's
NAME and COUNTER law (`scr%03d.gif` template DS+0x1b8f measured byte-for-byte by
scripts/tALTCHORDG_PORT_probe.py, which re-measures it each run with the
DS+0x1ca1 == "abres%02d" self-test; counter READ at 0x36048 before the write and
`inc` at 0x360cd AFTER it, so a failed write burns no number — the port's arm
advances the counter only on a successful write and its witness proves both
halves), and the vendor's LZW CODE-WIDTH LAW, which is NOT the textbook one:
fn 0x1f5114 emits the prefix code (0x35d09) BEFORE bumping next-code (`inc`
0x35d15, `add eax,0x102` 0x35d24, `cmp eax,edx / jle ret` 0x35d30 with the limit
word initialised 0x200 at 0x35d9e beside width 9 at 0x35d9c), i.e. the width
grows AFTER the code equal to 2^width has been emitted. That is the SAME law the
port's decoder pins (`next >= (1<<width)`, gif.cpp:172, measured against the
vendor's own 0opening.gif plane at t390) because the decoder adds its table entry
one code later in the stream; a giflib-style "early change" ENCODER is one code
EARLY and desyncs this decoder. Pinned by a hand-written early-change encoder in
tests/test_gifport_taltchordg.cpp whose ONLY difference from the shipped writer
is that law (packing identical, so the pin cannot pass or fail for a packing
reason): our decoder rejects it — `mutation killed: gif: LZW code beyond table`.
WITNESS (scripts/tALTCHORDG_witness.sh + tALTCHORDG_verify.py, run 2026-12-29,
live game under Xvfb, `xsend keyalt g` twice on the campaign rail): scr000.gif
then scr001.gif appear in the saves dir (640x480, 37601 bytes, 104 distinct
indices, 89949 non-index-0 pixels, decoded by PIL 12.3.0 — the same reference
rasterizer the t390 decoder pins came from, so the evidence is not purely "our
reader likes our writer"); an unwritable --saves dir prints "refused, counter not
burned" twice with the SAME number both presses; Escape still ejects to the
title afterwards, so the chord does not quit. Suite: 1220 tests, 0 failed.
NOT PORTED, NAMED: the obj+0x2eec clear/restore bracket (its only reader in the
whole image is the shipgiz.cpp:162 assert, F5/F10 — the port has no such assert);
the DAC-scaled palette (F9/F11, P4i — pixel equality with a vendor scr*.gif is
UNREACHABLE and is claimed nowhere in this repo); the vendor's fixed 640x480
grab on a non-4:3 window (the port grabs the letterboxed content rect, so a
1280x720 window yields 960x720 — P4ii).
STILL OPEN IN THIS ROW: (b) the Alt-N effect (persisted ascend.cfg dword 0, no
reader found — do NOT re-run that census); (e) RETURN/SPACE next-turn (a USER
call, DECISIONS.md has zero "P13 " lines as of 2026-12-29).

### tALTCHORD-F 2026-12-29 — LEG (f) CLOSED AND SHIPPED: Alt+'-' / Alt+'=' scale the pump
THE LAW (docs/re/_wip_tALTCHORDF.md F1-F4, re-derived THIS iteration from save
51.sav runtime code bytes — H=0x88, P0=0x1bf450, addresses PAYLOAD, pointer law
self-test DS+0x1ca1 == "abres%02d" PASSING on the same read):
 TRIGGER   dispatcher 0x54d18 reads the scancode word [0x28a4c4]; 0x0c ('-') and
           0x0d ('=') take NO arm of the 13-arm table (`cmp ax,0x20 / jb 0x54faf`
           -> `cmp ax,0x12 / jb 0x54ff1` -> `cmp ax,1 / jb 0x54ead / jbe 0x54e96`
           -> `cmp ax,0x11 / je 0x54df2` -> 0x5500b `mov eax,0xffffffff; ret`),
           i.e. the CHORD IS UNCLAIMED. Gate B's `cmp eax,-1 / jne 0x5497b` at
           0x54956 therefore does NOT jump, so the ALT-held path falls into the
           SAME msg-3 broadcast (0x5495b, edx=3, ecx=scancode) that the non-ALT
           path reaches at 0x5494d. That `[0x28a4c4]` still carries the scancode
           while ALT is held is proved by the table itself: its letters 0x1f 'S'
           / 0x26 'L' / 0x2d 'X' / 0x32 'M' are reachable ONLY with ALT held.
 PREDICATE none. All six pump arms — BatModeWnd '-' 0x1af85 / '=' 0x1afb5
           (dispatch 0x1b005 `cmp ecx,0xc / je 0x1af85`, 0x1afe6 `jbe 0x1afb5`),
           COSMOSWnd '-' 0x275b0 / '=' 0x275e4, research 0x479e1 / 0x47a1c —
           read ONLY the one global f32 DS+0x9f108 (runtime 0x2e1108, live value
           1.0 in save 51.sav) plus four constants, and no arm body touches any
           shift/ALT-state operand. Constants re-read this iteration and
           unanimous with tCOSPUMPSCALE-1's 40-save census: HI 10.0 (f32) /
           MULT_UP 1.25 / LO 0.1 / MULT_DOWN 0.8, guard BEFORE the multiply, in
           all three windows (BatModeWnd DS+0x432/0x436/0x43e/0x446, COSMOSWnd
           DS+0xf29/0xf2d/0xf35/0xf3d, research DS+0x24f0/0x24f4/0x24fc/0x2504).
 RESOLVER  that shared global, reached identically with or without ALT.
So the vendor scales all three pumps with ALT HELD and the port's `!KMOD_ALT`
was an invention with no vendor basis. D46-licensed (TRIGGER -> PREDICATE ->
RESOLVER terminates in the mutation).
WHAT SHIPPED: the `!KMOD_ALT` condition is REMOVED from the three port sites —
the research screen's `finer`/`coarser` bools (tRESWINKEY-1 arms) and the map /
system-view pump-scale arm (tCOSPUMPSCALE-1). The arithmetic was already the
vendor's (`pumpScaleStep`), so this is a strictness fix, not a formula change.
UNTOUCHED: the ALT-LETTER chain (ui.cpp `(ev.key.keysym.mod & KMOD_ALT) &&` —
the vendor's CLAIMED table, from which 0x0c/0x0d are provably absent) and
title.cpp (the title screen has no pump; test 4 pins that it gains none).
EVIDENCE: 4 source pins tests/test_altchordf_taltchordf.cpp — (1) no KMOD_ALT on
any of the three arms, (2) the arms still step the shared global (count n==2),
(3) the letter chain KEEPS its ALT gate and still reaches m/x/l/s, so a blanket
"delete every KMOD_ALT" mutation dies, (4) title.cpp gains no pump arm. Each is
mutation-killed: guard re-added to the research bool -> pin 1 FAILS; guard
re-added to the map/system-view arm -> pin 1 FAILS on the condition window;
letter gate widened -> pin 3 FAILS; research pump step deleted -> pin 2 FAILS
and test_pumpscale_tcospumpscale's n==2 count pin FAILS in lockstep. Runtime
witness scripts/tALTCHORDF_witness.sh (Xvfb + tools/xsend, campaign rail):
bare '-' 1.0 -> 0.8000, Alt+'-' 0.8000 -> 0.6400, Alt+'=' 0.6400 -> 0.8000,
asserted as an ORDERED SEQUENCE plus exactly three pump lines and no ALT-letter
side-effect line. The witness is DISCRIMINATING: with the guard re-added and the
binary rebuilt it FAILS `pump sequence is [0.8000], want [0.8000 0.6400 0.8000]`
— the Alt chords go dead, which is exactly the defect this row described.
NAMED RESIDUE (not touched this iteration, out of leg (f)'s scope): the port
comment at the ALT-letter chain still calls Alt-L/Alt-S "convenience, not
vendor law", which the tALTGATE-1 correction above says is WRONG (they are
vendor law, same state ids as the title buttons). A comment-accuracy fix, not a
behaviour change — the chords themselves are shipped and correct.

## OQ-SHIPLISTALIGN — orbital build-list (PLANLIST) row art/label geometry (t631 batch, user report 2026-12-13) — OPEN (geo.L/pitch/rect.x0 MEASURED tSHIPLIST-CAP1; CAP2 2026-12-20 MEASURED the full item ladder 1..34 live + non-black open-list frames (W2' CLOSED); CAP3 2026-12-20 WITNESSED the Ship row item 23 live — swapped hull lib 0x3be78c rec 0, scale 0x8000, geo L=-27 w60, anchor law holds at 0.5 scale — MEASURED; the label-column arithmetic and the USER race's hull record stay UNMEASURED, NOT closed)

tSHIPLIST-CAP1 2026-12-19 — LIVE WITNESS, no code shipped; docs/re/
_wip_t631SHIPLISTCAP1.md C1..C9. One debugger session
(work/r1/dbg-tSHIPLISTCAP1a1-20261219-212419, reads.json) stopped at the two
planned legs and banked the live PLANLIST state:
 (a) INSTALL leg 0x3b743 fired 1 s after the PLBUILD click: widget 0xfe6814
     (magic 0x12345678, name "PLANLIST"), live painter edx 0x1f9d4c =
     P0+0x3a8fc — F10's relocation inference CONFIRMED LIVE; +0x8c9 = 75.
 (b) PAINT leg 0x3a9b8 fired TWICE with full arg block: arg1 rect {x0=121,
     y0=121..195 ROW0 / 196..270 ROW1}, arg2 lib 0x48a998 (HEAP, magic "1.10",
     count 40, slot table self-rel 328), arg3 shape index = 0/1 (== item byte,
     the 0x3c84c law live), arg4 xoff 40, arg5 yoff 22/25, arg6 surface
     0x28ac44 (the GIF87a surface — F15's refutation re-confirmed live).
 (c) GEO READ AT LIVE ADDRESSES (the F19 free parameter, measured):
     row0 slot 0x48a9a0 -> geo 0x48aae0: L=-34 T=-4 R=33 B=33 (w68 h38);
     row1 slot 0x48a9a8 -> geo 0x48b0d0: L=-34 T=-1 R=33 B=33 (w68 h35).
     The lib is HEAP (0x48a998 < P0) — WHY every save-side read returned 0
     (F19's named negative, now explained).
 (d) ROW PITCH WITNESSED IN THE LIVE RECTS: 196-121 = 75 EXACTLY (R2's "which
     of pitch/band is 72" — the pitch FIELD is 75 live; the port's 72
     (kProjectRowPitch, planetview.h:192) is too small by 3 and the band
     height question stays separate). rect.x0 = 121 live (F19's inference now
     witnessed).
 (e) NAMED NEGATIVE: the run's screen grabs are BLANK (guest rect 86% pure
     black, row ink max 2 px) — dest_x = 121+40-34 = 127 abs = 7.0 panel-rel
     stands on the banked geo+args ONLY, unverified against pixels.
STILL OPEN (why the row does not close): the USER DEFECT is the Ship row
(item 23), whose art comes from the swapped lib/rec (0x3c88e..0x3c8a6,
WORD[2*owner+0x6fd60]) — that library's geo.L was NOT read this session
(witnessed rows 0/1 are Factory/Agriplot), and the vendor's label-column
arithmetic inside 0x2fb38 (constant 0x50 + the width-dependent alignment leg
0x2fc53/0x2fc71) was not witnessed. NEXT: read the item-23 swapped lib's geo
entry live and the label call's args at 0x3a9fb, and get a NON-BLANK frame to
verify dest_x against pixels.

tSHIPLIST-CAP2 2026-12-20 — LIVE LADDER, no code shipped; docs/re/
_wip_t631SHIPLISTCAP2.md C0..C8 (runs dbg-tSHIPLISTCAP2a1-20261220-004228,
-005308, -010100; harness scripts/tSHIPLISTCAP2_session.py).
 (a) W2' CLOSED: 22 non-black OPEN-LIST frames (ink 29,601..29,896 px in the
     PLANLIST rect, vision-confirmed rows+scrollbar). CAP1's black frames had
     TWO causes, both measured: first-fill paint stops fire BEFORE the window
     manager maps the list (pre-map ink 4,411 = globe only), and CAP1's
     post-disarm grab was post-placement-mode (its row clicks at (300,157/232)
     land in PLSQUARE 152,120..487,375 -> "Pick a Location", list closed).
     Grabs at scroll stops (guest frozen at the BREAK) cannot race.
 (b) SCROLL LAW: bottom-arrow click at guest (498,401) (measured off the t631
     witness; outside PLSQUARE so it cannot enter placement mode) advances the
     list exactly one row and repaints the top row rect (y 121..195).
 (c) ITEM LADDER 1..34 witnessed live (one stop per click, item id read at
     [EDI] byte0 at the 0x3a9b8 stop, cross-checked at esp+0x38):
     1,2,3,4,6,7,8,11,12,15,16,18,20,21,22,24,25,26,28,29,31,34 on this
     scratch planet; 0,5,9,10,13,14,17,19,23,30,32,33 FILTERED OUT by
     FUN_0003830c. EVERY row: same heap lib 0x48a998, geo L=-34/-35 R=32..34
     EXCEPT item 29 L=-27 R=24 (w52 h50), scale ebp=0x10000 everywhere.
 (d) NAMED NEGATIVE (the task's DONE-alternative): ITEM 23 (Ship) IS NOT
     BUILDABLE ON THE SCRATCH CAMPAIGN — the ladder walks 21,22,24 with no 23
     and runs to 34 (scroll exhausted). The item-23 exception 0x3a954..0x3a95e
     (ebp:=0x8000) and the F4 swapped-lib path 0x3c88e..0x3c8a6 are UNREACHED,
     not refuted. The witness needs a campaign state where Ship is researched
     (the t631 vendor screenshot came from the user's campaign, where the list
     reads Shipyard/Ship/Orbital Docks/Orbital Cloaker).
 (e) CAP1 ARG CORRECTION: arg5 "yoff 22/25" was the 0x1fc34 resolver OUT word
     (record-index), not a y-offset (real y push 0x3a991 push 0; esp+0x20 u16
     = 0 measured). arg3 == item id confirmed on rows 0/1 (Factory/Agriplot).
STILL OPEN after CAP2: the item-23 live witness (needs Ship-researched state:
cheat/research the scratch save or drive research in-game), and the label-
column arithmetic in 0x2fb38 (0x50 width + alignment leg 0x2fc53/0x2fc71).
[the first of these CLOSED by CAP3 below; the label-column half stays open]

tSHIPLIST-CAP3 2026-12-20 — ITEM 23 WITNESSED LIVE, no code shipped; docs/re/
_wip_t631SHIPLISTCAP3.md C1..C9 (runs dbg-tSHIPLISTCAP3a1-20261220-092258
..-112517; harness scripts/tSHIPLISTCAP3_session.py). Route: NOP the item-23
built-Shipyard sub-predicate (P0+0x38422, 14 bytes 80fa17..89c5 -> 90x14,
pre-bytes verified, read-back verified via the SMV write verb) so the vendor's
OWN paint path admits item 23 on a no-Shipyard scratch planet; the vendor's
0x3a954..0x3a95e exception then fires on its own.
 (a) ITEM-23 PAINT STOP (run -112517, stop scr15#0, reads.json): eip
     0x1f9e08 (=P0+0x3a9b8), lib 0x3be78c = SWAPPED HULL LIB (head magic
     "1.10", count 4; NOT the structure lib 0x48a998), rec index 0
     (0x3c8a6 law), ebp = esp+0x20 u16 = 0x8000 (the 0x3a954 half-scale
     exception fired live), geo slot 0x3be794 -> geo 0x3be7b4:
     L=-27 T=-17 R=32 B=9 (w60 h27 @16.16 -> 30x13.5 px at 0.5).
 (b) ANCHOR LAW HOLDS FOR THE SWAPPED ROW: dest_x = rect.x0(121)+xoff(40)
     +round(0x8000/0x10000 * -27) = 147.5 -> frozen-frame art ink x 147..177
     (w31); dest_y top = 196+41+round(-8.5) = 228.5 -> ink y 228..241 (h14).
     No item-23 special case beyond lib/rec/scale.
 (c) THE SWAPPED LIB IS RACE-SPECIFIC GEOMETRY: scratch-race hull rec 0 is
     L=-27 w60 (art lands panel-rel 27..57, RIGHT of the structure column
     6..64), while the t631 USER screenshot ship art sits panel-rel
     -0.8..25.8. The port must read WORD[2*owner+0x6fd60] hull-lib rec-0 geo
     at scale 0.5 through the same anchor law — NOT hardcode an offset; the
     user's left-shift is their race hull record's own L/w.
 (d) LABEL COLUMN pixels (indicative): same-frame label ink left edges
     Shipyard 202, Ship 202, OrgDocks 190, OrgCloaker 186 — not a single
     constant even in one frame; consistent with F1's vendor 96.9/94.5/95.3
     vs 56.2. Label-call ARGS at 0x3a9fb still unwitnessed (label leg
     unarmed; 3 bp legs hit the debugger recursion cap and froze the guest —
     catch label args off the stack at the paint stop instead).
 (e) HARNESS LAWS banked in _wip C9: DATA_BASE = P0+0x82BB0 (=0x242000 live)
     for DATA-segment reads; arm max 2 bp legs; arm_all-wrap so
     resume_and_rearm cannot rebuild lossy token patterns (t305 undercount:
     same-EIP repaints render as 2-char cell-diffs); drain_frozen watchdog.

USER DEFECT: in the original, the PLANLIST Ship row's art sits at the row's
LEFT art column with the label to the right of the art, like every other row;
the rewrite indents the Ship art and floats its label. Witness
work/r1/evidence/t631-ship-project-selection-rewrite-vs-original.png (left =
vendor, right = rewrite). docs/re/_wip_t631SHIPLISTALIGN.md F1..F9.

MEASURED (F1/F2, scripts/t631SHIPLISTALIGN_measure2/10/11/12.py; vendor-half
frame calibration: the PLANLIST LIGHT tan frame line spans img x155..667
y154..537 == windows.txt guest rect 120,120..520,420, so 1.2800 img px per
guest px; rewrite-half frame verticals img x969/x1492 for the same logical
rect kProjectListRect -> 1.3050). Guest px, relative to each panel's LEFT
edge:
  row0 Shipyard   vendor art 12.5..79.7 label 96.9 | rewrite art 12.3..78.2 label 86.6
  row1 Ship       vendor art -0.8..25.8 label 56.2 | rewrite art 34.5..61.3 label 86.6
  row2 Orb Shield vendor art 14.8..75.0 label 94.5 | rewrite art 12.3..78.2 label 86.6
  row3 Orb Missile vendor art 11.7..78.9 label 95.3 | rewrite art 18.4..75.1 label 86.6
So: the three STRUCTURE rows agree with the vendor within ~2 px (the structure
arm is right), the Ship row's art WIDTH agrees (26.6 vs 26.8, so the 0.5 scale
is right) and only its POSITION is wrong — 35 px too far right, label 30 px
too far right. The vendor's label column is NOT a constant (96.9/94.5/95.3 vs
56.2); the port puts every label at one x (ui.cpp `nameX = lr.x0 + 12 +
width + 14`).

REFUTED AS THE LAW: the PLBUILD strip painter 0x3cf00..0x3d22b (the "Ship / N
days until completion" panel, NOT the 4-row list). Its only per-item branch is
item 23's lib/rec swap (0x3c88e..0x3c8a6 -> WORD[2*owner+0x6fd60], recIdx 0)
and its 16.16 scale 0x8000 vs 0x10000 (0x3d08c `cmp bl,0x17` / 0x3d091 `mov
edi,0x8000`); the label origin is two independent WORDs off the row record
(0x3d0fc/0x3d107 -> push, blit 0x3d11b), so that painter has no per-item label
column to copy. Feeding the record geometry through blitShapeScaleF's anchor
law (dest.x = anchor + round(scale*rec.left), ui_internal.h:66 /
vendortext.cpp:226) reproduces the MEASURED REWRITE Ship art extent
(smship19 rec0 L=-27 W=60 -> 32.5..62.5 vs measured 34.5..61.3) and the
measured structure extent (planitem L=-34 W=68 at anchor panel_left+46 ->
12..79 vs measured 12.5..79.7) — i.e. the port faithfully implements the strip
painter's law and STILL disagrees with the vendor on the Ship row, so the list
painter is a different code path.

THE VENDOR LIST PAINTER IS NOW NARROWED (F6): FUN_00033458 (0x33456
`mov eax,eax`; 0x33458 `mov [eax+0x8fa],edx`; ret) is the SOLE writer of
widget+0x8fa, the per-row callback the generic TYPE-10 list painter 0x32950
invokes per row at 0x32a9c (`mov eax,esp` / `call dword [esi+0x8fa]`, the
tFLEETROW-BITE law). Of its 20 call sites (scripts/t631SHIPLISTALIGN_rowcb.py)
the PLANLIST's own is 0x3b743, inside fn 0x3aa0a — the msg-51 fill handler
already documented in planets-ui.md S15 (the skip-item-5 `cmp byte
[ebp-0xc],5 / je` at 0x3b76a/0x3b76e and the checker call 0x3830c at 0x3b786
are its signature). The install block: 0x3b71c `mov edx,0x25d4c` (the row
callback), 0x3b731 `mov word [eax+0x8c9],0x4b` (ROW PITCH 75), 0x3b73c
`mov byte [eax+0xc6],0xf2`, 0x3b743 `call 0x33458`. The fleet precedent
0x51d86 writes 0x50d10 with pitch 0x6a=106 == the measured fleet pitch, which
is what licenses reading +0x8c9 as the pitch.

OPEN (why the row does NOT close):
 R1 THE ART X LAW IS STILL UNMEASURED, but the PAINTER IS NOW IDENTIFIED AND
   F8'S NEGATIVE IS REFUTED (2026-12-16, docs/re/_wip_t631SHIPLISTALIGN.md
   F10..F13). The painter is NOT 0x25d4c: that value is the UNRELOCATED image
   reading of an immediate at 0x3b71d whose LIVE value (all 20 saves) is
   0x1f9d4c, and 0x1f9d4c - P0 = 0x3a8fc. 0x3a8fc IS the row painter — it
   begins with a real prologue, takes the generic loop's row-rect convention,
   paints the selection band (0x3a916 call 0x5e940, colour 0x96 selected /
   0xf2 not), skips art for item 0xff (0x3a924), resolves the shape through
   the SAME resolver as the strip (0x3a94b call 0x3c84c), applies scale 1.0
   with the single item-23 exception at 0x3a954..0x3a95e (uniform x=y, which
   is why the measured Ship art WIDTH already agrees), anchors via 0x3a986
   call 0x2fed0, blits at 0x3a9b8 call 0x5d5a1 with a stride-40 table arg
   (live 0x28ac44, obj 0x48c44) that the strip painter does NOT pass, and
   draws the label via 0x3a9fb call 0x2fb38 with a CONSTANT x offset 0x50=80
   off a copy of the row rect plus a width-dependent alignment leg inside
   0x2fb38 (0x2fc53 `and al,0x10` / 0x2fc71 `and al,1`) — which explains the
   witness's non-constant label column (96.9/94.5/95.3 vs 56.2) without any
   per-row-type column.
   REMAINING: 0x2fed0's anchor arithmetic goes through 0x5e14d's slot
   indirection and produces a CENTRED placement; with the full 398-px row
   rect that would put the 68-px structure bbox near x=167, whereas the
   witness measures 12.5 — so either the rect handed to 0x2fed0 is narrower
   than the row or 0x5e14d's slot table supplies the clip whose left is
   subtracted. Read 0x5e14d + the stride-40 table at obj 0x48c44 next. Do NOT
   "fix" the Ship arm from a guessed constant — D46: the trigger/predicate
   chain must terminate in whatever is ported.
 R1b HARNESS PITFALL FOUND WHILE DOING R1 (affects every past and future
   static read, not just this row): work/ascend_restored.bin is STALE at
   UNALIGNED code immediates. scripts/r1_restore_sites.py rewrites only
   ALIGNED differing u32s, so a link-time code pointer stored at an offset
   with off%4 != 0 keeps its pre-relocation value. Measured census over
   payload 0x1000..0x62000 against the live save (scripts/
   t631SHIPLISTALIGN_b2_delta.py, identical in 41/46/60.sav): 348 aligned
   differing u32s all decode with delta 0 (by construction), and 71 sites
   decode with delta +0x14bb0, ALL of them at off%4 != 0 (mod4: 28@2, 27@3,
   16@1), 58 distinct targets, 20 of them `mov r32,imm` callback targets
   including this one. H1 (true target = live-P0) vs H2 (true target = the
   stale file value) scored 20/71 vs 0/71 on "target begins with a function
   prologue". Independent corroboration: the TYPE-10 ctor's default row
   painter install site 0x32613 is in this class (file edx 0x1d8e8, live
   0x1f6a48 -> 0x32498), and reading +0x8fa out of a live TYPE-10 widget
   instance via the window registry yields exactly 0x32498
   (scripts/t631SHIPLISTALIGN_a3_livecb.py). COROLLARY CORRECTION:
   docs/re/_wip_tSHIPYARD4b.md F2's "GENERIC painter 0x1d8e8" is the
   unrelocated value; the live default is 0x32498. The GIZLIST (0x4d6c4) and
   FLEET (0x50d10) installs are at 4-ALIGNED sites and are unaffected (the
   fleet immediate reads live P0+0x50d10 exactly), so F2's conclusions stand
   except that one constant.
 R2 ROW PITCH 75 vs the port's 72 (kProjectRowPitch, planetview.h:192). The
   installer says 0x4b and 4x75 = 300 = the panel height exactly; the witness's
   teal hover band measures 92 img px = 71.9 guest px. Which of pitch/band is
   72 is unresolved, and the row band height is a separate question from the
   art column. Unfixed pending R1 (changing the pitch without the painter law
   would move the rows and the band together, un-measured).
   PARTIAL MOVEMENT 2026-12-16: the band is painted by the ROW PAINTER itself
   (0x3a916 `call 0x5e940(rect, colour)` with colour 0x96 when the selected
   flag ecx != 0, 0xf2 otherwise), over the row rect the generic loop hands
   it — whose bottom edge the loop computes as `row_top + pitch - 1` clamped
   to the window bottom (0x32a57 `mov ax,[esi+0x8c9]` / 0x32a69 `dec eax`),
   and whose top is the previous row's bottom (0x32aa2 `mov eax,[esp+0x10]
   inc eax`). So the BAND is pitch-minus-1 of the pitch FIELD, i.e. a pitch of
   75 should paint a 74-px band, while the witness measures 71.9 px. R2
   therefore does NOT resolve in favour of 75 either: the band measurement now
   contradicts BOTH 72 (too small by 0.1, agrees) and 75 (too big by 3). The
   generic loop also subtracts [win+0xbf] from the rect right edge when
   [win+0xb3]==-1 (0x32a29..0x32a3e), so a scrollbar-reserved state changes
   the rect without touching the pitch. Keep R2 open and settle it against
   the live widget's +0x8c9 and +0xbf rather than against the installer's
   immediate alone.
NO CODE SHIPPED this iteration. The witness predates no code change: HEAD's
Ship arm (ui.cpp `blitShapeScaleF(..., lr.x0+12, ..., 0.5)` +
`nameX = lr.x0 + 12 + int(sr.width*0.5) + 14`) is byte-identical to the build
at the witness timestamp (git rev-list -1 --before 2026-12-14T01:20 =
74661274, same lines), so the measured deltas above describe the CURRENT code.

t631-SHIPLISTALIGN-C 2026-12-16 — STILL OPEN, no code shipped, but the
remaining unknown is now NARROWED to one runtime quantity. docs/re/
_wip_t631SHIPLISTALIGN.md F15..F19.
  CLOSED SUB-QUESTIONS (cited measurement, live image save 46 B=0x1bf4d8):
 (i) F13's "stride-40 table at 0x48c44, prime suspect for a per-row art
     column" is REFUTED: live bytes at 0x28ac44 are `47 49 46 38 37 61 80 02
     e0 01 d7` = "GIF87a" 0x280x0x1e0, a 640x480 IMAGE SURFACE, and the blit
     stores that argument into the SURFACE slot of the rect struct it builds
     (0x5d5f9), which the unscaled sibling 0x5caac reads back as a surface.
     There is NO per-row art column table. F13's hypothesis is dead.
 (ii) The row art's x is NOT a centring. 0x2fed0's centring result
      ((rect.w - ink.w)/2 - ink.minx, with 0x5e14d computing the TRUE ink bbox
      by walking the shape's draw-command stream at 0x5e1e2..0x5e26c) is
      arithmetically incompatible with the witness for any single rect width
      (needs W=92.2 for the structure rows AND W=25.0 for the Ship row). The
      blitters instead place dest = rect.x0 + 40 + geo.L (0x5caac
      0x5cb41/0x5cb44; 0x5cf96 0x5d02e/0x5d031; the constant 40 is the
      `push 0x28` at 0x3a99d, which lands in arg4 under BOTH surviving arg-map
      readings).
 (iii) The Ship row does NOT draw from planitem.shp: 0x3c84c's item==0x17
      branch swaps the shape LIBRARY to word[[0x285508]+0x57 *2 + 0x2b1d60]
      (live: [0x285508]=0x26fe77, byte +0x57 = 0, table = 14..33 -> entries
      14..20 smship19/02/11/00/09/05/06, 21..27 dkship19/...) and forces the
      shape INDEX to 0, at scale 0x8000. This CONFIRMS the port's existing
      smshipLibs arm (ui.cpp tPF-4 SHIP LEG) rather than finding a new defect,
      and it means F3's planitem bbox table (all L=-34) never described the
      Ship row. The Ship row's defect remains POSITION only.
  WHAT STILL BLOCKS THE FIX (R3, precisely): the loaded library's geometry
  entry geo.L. With rect.x0 = 121 (independently confirmed: generic painter
  0x32a0b sets rect.x0 = widget[+8]+1, and the PLANLIST widget's live rect in
  41/46/60.sav is 120,120,520,420) and the FILE's declared planitem.shp bbox
  (rec22 L=-35, rec26 L=-35, rec28 L=-34) the law predicts ink left 6.0 /
  6.0 / 7.0 panel-relative where F2 measures 12.5 / 14.8 / 11.7 — a PER-SHAPE
  residual (6.5 / 8.8 / 4.7 px), which is what identifies geo.L, not the law,
  as the free parameter. Shape libraries are NOT resident in any banked save
  (the loaded-lib pointer table at shapeMgr+idx*4 reads 0 for indices
  14/21/22/29/30/31/35 in all three saves), so geo.L cannot be read offline.
  DO NOT PORT `lr.x0 + 40 + file.L`: it lands 6.5 px LEFT of the witness,
  worse than the port's current lr.x0+12, which already matches the structure
  rows to 0.2 px.
  THE ARG MAP IS SETTLED (F19, corrected in place): (rect, loadedLib,
  shapeIdx, 40, out_y, surface, 0, scale, scale, flags) — an interim
  "ambiguity" was my own off-by-4 evaluating the 0x3a996 load; the corrected
  walk agrees with all three callee bodies (0x61058's `*(lib+8+8*arg3)+lib`,
  0x5caac's rect reads, 0x2fed0's out-param slots). scripts/t631SHIPLISTALIGN_c1_argmap.py had a REAL BUG
  (`esp += 4` after a call, double-counting the ret-popped return address)
  that produced a wrong map earlier this iteration; it is FIXED and the trap is
  documented in the file. The x offset of 40 does not depend on the ambiguity.
  NEXT WITNESS, and it is the only blocker: ONE live capture with the planet
  build list OPEN, which settles geo.L, R2 (pitch 75 vs the 71.9-px band), and
  F12's un-witnessed msg-51 painter install in one shot. Static tracing of this
  frame has now produced one wrong arg map from a helper bug; stop tracing.
  BLOCKER STATUS 2026-12-19 (tRIGREVIVE-2, NO CLOSURE — nothing measured here):
  the capture rig that this row was blocked on is UP again under the standing
  D42 order — HEALTHY, game pid 832745, TL expiry 2026-12-21 19:22:21, ring
  banking at the 10 s cadence (docs/re/_wip_tRIGREVIVE2.md F1-F3,
  docs/BLOCKED.md rig section). The row moves from BLOCKED-ON-CAPTURE to
  CAPTURE-READY and is the assigned NEXT ACTION (tSHIPLIST-CAP1). geo.L stays
  UNKNOWN until that witness: it read 0 in every banked save, so no amount of
  save scanning closes it.


## OQ-SYSARTFLICKER — system-view planet art stops drawing (t631 System-1) — CLOSED AT MEASUREMENT (both halves: the zoom clamp 2026-12-16, the projection law 2026-12-17)

USER DEFECT (scratchpad/t631-build-notes.txt System-1): "It showed the planet
art at the beginning of the game, but somewhere along the line it stopped
drawing it. Then later, it started drawing it again."

CLOSED AT MEASUREMENT (the symptom's mechanism, scripts/tSYSARTFLICKER_repro.sh,
docs/re/_wip_tSYSARTFLICKER.md F1): the art is not lost, it is PROJECTED
OUTSIDE the BatModeWnd clip rect (ui.cpp:5803) by an UNBOUNDED zoom scalar and
returns the instant the camera returns — census stalk px 135 -> 0 over 18
zoom-in pumps, back to 135 byte-identical on Recenter (focal 722 both frames);
zoom-out 12 pumps also empties the field (stalk 37). All static skip-branches
enumerated and REFUTED as the cause: systemOrbits() has no visibility gate;
blitShapeScaleF returns false only for scale<=0 and sysFieldSpriteScale can
never be <=0; the blit cache re-verifies its renderer on every lookup
(vendortext.cpp blitCacheGet + releaseBlitCache at all 4 SDL_DestroyRenderer
sites). Camera state, not data state.

CLOSED AT MEASUREMENT (the vendor's zoom band, scripts/tSYSARTFLICKER_zoomclamp.py):
the zoom handler 0x1ce68 (TRIGGER: console zoom buttons msgs 54/55, pump
0x1b513) clamps the distance scalar EVERY pump at 0x1ced2..0x1cef6 against
[win+0x4e6e]=726.295227 and [win+0x4f1a]=7300.080566, live saved zoom
7051.628906, identical in 20/20 readable banked saves. The port's pump
(ui.cpp systemCam.zs *= 1.0/sysZoomF) had NO bound at all (sole zs writer).
PORTED: au::kSysZoomZsMin/Max + sysZoomClampZs (sysview.h, zs = focal/726.295
mapping), applied in the pump; pins syszoom_clamp_bounds/behaviour/
pump_cannot_escape_the_band/clamp_wiring_tsysartflicker (4), suite 1002/0,
re-run witness: focal saturates at 7010 = 722*kSysZoomZsMax, zoom-out art
restored (stalk 37 -> 132).

NOT CLOSED (the remaining half of the user's symptom): deep zoom-IN still loses
the whole body pass at zs = 0.9^-18 = 6.59, INSIDE the vendor band — measured
on the FIXED build (_wip F6 census). The residual is the ZOOM PIVOT LAW: the
port's field law y = H + zs*B/(DC+Y) scales every row off H = -4.50 (above the
window top y=7), while the vendor's plane row is zoom-INVARIANT (321.86 at every
zoom; zoom enters the DEPTH term czm = 1.0395*zoom and the sprite scale
16384*[win+0x4f1a]/depth, 0x1c5a3/0x1c77d — cited in _wip F5). Closing needs
the t631-SYSZOOM affine-depth re-gauge of fieldProject/sysFieldSpriteScale,
NOT more clamping. Second writer noted, not yet ported: 0x1d37e re-derives the
scalar from a vector length at window init (0x1d268 region) — TRIGGER for that
path UNKNOWN, treated as blocked per D46.

## OQ-PLANETCOUNT — "all systems seem to have only one planet" (t631 System-3) — CLOSED AT MEASUREMENT 2026-12-17 (no port change owed; the law was already the vendor's, the symptom was the SYSZOOM camera defect)

USER DEFECT (scratchpad/t631-build-notes.txt System-3): "All systems seem to
have only one planet. There should be a range of possible numbers of planets
per system, ranging I believe from 1-5."

MEASURED (docs/re/_wip_t631PLANETCOUNT.md F1/F2, probes
rewrite/tests/probe_planetcount.cpp + probe_planetcount2.cpp): THE PREMISE IS
FALSE AT BOTH LAYERS. (1) The generator already spans 1..5: mapgen.cpp
nplan(1, cfg_.maxPlanets=5) is the CLOSED OQ-012(b) uniform-1..5 law
(docs/re/mapgen.md 4.3), in-tree since 3b13baf9; seeded histograms
(seeds 1/2/42/2024, 50 stars) 1:15/8/6/10, 2:8/9/12/8, 3:10/14/9/10,
4:9/8/8/9, 5:8/13/13/13 — every count occurs, none dominates.
(2) The system view already draws ONE DOT PER PLANET: systemOrbits iterates
s.planets with NO colonisation gate; probe over all 50 stars of seed 42 gives
dots==planets for EVERY star (1:8, 2:12, 3:9, 4:8, 5:13 stars), distinct
screen positions inside the BatModeWnd rect. LIVE WITNESS (scripts/
t631PLANETCOUNT_witness.sh, --ui --seed 2024 --resume, home star Highbeam):
five planet sprites + sun drawn in the field (7 stalk clusters, 16246 ink px,
native-vision read confirms 5 bodies). The symptom the user saw is the
t631-SYSARTFLICKER residual — pre-2026-12-17 ANY held zoom ran the old
screen-space gauge off the clip rect and emptied the field to the centred sun
(_wip F4 timeline); CLOSED as OQ-SYSARTFLICKER the day before this iteration.
PINS (no src change needed — pins guard the measured law): rewrite/tests/
test_planetcount_t631planetcount.cpp x3 (span 1..5 across 4 seeds with
no-dominant-count check; dots==planets + distinct in-panel positions for every
3+-planet star; witness-seed home star >=3 bodies), suite 1009/0, MUTATION
2/2 KILLED (M1 colonised-dot-only draw -> 52 fails; M2 mapgen constant n=1 ->
34 fails). The cosmos.txt SEED lead in the queue row was NOT needed: the
star/planet seeding law (mapgen.md OQ-012(b), shells OQ-025) was already
measured and implemented; no cosmos-consumer RE was spent.

## OQ-SHIPBUILD2 — ship design screen fidelity (t631 Shipbuilder-1, "still just mostly wrong") — OPEN pending user re-review (sub-A backdrop + empty-cell diamond CLOSED AT MEASUREMENT + PORTED t631-SHIPBUILD2-A 2026-12-17; R1 drydock viewport PORTED + ON-SCREEN WITNESSED t631-SHIPBUILD2-R1W 2026-12-17, pixel-exact dkship19 rec==hull class; R2 icon-pad FACE CLOSED AT MEASUREMENT + PORTED t631-SHIPBUILD2-R2 2026-12-17 — faces are SHAPEFRAME records 2..8, the dim/grey premise REFUTED, the real law is a hover teal-well swap 242->150; R3 bottom button row CLOSED AS REFUTED)

USER DEFECT (scratchpad/t631-build-notes.txt Shipbuilder-1 + comparison
screenshot work/r1/evidence/t631-shipbuilder-screen-rewrite-vs-original.png):
the rewrite's ship design screen reads as "mostly wrong" next to the original.

SUB-A CLOSED AT MEASUREMENT + PORTED 2026-12-17 (docs/re/_wip_t631SHIPBUILD2.md
F1-F6; witness = the user's own screenshot calibrated 821 img px / 640 guest px
= 1.283 by the SHIPDESSCREEN manifest rect). F1: four diamonds measure at guest
centres (404,165) (368,291) (153,399) + the fifth (439,436) by exact
fill-colour census, against the tSHIPYARD-3 F6/F7 predicted class-0 cell
centres (403,166) (367,292) (151,400) (439,436) (43,454 — under the backdrop
frame line) — the cell-centre law CONFIRMED at pixel level on the original,
with negative controls (class-1-valid/class-0-invalid cell (367,220) and
control point (300,250): ZERO fill px). F2: tSHIPYARD-4c F8-D ("empty cells
are PURE BLACK, draw nothing") is REFUTED — its 17x17 centre patch cannot
touch a 74x37 diamond outline (bbox (-36,-18)..(37,18)) and the t253 witness's
R1/dosbox palette renders the same indices at (33,56,57)/(49,77,82)/(57,93,99),
20-23 outline px per cell ring. The empty cell is 8shipdes.shp rec 0 (leg D
0x4e903, PRESENTATION role): decodes CLEAN at 74x37 consuming the span exactly
(419 bytes walked), interior palette idx 242 = RGB(12,32,48) and edge idx 107 =
RGB(68,108,160) — EXACTLY the screenshot's colours (9201 fill px / 122 edge px
in the design panel). The earlier "loader-synthesised runtime header, NAMED
SEAM, UNPORTED" call was the same k==0 dims misread; the port's own bbox-diff
ShapeLibrary law already decodes rec0 correctly. F3: THE SCREEN CHROME IS
8shipdes.tmp rec 0 (magic '1.10', N=1, dims 639x479 = 640x480 content by the
slot-N bbox law; loader.md:87 lists it, pool referrer 0x5a305) — a full-screen
frame (outer border rows 0..3/473..478 cols 0..3/636..638, panel divider rows
106..110, rail divider col 480, top-left status box, top-centre viewport box,
2x4 icon-pad grid); 5/5 long frame lines match the user screenshot within
+-2 img px (+-1.5 guest px); the port had NEVER loaded it and drew the vector
stand-in rect 7,114..476,472 instead (tPLN2-5, chosen when rec0's dims words
read "garbage" — same misread as F2). PORT: ui.cpp loads 8shipdes.tmp and
blits rec 0 at (0,0) under all design-screen content; HullCellSprite::Empty
blits shipdesLib rec 0 at the cell centre (bbox anchor idiom); the vector rect
is REMOVED; shipdesign.h's EMPTY comment corrected (F8-D marked REFUTED).
Pins test_shipdeschrome_t631shipbuild2a.cpp x3 (rec0 dims/bbox, palette-identity
of interior/edge indices vs the screenshot colours, tmp chrome dims + port
wiring); suite 1012/0; MUTATION-CAUGHT (backdrop record 0->1 kills the wiring
pin). OPEN RESIDUES (named, _wip F6): R1 the top-centre 3D drydock viewport
— PORTED 2026-12-17 t631-SHIPBUILD2-R1, NOT live 3D: dkshipNN.shp (21 libs x
4 records x 315x223, already in extracted/ascend02/data) are PRE-RENDERED
drydock views and the vendor paints the box as ONE 1:1 blit — TRIGGER msg 1
(0x4df31) / msg 0x32 HULL (0x4de2e) set win+0xc1, PREDICATE 0x4ea3f,
PRESENTATION 0x4ea4c..0x4ead9 clear rect {7,114,321,336} + cache 0x9f10c slot
WORD[0x6fd6e+2*owner] + selector BYTE[design+0xaa] = hull class
(docs/re/_wip_t631SHIPBUILD2R1.md F1..F9; codec-desync claim shp.md:581 VOID —
84/84 records walk clean). Pins test_drydock_t631shipbuild2r1.cpp x4, suite
1015/0. RESIDUE WITHIN R1: CLOSED AT MEASUREMENT 2026-12-17
t631-SHIPBUILD2-R1W — on-screen ride-along witness PASS (scripts/
t631SHIPBUILD2R1W_witness.py, exit 0): full vendor-affordance play to the
design screen, HULL-tab cycles 3->0->1, viewport 7,114..321,336 pixel-matches
dkship19 rec == hull class with 0 of 70245 written px mismatch on all three
states (docs/re/_wip_t631SHIPBUILD2R1.md F11). The witness also CAUGHT AND
FIXED a port bug: the tile-click arm re-evaluated availability AFTER
orderProject consumed pendingItem, so the design screen never opened on the
tile-click path (F13; suite 1015/0 after fix); and R3b's phantom grey strip
is witnessed absent on the live screen (F12). R2 icon-pad FACE art CLOSED AT MEASUREMENT + PORTED 2026-12-17
t631-SHIPBUILD2-R2 (docs/re/_wip_t631SHIPBUILD2R2.md F1-F7): the seven tab
faces are SHAPEFRAME record n (WEAPONS SF2->rec2 ... SPECIAL SF8->rec8), NOT
the port's t+1 — F2 windows.txt geometry (the 70-wide rec3 IS the wide HULL
rect 524..593; rec0/rec1 are the hull-grid empty diamond 0x4e903 / hover
frame 0x4e886, which the old mapping drew INTO the WEAPONS tab) confirmed
pixel-exact on the t253 native 640x480 corpus, 21/21 inactive tab states
(scripts/t631SHIPBUILD2R2_padcensus.py + _facecensus.py). THE DIM/GREY
PREMISE IS REFUTED: no dimmed record exists in 8shipdes.shp (F1 census) and
none of the 10 design-screen captures shows one. THE FACE LAW IS A HOVER
TEAL-WELL SWAP: the face equals its SHAPEFRAME record EXACTLY except the tab
UNDER THE MOUSE, which re-blits through the palette-TRANSLATION blitter with
slot [pal_base+0xf2]=0x96 — well 242 (12,32,48) renders as 150 (16,69,77) —
pixel-exact 7/7 hovered-tab states, residual = the mouse arrow only
(scripts/t631SHIPBUILD2R2_wellswap.py + _hoverscan.py + _activeidx.py);
reopen_game.png (ENERGY selected, mouse OFF the pad) is pixel-identical to
the hovered shot's other tabs, so SELECTION paints NOTHING on the face and
the discriminator is hover, not selection. EVIDENCE-ROLE: TRIGGER mouse-over
dispatch 0x317d4 (DAT_0007d35e == win+0x41), hot-paint arm FUN_00031a30
remap blit 0x31a95..0x31ab2 (FUN_0005cf77/0x5cf96, steady slot restore
0x31aa4), cold arm plain blit 0x31897/0x3189f in FUN_000317bc; sibling slot
242->0x50 is the t425c TYPE-25 toggle-ON law. PORT: ui.cpp faceRec=t+2 +
blitShapePalSwap(242->150) under the mouse, the invented
SDL_RenderDrawRect selection box REMOVED (no vendor counterpart on the
face); pins test_tabface_t631shipbuild2r2 x3, MUTATION-CAUGHT (faceRec
t+2->t+1 fails 2 pins), suite 1018/0. NAMED RESIDUE: no port-side hover
screenshot yet (needs the ~25-min R1W-style build drive); the vendor law is
measured, the port rides the same cached-blit path. R3 the bottom button row — CLOSED AS REFUTED AT
MEASUREMENT 2026-12-17 t631-SHIPBUILD2-R3 (docs/re/_wip_t631SHIPBUILD2R3.md):
the original's bottom band (guest y445-470) holds ZERO text pixels — only the
(43,453) diamond's edges and the backdrop frame band y471+ (row profile
scripts/t631SHIPBUILD2R3_bandcensus.py; bitmap bandbmp); the 135-record
windows.txt census has NO STATE-'1 8' record below y430 and NO TEXTITEM on
any design-screen record (wincensus); and the five label words SCHEME/CLEAR/
DISH/DONE-label have ZERO hits in ascend.exe, both payload images, all three
.cobs and static.txt under a control-tested search (control SHIPDESSCREEN 4
hits, gizmo 2) — scripts/t631SHIPBUILD2R3_{labelstrings,coblabels,
control_strings}.py. The rewrite's grey strip in the screenshot was the OLD
vector rect's bottom edge (x7.0..474.2 at y469.5, exactly rect 7,114..476,472)
which sub-A already removed. Nothing to port; EVIDENCE-ROLE LAW forbids
inventing the row.
LEDGER INDEX NOTE: this row is NEW (the SHIPBUILD2 work had no OQ row before
this iteration; the queue row lived only in STATE.md).

## OQ-ADVSPD — continuous advance too slow (t631 batch, user notes General-5 "Continuous advance speed for turn advance is too slow", scratchpad/t631-build-notes.txt:10) — CLOSED AT MEASUREMENT + PORTED t631-ADVSPD 2026-12-17
THE PORT'S 250 ms CADENCE HAD NO VENDOR PROVENANCE: ui.cpp pumped the
NEXTTURNCONT leg at `nextAuto = SDL_GetTicks() + 250`, a value the in-code
comment itself attributed to "the SAME 250 ms cadence the autoplay harness
law banked" — a harness instrument, never a vendor constant (the D46 invented
seam). THE VENDOR HAS NO PACE CONSTANT AT ALL [verified, disassembly]: the
frame-pump tail 0x54b79..0x54ba3 (re-disassembled raw from
work/ascend_restored.bin this session) tests latch [esi+0x24d9c]==-1, ring-B
count 0 (0x54b82), no modal (0x54b8f), then posts ring-A command 7 (0x54b98
`mov edx,7` / 0x54ba3 `call 0x56ad4`) with NO timer read, counter, or delay
anywhere in the leg; a whole-image scan of the main loop 0x20fd4..0x230d8 has
ZERO wait instructions (hlt/int 0x1a/int 0x3da: 0 occurrences in the loop;
the 4 whole-image int 0x1a hits are the DPMI stub table at 0x75fdc et al.);
the fire loop 0x56608 has EXACTLY ONE caller, 0x5481e, inside the same pump
fn 0x54650 that hosts the CONT post — one fire-loop pass and one CONT post
per main-loop pass. So the vendor's turns/second IS its main-loop pass rate
(CPU/draw-bound by design). THE PASS RATE IS MEASURED TWICE, DISJOINTLY
[docs/re/_wip_t631ADVSPD.md W4]: (a) 29.25 +-0.5 passes/s — cosmos azimuth
integration 58.5 deg/s / the pump's verbatim 2.0 deg step (tNG-S S30-X5, run
dbg-tngh-20261123-130254, independently re-cited from _wip_tPF7.md P6 which
shipped kPumpMs=34 on the same chain); (b) 34.8 turns/s PEAK from the
vendor's OWN save ring work/r1/playcap/live-timeline.jsonl (watcher cadence
constant 10 s per the BLOCKED.md cadence law, so each window is a LOWER
bound): 19 burst windows, top 346 turns in 9.9 s (t692->1038, 2026-10-21
23:35), 324 in 9.9 s, 322 in 10.0 s, 169 in 7.2 s (t1086->1255, 2026-11-01
18:42); the manual-NEXTTURN population is the 959-sample dturn==1-per-10 s
cluster and NEVER exceeds 5 turns/10 s outside bursts — so CONT-advance
turn rates ARE directly measurable from the save ring, no rig needed. The
low tail (~3-16 turns/s) is bursts straddling window edges, NOT a proven
size-dependent slowdown — no decay law ported (honest negative). PORT:
ui.h kContAdvanceTickMs = 32 (the 16 ms paint grid's slot nearest the
measured 34.19 ms period; 31.25 turns/s, between witness (a) and the (b)
peak); ui.cpp cont-pump leg uses it; AUTOPLAY KEEPS 250 ms (harness
instrument, pinned separately so it cannot drift with the game-law
constant). EVIDENCE-ROLE: TRIGGER CONT button msg 8 -> ring-A case 0x55f93
toggle 0x55fc0 (tHALT-1 H4/L3b); PREDICATE the three-term gate 0x54b79..
0x54b96 with NO pace term; RESOLVER 0x54b98 post code 7 -> case 0x55ecb ->
FUN_00024f24 (aicode.md S1). The RATE rests on the two live measurements,
not on the resolver. PINS test_timecontrols_tPF1.cpp (timehalt_wiring:
pump leg must name kContAdvanceTickMs and must NOT contain "+ 250"; autoplay
leg must keep "+ 250"; rate window CHECK 1000/kContAdvanceTickMs in
[28.75, 34.8]) — MUTATION-CAUGHT: constant 250 fails the rate pin (1023
tests, 1 failed), restored md5 29f13b206834178fa5f92441d5d221ff, suite
1023/0. LIVE WITNESS scripts/t631advspd_witness.py PASS: real port under
Xvfb, CONT clicked at (594,67), the app's own "ui cont advance t" witness
lines sampled at 10 Hz -> 16 advances in 0.50 s = 31.96 turns/s (was 4.0).
RESIDUES (named, row stays honest): the vendor's pace on 1995 hardware is
unrecoverable and machine-dependent BY CONSTRUCTION (no constant exists to
port); the burst tail's possible load-dependence is unmeasured; the port's
achieved rate also rides its own paint grid (measured 31.96, nominal 31.25).


## OQ-RSSCROLL — research up/down scroll too slow (t631 batch, user notes Research-3 "Up/down scroll speed is too slow", scratchpad/t631-build-notes.txt:17) — CLOSED AT MEASUREMENT + PORTED t631-RSSCROLL 2026-12-17
THE LAW WAS ALREADY THE VENDOR'S; THE DELIVERY WAS THE DEFECT. The scroll
law (hold-latch press table 0x47b44..0x47c42, release 0x47d3b, pump msg 0x3a
interval-0, step +-1.0 x f32[0x9f108]=1.0 into win+0xe3 posY) was closed by
tPF-7/tRS-SC and the port implements it; the assignment's suspected defect
class (click-gated one-step-per-press) is REFUTED by code reading — the port
already pumps while held. THE MEASURED DEFECT (scripts/t631rss_rate.py, seed
5, Xvfb, xsend clickdn-hold + 10 ms sampling of the change-only "ui research
center" line): MEDIAN PUMP GAP 50.5 ms = 19.8 pumps/s against the pinned
34.19 ms law (kPumpMs, tPF7 P6 chain). ROOT CAUSE: the pump blocks (research
kPumpMs, cosmos/system-view kFireLoopMs) sit INSIDE the paint block (ui.cpp
tPF6-CPU `if (!paintNow) continue`, 16 ms grid) so the threshold is only
TESTED once per paint pass (~25 ms here): 2x25=50 >= 34 fires every SECOND
pass — the pinned period quantizes UP to the grid. The vendor has no grid:
fire loop 0x56608 one caller 0x5481e inside pump fn 0x54650 (t631-ADVSPD W4)
= one tick per pass, rate IS the period (29.25 +-0.5 passes/s witness (a),
34.8/s peak floor (b)). The same quantization hit the cosmos/system-view
dials (2 deg/pump t416 F2: 2 x 19.8 = 39.6 deg/s delivered vs the MEASURED
58.5 deg/s law — the tPF7 witness floor >=12/s passed while the screen still
felt slow, which is why this class survived tPF-7). FIRST INSTRUMENT CAVEAT
(recorded so nobody re-counts): counting change-only log lines over a 3 s
hold measures the CLAMP TRAVEL (resClampPosY bounds the move leg at the
frontier Y-extent, 15 world units at seed 5 turn 0), not the rate —
t631rsscroll_witness.py's "4.77/s" is travel/range, the rate probe's median
gap is the number. FIX (ui.h pumpTicks + 3 call sites): catch-up delivery —
n = floor(elapsed/period) ticks (CAP 2: the vendor never catches up after a
stall, its pass rate IS the rate — beyond 2 periods drop the backlog, reset
stamp to now), stamp advanced by n*period so the remainder CARRIES and the
AVERAGE rate equals the pinned period at any paint phase. LAW CONSTANTS
UNTOUCHED (kPumpMs 34, kFireLoopMs 34, kRotStepDeg, kScrollStep). POST-FIX
MEASURED: median gap 30.4 ms = 32.9 pumps/s, 2 s hold average 28/s — inside
the vendor band 29.25 +-0.5. PINS test_pumpcatchup_t631rsscroll.cpp x3
(arithmetic contract incl. stall-cap + no-overshoot sweep; rate over a
virtual 25 ms grid within 5% of 1000/34 AND the broken baseline reproducing
the measured 19.8; wiring: 3 pumpTicks sites, zero bare `last = nowMs`
resets, sysview clamp per-tick inside the loop); test_campump_tpf7b count
pin 2->4 (each gate now names kFireLoopMs twice). MUTATION 4/4 CAUGHT:
M1 neuter catch-up (n=1, stamp:=now) 7 fails; M2 cap removed 2; M3 research
site reverted 3; M4 sysview reading the cosmos stamp (the bug this edit
itself introduced mid-flight) 3. Suite 1026/0. EVIDENCE-ROLE: TRIGGER
scrollbar press msg 52/53 + hold latch (windows.txt verbatim rects, tPF-7);
PREDICATE latch word dat_764c4 pair != 0 (pump gate 0x47c88); RESOLVER the
fadd into win+0xe3 (0x47cd0..0x47d12); the RATE is the fire-loop pass rate,
measured live (t631-ADVSPD W4), not a constant — the port's timer form of
"every pass" was the seam. RESIDUES (row honest): the vendor's absolute rate
on 1995 hardware is unrecoverable and machine-bound BY CONSTRUCTION (same
residue as OQ-ADVSPD); the port's achieved rate still rides its own paint
cost (measured 32.9 median / 28 average vs nominal 29.4 — within band);
the research screen's ~25 ms paint pass (why the grid quantized) is a
rendering-cost residue, NOT a cadence law — uncapped paint cost is
tPF6-CPU's domain, named not closed.

## tFLEETMAP (2026-12-18) — FLEET-surface flow map; NO OQ row closed (honest
negative). The fleet-list surface has no OQ row; this iteration wrote
docs/re/flowmap-fleetlist.md (rows R1..R12, every cell an address or an
explicit UNKNOWN) and REFUTED the "[w+0x8cd] = selected row" reading carried
since tFLEETROWCLICK (see REFUTED-ROUTES tFLEETMAP block: +0x8cd low = scroll
offset, +0x8cf = HOVER row; the white row follows the mouse and every click
road forwards the hover word). Open items this map NAMES but does not close:
(1) what could ever write [0x9f100] (the 0x1c01-vs-0x1c02 selector — exactly
one referrer, the test at 0x33356, zero writers in the code image; the 0x1c02
leg has no FLEETWND handler either, so it needs no port — a live memory
witness would be needed to name it, added to the standing capture wish list);
(2) the scrollbar TRACK page-jump + drag latch [w+0x8e5] (0x332d9..0x3330b,
mapped but unported — the port's scroll column is inert per t405); (3) the
pager's button-dependent repeat rate (0x33434 posts the 0x193 repeat with
ebx=2 for msg 5 vs 1 for msg 4 — the port has no repeat timer). Port deltas
(hover-driven white row + hover-bound right-press + the scrolled-list
absolute-index fix) are pinned tests/test_fleethover_tfleetmap.cpp, suite
1035/0; open ledger stays [OQ-016, OQ-019].

## tFLEETLIST-R8 (2026-12-18) — fleet-list gutter law ported; tFLEETMAP open
## items (2) and (3) CLOSED at measurement (refuted-as-stated), (1) stays
## open; no OQ row numbers touched (the fleet surface has none — honest
## negative). Full derivation docs/re/_wip_tFLEETLISTR8.md F1..F10.
CLOSED (2) "scrollbar TRACK page-jump + drag latch [w+0x8e5]": the page-jump
DOES NOT EXIST. fn_0x33058's track branch 0x332ad..0x33312 posts nothing —
its only call is the scrollbar painter fn_0x32af8, and the latch's only
consumer is that painter at 0x32b94..0x32bb5 (latch 2 pulls the thumb's
BOTTOM edge to the trough midpoint 0x32baa, latch 3 its TOP edge 0x32bb2):
trough-half SHADING, presentation only. The 0x193 self-send at 0x33178 fires
on the LEAVING pass (0x33152/0x33163) and its arm 0x32786 is repeat
TEARDOWN, not a drag release. Scrolling comes only from the gutter step road
+ keys. Ported instead: the press gutter is ONE split step column (0x3333e
x >= [w+0x10]-[w+0xbf] = 604 — [w+0xbf]=28 measured live, ships.md S43 —
split at the trough midpoint 259, 0x333c1..0x333da; the arrow glyphs are
painter decoration, not hit boxes).
CLOSED (3) "pager's button-dependent repeat rate": REFUTED as stated. The
ebx=2-vs-1 at 0x3342f..0x33434 is the ARGUMENT TO fn_0x5669c (0x3344a), the
msg-0x193 input-change subscription (ebx -> [entry+0x4614], tested by pump
fn_0x56798 at 0x56826 against the button-change flags) — it picks WHICH
RELEASE CANCELS. The repeat period is `push 0x1e` at BOTH 0x333f2 and
0x3340f: 30 ticks for both buttons. The real law is the RAMP: each fire
re-reads its own slot (fn_0x5649c 0x327be) and stores max(floor(2p/3)-1,0)
(0x327ca/0x327dd/0x327e0 + fn_0x564d8 store 0x327f5); the pump re-arms by
ADDING the current period (0x5663b), giving 30,19,11,6,3,1,0,0… ticks
(94.7 t/s TICK LAW = ~317 ms first gap), and period 0 never stops (0x5666c
`jb skip` never taken) — only the release (0x32786: fn_0x56730 + fn_0x56434
cx=-1) or mouse-leave (0x326d6) tears it down. The installer's period gate
0x563a5 zeroes the period only if [core+0x48a6]==-1 or [core+0x48aa]==-1;
MEASURED 0/0 in 20/20 saves (work/r1/playcap/save/41..60.sav, core object at
guest linear 0x242000+0x7a35c, mapping validated by the [core+0x4736] = -1
ring-fill canary vs the init write at 0x544d8) — normal play keeps 30.
PORT: gutter split + hold-repeat with the ramp + per-button release cancel +
leave-cancel shipped (fleetlist.h/.cpp, ui.cpp pump on the ~16 ms paint
grid — cadence floor named as a seam); pins test_fleetgutter_tfleetlistr8.cpp
P1..P5, suite 1043/0; mutation script scripts/tFLEETLISTR8_mutate.sh (7
mutants incl. the refuted-R7 double-period mutant). OPEN (unchanged): (1)
[0x9f100] writers — still zero in the image, capture wish-list stands.

## t631-PLANETNAME (2026-12-18) — "Advanced Chemistry shows Fertilization
## Plant" (t631 batch, Planet note 7, user report 2026-12-13); NO OQ row closed
## — honest negative, the substitution is unreachable on HEAD and the
## name-index hypothesis class is DEAD. Full derivation docs/re/
## _wip_t631PLANETNAME.md.
MEASURED: vendor LIVE item table (save-bank-20261213/41.sav, item0 base
0x2b5ec8 stride 0x28, name +0x0a, REQUIRES +0x05): item 7 "Artificial
Hydroponifer" req=10, item 13 "Fertilization Plant" req=52 — the port's
loadPlanItems reproduces all 39 rows byte-for-byte. Vendor LIVE research table
(same save, stride 0x4b): row 10 "Advanced Chemistry", row 52 "Ecosphere Phase
Control" — so req 52 gates on Ecosphere Phase Control, NEVER on Advanced
Chemistry, in the vendor as in the port. Checker REQUIRES leg 0x3834d..0x383ad
(PREDICATE, called from list-fill 0x3b786): req = byte[0x73e45+item*0x28],
255=pass, else count-word[0x74744] > req AND seen-bit at research record
0x7478b+req*0x4b +0x18 — item index and req index use DIFFERENT strides
(0x28 vs 0x4b), no shared variable, no conflation seam. Port membership with
row 10 granted gains item 7 and not 13 (pins test_planame_t631.cpp, 3 tests
pass, mutation-checked: renaming item 7 kills P1/P2). Bisection dead-end: no
diff in loadPlanItems or the projectOptionsFor name source between the
~2026-12-13 build 084b6dc4 and HEAD, so not a post-report regression either.
CLOSING WITNESS NEEDED: a live port session where the substitution recurs,
with the ui.cpp "ui planlist opts" paint-site line captured (zero such logs
exist in work/r1/playcap).

## tFLEETLIST-R9 (2026-12-18) — the fleet-list KEYBOARD pager road is CLOSED
## as MOUSE-ONLY (honest negative: no key posts 0x191/0x192, no key scrolls
## the fleet list in the vendor); the row-band-top discrepancy is CLOSED at
## measurement (47, not the text-ink 52) and ported. No OQ row numbers
## touched (the fleet surface has none). Full derivation docs/re/
## _wip_tFLEETLISTR9.md F1..F6; flowmap-fleetlist.md R10 rewritten in place.
CLOSED (R10 key road): the full immediate census over the whole code region
(scripts/tFLEETLISTR9_keys.py + _probe2/_probe4, 140,149 decoded insns) shows
the ONLY posters of msg 0x191/0x192 are the mouse gutter self-sends
0x333de/0x333fb (flowmap R7); every other 0x191/0x192 immediate is a stack
frame offset or struct offset. The vendor key road is: pump fn_0x53d46 reads
the BIOS key state [0x484a0] (INT 16h AH=1/AH=0 reader 0x2a6e3..0x2a737,
[0x484c4]=scancode [0x484c6]=char) -> game key dispatcher fn_0x54d18 (a
scancode RANGE TREE 0x54d25..0x55015: ESC 1, macro record/play 0x13/0x19 via
the fn_0x5987c/fn_0x598a8/fn_0x598fc trio, debug toggles gated on [0x10ba0],
window-close 0x1f/0x26 via fn_0x56e10 -> msg 2 broadcast) -> UNCLAIMED keys
broadcast MSG 3 at 0x54976 (edx=3, ecx=char, ebx=scancode). STATSHIPLST's
msg-3 arm dies in the generic handler: fn_0x32664 0x328da -> 0x3292b ->
fn_0x336b4 -> 0x30f55 -> 0x30fa9 xor eax,eax;ret (no scancode compare anywhere
in fn_0x336b4); FLEETWND fn_0x51cc4 drops it the same way. Key repeat is BIOS
typematic — fn_0x56374 has NO caller on any key road. Calling-convention
correction banked for future censuses (F2): fn_0x56b5c takes the msg id in
EDX, fn_0x56ca4 in EBX. The port ships no fleet keyboard scroll — FAITHFUL,
not a gap; the STATE.md premise "any measured key mapping is a gap-closer" is
REFUTED. Residue named (outside this surface): a msg-3 CONSUMER census across
all window handlers (some window may consume keys; the fleet chain provably
does not).
CLOSED (row-band top, the tFLEETLIST-R8 NAMED DISCREPANCY): the vendor's row
band top is [w+0x8d9] = [w+0xc]+1 = 47 (fn_0x33058 0x3319c/0x331ad/0x331b0),
bands tile [47,152][153,258][259,364][365,470] (0x3321a bottom=top+pitch-1,
pitch tag [w+0x8c9]=0x6a installed 0x51d72, clamp [w+0x14]-1=471 at
0x33227..0x33242); pixel-confirmed on work/screens/t253/fleet_open_game.png:
first all-black content row y=47, last 471 (x 8..603), NAME ink tops
52/158/264/370 = bandTop+5, art ink tops 71/177/283/389 = bandTop+24. The
port's kFleetRowsTop=52 was the TEXT-INK top used as the HIT top — a 5-px
dead strip at every row boundary (vendor y=153 is row 1, the port said row 0)
and a 5-px dead strip at the band top. PORT: new kFleetRowBandTop=47 for
fleetHitFor/fleetHoverRow (the 5 ui.cpp hit/hover call sites retargeted);
kFleetRowsTop=52 stays the paint/text origin (the art anchor 45 folds to the
same 0x32+dest[+8]=97 absolute, tFLEETROW-1 — paint unchanged). Pins
test_fleetbandtop_tfleetlistr9.cpp P1..P3 + the retargeted
fleetlist_geometry_measured_t407; suite 1046/0; mutation
scripts/tFLEETLISTR9_mutate.sh 3/3 killed (47->52, 47->46, 52->47).

## tMSG3CENSUS (2026-12-18) — the msg-3 KEY-BROADCAST consumer census is
## CLOSED: all 31 handler tables enumerated, 26 drop msg 3 at the generic
## handler, 5 consume it, and the broadcast REGISTER LAW is CORRECTED
## (ebx=CHAR, ecx=SCANCODE — the R9 assignment line had them transposed).
## No OQ row numbers touched (the keyboard surface has none); this block IS
## the ledger entry. Full derivation docs/re/flowmap-keyboard.md F0..F3 +
## docs/re/_wip_tMSG3CENSUS.md; the raw per-table census regenerates via tMSG3CENSUS_walk.py (work/ is git-ignored); tracers
## scripts/tMSG3CENSUS_{sweep,dispatch,tables,trace,deep,deep2,walk}.py.
REGISTER LAW (TRIGGER, verified byte-for-byte): INT 16h reader 0x2a6e3..
0x2a730 stores the CHAR at [0x484c6] (0x2a70e, `xor dh,ah` kills the scan
byte) and the SCANCODE at [0x484c4] (0x2a721 `sar eax,8`); pump 0x5495b..
0x54976 loads cx=[0x484c4] (scancode) bx=[0x484c6] (char) and calls the
broadcast fn_0x56b5c which parks ebx->[esp] ecx->[esp+4] (0x56b69/0x56b6c).
Proof against the law: the text field's charset test is on BL (0x33964..
0x3398a accept 0-9A-Za-z space-hyphen).
CONSUMERS (the whole vendor keyboard surface beyond fn_0x54d18):
K1 text field 0x887f0/0x33940 — THE typing surface (charset+length-capped
append via 0x2f784, ink count [w+0xb3], refresh [w+0xa7]+0xc). The port has
no text-entry screen yet; when built, K1 is the spec.
K2 0x889cc/0x3aa08 (identity UNNAMED) — sc ESC posts msg 2 to child
[w+0x35]->[w+0x41] (0x3ad05); sc R/T/I/O/S/M/Z/1/2 arms ALL gated on
[0x10ba0] debug flag (cheats on selected-object [0x43508]).
K3 research window 0x88a60/0x47614 — UNGATED sc arms: Kp7/Kp9 -> [w+0xe3]=
-100.0f (0x47a53), Kp4-6/Kp+/Kp-/KpPgDn -> +994684.0f (0x47a7a), sc M ->
`not [0x764ae]` toggle (0x479a5), sc Z/X -> [0x9f108] x2.0/x0.5 (0x479e1/
0x47a1c); sc 0x20..0x2e debug-gated tech-mask arms; default -> hover re-hit
0x47478. THIS CLOSES OQ-RSHOVER RESIDUE R1 (the 12 msg-3 sites at 0x47aa1,
"ECX role un-banked"): ECX is the scancode and every arm is attributed in
flowmap-keyboard.md K3.
K4 COSMOSWnd 0x885fc/0x26b34 — sc Z/X scale [0x9f108] (same float as K3, a
shared scale variable); rest debug-gated or silent.
K5 BATMODE 0x88498/0x1aef8 — msg 3 falls into the MOUSE hit-test body with
char-as-x/scancode-as-y (0x1b085..0x1b0a3): a vendor quirk, NOT ported.
NON-CONSUMERS (26 tables incl. FLEETWND 0x88b58/0x51cc4 and STATSHIPLST
0x88820/0x32664 — confirms tFLEETLIST-R9's mouse-only close from the other
direction): all drop at fn_0x336b4 -> 0x30fa9 `xor eax,eax; ret`.
0x88838/0x320f8 refreshes its list on ANY key (jump-table slot -> 0x32000
re-layout) but reads NO key register.
PORT DECISION: NO CHANGE (flowmap-keyboard.md F3(a)-(d)) — K1 has no port
screen yet; K3/K4's float effects ([w+0xe3], [0x9f108]) are unnamed, porting
would invent semantics (D46: TRIGGER known, RESOLVER effect unnamed); K5 is a
quirk. NAMED RESIDUE: what [w+0xe3]/[0x9f108] do visibly (reswin scroll/
scale?), and a live keypress capture witnessing K1/K3 delivery.

## tRESWINKEY-1 (2026-12-18) — THE RESWIN KEY-FLOAT RESIDUE ABOVE IS CLOSED
## AT MEASUREMENT + PORTED: [w+0xe3] = camera POSITION Y (tRS-SC P3) with the
## per-paint frontier clamp 0x47ef1..0x47fbd, so the arms 0x47a53/0x47a7a are
## SCROLL TO TOP (-100.0f = 0xc2c80000; the earlier "994684.0" prose was a
## decode slip — 0x49742400 = +1.0e6) / SCROLL TO BOTTOM; [0x9f108] = the
## PUMP DELTA SCALE (multiplies BOTH pump legs 0x47cac rot +-3.0 and 0x47cf4
## scroll +-1.0), MEASURED 1.0 EXACT 40/40 saves (scripts/tRESWINKEY_f4.py),
## stepped by the '-'/'=' key arms x0.8 (guard v>0.1) / x1.25 (guard v<10.0) —
## constants MEASURED at the fixup-patched runtime pool (scripts/
## tRESWINKEY_f4b.py: the file-image disasm of those immediates is garbage,
## the runtime addrs 0x2444f0/4/0x2444fc/0x244504 hold 10.0f/1.25/0.1/0.8,
## unanimous 40/40; the cosmos handler's copies ds:0xf29/0xf2d/0xf35/0xf3d
## are identical values). SCANNODE LABEL CORRECTIONS to the K3 row above
## (raw-byte tree re-derivation 0x47aa1..0x47b40, docs/re/_wip_tRESWINKEY.md
## F0): the scale keys are AT set-1 0x0c/0x0d = MINUS/EQUALS, NOT Z/X (Z=0x2c,
## X=0x2d fall to the 0x20..0x2d DEBUG-GATED arm); bottom-scroll is
## {Kp1/END 0x4f, Kp3/PGDN 0x51} only — 0x4a..0x4e (Kp4/5/6/Kp+/Kp-) go to
## the DEFAULT arm (cmp 0x4f/jb 0x47b31); TOP = {Kp7/HOME 0x47, Kp9/PGUP
## 0x49}; 0x47929 CLEAR-all is DEAD CODE (the 0x20..0x2d jbe shadows sc 0x21).
## PORT: ResCam::pumpScale + resPumpScaleStep + kScrollToTop/kScrollToBottom
## (researchview.{h,cpp}); ui.cpp research-screen key arms HOME/Kp7/PGUP/Kp9,
## END/Kp1/PAGEDOWN/Kp3 (clamp through resClampPosY then hover re-hit — the
## vendor arms tail-call paint THEN 0x47478, 0x47a6c/0x47a93) and '-'/=' on
## the pump scale; suite 1050/0; pin test_reswinkey_treswinkey (4 tests),
## mutations MULT_UP/guard/both legs/MULT_DOWN all caught, restore md5
## 7cba5d4c9343610d5c839bc90b322551; hoverpane_writer_census 2->3 (the key
## arm is a legitimate third resSel writer — vendor re-hits 0x47478 at the
## tail of EVERY msg-3 arm). STILL OPEN residues: the M/J/K/L pump-reset
## [0x764ae] effect (unnamed, BLOCKED), and a live keypress capture
## witnessing K1/K3 delivery (unchanged wish).
## tCOSPUMPSCALE-1 (2026-12-18) — THE COSMOS [0x9f108] RESIDUE ABOVE IS
## CLOSED AT MEASUREMENT + PORTED. Exhaustive census (scripts/
## tCOSPUMPSCALE_census.py, disp32==0x9f108 over all obj0 code [0x14bb0,
## 0x82bb0)): 26 SITES TOTAL — init 0x3580f (stores 1.0), SIX '-'/'=' arms
## (reswin 0x479e1/0x47a1c, COSMOSWnd msg-3 tree 0x27614 -> 0x275b0/0x275e4,
## BatModeWnd msg-3 tree 0x1afe1 -> 0x1af85/0x1afb5 — the system-view arms
## were UNNAMED before this iteration), and SIX delta readers (0x47cac/
## 0x47cf4 reswin; 0x1ca0b system-view rotate, 0x1ceae system-view zoom
## factor; 0x283f8 cosmos orient angle, 0x28477 cosmos FOV step). NOTHING
## ELSE touches the global => the tSYS2ROTATE "game-speed scalar" label is
## REFUTED: it is a player-set PUMP-SPEED scale. Constants MEASURED
## IDENTICAL in all three pools, 40/40 saves (scripts/tCOSPUMPSCALE_f4.py —
## fixup-resolved; HI 10.0 / MULT_UP 1.25 / LO 0.1 / MULT_DOWN 0.8, scale
## 1.0 EXACT; the file-image immediates at six of these sites are
## fixup-patched — reading them raw yields 0.0/garbage, re-caught trap).
## Cosmos FOV bounds ds:0xfb0/0xfb4 = 20.0/60.0 measured. PORT: one global
## rewrite/src/ui/pumpscale.h pumpScale() + pumpScaleStep() (the vendor has
## ONE variable armed by three windows — the tRESWINKEY ResCam::pumpScale
## MEMBER was the modelling error, removed); ui.cpp arms '-/=' on
## kScreenMap/kScreenSystemView (vendor 0x275b0/0x275e4 + 0x1af85/0x1afb5;
## Kp-/Kp+ AT 0x4e/0x55 fall to the DEFAULT arms in both trees — NOT bound);
## readers wired: ResCam::tick both legs, Camera3d::tick spin+tilt (0x283f8
## scales the angle arg), system-view spin delta (0x1ca0b) + zoom factor via
## sysHoldZoomFactor(sysHold, sysPumpScale) (0x1ceae) — the sysview.h
## "game-speed scalar NOT modelled" seam CLOSED. NOT ported (named residue):
## the cosmos FOV leg 0x28477 ([win+0x57a] += +-1*scale, bounds 20/60) — the
## port models that leg as the documented multiplicative focal step
## (cam3d.h); stacking the scale on a modelled law compounds two
## approximations. Suite 1053/0; pin test_pumpscale_tcospumpscale (3 tests)
## + test_reswinkey updated to the global; mutations MULT_UP/guard/cosmos-
## spin-leg/zoom-factor/spin-delta all caught, md5s restored clean.
## Measured-pool trap for future readers: fixup_sites.tsv runtime_linear
## ALREADY INCLUDES the 0x242000 pool base — read member at runtime_linear+H,
## NOT (runtime_linear-0x242000)+H.
METHOD LAWS BANKED: handler tables live at [w+0xa7], installed obj1-RELATIVE
in some installers (`mov [eax+0xa7],0x58e8` @0x1ac21) and payload-ABSOLUTE in
others (`mov [eax+0xa7],0x88498` @0x1abe6) — normalise with the 0x82bb0
pointer law before dedupe (34 installs -> 31 tables); linear sweeps misalign
at entries swallowed by longer preceding insns (0x51cc4, 0x320f8) — walk from
each handler's own entry.

## tCOSFOV-1 (2026-12-18) — THE COSMOS ZOOM LEG IS AN ADDITIVE FOV ACCUMULATOR:
## CLOSED AT MEASUREMENT + PORTED. The tCOSPUMPSCALE-1 named residue (the
## cosmos FOV leg 0x28477 ported as a multiplicative focal step) is CLOSED:
## the vendor law is now measured verbatim and the port models it exactly.
## docs/re/_wip_tCOSFOV1.md F1-F8. MEASURED LAWS:
## F1 0x203b8/0x203e4 VERBATIM: focal = halfWidth / tan(fov_deg * deg2rad *
## 0.5) — fov is in DEGREES (converted by f32 ds:0x5900 = 0.01745329238474369
## MEASURED via the fixup table; f32 ds:0x833a4 = 0.5; fptan at 0x77567).
## halfWidth is the window half-width WORD ([win+0x576], sar 0x10 of the
## packed [win+0x574]; COSMOSWnd windows.txt X0 7/X1 465 -> 229), so the
## vendor default focal = 229/tan(17.5deg) = 726.2952271 — the SAME constant
## the system view already ships (_wip_tSYS2FOCAL4), independent corroboration.
## F2 REFUTED: the t416 note's "hard clamp [1.0,100000.0]" — the pushes at
## 0x2848f/0x28494 are the camera NEAR/FAR plane args of 0x203b8 (stored
## [cam+0x2c]/[cam+0x30]); the vendor has NO focal clamp anywhere.
## F3 the guard is DIRECTIONAL and PRE-STEPS: refuse iff (fov < 20.0 (ds:0xfb0
## MEASURED 0x41a00000) && edx<0) || (fov > 60.0 (ds:0xfb4 0x42700000) &&
## edx>0); a refuse CLEARS latch bit 4 (0x2845f and [win+0xc0],0xef) — the
## bound-stop releases the zoom latch itself; an accepted step is fov +=
## edx*pumpScale (0x28477) with NO clamp, so the boundary value itself steps
## (20.0->19.0) and scale>1 overshoots to 20-scale/60+scale, latch stopping
## only the NEXT pass. F7 sign: ZOOMIN(msg 54) sets bit4/clears bit5 -> pump
## 0x27a85 edx=-1 -> fov SHRINKS (focal grows); ZOOMOUT(55) -> edx=+1.
## F5 caller census of 0x203b8 (scripts/tCOSFOV1_callers.py, 9 sites): 8 pass
## [win+0x57a] with near/far (1.0,1e5); the four window init/resize paths and
## the recenter 0x26a9f all STORE 35.0 into [win+0x57a] first — resize RESETS
## the zoom; only the zoom leg 0x284a5 preserves it. PORT: Camera3d gains the
## fovDeg accumulator (default 35.0), focal() DERIVED via the 0x203e4 law,
## zoom(dir) = the 0x28428 leg verbatim incl. the latch-release and the
## pumpScale coupling (tCOSPUMPSCALE's last unported reader — that residue
## note in pumpscale.h is retired); kZoomStep/kFocalMin/kFocalMax DELETED;
## reset() restores fov 35 (the CENTERHOLO store). kStandoff 1760 -> 1836:
## the vendor's 1500 is self-consistent with its SPHERICAL field
## (f*R/sqrt(d^2-R^2)=222.9 <= 229) but the port's documented field is a
## CYLINDER (mapgen.md OQ-025: independent z-marginal) whose worst case
## f*R/(d-R) clips at 1760 (242.1 > 229) — 1836 = R*(1+f/229) rounded up is
## the smallest standoff keeping the t399 D11 bounds pin true under the
## MEASURED focal (worst case 228.92 <= 229); named seam, the FOV/focal law
## ports exactly, the standoff is the port's field-model compensation.
## Pins: test_fov_tcosfov1.cpp x5 (derived focal incl. the 726.2952271
## witness + band endpoints; guard edges 20.0-steps/19.0-refuses + latch
## release + unwind-from-outside; scale coupling incl. the 2.0 overshoot to
## 19.0 and the 0.1 fine step; reset-to-35; no-clamp monotonicity);
## test_cam3d_t399 + test_axis_t416 re-pinned to focal 726.2952/standoff
## 1836 (east-star 170 -> 174 px); test_pumpscale_tcospumpscale wiring pin
## flipped to the scaled leg. SUITE 1058/0. MUTATIONS 4/4 CAUGHT (sign flip
## +dir 23 fails; latch-release removed 9; pumpScale removed 7; guard < ->
## <= 7; half-angle removed 15), md5s restored (cam3d.cpp
## ca8cbc368ba4a9387cc7e1811a4144e8). NO OPEN RESIDUE in the pump-scale law:
## all six delta readers now ported.

## OQ-P9RULING — playtest-9 defect triage (USER RULING 2026-12-20 00:58, docs/DECISIONS.md:1698) — OPEN (triage landed tP9RULING-20261220; full rows in docs/re/_wip_tP9RULING1.md)
RIG STATUS tRIG-1 2026-12-22: the capture blocker on the Q10/Q11/Q12 legs is
CLEARED and MEASURED (docs/re/_wip_tRIG1.md — cold-leg BP register read on the
dbg rig + attributed save-ring restore to turn 1086; runbook in the same doc).
No ledger row closes on rig standup alone (strict-close); the rows below stay
OPEN awaiting their captures.
User played playtest-9 and filed 16 numbered defects + "OQ-019+OQ-016 =
fund-capture" (re-confirmed; standing plain-language rule from DECISIONS.md
applies to the next ruling page). Standing rule: user-reported defects
outrank offline census work. Triage status per complaint group (witnesses
scratchpad/t688-*.png):

P9-SYSWITE (system view: white discs over everything + no depth occlusion) —
CLOSED AT MEASUREMENT tP9SYSWITE-1 + tP9SYSDEPTH-1 2026-12-20 (docs/re/
_wip_tP9SYSWITE1.md W1-W12; both halves closed — white-disc marker law W1-W8,
depth-sort law W11-W12): the discs are the BUILD-MARKER ARM (renderer
0x1a70a..0x1a796, gated kind==1 && 0x39a00==-1 at 0x1a732 = build-in-progress,
star-uniform because the port models one PlanetState per star) drawn in the
WRONG INK: the port used kOwnerRgb[0]={255,255,255} where the cited vendor ink
is game.pal[0x13+4*T18[owner]] (0x1a756..0x1a778; census T18[race0]=0 622/622
t9M -> pal 0x13 dark green), and the WRONG RADIUS: fixed colonised?7:4 instead
of bbox-right WORD[item+0x17] x the art scale (0x1a737 fild + fmul
scale_float 0x1a719 + fadd ds:0x82f69 rounding const [loader-patched, static
image 0.0 — named residue] + fistp; rx==ry so 0x5efb8 draws a circle).
REPRODUCED on HEAD (scripts/tP9SYSWITE1_shot.sh + --dbg-pending-build hook):
pending build -> pure-white r7(149px)+r4(49px) discs over the art, pixel-diff
exact vs no-build run; the witness cluster family (82px/11x11 + 3x ~24px/5x6
at the 0.8 playtest scale) is the same r7/r4 family downscaled. The sprite
ART itself carries NO white pixel (planets.shp 55/55 records decoded via
tools/shp_pngdump, zero pixels >230 on any channel — the sprite-core
hypothesis REFUTED). FIXED ui.cpp marker arm: ink chromePaletteArgb(0x13
owned / 0xf3 unowned-unreachable) + radius lround(bbox_right*artScale);
post-fix witness: discs now (0,170,81)=pal 0x13, small body r4->r5, white
census 3->1 (the 13px sun-core glow, faithful tSYSSCR-2 F8); pin
planetart_build_marker_ink_radius_tp9syswite1 mutation-caught 2/2, suite
1069/0. The big-sphere-without-a-disc witness detail: it is a BACKGROUND
NEBULA record, not a dot (port repro: the same-size blue body carries no
stalk and no disc; the "stalk" beside it is a lane dropline) — the
star-uniform gate stands. DEPTH HALF CLOSED AT MEASUREMENT tP9SYSDEPTH-1
2026-12-20 (docs/re/_wip_tP9SYSWITE1.md W11/W12): W9's "no depth sort"
negative is WITHDRAWN — it call-scanned the producer (0x1bfa4..0x1d360) and
the renderer (0x1a4f8..0x1a900) but the SORT CALL SITS IN THEIR CALLER, the
frame pre-pass 0x1d7dc: sort list OBJ (win+0x1d36) at 0x1d81c and list B at
0x1d823 via generic sort 0x76ec6 (elem 4, median-of-3) with comparator
0x1a364 = DESCENDING BY FLOAT item+0x2f (A>B -> -1 at 0x1a386); item+0x2f =
the perspective divisor (0x530b4 out[2], the slot 0x53374 divides by, stored
0x1c33f/0x1c587 after the >0 cull 0x1c2da — LARGER=FARTHER); renderer 0x1a4f8
then walks FORWARD (0x1a850/0x1a868) = farthest-painted-first, and the hover
hit-test 0x1a3b8 walks BACKWARD (0x1a3da) = nearest wins. 0x1a338 is the list
CLEAR (mov [eax+0x800],0), not an append (W9 mis-read; the append is 0x1a344
at producer sites 0x1c350/0x1c9ce/0x1c9e8). PORT: fieldDepth() extracted as
the czm single source (sysview.cpp:196), OrbitDot.depth, systemOrbits sorts
descending (stable_sort, named deviation from the vendor's unstable
quicksort), the sun draws at ITS sorted slot (key == zoom exactly, 0x1c404
camera-plane law), hover needs no change (already backward). Pins
sysdepth_fielddepth_is_the_pinhole_divisor_tp9sysdepth1 +
sysdepth_orbits_sorted_descending_tp9sysdepth1, mutation-verified (flip ->
8 fails, revert -> 1071/0). Residues named in W12 (lane-stub interleaving,
kind-7 key nudge, list A unsorted-first). The white-disc half above already
closed; whether the marker fix was the whole occlusion complaint remains a
PLAYER-perception question — the sort law is now ported regardless.
(Prior triage text kept for provenance: mechanism located statically
pre-repro; PIL cluster scan of screenshot 1: 4 white disc clusters at
stalked bodies.)

P9-SHIPGONE (ship not drawn in system after leaving orbit; fleet-pane click
inert) — CLOSED + PORTED tP9-SHIPGONE-3 2026-12-22 (docs/re/
_wip_tP9SHIPGONE1.md S5h/S5i/S5j; 6/6 mutation kills, suite 1100/0). RESIDUAL
(kept honest, S5i): the per-ship 3-D POSITION law is NOT measured (no float
triple at any ship-record offset 0..0x15a projects to an item foot — the
position is runtime state GAP-ROW-16 ShipInTransit does not carry); the port
scatters deterministically inside the MEASURED band (r 4.9..13.4 cells,
lift/r 1.4). THE DRAW
LEG IS THE FRAME PAINTER 0x1d85d (eax=win) — the S5d "legs are NOT the paint
path" claim is RETRACTED: the zero stops were a SILENT-WINDOW ARTIFACT (the
vendor repaints the field on INPUT and DOSBox only blits VRAM, so a paint-leg
window with no input pulses is a guaranteed zero; run 133728's _raw_18/19/20
screenshots are byte-identical across the whole silent window while the
autosave ring advanced — guest alive, screen frozen). With hover pulses over
the field viewport the leg FIRES IN 4 s (run 20261222-145312): item array at
the painter entry = 30 items kinds {6:1 sun spriteless slot 0xffff, 255:1
cleared tail, 0:1 star slot 52, 1:3 planets slot 29, 3:2 lanes slot 53,
2:13 SHIPS, 4:9 nebulae slot 54}. SHIP-OBJECT LAW MEASURED LIVE: one kind-2
item per STATE-4 ship (all 13 state-4 Atropos ships present, the ONE state-3
orbited ship ABSENT — producer re-check 0x1d6bb confirmed live), shape slot =
OWNER'S LIB (owner 0->14, 1->15, 2->16, all 13 items), frame = HULL CLASS
(hull-1 ships frame 1, hull-3 'Stainer' frame 3), position item+0x25/+0x27
>>16 = SCREEN PIXELS (xs 141..343 ys 46..315, matching the pixel witness),
f33=0 on every kind-2 item (no tint flags). BLIT LEG 0x1a6d8 FIRES and walks
the stride-0x35 item array (banked stop esi = base+0x35*21 = kind-4 nebula
item; a kind-2 blit stop is the row's one remaining capture residue, the
window died at a harness timeout before keep() collected one). ROW-CLICK MSG
ID MEASURED: fn 0x51F52 fires with ECX=0x4 (msg 4 = LEFT HELD, msg taxonomy
_wip_tMSG45GESTURE) and EBX=EDX=7 = THE ROW INDEX, EAX=ESI=the ship record —
kind-4 arm 0x51ff6 posts SET-STATE 16 + ds:0x43504 := ship's star, i.e. the
click NAVIGATES the system view. Instrument law banked: paint/blit-leg
capture windows MUST pulse input (scripts/tP9SHIPGONE_session.py w3_pulse).
PORT HALF DONE tP9-SHIPGONE-3 (S5j): systemShipObjects/sysShipFieldAdmit/
sysShipLayout in sysview.h/.cpp + the merged depth-sorted paint pass in
ui.cpp (dropline pal144/pal114 by the [item+0x1f] gate, smshipLibs[owner]
frame sysShipArtRec(hullClass), scale floor 16384); row-click navigation was
already ported by tFLEETROWCLICK and is re-pinned end-to-end in
tests/test_shipfield_tp9shipgone.cpp. Cross-refs OQ-019 residue
(OPEN-QUESTIONS:1006).

tP10-SHIPORDER (ships selectable in the system field; field-click issues a
move order) — SELECT LEG CLOSED AT STATIC MEASUREMENT + PORTED
2026-12-24 (docs/re/_wip_tP10SHIPORDER.md F1..F6). TRIGGER cited: msg-4
dispatcher 0x1b070 -> 0x1b91c (entered only when [win+0xaf] != 0 or the
click hits a clip); PREDICATE 0x1b9f6..0x1ba39 (clicked clip kind==2, mode
[win+0xb7]==0, owner gate, MOVES gate); RESOLVER [win+0xb7]:=2 +
[win+0xb3]:=clip (0x1ba08), highlight paint 0x1d662 kind-agnostic. PORT:
sysSelShip state + sysShipHit/sysShipSelectable (sysview.h/.cpp) + the
white hollow-rect marker (S5 law) on the selected sprite + row/dot/ship
mutual exclusion (one selected object, 0x1bdb4) + empty-space deselect
(0x1b93d -> 0x1ca38). ISSUE LEG: the vendor's own arms are the kind-1
mode-0 same-clip publish 0x1baa7 (command 0x11 -> executor 0x3ca60
[ship+0x58]:=2/[ship+0x59]:=target) and the mode-1 msg-0x322 relay
(0x1b96a..0x1b99e -> 0x162ac action-3 arm [ship+0x5d]:=0); the mode-1 ARM
MSG 0x51 is UNREACHABLE-BY-CAPTURE (REFUTED-ROUTES t321(2)/t322 binding),
so the port fires the ALREADY-CITED S11 issuer (0x41adf..0x41b60,
Campaign::issueShipOrder) on a map-star click while a ship is selected —
LABELLED PORT CHOICE, honest seam F5.2: the vendor binds the destination to
a clip in the same system view; the port binds it to the strategic-map star
click. Pins tests/test_shipselect_tp10shiporder.cpp (select predicate
owner/kind gates, nearest-within-radius hit, mutual exclusion wiring),
MUTATION-CAUGHT 4/4 (drop owner gate 4 fail; drop kind gates 7 fail;
unbounded radius 3 fail; farthest-wins 9 fail), suite 1120/0. Row status:
SELECT leg CLOSED; the ISSUE-leg destination-binding seam STAYS OPEN
(strict-close: no live witness of the select->order click pair, t306/t322).
Item 3 (lane-transit ship draw, W4(a) residue) CLOSED AT MEASUREMENT
2026-12-25 tP10-SHIPORDER-F (docs/re/_wip_tP10SHIPORDERF.md F0/F2b/F3/F4):
the vendor DRAWS NOTHING mid-lane (predicate 0x22304 admits states 1/2/3/4
only — tP9SHIPGONE 13/13 census; the cosmos builder emits no kind-5 ship),
so there is no mid-transit draw to port; the real gap was the ARRIVAL SEED
FRAME, now measured: the placement tail 0x21f58 seeds at the lane EXIT-END
stub vector, unit(src-dst)*(25/22|d|+2000) field units (F2b 20/20 endpoints,
bank-t261-t1255), endpoint = arrival star proven statically at 0x2203a (the
tail stores the chosen endpoint ptr as the state-4 parent handle); ported to
Campaign::seedShipFieldPos(src,dst), pin
shipfield_arrival_seed_lane_mouth_tp10shiporderf mutation-caught (mouth
offset zeroed -> 3299 failures), suite 1138/0.

tP10-SHIPORDER-G (the LEAVE-ORBIT SEED — playtest-10 item 5 "after leaving
orbit it should be near the planet it left orbit from") — CLOSED AT
MEASUREMENT + PORTED 2026-12-26 (docs/re/_wip_tP10SHIPORDERG.md F1-F5;
instruments scripts/tP10SHIPORDERG_census.py / _sig.py / _orbit.py / _wide.py
over the banked-save corpus, 420/420 + 309/309 kind-3 rows across 120 save
dirs). THE ORBITING (kind-3) RECORD CARRIES AN ORBIT-SLOT TRIPLE: y == 0
EXACT (420/420 — the PLANET plane, not the arrival seed's y=-192 plane), x/z
32-aligned (420/420, the S68 quantiser), at a RADIUS FROM THE STAR EQUAL TO
ITS PARENT PLANET'S FIELD RADIUS (residual min 0.0000 / median 0.0086 / max
0.0229 relative = the 32-grid quantiser; 309/309 within 5%), at a per-SHIP
azimuth (F5: deltas vs the parent planet's own azimuth span the full circle
{-140..+135}, NOT a fixed offset, NOT a shared slot). The triple is STABLE
across turns (0/128 (game,slot,planet) keys drift). HYPOTHESIS REFUTED FIRST:
the triple is NOT the parent planet's position (0/420 exact, F1). STATIC
(role-tagged, D46): leave-orbit 0x22127 is the RESOLVER and writes kind := 4 +
parent := star ONLY (runtime code bytes re-verified this iteration:
0x22127 mov byte[ecx+0x58],4 / 0x22130 mov [ecx+0x59],eax); the leave-orbit
fn 0x49d30 case-3 writes kind+parent+slot-free and NO triple; a full disp32
scan of the code span for +0x9e/+0xa2/+0xa6 finds NO float store on the
build-completion or leave-orbit paths — THE STAMPING WRITE SITE IS TRIGGER:
UNKNOWN, so what is ported is the MEASURED INVARIANT (every kind-3 row
carries an orbit-slot triple), not a call site. PORT: Campaign::
seedOrbitSlotPos (radius = parent planet's Planet::fx/fz hypot, azimuth = one
draw per orbit entry on the isolated orbitPosLcg_ stream (salt named non-port,
colonLcg_ precedent; shipPosLcg_ and rng_/worldLcg_ untouched so gate 3l
byte-identity holds), x/z through shipPosQuantize, y = 0 EXACT), called at
BOTH orbit-entry points: the build-completion tail and the lane-arrival 4->3
drop (the census shows NO kind-3 row keeping the arrival seed's -192 height,
so the landing re-stamps). Leave-orbit PRESERVES the triple (0x22127 writes
kind+parent only) — the port already preserved; THE BUG WAS THE MISSING ENTRY
SEED: the port's orbiter carried the (0,0,0) default, so a just-launched ship
drew ON THE SUN. Pins tests/test_orbitslot_tp10shiporderg.cpp P1 (born ship:
y==0, 32-aligned, radius == planet radius within 22.7, r > 100 not-the-sun),
P2 (leave-orbit preserves the stamp byte-exact), P3 (a staged 4->3 landing
re-stamps: no -192 survives into orbiters_); MUTATION-CAUGHT 3/3 (M1 build
stamp removed -> 2 fail; M2 landing re-stamp removed -> P3 fails o.posY;
M3 radius constant 300 -> 1 fail); suite 1143/0.

tP10-SHIPCMD (D48 playtest-12 "unable to select a ship in the system view,
or issue orders to it") — L1+L3 CLOSED AT MEASUREMENT + PORTED 2026-12-26
(docs/re/_wip_tP10SHIPCMD.md F0..F7; repro fixture
work/r1/evidence/tp10shipcmd_repro_03.sav, the reporter's own CSAV v4 day-391
save; witness scripts/tP10SHIPCMD_witness.sh, geometry probe
scripts/tP10SHIPCMD_probe.sh + rewrite/tests/probe_tp10shipcmd.cpp, lane-hit
probe rewrite/tests/probe_tp10lanehit.cpp). ROOT CAUSE (F2/F3, MEASURED):
Planet::fx/fz (the system-field position, tQ11-PLANETPOS stand-in) is DERIVED
state the save format never writes (writer stores index+name only) and the
reader (readCampaignStateInto) never re-derived — every loaded game stacked
EVERY planet of EVERY system on the sun's principal point (0,0 projects to
(236,239) at every camera), and with the dots on the sun the field click's
dot-vs-ship tie (F4: screen-distance `<=`, dot always wins) resolved to the
DOT and the arm it entered CLEARS the ship selection — the exact reported
defect; a fresh game never showed it because generation fills fx/fz. FIX:
applyPlanetFieldPositions(planets, seed, slot) called from the reader (the
derivation is a pure function of (seed, slot, count), mapgen.cpp
tQ11-PLANETPOS W7; regeneration reproduces the fixture's galaxy 100/100
stars, 313/313 planet names, Crell slot-6 planet 0 at fx=322.9 fz=589.3 =
the 672-family radius the tP10-SHIPORDERG F4a census measures; golden
checksums a926d020cd65e494/3cd286c0881cfdfb/29ef77ea05d9b026 identical
pre/post refactor = generation no-op; NOT serialised: bumping kSaveVersion
would refuse every existing save). Tie-break fixed to DEPTH per the vendor's
one-list backward hit-walk (0x1d7dc sort DESCENDING [item+0x2f], 0x1a3b8/
0x1a3da; tie->ship is a NAMED choice, vendor equal-depth clip order TRIGGER:
UNKNOWN t296 S6), and the planetIndex-vs-vector-index mixup in the dot arm
fixed (sysDotVectorIndex; the colonised flag was read off the wrong dot).
L3 LANDED: with a ship selected, a system-view click on a LANE marker issues
issueShipOrder to the lane's far endpoint — LABELLED PORT CHOICE at the
TRIGGER (BatModeWnd arming chain unreachable by capture, t323/t332; same
precedence as the map leg's seam F5.2), predicates/resolvers cited in
Campaign::issueShipOrder; lane hit = the hover's own sprite-bbox test
(tSYS2-LANES-4), MEASURED hittable at the stub end (34,393 kind 2) NOT the
dropline midpoint (31,369 kind -1) — the dropline is chrome, the marker is
the target. WITNESSED end-to-end on the reporter's save: field click
(236,239) -> "ui system select ship 0" + marker 94/96 white px; lane click
(34,393) -> "ui sysview lane order ship 0 -> Terpsichore"; fleet-row select
"ui sysview row 0 select ship" (s5probe, app alive throughout — the witness
S5 xsend segfault is xsend-vs-Xvfb, not the game). PINS tests/
test_planetpos_tp10shipcmd.cpp P1-P3 (fx/fz survive save/load exact, none
zero) + P4 (fixture load -> order -> save -> reload, orderTarget survives;
fixture stays read-only), suite 1147/0. ALSO MEASURED (F0): --resume never
loads the save (main.cpp:902 pre-selects Campaign); the load route is the
title LOAD menu. L2 SHIP-CONTEXT RIGHT PANE CLOSED AT MEASUREMENT + PORTED
tP10-SHIPCMD-L2 2026-12-26 (docs/re/_wip_tP10SHIPL2_F2.md F2..F7; TRIGGER->
PREDICATE->RESOLVER chain measured end-to-end from save 49.sav runtime bytes,
instruments scripts/tP10SHIPL2_decode.py + tP10SHIPL2_writers.py; the
STATE.md fallback "TRIGGER: UNKNOWN" clause DOES NOT APPLY — the trigger is
the row click msg 0x1c01 arm 0x15f2e/0x15f35 [win+0xab]:=3 + [win+0xb9]:=2,
and the four category tabs are the windows.txt W/S/I/Z buttons msg
810/811/812/813 -> [win+0xba] stores 0/1/4/5 at 0x16286/0x15926/0x1594c/
0x15972, corroborated INDEPENDENTLY by the vendor's own help.txt batlw/
batls/batelse/batspec texts). The include law 0x16a32..0x16a6d partitions
ALL 76 gizmos exactly once across the four tabs (10+6+23+37, verified
against the shipped gizmos.txt census in pins test_shipctx_tp10l2.cpp);
the row painter fn 0x15218 law (gizmos.shp rec=cidx centred, selection bar
0x96 mode-0-only, active-toggleable outline ink 0x13+4*T18, name clip 91,
grey modes 2/3 = "(depleted)"/"(insufficient power)") + the row-click law
0x15fed (PASSIVE not selectable / TOGGLEABLE toggles / else select +
NOTARGET-clear arms the [ship+0x62] target-request block = the L6
precondition) are PORTED (ui/sysview.h sysShipPaneIncludes/sysShipRowMode/
sysShipRowClickOf/sysGizFilterForCtl + ui.cpp pane paint, tab handlers,
My^Items exit 0x158c0, ship header art k11 arm 0x164c3). NAMED SEAMS (not
closed by this row): the child show/hide leg for which button-set is visible
per pane mode (msg 0x53 via 0x56ca4 at 0x15f6d, undecoded — port assumption:
tabs visible in ship-detail only, corroborated by the planet-detail witness
showing bare chrome there); the slot ACTIVE/charges dword (port rows paint
charged/active, never grey — OQ-019 owns per-slot state); the ship-mode
header rect is not pixel-witnessed (both F12 header witnesses were planet
rows). REMAINING OPEN (strict-close):
L4 empty-space z rubber-band — CLOSED AT MEASUREMENT + PORTED tP10-SHIPCMD-L4
2026-12-26 (docs/re/_wip_tP10SHIPL4.md F1..F12; the TRIGGER the old row
called UNKNOWN is MEASURED: BatControlWnd msg-4 click arm 0x1b0d6 mode 2->3
+ 0x1bd80 row->z, second click 0x1b11d posts COSMOSWnd msg 0x326 action 5
with the [win+0x1d0a] point block, consumer 0x1638f writes [ship+0x5d]=7/
[ship+0x5e]=0/the triple +0x6a/6e/72, turn-engine case-7 arm 0x41c56 re-
posts the march; the mouse-move arm 0x1b29f drives the pending point; the
painter is the kind-6 ghost clip 0x1a525 palette gate with the 0xf3 armed
override 0x1a536..0x1a548). PORT: sysPointMode mirrors [win+0xb7], the
hover/click/commit/cancel arms + the rubber-band paint in ui.cpp,
issueShipPointOrder + the march leg in campaign (LABELLED RESIDUES: the
march STEP RATE — the vendor's queue-consumer math is undecoded, the port
steps one lane-mouth |T| per turn; the hover's plane-intersection METHOD is
a labelled choice verified 18576/18576 <=1px round-trip, scripts/
tP10SHIPL4_unproj.cpp; the order is TRANSIENT across saves by design).
Pins tests/test_pointorder_tp10l4.cpp x5, suite 1158/0.
L5 right-click cancel SCOPE — CLOSED AT MEASUREMENT + PORTED (same WIP doc
F10, the msg-5 arm 0x1b89f->0x1b19a read end-to-end): the answer is BOTH,
context-split — right-click over a hovered/selected clip DESELECTS (ecx=0
into the dispatcher, 0x1b93d test ecx -> 0x1ca38 deselect helper); over
EMPTY space with the z-drag armed it CLEARS the mode (0x1b20f [win+0xb7]:=0)
and an ALREADY-ISSUED order is NOT cancelled (the arm never touches the ship
record). Ported in the same commit (ui.cpp msg-5 arm); the S6 witness note
stays valid — the deselect was unobservable there because issue already
cleared selection at 0x1bab3.
L6 weapon-system targeting — TRIGGER CHAIN CLOSED AT MEASUREMENT tP10-SHIPCMD-L6
2026-12-26 (docs/re/_wip_tP10SHIPL6.md F1..F9, save 49.sav runtime bytes via
scripts/tP10SHIPL2_decode.py); THE PORT IS STILL OPEN.
THE MEASURED CHAIN (every link cited in the WIP doc): TRIGGER = the rail
system-row click 0x16076 stores [win+0xb0/b1] and, for a TARGETABLE gizmo
(flags&0x40 CLEAR — the L2 doc had this branch INVERTED, corrected at F1),
posts msg 0x51 0x16147 which the map's arm 0x1b7dd turns into MODE 1; the map
click then runs the dispatcher's mode-1 arm 0x1b953, which maps the clicked
clip kind to an ACTION (kind2 SHIP->3, kind1 PLANET->2, kind3 LANE->4) and
POSTS msg 0x322; the consumer 0x15baa gates on a ship being selected in the
rail ([win+0xab]==3), writes the ARMED REQUEST BLOCK [ship+0x62]=1/
[ship+0x63]=gizmo row rec/[ship+0x66]=target/[ship+0x67]=sub-action, and the
kick 0x49f28 dispatches on [ship+0x62]==1 into 0x4a360 (charge gate
[rowrec+1]!=0, then the per-target validator 0x4b8e4 ship / 0x4c794 planet /
0x4ca50 lane / 0x4cd90 no-target); the return lands in [ship+0x84] and the
map tests bit 0 (0x15cd0) — ACCEPTED (-1) leaves mode 1 and posts 0x326,
REFUSED keeps the crosshair armed. THE SHIP-TARGET VALIDATOR 0x4b8e4: design
range cap, target non-null, BOTH records kind-4 (in free space), SAME STAR
([ship+0x59]==[target+0x59] — a system test, not a distance test), then the
range maths.
*** CORRECTION, THE HEADLINE FINDING: the weapon attack order is NOT the
[ship+0x5d]:=3 write the previous row named. 0x15d4a is the MOVE-TO-TARGET
order and it runs on the follow-up msg 0x326 ONLY WHEN [win+0xb0]==0, i.e.
when NO system row is selected — firing at something does NOT retarget the
ship's movement. The order-state-3 consumer 0x41bb3 confirms it: state 3
re-arms the march toward [ship+0x5e] each turn (0x41c2f..0x41c4e, sub-action
1 = walk to the target's position triple) and clears + announces on arrival
(0x41bff + msg 0x10), and the whole arm ASSERTS the ship is the CURRENT
PLAYER's (0x9a6 assert) — it is a movement order, never an attack. The attack
carrier is the [ship+0x62..] request block, spent by the 0x4a360 caller that
passes edx=1 (0x16de8 rail-window family, 0x25569 the AI issuer). ***
THE SPEND/CADENCE QUESTION CLOSED AT MEASUREMENT tP10-SHIPL6-FIRE 2026-12-26
(F12/F13, docs/re/_wip_tP10SHIPL6.md; instruments scripts/tP10SHIPL6FIRE_scan.py
+ _tree.py): a byte-exact census of EVERY word-decrement encoding in the code
span [0x14bb0,0x82bb0) finds EXACTLY ONE site — `dec word [ecx+1]` at 0x4a390,
the edx==1 leg of 0x4a360 — so the charge has ONE spend site, reached only via
the kick 0x49f28 with edx==1, and the edx==1 caller census is exactly TWO
roads: (A) THE AI: fn 0x25400 (inside the once-per-turn race routine 0x249b4,
caller 0x25056) issues each order through 0x41260 (its only two callers
program-wide: here and the UI group-commit 0x16eb0) and 0x25580 dispatches the
returned kind — kind 3 -> 0x25560 edx=1 kick = ONE CHARGE AT ISSUE TIME, once
per order, inside the per-order loop, with NO re-fire leg for a standing
request; (B) THE PLAYER: fn 0x16de8 (kind 3 -> edx=1 kick, kind 2 -> 0x39c10,
BOTH arms then clear the selection at 0x16e22) reached from exactly 3 sites
and NO table entry (full E8 + full-image u32 census): 0x1b8e3 (BatModeWnd
msg-1/2 arm gated [win+0xb7]==4, the ship-DETAIL pane that 0x17224 sets —
leaving detail spends the pending request of the selected ship; msg-8
reachability to this arm is WALKER-AMBIGUOUS, named), 0x1764d (the
[win+0x4f37] switch arm 0x17611, success-only after posting msg 0x52), and
0x16f09 (the tail of the group-order commit fn 0x16e4c, callers 0x159f9/
0x15a7e = the msg 0x324/0x325 arms: issue every queued order through 0x41260,
validate kind-3 with edx=0, then spend once at finish). THE PER-TURN WEAPON
PASS 0x4a5c5..0x4a5fc (the loop the port's shipsim dispatcher already ports)
calls 0x49f28 with `xor edx,edx` at 0x4a5ec — IT NEVER SPENDS; it validates
slots and banks the engage bit. So THE CADENCE LAW: one charge per ISSUED
order, spent at issue/finish time, never per turn while an order stands; the
port's aggregate once-per-fire consumption (shipsim.cpp --slot.use at 608/842)
is cadence-EQUIVALENT — no port change ships. THE RESIDUAL SEAM (unchanged,
OQ-019-owned): the vendor's player-side spend EVENT (leave-detail /
group-finish, coupled to the 0x16e22 deselect) has no port analog because
ShipInTransit carries no per-slot charge word — same count, different instant.
REMAINING OPEN (strict-close): the PLANET/LANE target validators — bodies
0x4c794 / 0x4ca50 unread (the port names the seam and keeps the crosshair
armed on those clicks, the vendor's refused shape F2); the per-slot CHARGE word 0x4a37f
and the power word pair (+0x36/+0x88 afford gate F10) have no port fields
(OQ-019 owns per-slot state); design[+0x3a] name-vs-gizmos.txt mapping
(F10 corrected +0x36 = POWER COST, not a range cap — the range leg is
+0x3a, the same leg gunEngageFlag cites at 0x4baae); the msg-0x323 caller
unmeasured (F3: 0x323 has no arm — falls to the default; no open question
remains unless a caller is found).
PORT LANDED tP10-SHIPCMD-L6-PORT 2026-12-26 (the SHIP-target leg, every
link cited by F1..F11 above): Campaign::requestAttack (campaign.h) is the
0x4b8e4 validator mapped onto ShipInTransit — both kind-4 (0x4b982 via
sysShipFieldAdmit's kind test), SAME STAR (0x4b997 via .target), self
excluded (0x4bae2), GZ_TARGETSHIP flag bit 0 (0x4bae6, gizmos.md §1 — all
10 cat-0 rows carry it), range 0 = unlimited else dist <= range<<5
(0x4b9a3/0x4baae, the gunEngageFlag C9 reading); ACCEPT writes the request
block (attackGizmo/attackTarget/attackSub = [+0x63]/[+0x66]/[+0x67]) and
CLEARS the movement order (F11 0x1636a: an accepted commit zeroes the
order byte — firing CANCELS a pending march, and F7: it never writes a new
one). THE UI (ui.cpp state-16 click chain): a targetable gizmo-row click
arms TARGET MODE (sysArmedGiz = the [win+0xb0/b1]+map-mode-1 pair, F1);
while armed the map click resolves through the mode-1 arm 0x1b953 kind map
(SHIP clip -> requestAttack; PLANET/LANE -> named-seam printf, crosshair
stays armed; EMPTY click -> nothing, 0x1b160 test-ah-ret — the mode is NOT
cleared); ACCEPT drops target mode + the gizmo selection + the pane to the
object list (0x1b9b4/0x15e7e/0x15e91) and KEEPS the ship selected ([win+
0xaf] untouched); REFUSE keeps everything armed (0x1b9ab). The lane-order
hover computation was hoisted so the L3 arm and the L6 arm share ONE hit
test. F11 MEASURED THIS ITERATION (0x1632f head: [ship+0x5d]:=0 runs
BEFORE the dh test — every ship-kind commit clears the order byte; plus
the dead al==3-without-system-row path closure, _wip F11). Pins
tests/test_attackreq_tp10l6.cpp x3 (accept writes block + clears order +
never moves the ship; the six refusal predicates incl. the owner gate
living in the CALLER not the validator; the range leg both sides), suite
1161/0. test_sysview_t410 wiring pin updated: the accepted-attack commit
is the SECOND legal unpaired sysSelRow reset (0x15e7e pane reset without
[win+0xaf]).
LIVE ACCEPTANCE tP13-PLAYTEST 2026-12-26 (rewrite-side, NOT vendor
measurement — the row stays OPEN on the named seams below): the whole
weapon-target leg was driven END-TO-END on screen for the first time
(scripts/tP13_playtest13_witness.sh on the playtest-12 repro save 03.sav,
9/9 assertions, log /tmp/p13a/a.log): weapon-row arm -> enemy click ->
"ui sysview attack: ship 0 fires giz 0 at ship 1 (0x4b8e4 accepted)" ->
pane drops to the object list with the ship still selected; the F2
refuse-path (empty click keeps the crosshair armed, second target click
accepts WITHOUT re-arming) passes live; the L1/L2/L3/L4 legs pass on the
same run. The scene needed a new witness hook (--dbg-attack-demo,
main.cpp: player ship with designSlots[0]=gizmo 0 Mass^Barrage^Gun + one
owner-1 ship same-star posZ +640, 18.5 px apart at the default cam —
outside the 9 px sysShipHit radius). The attack REQUEST is what was
witnessed; the FIRE itself stays the per-turn aggregate pass (tP10-
SHIPL6-FIRE cadence law).
VALIDATORS 0x4c794/0x4ca50 CLOSED AT MEASUREMENT + PORTED
tP10-SHIPL6-TARGETS 2026-12-27 (docs/re/_wip_tP10SHIPL6TARGETS.md F10/F11/
F13/F14/F16/F17, runtime bytes saves 42-51.sav): the PLANET validator is
AFFORD(design[+0x36] power <= [ship+0x88]) AND range-0-unlimited (0x4c831)
AND MAX-RANGE dist <= range<<5 EQUAL-PASSES (0x4c8f4 jbe; executed x87 proof
work/tP10SHIPL6TARGETS_x87gate.c) AND flag design[+0x33]&0xC
(TARGETORBIT|TARGETSURFACE, 0x4c928; +0x33 IS the gizmos.txt flag mask,
live-table census 76/76); NO same-star gate (0x4b997 is ship-validator
only). The LANE validator is AFFORD AND range-0-unlimited AND MAX-RANGE to
the lane MOUTH (0x4cb88 fild-budget/fcomp-dist/jae — same max-range
polarity; t377 C1's too-close reading REFUTED by the executed proof AND the
M1 magnetron witness re-adjudication: 257.2 <= 1600 commit) AND flag
design[+0x33]&0x2 (0x4cba7); aim point = unit(A-B)*(25/22*d+2000) mouth
stub, end chosen by 0x4cad1 (at the A end aim toward B), mouth law measured
58/58 lanes in saves (F17). PORT: Campaign::requestAttackPlanet /
requestAttackLane (campaign.h) + the ui.cpp mode-1 PLANET/LANE arms
(sub-actions 1/2, order-clear 0x1636a); pins test_attackreq_tp10l6 P4/P5;
test_sysview_t410 wiring pin rowReset==dotReset+4. NAMED SEAMS left open:
power-afford (ShipInTransit has no power word — same seam as requestAttack
(b)), the [ship+0x9c] bit-4 budget doubler (no status word on the port
record), the [lane+0x23] blocked-marker spend legs (0x4cbe9..0x4cc33), the
per-slot charge word, the power pair, design[+0x3a] name-vs-gizmos.txt
mapping. NEW DEFECT FOUND THIS ITERATION: shipsim.cpp useMagnetron carries
t377 C1's INVERTED too-close polarity (`rangeOK = !(dist < range*32)`,
shipsim.cpp ~858) — the F16 proof + M1 witness show the vendor gate is
MAX-RANGE. FIXED THE SAME DAY (tT377-MAGNETRON-POLARITY, see the OQ-019 note
above: docs/re/_wip_tT377POLARITY.md F1..F7) — predicate flipped to
`dist <= range*32`, pins rebuilt on the measured aim triple, the old predicate
killed as a mutant by 7 pins. The [lane+0x23] blocked-marker legs are now
FULLY MEASURED (SET by cidx 0x20 Lane Blocker at 0x4cd7c->0x4cc0e; CLEAR by a
cat-0 weapon with design[+0x52] Level>1 at 0x4cbe9/0x4cbf3->0x4cbfd; the port
has no writer for SimLane.closed so the transit-DENY path is dead code) and
are the next task tP10-LANEBLOCK-PORT.
tP10-LANEBLOCK-PORT LANDED 2026-12-27 (docs/re/_wip_tP10LANEBLOCKPORT.md
F1..F6): the marker spend legs ARE PORTED (Campaign::requestAttackLane commit
tail — SET cidx 0x20, CLEAR cat-0 level>1 via SimDesign::level, parent-or
cidx 0x3e ORs 1<<owner into the FAR end's starSelVis_; the +0x3e-vs-+0x52
field question resolved by probe: the two dwords agree on EVERY cat-0 row
10/10 and +0x52 is 0 on every non-cat-0 row, so level is the right field);
the deny consumer is laneHopFrom (0x49a21's deny shape at hop granularity,
labelled seam) — the deny path's first live witness pins green
(test_laneblock_tp10lane, 4 tests, three mutants killed). STILL OPEN on this
row: the power-afford seam, the [ship+0x9c] bit-4 doubler, the per-slot
charge word, design[+0x3a] name-vs-gizmos.txt mapping, the Destabilizer
0x4cc40 walk and the 0x41b42 arm-instead-of-hop issuer leg (F6, no player
trigger mapped — D46 blocked).
tGIZMO-TARGETMODE LANDED 2026-12-27 (docs/re/_wip_tGIZMOTARGET.md F1..F4 —
THE TARGETING PRESENTATION HALF: reticle cursor + hover leader line, D48a
witness "light-blue ring + red cross"). F1 THE CURSOR LAW, fn 0x1be10
(PRESENTATION): record id = [win+0xb8 base = CURSORSHAPE lib, windows.txt
attaches CURSORSHAPE 2 to exactly two windows — BatModeWnd L1186 the system
view, and L216] + mode offset (map-mode 1 -> +8; modes 2/3 -> +6; else +0) +
([win+0xaf] hovered-clip != 0). mouse.shp decoded with the validated
r1_shp_unifiedlaw parser + the C++ ShapeLibrary dims law (bbox-DIFF, game.pal
6-bit v*255/63): rec 10 = a 17x17 light-blue RING (palette ramp 105-107,
109-111,151) hotspot centre; rec 11 = the SAME ring PLUS red pixels (82,83)
forming the cross — exactly the D48a witness; ring-accept = 10, ring+cross =
11 (the +1 hover term: hover a CLIP and the cross appears). F2 THE LEADER
LINE, hover leg 0x1b2d9..0x1b384 (PRESENTATION over the PREDICATE): the hover
pass posts the SAME msg 0x322 validator the click posts and keeps ONLY its
accept bit -> line colour 0xf3 white (accepted/in-range) vs 0x6b dark
(refused); help.txt batlw p2 corroborates "WHITE if you are IN RANGE, or DARK
if you are OUT". F3 the armed-clip [win+0xaf] is the click arm's own hit set
(ship>dot>lane, depth tie-break); F4 out-of-bounds clears it (0x1b25b) -> no
clip, no line, cursor base-10. PORT: sysview.h sysCursorShape +
sysTargetLineColor + SysTargetHover (pure); campaign.h requestAttack/
requestAttackPlanet/requestAttackLane split into CONST predicate halves
(attackShipPredicate/attackPlanetPredicate/attackLanePredicate — the hover
line asks the SAME question the click asks, NEVER the mutating commit; the
marker legs 0x4cbe9..0x4cc1f stay on the mutating side per D46) — no
behaviour change on the click path; ui.cpp hover leg resolves the clip with
the click chain's own hit helpers and paints the line ship->clip-tip in the
verdict colour, and the cursor swaps mouse.shp rec 10/11 via
SDL_CreateColorCursor while armed (restored every non-armed frame). WITNESS
scripts/tGTM_witness.sh PASS (xsend warp-only motion, NO click): hover on the
enemy -> 27 white corridor px, hover off -> 0 new px (w2 keeps only the
ship's own 12), re-hover -> the SAME 27 px set (w3==w1 exact); zero "ui
sysview attack" log lines = hover painted without committing. Pins
tests/test_gizmotarget_tp10tm.cpp x6 (cursor id law, colour law, predicate
agrees-with-and-never-mutates-request x3, no-hover-no-line), suite 1175/0.
STILL OPEN on this row: the armed-click REFUSE feedback beyond keeping the
crosshair (0x1b9ab) and the msg-0x323 caller remain as previously named.


P9-NOBUILDPOPUP (no popup on first ship build completion) — CLOSED AT
MEASUREMENT + PORTED tP9-NOBUILDPOPUP 2026-12-22 (docs/re/
_wip_tP9NOBUILDPOPUP.md W1-W7). THE VENDOR LAW (runtime code bytes, save
57.sav H=0x88 P0=0x1bf450, instrument scripts/tP9NOBUILD_decode.py): the
build-completion tail 0x391ba calls 0x49c14; kind==1 arm 0x49c8c gates
owner==player (ds:0x7458e) + 0x49c98 mode!=0x11, then 0x49c9d posts ring
topic 0x11 via 0x55a60 (ebx=ship rec, ecx=build-planet rec from 0x49c4e)
BEFORE setting kind:=3 at 0x49cd6; kind==2 posts 0x12 (refit) at 0x49cc2.
THE TOPIC->HANDLER TABLE IS RUNTIME-ONLY: 0x2ab04 dispatches
`jmp [edi+disp32]`, the FILE-image disp 0x15eec reads as relocated garbage;
the runtime disp is guest-linear 0x1e9eec and the save's bytes give topic
17 AND 18 -> handler 0x2ad76 (topic 1 -> 0x2acfa — CORRECTS the header label
of _wip_t631POPUPART W2; its W5 table/W9 were already right). Handler 0x2ad76
formats help.txt event17 'Construction of ship "%s" is complete on %s.'+
'@@%s has %d free population...' from (ship name rec+0x34 = the hull-class
name, planet name +0x24 x2, free pop +0x42-+0x4c UNCONDITIONAL), writes shape
slot1 = 0x0E+player-race lib (slot table word[0x6fd44+2i] IDENTITY 45/45 on
runtime save bytes -> the owner-keyed smship family, tSYS2-SHIPART) record =
BYTE[ship+0xaa] hull class (0x2adad..0x2adc8), slot2 = planets.shp
5*terrain+size. Pump goto arm 0x55d1c->0x55bc7: topics 0x10/0x11/0x12 arm
edi=0x11 PLANET view + DAT_0x43508:=p2 (the build planet) — the port's
noticeGoto default 17 + front.star already matched. PORT: campaign.cpp
build-completion tail posts CampaignEvent{topic 17, star, event17 text,
shipClass} for o==kPlayer right after the orbiters_ push (the 0x39117
event01 skip stays); ui.cpp popup paints smshipLibs[player].record(shipClass)
at inset+(80,50) + the planets.shp sprite at (240,60) for topic 17;
CampaignEvent.shipClass + camsave v2 round-trip. Pins
test_newshipnotice_tp9nobuildpopup x3 (fires+text+class+no-event01; hull
class follows setPendingHullClass; save round-trip + load queues nothing),
mutation 3/3 CAUGHT (drop post, topic 17->1, class->-1); suite 1103/0.
RESIDUES (named, not invented): topic 0x12 REFIT has no producer to port (the
port's Refit button is the shared-leg no-op, ui.cpp named seam); the 0x49c98
mode-0x11 drop-gate is the same model-layer residue event01/event15 carry; no
live screenshot witness of the popup (pins are static-law + mutation, the
tSHIP-ORBIT standard).

P9-EVQ-REPLAY (returning from title replays ALL past popups) — CLOSED AT
MEASUREMENT + PORTED tP9-EVQREPLAY 2026-12-20 (docs/re/_wip_tP9EVQREPLAY.md
F1-F6). THE VENDOR FACT the row asked for: the ring SURVIVES a title return —
it is GAME-OBJECT state (0x7a35c write cursor WORD +0x475a, read cursor WORD
+0x475c, records 10 B at +0x475e; post fn 0x55a60 refuses at 32 (0x55a7f),
stores at the write cursor 0x55a92/0x55aac/0x55ac5 and INCs ONLY the write
cursor 0x55acc/0x55ad9; the EVENTWIN pump 0x55ae8 reads one record off the
READ cursor 0x55cbc..0x55cdf and advances it 0x55d6f, and the ONLY zeroing
sites in the payload are the consume-path pair 0x55d8a/0x55d93 when read
catches write). Exhaustive aligned-displacement census (scripts/
tEVQESCAPE_xref3.py, 1949 anchors, 0x14bb0..0x82bb0): +0x475a has 7 refs
(pump read 0x54b51, post INC x2, consumer reads 0x55b46/0x55cbc/0x55d77,
consume reset 0x55d93) and +0x475c has 4 (record read 0x55cd3, advance
0x55d6f/0x55d7e, consume reset 0x55d8a) — EVERY store sits in the post fn or
the consume tail; NO eject/title/mode clear exists, and the memset-like helper
0x304b4's 9 call sites never touch the game object. The +0x4758 stores near
the ring (0x56f27/0x56f32/0x56f56/0x5705b) belong to the SEPARATE 16-deep
screen-history ring +0x4736 (depth +0x4756) inside SET-STATE 0x56e10 /
POP-STATE 0x57020, never to the notice cursors. MEASURED SAVE CONTRACT: the
ring is EMPTY in 100/100 banked vendor saves (+0x475a==0, +0x475c==0, depth
+0x4756==0, screen-ring canary all-0xffff; convention-A member addressing
B+0x82bb0+0x7a35c per tFIXUPAUDIT_registry). EVIDENCE-ROLE: the drain question
was TRIGGER-side — since no eject edge clears the ring, NO drain-on-eject may
be ported; the load-time empty-ring init IS licensed by the 100/100 save
measurement. PORT (the task's SURVIVES branch): the port's ring stand-in moved
from runCampaignUi LOCALS (ui.cpp:331 noticeQueue/noticeSeen — the defect) to
CAMPAIGN state (campaign.h noticeQueue_/noticeSeen_ with mutable-ref
accessors; ui.cpp:338-339 binds loop references), so the eject-to-title leg
(tESC-1, same live Campaign) keeps undisplayed notices queued and a re-entry
re-queues NOTHING; readCampaignStateInto resets the ring EMPTY and the
watermark to events_.size() (the F5 save law). Pins
test_noticering_tp9evqreplay.cpp x4 (second-drain-queues-nothing + same-ring
identity; fresh campaign cold ring; save->load empty ring + watermark==
events_.size() + drain-after-load queues nothing + campaignStateEqual clean;
ui/camsave wiring source-scan with anti-comment trap), MUTATION-CAUGHT (drop
the load clear -> 1 fail; drop the watermark reset -> 3 fails; drop the
reference binding -> 1 fail), suite 1077/0. Runtime: tESC1_eject_witness.sh
ALL LEGS PASS on the changed build (eject/re-entry/advance/exit). Sub-row of
OQ-EVQ.

P9-POPUPCHROME (single-pixel outlines around popup buttons; text not
vertically centred) — CLOSED 2026-12-20 tP9-POPUPCHROME (THE VENDOR DRAWS NO
BUTTON WELL AT ALL: the defect was INVENTED CHROME). Static RE of the paint
path (docs/re/_wip_tP9POPUPCHROME.md W1..W5, work/ascend_restored.bin):
EVENTWIN's paint slot 0x2b3b4 = jmp 0x34a04 (tEVENTBTN W2); after the band
pass and the help-record loop it calls the CHILD PAINTER 0x34a04:0x34d08 ->
0x314a8 (walks the [win+0x67] child array, paints each child with
[child+0x39]==-1 through its own class paint slot), so the TYPE-0 buttons
paint through 0x30fb4. THERE (0x30fc6..0x31175): SHAPEFRAME arm skipped
(EVENTBUTTON0/1 SHAPEFRAME -1, windows.txt ln 2204/2221 verbatim); WELL FACE
= fill palette 0xf2 (0x31053 push 0xf2 / call 0x5e940) — THE SAME COLOUR as
the dialog face (0x34a13 fills the window rect 0xf2), so the well is
invisible; the four 0xf3 bevel lines (0x310d0/0x31112/0x3113d/0x31170) are
GATED on dword[win+0x5f]==-1 (0x310c6) and the field-init 0x30bc0 writes 0 —
the resyncing whole-code-segment write census (tMSGPARAM1_scan.scan, the
non-resyncing capstone truncation trap re-encountered and avoided) finds the
SOLE -1 writer at 0x558c3, the dynamic 0x557xx bottom-right text-width button
family (alloc 0xab bytes, name string id 0x1e), NOT the windows.txt
EVENTBUTTONs. PIXEL WITNESS (work/r1/t298-run2-swallowed-popup/
_raw_11_popup.png, scale 1.0, palette game.pal x4): the whole button band
guest y337..367 x88..406 is uniformly 0xf2=(12,32,48) — rows 337/367 are
319/319 pure, edge columns 88/89/246/247/248/405/406 over 337..367 are 31/31
pure — ZERO outline pixels of any colour. LABEL LAW (0x31096..0x310be):
0x2fb38 with the button's OWN rect (copied to 0x7d3a2), colour-int -1 ->
default pen 0xf3 (0x2fb8f) = game.pal (63,63,63)x4 = (255,255,255) = the
measured ink EXACTLY; flags bit0|bit1 from field-init 0x30bae/0x30bb4
(-1/-1); bit0 centre-X (0x2fc71..0x2fc8d) confirmed by tEVENTBTN W7 (ink
centres 167.0/327.0 vs 167.75/327.25); ink rows 345..354 vs band top 337 ->
INK TOP = band y0 + 8 (the 0x2fb38 vertical-leg selection for flags=3 is the
NAMED RESIDUE W5a — the witness is the arbiter for presentation). PORT:
ui.cpp notice painter — the invented fill (8,32,49) + outline (150,130,110)
DELETED (nothing drawn for the well; the face fill already covers it), label
pen kText(235) -> white 0xf3, y br.y0+6 -> br.y0+8; x-centring unchanged.
Pins test_noticechrome_tp9popupchrome.cpp x3 (no-well-chrome source scan,
white-at-y0+8 source scan, band geometry unchanged 88/337/247/407/367);
MUTATION-CAUGHT 3/3 (y0+8->y0+6 kills 1; white->kText kills 1; re-adding a
RenderDrawRect kills 1); suite 1080/0. RESIDUES NAMED: (a) the 0x2fb38
vertical-leg chain for flags=3/edx=-1 (0x2fcd6 capstone desync); (b) the
vendor label face is the .shp popup face (10 rows) vs the port's smfont h=8
— the pre-existing ui-runtime.md glyph-height seam; (c) the 0x5bf71 bevel
endpoint mapping (unreachable for these buttons); (d) dialog BODY ink sits
at win.y0+130 vs the port's +120 (same face-inset seam, not this row's
defect). EVIDENCE-ROLE: everything ported is PRESENTATION (paint path only),
no state mutation.

P9-SHOPART (project box shows Orbital Missile Base art when project=Ship) —
CLOSED 2026-12-20 tP9-SHOPART (port + pins, law cited + live-witnessed). The
box body 0x3cbb1..0x3d120 read in full this iteration
(docs/re/_wip_t631SHIPLISTCAP3.md C10): ordered arm stores [esp+0x68]=item
(0x3cfcb), bx=WORD[PL+0x52] (0x3d041, item 35 skips the load 0x3d03b),
0x3d055 dispatches cell==0xffff -> helper 0x3c84c else 0x3c8b0; BOTH swap
lib WORD[ds:0x6fd80] -> WORD[ds:0x6fd60+2*owner] for item 0x17
(0x3c888..0x3c8a6 rec FORCED 0; 0x3c91a..0x3c970 rec=BYTE[ship+0xaa] hull
class, owner=[ship+0x54]>>16); scale 0x3d087/0x3d08c/0x3d091
edi=0x10000->0x8000 pushed twice as the 0x5d5a1 SX/SY pair (0x3d0e7/8,
shp.md S29). Same swap+scale+anchor law witnessed LIVE at the row site
(dbg-tSHIPLISTCAP3a1-20261220-112517 scr15#0: lib magic "1.10" count 4,
rec 0, scale 0x8000, dest 147.5/228.5 vs ink 147..177/228..241). The ARMED
pick arm is fully derived too (0x3cf51 bx=0xffff -> item helper -> rec 0).
Port: projbox.h/.cpp projectBoxArt (new pure law fn) + the ui.cpp box paint
site now blits smshipLibs[owner] rec at 0.5 via blitShapeScaleF for item 23,
planitem record item otherwise (pins projbox_ship_art_swaps_hull_lib_tshopart
+ wiring pin; mutation-verified: delete a.hull=true -> 4 fails, rec-law -> 3
fails; suite 1073/0). RESIDUAL (named, not this row's defect): the box
blit's own x/y push words 0x3d0fc/0x3d107 are not statically resolved —
the port keeps its centred placement (labelled choice).
OQ-SHIPLISTALIGN itself stays open unchanged (user witnesses the misalignment
persists; tSHIPLIST-CAP3 remains its closing capture).

P9-RSHOVERETA (research hover shows no time-to-research) — CLOSED AT
MEASUREMENT + PORTED tP9-RSHOVERETA 2026-12-21 (docs/re/_wip_tP9RSHOVERETA.md
F1-F12). THE DEFECT WAS TWO PARTS, both port inventions, both replaced by live
save-byte decodes (save 49.sav, scripts/tP9RSHOVERETA_decode.py):
(1) THE GATE — the vendor draws the days line for EVERY UNOWNED pane row
(paint gate 0x488ec = the row's owned-bit dword[row*75+0x2b678b]>>24 &
(1<<race), the same test the study-commit arm 0x47dd3 uses), NOT only the
studied row (the paneRow==studied gate 0x486ab skips ONLY the 'Current
Project:' header); the port gated the line on paneRow==queued so hovering an
unqueued circle showed no time at all (port-run repro witness: pre-fix hover
pane has no line, post-fix shows it — /tmp/rshovereta3 hit_1_row6_at_400_240
.png).
(2) THE RATE + SENTINEL — days = FUN_00047010 verbatim (rate<=0 -> 0xffff ->
static #123 "(No Progress)"; else max(1,(rem-1)/rate+1), 0x47029 clamp;
plural pair static #28 ""/#29 "s" at 0x4895f) and rate = FUN_00046de0
(TRUNC((RESsum+1)^0.85) over the owner's planet RES words word[rec+0x46],
sum 0 -> 0 -> the No-Progress arm; the fn ARG eax is IGNORED, 0x46de8). The
port's old shape ("(0 days)" for rate<=0, rate = last-turn bucket techRate_
pre-^0.85) never matches the vendor: the vendor NEVER renders "(0 days)".
LIVE-RAM CROSS-CHECK (one ring turn sampled 20x, honest scope): race 0,
RESsum 520 -> rate 203, row 59 cost 11760 prog 4279 -> 37 days.
PORT: researchview.cpp researchDaysLine (0x47010 verbatim, int,int) +
campaign.{h,cpp} researchRateFromResSum/researchRateForDisplay (0x46de0) +
ui.cpp pane gate !paneOwned + indpopups.cpp PlRes rate operand switched off
techRate_. Pins researchview_days_line_t408 (rewritten) +
researchview_rate_law_tP9rshovereta, suite 1092/0, MUTATION-CAUGHT (clamp
removal 2 fails after the pin was strengthened — the first pin set SURVIVED
clamp removal, honest negative banked F12; exponent->raw-bucket 5 fails).
RESIDUAL (row stays informative, not open): the rate>0 "(N days)" branch has
unit + live-RAM witnesses and now a VENDOR SCREEN WITNESS (tP9-RSHOVERETA-Q12
2026-12-22, docs/re/_wip_tP9RSHOVERETA_Q12.md W1-W3: the restored turn-1086
campaign on the dfsg rig renders "(37 days)" under "Megagraph Theory" for the
studied UNOWNED row 59 with NO hover, read mechanically off the screenshot at
0.00 mismatch/char against the vendor bigfont with candidate discrimination
"(36 days)" 0.857 / "(38 days)" 0.851 / "(No Progress)" 0.318 — the exact
value the closed law predicts from that snapshot's own bytes before the
screenshot). PORT-SIDE SCREEN WITNESS CLOSED AT MEASUREMENT tP9-Q12B
2026-12-22 (docs/re/_wip_tP9Q12B.md W1-W4; runs
work/r1/tP9Q12B-{6campuses,2campuses}-20261222-192809, instrument
scripts/tP9Q12b_port_witness.sh + the new --dbg-res-items witness hook in
main.cpp, the --dbg-pending-build precedent, flag-gated so the seeded
campaign is bit-identical without it): with N Research Campuses ACTIVE on the
home star the port's research pane renders the rate>0 branch and the pixels
agree with the closed law computed independently from the hook's own witness
line BEFORE the screenshot — N=6 RESSUM=19 RATE=12 -> band y168..176 decodes
"(8 days)" at 0.00 mismatch/char (unique: "(18 days)" 0.842/6, "(9 days)"
0.989/1, "(No Progress)" 0.313/44) and N=2 RESSUM=7 RATE=5 -> "(18 days)"
0.00 (unique: "(19 days)" 0.990/1, "(8 days)" 0.934/8), both == the vendor
formula TRUNC((RESsum+1)^0.85) then max(1,(rem-1)/rate+1) with Xenobiology
runtime cost 90. The same shots side-witness the GATE law on the port: the
days line draws on a HOVERED UNOWNED row with no "Current Project:" header
(03_hover) and the pane is fully BLANK with no hover and nothing queued
(02_research_open), mirroring vendor W3 + the t268 blank. HONEST RESIDUALS
that this does NOT claim: the rate came from INJECTED items rather than a
naturally-played port campaign (the natural-state side is the vendor's W1-W3);
and the port's pane face is smfont where the vendor's turn-1086 pane was
bigfont — the FONT choice of the port pane is a separate, unresearched
question, not this row's claim. Suite 1100/0.

P9-SHIPBUILD (shipbuilder: B1 defaults Enormous pre-research; B2 selected
device not shown in middle-top box; B3 black backgrounds + missing race art
top-left) — B1 CLOSED AT MEASUREMENT + PORTED tP9-SHIPBUILD-B1 2026-12-20;
B2 CLOSED AT MEASUREMENT + PORTED tP9-SHIPBUILD-B2 2026-12-21 (docs/re/
_wip_tP9SHIPB2.md W1-W8); B3 CLOSED AT MEASUREMENT + PORTED tP9-SHIPBUILD-B3
2026-12-21 (docs/re/_wip_tP9SHIPB3.md W1-W9). B3 THE MEASURED LAW,
PRESENTATION-ONLY (D46: the [win+0xbd] writers 0x4dfd6/0x4e458/0x4e517 inside
msg handler FUN_0004dd50 are DIRTY-FLAG stores cleared by the paint leg itself
at the leg tail — not player inputs; the port repaints wholesale so no state
mutation is ported). THREE PAINT LEGS of FUN_0004e6fc were unread before:
(1) PROLOGUE FILLS 0x4e745/0x4e787 `push 0; call 0x5e940` — the fill helper's
stack arg is the PALETTE INDEX (0x5e940 disasm: rect struct at [ebp+8], colour
at the pushed arg), index 0 = game.pal[0] = (0,0,0) BLACK: RIGHT COLUMN
{330,114..476,472} and HULL-CELL BOX {7,345..329,472}, run FIRST every paint
pass (witness: the native t253 shot measures 83% palette-0 black in both; the
rewrite let the 8shipdes.tmp navy backdrop through at (17,20,30)).
(2) NAME-BOX BLACK GROUND 0x4eaf3..0x4eb1f: rect {7,7,304,102} filled palette
0 inside the [win+0xbd] leg, before the name/stat-bar legs (native t253: 93%
palette-0 black). (3) THE RACE FLAG 0x4eb39..0x4eb4b -> 0x53dd8/0x53e58:
raceflag.shp (cache slot WORD[0x6fd84]==32, t427 measured) record = the PLAYER
RACE BYTE ds:0x7458e (aicode §7.3), blitted at rect-origin+(3,3) = (10,10);
raceflag rec0 decoded with the port's own shp.h law = 15x25 bbox (0,0) with
its OWN pal-19 outline + 0xf2 navy interior + green glyph pal 10..13 — the
native t253 witness's pal-19 outline columns measure EXACTLY x 10/24 y 10/34
(15x25), so anchor == top-left, NO separate frame draw (t426's cosmos plaque
frame belongs to that screen's compositing, not this leg). The 0x53e58 ramp
rewrites palette slots 15..19 (B,B-1..B-4, B=(4*BYTE[0x12e18+0x1ee*race]+0x13)
&0xff — the shl 2 at 0x53e89 that t427 F4 missed) but rec0's glyph uses
10..13 + f2 + 13, OUTSIDE the ramp window, so the witness is ramp-identity
INDEPENDENT of the race byte; ramp tinting for records that do use 15..19
stays named seam T427-D. WITNESS CORRECTION: the t688 composite's original
half is +-6 px off (its name-text ink centre measures 149.1 vs the
tSTYLEBLOCK-pinned 155.5) — the NATIVE work/screens/t253/
design2_defenses_game.png is the ruler for this leg. PORT: shipdesign.h
kDesignRightColBox/kDesignHullBox/kDesignNameBox/kDesignFlagX/Y 10,10; ui.cpp
fills the two prologue rects black after the frame blit and the name box +
raceflag blit before the readout text, in the vendor's pass order. Pins
tests/test_designblack_tp9shipb3.cpp x2 (law + wiring/order), suite 1084/0,
MUTATION-CAUGHT all three ways (kDesignFlagX 10->12 -> 3 fails; the name-box
fill+flag block disabled -> 4 fails; kDesignRightColBox.y0 0x72->0x73 -> 2
fails; restored 1084/0). B2 THE MEASURED
LAW, PRESENTATION-ONLY (no state mutation, so D46 needs no TRIGGER beyond the
already-ported selection): the paint block is 0x4e940..0x4ea3c of the
SHIPDESSCREEN paint fn, sitting between the hull-grid loop (ends 0x4e93b) and
the drydock viewport (0x4ea3f), bracketed by clip set 0x55208 / clip restore
0x55240. PREDICATE 0x4e94b `cmp BYTE [win+0xbb],-1 / je` — the selected-device
byte; TRIGGER (reused from tSHIPYARD-3 F8/F9, not re-derived) SELECT-CHANGE msg
0x1c01 -> handler 0x4ddaf writes byte[win+0xbb] = gizlist[idx].byte 0xcb.
EFFECTS: fill rect {315,7}-{476,105} with palette 0xf2 (0x4e983 push 0xf2 ->
0x5e940); icon blit 0x5caac(struct, gizmos payload, [win+0xbb], 80, 0x3a) so
the composed origin is (x0+80+bbox.left, y0+58+bbox.top); name text 0x2fb38
with flags 0x42 and y-param 3 = horizontal-centred in the rect at y0+3.
WITNESS (scratchpad/t688-shipbuilder-rewrite-vs-original.png, right half =
original, gutter measured x≈783 not 770): box fill measures (12,32,48) == game
.pal[0xf2] raw (3,8,12) scaled; icon ink bbox maps to guest x 358.5..427.1
y 34.5..83.1 against the composed origin 362/32 for gizmo 28 (bbox L-33 T-33
R34 B15). HONEST LIMIT, stated in the pin: gizmo 28's bbox is near-symmetric,
so the vendor anchor (x0+80,y0+58)+bbox and a naive "centre the sprite in the
box" COINCIDE on this witness — the static immediates 80/0x3a are the primary
evidence, and any gizmo asymmetric in y would discriminate. PORT:
shipdesign.h kSelDeviceBox/kSelDeviceIconDx 80/kSelDeviceIconDy 0x3a/
selDeviceNameX/kSelDeviceNameY + kSelDeviceFillPal 0xf2; ui.cpp paints the leg
between the grid loop and the drydock leg in the vendor's own order, gated on
designSelGizmo >= 0, clipped to the box. Port trigger already existed
(designAutoSelect = the ported 0x4e5e4 auto-select-first-row law, plus the rail
row click ui.cpp:1948), so B2 needed no new input edge. Pins
tests/test_seldevice_tp9shipb2.cpp x2 (law + source-anchor wiring), suite
1082/0, MUTATION-CAUGHT both ways (kSelDeviceIconDy 0x3a->0x50 -> 4 failures;
disabling the leg -> the wiring pin fails). NAMED RESIDUES, NOT CLOSED: the
0x2fb38 flag bit 0x40 is never tested anywhere in the function (census
0x80/0x10/0x1/0x4/0x8/2/0x20) so the placement law borrows the tSTYLEBLOCK
calibration of the same legs at flags 0x2; and the CLIP — the leg is bracketed
by 0x55208 (set) / 0x55240 (restore), where 0x55208 loads two words [eax+0x3006]
/[eax+0x300a] and calls 0x5b732, asserting via 0x2a428 (file 0x4ab line 0x2cf0)
if the intersection is empty, but WHICH rect it installs is not derived (the
caller's arg registers at 0x4e940 are untraced) — so the port clipping the icon
and name to the BOX is a conservative reading, not a measured law; it is
observationally identical for all 76 gizmos.shp records (max bbox 70x52 at
record 20, L=-34 T=-36, lands 361..430 x 29..80 inside the box). B3 CLOSED
2026-12-21 (see the B3 block above).
B1 THE MEASURED LAW (docs/re/_wip_tP9SHIPB1.md W1-W6): a fresh ship record is seeded class 0 "Small" —
TRIGGER the design-window open msg 0x34 0x3b8c8/0x3b80d (predicate
[ebp-0x1c]==0 no bound record) or the order path 0x3f84b -> PREDICATE the
allocator 0x24918 free-slot scan (zeroes edx at 0x24965/0x24985) -> RESOLVER
0x4904c -> 0x49534 0x4953a `mov [rec+0xaa],dl` class:=0 + cap_table[0]=5
(0x49556) + the class-NAME copy 0x4956f..0x4958b RUNS (name byte zeroed by
0x4929c fails the player-skip) stamping "Small"; PRESENTATION witness: the
user's own screenshot reads 'Chamachies "Small"' with the five class-0 cell
diamonds (_wip_t631SHIPBUILD2 F1). The AI tier-mask chooser 0x40358 (sole
caller 0x3f86d inside the AI builder 0x3f758; class = highest tier whose
byte3 mask ds:0x747d6/0x74d1c/0x750a0 bit 1<<owner is set, walk-down floor
1) explains the C3 AI distribution and has NO port surface (the port AI never
queues Ship). The tORBITCELLC C2 zero-class census measures OUTCOMES (every
corpus ship was HULL-cycled); the seed law and the census are consistent
(R3's "unwitnessed class 0" is exactly the fresh untouched design). PORT:
orderProject seeds pendingHullClass = 0 (campaign.cpp, was 3 — the C3 outcome
MODE was never the seed); the design screen/grid/name follow the field
(designNameView kHullClassNames[0]="Small", kCap[0]=5 grid); pins
test_pendinghull_t631shipinprog P1/re-order + test_projbox_tprojeta rec==0
updated, buildpaint truncation pin re-targeted to class 1 (70|70 made every
quotient exact); MUTATION-CAUGHT (seed back to 3 -> 3 tests fail, restored
1080/0). B3 CLOSED 2026-12-21 (see the B3 block above).

P9-SAVETITLE (save from title screen must work when a game is in progress) —
CLOSED 2026-12-21 (tP9-SAVETITLE, port-side). The eject leg hands the live
Campaign to runTitleScreen (main.cpp arms liveForTitle ONLY after the eject
break — mutation-pinned); a title SAVE pick writes the slot through the
existing writeCampaignSave writer (witnessed 01.sav, CSAV magic, day = live
turn) and resumes the campaign ("goes to the Galactic Display", help
savescr). A COLD title (no game entered) lists the real .sav files like the
load screen but refuses a pick with the named reason and writes NOTHING —
the cold-title list law is an ANALOGY from the load screen, NAMED as such;
the vendor cold-title screen was never witnessed, that cell stays UNKNOWN.
Witness: scripts/tP9SAVETITLE_witness.sh ALL LEGS PASS (cold refusal + no
write, chrome pixels, live write + resume). P9-SAVECHROME CLOSED 2026-12-21
same task: runLoadScreen paints the MEASURED chrome both modes (mode band
LOADSCREEN rect (7,7)-(632,37): save red pal115 (142,0,0), load green pal16
(0,85,40); body navy pal242 (12,32,48); map Markov margins; rows pitch 86
h 68 cap 5 — docs/re/_wip_tP9SAVETITLE.md W5-W8, pixel-witnessed LEG1b).
The "mineral-frame" premise was REFUTED earlier (tTITLE_w W4/W6): no
SHAPEFRAME art on this screen. P9-MUSICCYCLE (original cycled songs in-game; port plays theme00
only — audio.h:77 playMusic()=playTune(0), the sole in-game music call; the
ui.cpp:8180 cue table is movie-only) — CLOSED AT MEASUREMENT + PORTED
tP9-MUSICCYCLE-PORT 2026-12-21 (see the STATUS AFTER tP9-MUSICCYCLE-PORT block
below for the full evidence + the mod-5 FORM correction; the cycle ships with
pins test_musiccycle_tp9musicport.cpp, 5/5 mutants killed). INVESTIGATED
2026-12-21 TWICE
(tP9-MUSICCYCLE then tP9MUSICCYCLE-2). >>> THE SECOND PASS REFUTES THE CORE
CLAIM OF THE FIRST: read docs/re/audio.md S8 and _wip_tP9MUSICCYCLE.md F9-F12
before this paragraph. The paragraph below is kept for the record; its
"PROVABLY NOT WHAT CHANGED THE TUNE" and its "OPEN SEAM" are both VOID — they
came from mapping a restored-image immediate (0x89604) through the DS law when
r1_restore_sites.py had already rewritten it into payload-offset notation
(0x89604 == DS 0x6a54, the pump's own last-tune word). The pump IS the writer:
DS 0x6a54 has exactly one store in the whole runtime code image (0x54c81, right
after the pump's play call 0x54c7c) and equals the current tune in 1184/1304
saves, the 120 exceptions being exactly the state-13 saves the pump's own gate
excludes. TRIGGER is therefore ATTRIBUTED (the main-loop pump, not a player
input). The row stays OPEN anyway: the re-arm edge (who stores obj+0x227 = 0 in
play) is unwitnessed at a 10 s sample rate, and the mod-5 ORDER law is
static-cited only. See the status block at the end of this row.
HONEST NEGATIVE [SUPERSEDED IN PART — see above], nothing closed: the cycling is REAL AND MEASURED (six distinct
tunes in saves — theme00 584, theme01 72, theme02 149, theme03 302, theme04 802,
race11 120; live ring moved 4->3->2 in ~30 s), the vendor's tune-advance pump IS
found and fully mapped (FUN_00054650's music block 0x54ba8..0x54c88: predicates
obj+0x223==-1 / obj+0x22b==0 / obj+0x227==0 / state id not in {6,7,13}; order
law candidate = ([0xa2044]tick + [0x484ec]mouseX)/5 mod 5 over pool indices
0..4 = theme00..theme04, with a no-immediate-repeat fallback), AND IT IS
PROVABLY NOT WHAT CHANGED THE TUNE — its own last-tune word WORD[DS 0x89604]
(sole writer 0x54c82) reads 0 in 1304/1304 saves while 1216 saves hold a
non-zero tune, its request leg is inert in 1304/1304 ([DS 0x6a56]==0 and
guard[0]==0; note the pump reads [0x6a52]>>16 = the word at 0x6a56), and NO
song-end detector exists anywhere (all six callers of the stop helper 0x4f9bc
are subtitle/movie teardowns or the pump's own legs). TRIGGER: UNKNOWN — the
writers of the current-tune field WORD[obj+0x6fc] are only 0x4f9ab (inside the
play helper FUN_0004f86c) and 0x4fa33 (dead fn, zero callers); of FUN_0004f86c's
six callers none is yet tied to a witnessed input edge, and the race-theme
window handlers' table law (BYTE[DS:0x12e17+idx*494]+8) does not match the
captured table bytes (27/28 vs the observed 19). OPEN SEAM: WORD[DS 0x6a54]
mirrors the current tune in 1240/1304 saves yet has NO absolute-address store
anywhere in the image (byte pattern occurs exactly once, the pump's own read at
0x54c1e) — the writer was inferred to be base-relative or a block copy. That
inference is REFUTED by tP9MUSICCYCLE-2 below (the other references exist in
payload-offset notation 0x89604; the pump at 0x54c81 is the sole writer). Per the
EVIDENCE-ROLE LAW (D46) the port KEEPS playMusic()=playTune(0) (theme00 = the
measured fresh-game tune, 584 saves); no code shipped this iteration. The
ledger row's "0x4f9bc mute word" label is CORRECTED: 0x4f9bc is the STOP-TUNE
function, and obj+0x227 == -1 is the pollable "tune open" flag.

STATUS AFTER tP9MUSICCYCLE-2 (2026-12-21, same day; docs/re/audio.md S8,
derivation _wip_tP9MUSICCYCLE.md F9-F12, witnesses
scripts/tP9MUSIC2_runtime_disasm.py / _writer_census.py / _census_fixed.py /
_rearm_census.py — all decode data immediates from the SAVE's runtime code
bytes, which is notation-free):
  ATTRIBUTED (measured): the pump FUN_00054650's music block is the writer of
    the in-game tune. TRIGGER = the main-loop pump itself (unconditional call
    from 0x217b3), NOT a player input. Its store 0x54c81 to DS 0x6a54 is the
    ONLY store to that word in the runtime code image (absolute + base-relative
    sweep), and DS 0x6a54 == the current tune WORD[obj+0x6fc] in 1184/1304
    saves; the 120 exceptions are exactly the state-13 race11 saves, which the
    pump's own state gate 0x54bd0 excludes.
  ATTRIBUTED (measured): the state-13 race-theme tune is handler 0x26f60,
    120/120 — its index byte is DS 0x6775 (runtime 0x248775), not the DS
    0x89325 the first pass read off the restored image; BYTE[DS 0x12e17 +
    2*494]+8 == 19 == race11.raw. Handlers 0x2b414/0x2bee0 (index DS 0x7458e ==
    0 everywhere, law would ask for tune 27, zero saves hold 27) never fired;
    handler 0x5a85b is unreachable in captured play (zero static AND zero
    runtime pointers to its 0x5a6df..0x5a8c0 cluster).
  STILL OPEN — the re-arm edge: who stores obj+0x227 = 0 during in-game play.
    Static chain complete (pump 0x54cea -> stream service 0x4fa54, whose guards
    obj+0x22b==-1 and obj+0x20b==0 both measured NON-exiting in 1304/1304 ->
    zero-length read 0x4faee -> stop 0x4f9bc at 0x4fafd -> 0x4f9d2 stores
    obj+0x227 = 0 -> pump gate 0x54bc3 re-arms), but a 10 s save-ring sampler
    cannot witness a stop that lasts one pump pass (~33 ms at the measured
    29.25 passes/s): all 20 live saves read obj+0x227 == -1 on BOTH sides of a
    real 3->2 tune change. Candidate writer set is CLOSED (0x4f9d2 inside the
    stop helper; 0x4ee65 audio-object reset reachable only from 0x4ee05; the
    stop helper's six callers — no other rel32 caller or runtime pointer exists).
    WITNESS NEEDED: BPLM write-watchpoint on guest-linear 0x248a54 (pump
    last-tune = the play witness) and DS 0x7885f/linear 0x2ba85f (obj+0x227) in
    one short live session; the same session settles the ORDER LAW, which is
    static-cited only (mod-5 evaluated at save time matches 33/83 transitions —
    expected, tick/mouseX are sampled long after the play, not evidence
    against).
  PORT: UNCHANGED, playMusic() = playTune(0). Per D46 the re-arm edge is the
    trigger for a cycle; without a witnessed cadence, shipping mod-5 rotation
    would invent timing the vendor was never observed exhibiting.
  HARNESS DEFECT FILED (docs/BLOCKED.md, pitfall tNOTATION-1): any census that
    maps a restored-image immediate >= 0x82bb0 through linear = 0x242000 + a is
    wrong by 0x82bb0 and silently reads BSS zero. Signature: "field is 0 in N/N
    saves AND no absolute writer exists" — both halves are one bug. Suspect
    scripts named in _wip_tP9MUSICCYCLE.md F12 need re-checking against it.

STATUS AFTER tP9-MUSICCYCLE-3 (2026-12-21, same day; debugger witness run
work/r1/tP9M3-20261221-172031, instrument scripts/tP9M3_music_session.py,
derivation docs/re/_wip_tP9MUSICCYCLE3.md, law docs/re/audio.md S9) — BOTH
OPEN ITEMS CLOSED AT MEASUREMENT:
  (a) RE-ARM TRIGGER WITNESSED 4x (code BP at 0x4f9d2, the only in-play writer
    of obj+0x227): at all four stops (ticks 36872/51295/66648/81072)
    [esp+0x14] = 0x20ef52 = P0+0x4fb02 -> the call at 0x4fafd, THE STREAM-
    SERVICE EOF LEG (read 0x20b44 returns 0 -> close 0x20a7c -> stop helper
    0x4f9bc); obj+0x227 == -1 immediately before every store. The other five
    legal callers of 0x4f9bc never fired in idle campaign play. D46 chain
    complete: TRIGGER read()==0 edge 0x4faee -> PREDICATE pump gate 0x54bc3 ->
    RESOLVER 0x4f9d2 + pump auto-pick 0x54c7c/0x54c81. NO player input.
  (b) CADENCE LAW MEASURED 4/4 at the play edge (BP at 0x54c7c, edx = chosen
    tune BEFORE the 0x54c81 store): played == (tick+mouseX)/5 mod 5 whenever
    != last (4/4: 0->4, 4->3, 3->4, 4->3 with mouseX parked 320 = 0 mod 5);
    each play 1-2 ticks after its re-arm — EOF->re-arm->pick->play witnessed
    end-to-end. HONEST RESIDUE: the (last+1) mod 5 repeat branch was NOT
    directly witnessed (0/4 collisions at parked mouseX); it stays static-cited
    (0x54c67..0x54c72). Period = tune length (~14400 ticks ~ 150 s at the
    scratch tick rate), not a timer. Ring notes in the witness run show tune
    0->4->3->4 with zero player input.
  PORT STATUS: the D46 blocker is REMOVED — a TRIGGER->PREDICATE chain now
    terminates in the resolver. The remaining work is the PORT ITSELF
    (EOF-triggered mod-5 cycling in rewrite/src/ui/audio.{h,cpp} replacing
    playMusic()=playTune(0), with a pinned test). That is a code task, not an
    evidence gap; the row stays OPEN for the port and closes when it ships.
  STATUS AFTER tP9-MUSICCYCLE-PORT (2026-12-21; docs/re/audio.md S10, port
  trail docs/re/_wip_tP9MUSICPORT.md F0-F6, instrument
  scripts/tP9MUSICPORT_decode.py) — CLOSED AT MEASUREMENT, PORT SHIPPED.
  FORM CORRECTION FIRST: the "(tick+mouseX)/5 mod 5" phrasing above is a
  MIS-TRANSCRIPTION of the instruction pair 0x54c56 xor edx,edx / 0x54c58 div
  ecx — x86 div leaves the QUOTIENT in eax (dead, overwritten at 0x54c5a) and
  the REMAINDER in edx, and 0x54c60 mov esi,edx takes the remainder: THE LAW IS
  (tick + mouseX) MOD 5 (re-decoded from the save's runtime bytes per
  tNOTATION-1; mod-5 predicts 4/4 banked witnesses, /5-then-mod-5 predicts
  3/4 — misses tick 51298/mouseX 320/last 4 -> played 3). THE PORT:
  trackNames() is index-aligned to the vendor TUNEID space {theme00..04,
  victory, intro00, intro01} (t440 zero-based table; the intro cue table now
  uses the vendor's own ids 6/7); musicCyclePick(tick,mouseX,last) implements
  the mod-5 law + the static repeat branch (last+1)%5; beginCampaignMusic() is
  the entry edge (re-issues the current tune as a SINGLE play — SDL2_mixer
  cannot de-loop a playing tune; one audible restart at the boundary, NAMED
  RESIDUE — because the witness shows theme00 ran UNBROKEN across the
  title->campaign transition and EOFed at its full 371.5 s at tick 36872;
  S10.2 measures the vendor plays a tune ONCE: re-arm intervals == tune byte
  length at 22050 B/s on two tunes, 98.3+-0.1 ticks/s both); pumpMusicCycle
  mirrors the vendor block order (pick 0x54ba8 before service 0x54cbb; EOF ==
  !Mix_PlayingMusic() after a loops-0 play, verified vs SDL2_mixer 2.8.1 under
  the dummy driver); the campaign pump calls it every pass with
  SDL_GetTicks()*98/1000 + SDL_GetMouseState x. playMusic()=playTune(0) is
  GONE; the title screen keeps looping theme00 (S6.6 unchanged). NAMED
  RESIDUES: the pick chain's other two arms (request==-1 -> tune 0, and
  guard!=0 -> replay last, S10.1 — measured inert in 120/120 saves), the
  repeat branch (static-cited, 0/4 witnesses), the vendor's state 6/7/13 pick
  suppression (0x54bd0/0x54bdc/0x54be2/0x54bee, screens unmapped in the port),
  and the tick-scale phase (only the pick's phase depends on it). PINS
  test_musiccycle_tp9musicport.cpp (the 4 banked witnesses; mouseX-sensitivity
  pins that FAIL under the /5 mis-transcription; repeat branch incl the 4->0
  wrap; never-repeat/domain sweep; headless state machine; campaign-entry law)
  — 5/5 mutants killed (quotient-not-remainder, repeat->cand, modulus 4,
  service-never-arms, begin-arms-while-playing). audio_music_tune_table_law +
  audio_tuneid_zero_based_t440 + audio_tune_switch_law UPDATED to the 8-entry
  table (index i == vendor TUNEID i, checked against music.txt line-by-line).
  The title-screen Save-button row P9-SAVETITLE and P9-RSHOVERETA are separate
  rows and stay as they were.

PRIORITY for follow-up iterations (the ruling's own grouping): 1) P9-SYSWITE
+ P9-SHIPGONE; 2) P9-EVQ-REPLAY + P9-POPUPCHROME; 3) P9-SHOPART (with
tSHIPLIST-CAP3) ; 4) P9-SHIPBUILD B1-B3; 5) P9-SAVETITLE/SAVECHROME +
P9-MUSICCYCLE + P9-RSHOVERETA.


## OQ-DATA-COB-OPTIONAL — are the .cob archives required to launch? — CLOSED AT MEASUREMENT 2026-12-21 tDATA-COB-OPTIONAL (queue row Q11; USER-RULING/PORT-SIDE, law docs/re/_wip_tDATACOB1.md)

MEASURED ANSWER: NO — `extracted/ascend00` alone is a complete data dir, and
the port now says so. Census (docs/re/_wip_tDATACOB1.md F1, grep CobArchive
over rewrite/src, 2026-12-21): the ONLY reader of the containers outside
`formats/cob.*` is `main.cpp` `loadGameData`, whose `GameData::archives` is
consumed by the boot report line alone (`archives: N n0 n1 n2  (.bin tables
parsed: N)`); every play-time reader opens `dataRoot/extracted/...`
(buildCampaign restree/planitem/gizmos/starstat/names/help+raceNN.dip;
title.cpp/ui.cpp ascend01+ascend02 shape libs; audio.cpp soundfx.txt +
.voc/.raw; shipdesign.h kDrydockLibDir = "extracted/ascend02/data"). The 7
`.bin` members the boot cross-check parses live ONLY in ascend02.cob
(`python3 scripts/cob.py list`: battle 50032, beginnew 18424, galactic 24688,
planet 83128, ship 52072, species 28768, tutintro 9232; ascend00/ascend01 hold
zero .bin members) — so the cross-check is an ascend02-side container check and
is worth keeping WHEN the container is there, which it still is.

PORT (USER-RULING role, same class as D47 tLAUNCH-0ARGS; no vendor claim):
`dataRootUsable` = `extracted/ascend00` is a directory, nothing else
(launchpaths.cpp); new `dataArchiveDir()` reports the container dir (root, or
`game/`, any of ascend00/01/02.cob) or "" — reported, never required; the
refusal text names `extracted/ascend00` ONLY (the old text blamed
"ascend00.cob" too, sending users to unpack archives they already had);
`loadGameData` records a missing OR unparseable container in
`GameData::skipped` and returns ok (boot prints
`archives: SKIPPED n of 3 (.cob containers are optional ...)` + one `skipped
<name>: <reason>` line each, then the usual count line); the launch line gained
`archives <dir>|none (optional, cross-check skipped)`. THE DEGRADE IS NOT
SYMMETRIC: containers with no `extracted/ascend00` are still refused — a
container is not a substitute for the tables.

WITNESS (scripts/tDATACOB1_witness.sh, PASS 2026-12-21, real binary under
Xvfb, scratch dir holding ONLY copied extracted/ascend00+01+02 — no container,
no game/): launch line `archives none (optional, cross-check skipped)`, then
`archives: SKIPPED 3 of 3` naming all three, `archives: 0  (.bin tables
parsed: 0)`, `ui window 640x480`, `ui title art ok`, exit 0, ZERO "data load
FAILED". Leg d: same dir + ascend02.cob only -> `archives <dir>`, `SKIPPED 2 of
3`, `archives: 1 89`, `(.bin tables parsed: 7)` — the cross-check still runs
when a container is present. Leg e (control): `--data <dir with ascend00.cob
and no extracted/>` exits non-zero with "no game data found ... Expected a
directory holding extracted/ascend00 (the .cob archives are OPTIONAL ...)" and
no archive blame. Gate stage 4b-2 keeps it: an extracted-only tree (symlinked)
boots AND PLAYS (`--ui --resume --campaign 3 --autoplay` -> `ui ok: turn 3`)
with the skip warning present, and the container-only dir is still refused.
PINS test_launchpaths_tdatacob1.cpp x4 (extracted-only usable + archives
empty; container dir reported, ascend02-only counts, --data override carries
the field; containers alone refused with the extracted-only reason; precedence
and saves law unchanged) + test_launchpaths_tlaunch0args.cpp INVERTED at its
old "extracted/ present but the .cob pair missing is ALSO unusable" pin (that
premise is what this task refutes). SUITE 1096/0; gate GATE_EXIT=0 (full run,
4b's own `(.bin tables parsed: 7)` unchanged on the full-data tree). MUTATION
CHECK: restoring the old conjunctive usability rule -> 10 unit failures;
silencing the skip warning -> the witness fails at leg (b). NO OPEN RESIDUE:
tSETUP-SCRIPT (the one-command unpacker) stays a separate queue row.

## OQ-SETUP-SCRIPT — one-command importer for user-supplied game data — CLOSED AT MEASUREMENT 2026-12-21 tSETUP-SCRIPT (queue row Q12; user-ruling tooling, law docs/re/_wip_tSETUPSCRIPT.md)

MEASURED ANSWER: `scripts/setup_data.sh` now produces a launch-ready data dir
from a user's own Ascendancy folder, and the REAL binary boots from what it
produces with ZERO switches. Witness `scripts/tSETUPSCRIPT_witness.sh` PASS
2026-12-21 against a scratch copy of the vendor dir: produced tree counts
54/328/89 exact; source folder byte-unchanged before/after (md5 manifest,
decoy file intact); produced tree holds `extracted/` ONLY (zero `.cob` copied,
no `game/` subtree, nested member `ascend02/data/intro65a.flc` present); a
zero-arg launch with cwd = produced dir prints `launch: data
/tmp/tsetupscript/launch/data ... archives none (optional, cross-check
skipped)` and reaches `ui title art ok` with zero `data load FAILED` (the D47
launch-dir rule picks it; the destination-layout sufficiency itself is
tDATA-COB-OPTIONAL's measured result, docs/re/_wip_tDATACOB1.md F1 — this row's
new proof is the SCRIPT producing that layout); re-run idempotent
(byte-identical tree, no staging leftovers); refusals measured: no-archive
source names `ascend00.cob not found` and writes nothing, target==source and
target-inside-source refuse before any write, non-interactive-with-no-source
fails fast (no hang on the prompt); DOS install-tree shape (archives under
`SRC/game/`) found and left untouched; the interactive prompt path itself was
run under a pty and accepted a typed path (54/328/89).

TOOLING (no rewrite/src change, no vendor claim): source = arg, else
`$ASCENDANCY_DATA`, else prompt; extraction reuses `scripts/cob.py extract`
(no new decoder); staging-dir + count-verify-then-swap so a failed run cannot
leave a half-written tree; gate stage 4b-3 guards the importer contract
(counts + no copied container; source-untouched is the gate-wide P0 checksum
of `game/`, produced-tree bootability is gate 4b-2). README §Supply your own
data now leads with the one command. NO OPEN RESIDUE.

## tP9-Q10-FLEETLIST (2026-12-22) — fleet-list capture wish LANDED at
## measurement; no ledger row closes (fleet surface has no OQ row — honest
## negative, same as tFLEETMAP). Full evidence docs/re/_wip_tP9Q10.md.
## Witnessed live (dbg rig, run work/r1/tP9Q10-20261222-082202, turn-1086
## ring, cold-leg BP protocol): msg-8 hover POST 0x56cda->STATSHIPLST; msg 4
## (clickdn) and msg 5 (click3) and msg 0xc (shift+left) all ENTER the
## STATSHIPLST handler 0x32664 (edx=msg, eax=win rec, runtime rect
## +08=7/+0c=46/+10=632/+14=472 = windows.txt EXACT); NEW msg 0x0e posted to
## STATSHIPLST during shift+left (first sighting). LIVE READ ds:0x9f100
## (linear 0x2E1100, one-shot MEMDUMPBIN at every stop): 0x00000000 through
## hover/left/right windows, 0xFFFFFFFF from the first shift+left stop on —
## THE SELECTOR HAS A LIVE (NON-STATIC) WRITER; t316's "zero writers in the
## image" holds statically (byte-exact disp32 census: refs only 0x33358 read
## + 0x415f data) but the value is DYNAMIC — the 0x1c02 leg is NOT dead code.
## CHAIN BREAK (static, capstone full-image): msgs 4/5/0xc can NEVER reach
## the 0x33356 selector — dispatch 0x32664 routes 4|5->0x32730, 0xc->same
## in-rect branch that calls 0x336b4, and 0x33320 is reached ONLY via 0x32771
## (in-rect msgs outside {1,4,5,6,7,8,9} and <0x191). Additionally the button
## msgs arrive at 0x32664 with Y-word ecx=1 CONSTANT (dispatcher 0x56c60
## loads ebx/ecx from the input pump stack) so in-rect rejects them at
## 0x32742 (1 < 46) — the pump's Y-build (loop head 0x56ba3) is named
## residue. REFUTED: "row click reaches 0x33356" (flowmap-fleetlist F5
## premise); REFUTED: "0x1c02 leg is dead code". OPEN (capture wish refined):
## (a) writer of ds:0x9f100 — dosbox WRITES bp on 0x2e1100 + shift-click;
## (b) pump Y=1 origin 0x56ba3; (c) which msg id rides 0x32771 in real play
## (0xa..0xbb candidates). Instrument scripts/tP9Q10_session.py (reusable:
## legs p4c/p5/lst/emit/sel/post, one-shot selector dump at EVERY stop).


## P10-LOAD (playtest-10 General-2: "When I load a save, it should go to the galaxy screen. In this build, it drops back to the title screen, and I can't actually access the saved game. When I click return to current game ... it returns to a different game that's at day 0 ... no species selected") — CLOSED 2026-12-24 tP10-LOAD (port-side; law docs/re/_wip_tP10LOAD.md F1-F7)

MEASURED DEFECT (source-level, @0ddc70ae): the title Load screen's accepted
pick discarded its result (title.cpp computed the slot path then fell through
to the title loop), and cold RESUME ("Return to Current Game") always booted
a FRESH scenario (main.cpp entered the campaign constructor unconditionally —
the day-0/no-species symptom; playerSpecies -1 = human default). FIX: title
Load pick + mid-game Alt-L pick + cold RESUME all route through
loadCampaignSaveWithTablesFor (the existing pinned restore machinery, same
writer/reader as tP9-SAVETITLE); main.cpp loop restores before the campaign
entry; a loadDir validator rejects non-CSAV slots at the pick (named refuse,
nothing loaded). E2E WITNESS scripts/tP10LOAD_witness.sh PASS (xvfb+xsend,
real binary): load pick at title -> "load restore ... turn 1" enters the
campaign at the SAVED turn (not day 0); cold restart RESUME -> "ui title
resume restore" enters the saved game. Pins test_loadentry_tp10load.cpp
(round-trip campaignStateEqual, newest-loadable pick law, foreign-slot
refuse, title-branch shape) suite 1115/0. HONEST NEGATIVES: the vendor
load-screen row-click TRIGGER is still unmapped (D46: this wires the EFFECT
of an affordance that already existed on the port's own screen — no new
affordance, no vendor-behaviour claim); the day-0/no-species symptom is
closed only insofar as a cold RESUME with a save on disk now restores it — a
truly fresh machine with zero saves still shows the fresh scenario (correct);
vendor .SAV import stays out of scope (REFUTED route).

## P10-PLANET-ESCAPE (playtest-10: "Escape inside a square popup dumps the whole planet screen to the system screen") — CLOSED AT MEASUREMENT + PORTED 2026-12-24 tP10-PLANET-ESCAPE (law docs/re/_wip_tP10PLANETESC.md F1..F11)
VENDOR LAW, TRIGGER->PREDICATE->EFFECT fully cited: the hotkey ESC arm
0x54e96 GATES STATE 17 OUT OF THE SCREEN POP (`cmp [core+0x4226]>>16, 0x11 /
mov eax,-1 / jmp epilogue` — raw 0x54ead b8 ff ff ff ff e9 61 01 00 00, a
DIFFERENT epilogue from the pop leg's 0x54ec3 `xor eax,eax`), so the pump's
consume test 0x54956 falls through and ESC reaches the state's windows as
msg 3; PLANETALLOC's key tree 0x3aea0 (dispatches on the SAVED scan code
[ebp-0x1c]) arm scan==1 = ESC arm 0x3ad05: hides PLANLIST ([w+0x35], msg 2
targeted post 0x56ca4 at 0x3ad0e..0x3ad21), ELSE hides PLSQUARE (0x3ad32..
0x3ad42, the same teardown the popup OK button drives — t631-PRODBOXPOPUP),
ELSE queues msg 3 with the scan code ZEROED (0x3ad4c, xor ecx,ecx 0x3ad56)
whose queue-runner case-3 arm 0x55fcb contains NO pop call — ESC ON AN IDLE
PLANET SCREEN DOES NOTHING. Escape NEVER leaves state 17; the keyboard has NO
exit from the planet screen at all (no set-state call anywhere in handler
0x3aa0a..0x3c200; exits are mouse affordances only). The old _wip_t410 "Esc
17->16 [verified]" claim described the PORT's default, not the vendor (F9).
PORT: doEscape gains three state-17 arms in the measured precedence (close
project list / dismiss square popup / inert), no stack escape, no screen
assignment (rewrite/src/ui/ui.cpp); pins test_planetescape_tp10.cpp x4
(source-scan pattern of test_toTitle_tESC1.cpp; list-before-popup ORDER
pinned to 0x3ad0c's test order); suite 1124/0; LIVE WITNESS
scripts/tP10PLANETESC_witness.sh VERDICT PASS 4/4 legs (open list -> ESC
closes list, open popup -> ESC closes popup, idle -> inert; ZERO "ui screen "
transitions across all three ESC presses; screenshots /tmp/tp10_esc_shots,
every after-esc shot byte-identical in size to the planet-view baseline).
**AMENDED + PARTLY REFUTED 2026-12-25 tP10-ESCPLANET (user game-breaker: "now
I can't exit the planet screen at all") — the IDLE leg of the law above is
WRONG and the port is FIXED; legs 1/2 (list, popup) STAND (docs/re/
_wip_tP10PLANETESC.md F12..F14).** THE ERROR: F10 read the queue runner's
dispatch table (`0x55e86 jmp dword cs:[eax*4+0x215220]`, cmp dx,8 -> 9 cases)
ONE SLOT too far right (base 0x55dd4), reading case 4 (0x55fcb, a
message-string builder with no pop) as case 3. THE TRUTH (save-runtime bytes,
arbitrated by scripts/tP10ESCPLANET_table.py: the correct base 0x55dd0 =
disp32 - P0 puts ALL NINE entries on instruction boundaries of a linear walk
of 0x55df0..0x56380, 9/9; the wrong base 4/9 with its 9th entry outside the
code span): REAL case 3 = 0x55ead = `mov edx,-1 / mov eax,ebp / call 0x57020`
— the SAME screen pop the hotkey arm 0x54ebe runs for every non-17 state,
UNGUARDED. So the state-17 hotkey gate DEFERS the pop one pump step (windows
get the key first: list/popup close wins, legs 1/2 jmp out WITHOUT queueing)
and the nothing-open leg 0x3ad4c QUEUES msg type 3, which the runner turns
into the pop. Queue type 3 is the generic deferred screen-pop request —
0x35715/0x36bbf/0x52045 post it identically and the arm reads none of the
record params (the zeroed scan code is an unused parameter). The old t410
"Esc 17->16" note is VINDICATED (F9's retraction of it was wrong). PORT:
doEscape's idle planet arm now pops one guarded level (`if (stack.escape())
{ screen = stack.top(); }`, the guard mirroring the pop's own depth-0 no-op
0x5702f); pins rewritten (inert line ABSENT, guarded single pop, one-level
ScreenStack behaviour, list<popup<pop order), mutation 4/4 KILLED
(scripts/tP10ESCPLANET_mutate.py), suite 1139/0; LIVE WITNESS re-run PASS 4/4
with L4 = "ui screen Planet Display -> Planets (esc)" and the inert line gone.
GENERAL LAWS BANKED: (1) a jump-table disp32 converts as payload = guest - P0,
NOT - P0-H (tNOTATION-1's off-by-H class reaching table TARGETS), and any
"no X anywhere" claim over a dispatch table must carry boundary-arbitration
evidence; (2) scripts/tP10SYSROW_decode.py's guest_to_file is wrong for tables
whose disp already carries P0 — arbitrate by instruction boundaries, always.

## OQ-P10-SYSROW — system-view planet-row press -> planet screen (playtest-10
## note 4: "I'm unable to double-click other planets in the system and view
## them") — CLOSED AT MEASUREMENT + PORTED tP10-SYSROW-DCLICK-B 2026-12-25
## (TRIGGER+PREDICATE CLOSED tP10-SYSROW-DCLICK-A; RESOLVER IDENTIFIED
## tP10-SYSROW-CONSUMER clause (6); LIVE TRIGGER WITNESS L1/L2 BOTH BRANCHES
## tP10-SYSROW-WITNESS clause (7); PORT clause (8) below — rewrite/src sites
## statuslist.{h,cpp} + ui.cpp, pins test_starclick_tstarclick.cpp, live
## witness scripts/tSTARCLICK_witness.sh PASS). Law:
## docs/re/_wip_tP10SYSROW.md F0-F19 (F10/F11 SUPERSEDED by F13/F15 — read
## those).
WHAT CLOSED (all measured from save 49.sav runtime code bytes, instruments
scripts/tP10SYSROW2_lin.py + tP10SYSROW2_xref.py + tP10SYSROW2_dispx.py):
(1) SURFACE IDENTITY CORRECTED — the system-view planet list is STATPLANLST
(TYPE 10, PARENT STATUSWND, STATE `1 10`, rect 7,46-632,472,
work/r1/game/windows.txt:1034), NOT BatListWnd. BatControlWnd/BatListWnd/
BatModeWnd are the STATE `1 16` BATTLE-MAP family (t332 clause (2): never
active in captured campaign play), so every t306..t339 conclusion about the
"planet row" chain was about the battle map, not this surface.
(2) WINDOW-RECORD CLASS LAW: [rec+0xa7] IS the class-table pointer (read
directly from the save, no bias). Measured 6 records in 49.sav (magic
0x12345678 at rec+0, slot id at rec+0x41): STATUSWND 0xfd9fbc slot 54 -> table
0x247fc0 (msg fn 0x51834); STATPLANLST 0xfda074 slot 55 -> 0x247c70 (msg fn
0x32664); STATSHIPLST slot 96, PLANLIST slot 82, BatListWnd slot 62 -> ALL the
same 0x247c70; BatControlWnd slot 61 -> 0x247850 (msg fn 0x156d4). The class
table is installed by `mov dword [reg+0xa7], imm32` at ctor time (59 sites;
0x324e0/0x32513 -> 0x247c70). CORRECTS t339 clause (3) for this corpus: window
records ARE resident in playcap/save/49.sav (t339's "absent" holds only for the
t299-leg corpus).
(3) POST ABI, WHICH INVALIDATES A PRIOR NEGATIVE: fn 0x56ca4 takes the MESSAGE
ID IN EBX and the param in ECX/stack (0x56ca8 mov edi,ebx / 0x56caa mov ebx,ecx
/ 0x56cda call [esi+8]); EDX carries only the target slot id. Therefore
REFUTED-ROUTES t321 clause (2) ("MSG-0x50 HAS NO SENDER OUTSIDE fn 0x1aef8 —
whole-image `mov edx,0x50` census") censused the WRONG REGISTER and is not a
negative about posts. A correct-register census (mov ebx,0x50/0x51 across
0x14bb0..0x82bb0) finds 9 sites, 0x16147/0x161b8/0x51a9a/0x51ad1/0x5200f being
the window-posting ones.
(4) TRIGGER -> PREDICATE (portable half): STATPLANLST row press -> class msg fn
0x32664 in-rect test 0x32730..0x3274e -> fn 0x33320 -> fn 0x56ca4 posts msg
0x1c01, param = hover row, to slot [w+0x63] = 54 = STATUSWND. STATUSWND's
handler fn 0x51834 dispatches msg 0x1c01 to 0x51a67 (msg 4/0xc fall through to
fn 0x336b4 at 0x51873); the child is bound BY NAME at 0x5188d via fn 0x56d1c
("STATPLANLST", string verified at member 0x244abe, assert 0x1cb @0x518a6).
Arm 0x51a67: rowrec = fn 0x32fa4(list, param); PREDICATE `cmp dword [DS
0x484ec], 0x96` at 0x51a78; TAKEN -> DAT 0x43508 = rowrec + post msg 0x11
(0x51a8e/0x51a9a); NOT TAKEN -> DAT 0x43504 = star table DS 0x13bc5 +
(rowrec[+0xa]>>16)*96 + post msg 0x10 (0x51ac9/0x51ad1); tail 0x51ad6 mirrors
[STATPLANLST+0x8cd] into [STATUSWND+0xaf]. DAT_43504 therefore has a
CAMPAIGN-REACHABLE writer (0x51ac9) that the t306..t322 hunt never credited —
its writer census is now 0x28ec2, 0x28ef6, 0x36b01, 0x51ac9, 0x52003, 0x55c52,
0x55d35.
(5) "DOUBLE-CLICK" IS NOT A CLICK COUNT: no tick/timer compare exists in fn
0x32664, fn 0x33320, fn 0x51834 or arm 0x51a67. The two-outcome behaviour is
the 0x51a78 split. WHAT [DS 0x484ec] IS REMAINS UNVERIFIED: it reads (320,240)
= the resolution constant in 20/20 playcap saves (writer 0x2a786/0x2a78f stores
an (x,y) pair with a same-position counter at DS+0x484e8), and the same 150 is
the half-width split the layout code at 0x505cd uses. DO NOT PORT "mouse X >
150" as if it were measured.
(6) RESOLVED STATICALLY tP10-SYSROW-CONSUMER 2026-12-25 (_wip_tP10SYSROW.md
F13/F15) — THE CONSUMER IS THE SCREEN-CHANGE FUNCTION, AND MSG ID == SCREEN ID.
Correction first: the pre-F13 reading of this clause was WRONG in two ways, both
from the off-by-H immediate-annotation trap (scripts/tP10SYSROW2_lin.py's
`; imm->DS` annotation subtracts DS_LIMIT from EVERY immediate, which is wrong
for CODE pointers — a code pointer is P0+code_addr, so it reads 0x88 low).
(a) The boot handlers are 0x5a294 (+0x30ec) and 0x266f8 (+0x30f0), NOT 0x5a20c/
0x26670 (those land mid-body). (b) fn 0x56e10 is NOT a route-table dispatcher
cut off at 0x56ee5 — read whole (0x56e10..0x5701f) it is THE SCREEN CHANGE:
early-out `cmp di,[mgr+0x4228]; je` (already on that screen), leave-handler leg
(index = [mgr+0x4226]>>16, handler +0x30f0), screen-stack push of the outgoing
id (mgr+0x4736/index +0x4758/count +0x4756, wraps at 0x10), then
**0x56f66 `mov word [mgr+0x4228], di` = the screen-change store**, then the
ENTER handler of the NEW id at entry+0x30ec called with eax = the id (0x56fc5->
0x56ff0). Corroboration that the id space is the windows.txt STATE/SCREEN id
space: boot calls fn 0x56e10 with edx=0 (0x21733) = screen 0, whose windows.txt
state-0 top-level windows are INTRO/FRESHGAME/RESUME/LOAD/SAVE/EXITTODOS.
(c) THE ENTER HANDLER fn 0x5a294 IS A SCREEN-ID -> TEMPLATE SWITCH
(`dec eax; cmp ax,0x13; jmp [eax*4+0x219694]`, arms 0x5a2ae..0x5a3eb), each arm
loading a named template through fn 0x1fe20 (get-or-load-by-name over
[obj+0x2ede] stride-0x32 entries via 0x775aa, loader 0x1f95c). MEASURED MAP
(strings DS 0x37f2..0x388e at P0+H+DS, cross-checked against the windows.txt
STATE-id parse): 1->1starmap(COSMOSWnd/STATUS/FLEET/RESEARCH state 1),
3->3cfgnew, 7->7racesel(RACE_1..7), 8->8shipdes(SHIPDESSCREEN), 9->9ENDGAME,
12->12start(STARTGAME), 13->13negot(NEGSCREEN), 16->16battle(BatControlWnd/
BatModeWnd), 20->20res(RESWIN); ids 2/4/10/14/15/18 share 10status.tmp;
ids 5/6/11/17/19 have NO ARM (0x5a3eb returns without loading).
(d) SO THE ANSWER TO THE SEAM: the row press posts {code 1, id 0x11} (planet
branch, [DS 0x484ec] > 150) and {code 1, id 0x10} (star branch), code 1 in the
0x215220 table IS fn 0x56e10 = the screen change, so 0x11 = SCREEN 17 = the
PLANETALLOC family (windows.txt state-17 top-level = PLANETALLOC +13) and
0x10 = SCREEN 16 = the BatControlWnd/BatModeWnd family (template
16battle.tmp). The PLANET branch is the one the playtest-10 complaint asks
about and it lands on the planet-allocation screen — coherent. NAMING CAVEAT:
t332 labelled the state-16 family the BATTLE map; whether it doubles as the
system view is NOT settled by this iteration, so read "0x10 = screen 16" as a
screen-ID fact, not as "the star-system view". F7's planet-vs-star split of
the 0x51a78 branch is CONFIRMED (planet record -> 0x11, star record -> 0x10).
The "0x11 is registered nowhere" paradox DISSOLVES: 17 having no
enter-handler and no template arm is the ANSWER (switching to it changes
mgr+0x4228 and posts msg 6/msg 2 but loads no template — PLANETALLOC's 14
state-17 windows are shown by per-state visibility), not a gap.
(e) INDEPENDENT CROSS-CHECK of the id meanings (same iteration, whole-span
census of all 44 call sites of the enqueue fn 0x56ad4): the other sites posting
0x11 write DAT 0x43508 first (0x1b5f2, 0x1bab9 — inside the BatControlWnd/
BatModeWnd family) and the site posting 0x10 writes DAT 0x43504 first (0x28ed8)
— the same planet-record/0x11 vs star-record/0x10 pairing as the STATPLANLST
arm, from code the STATUSWND path does not touch.
(7) LIVE TRIGGER WITNESS LANDED tP10-SYSROW-WITNESS 2026-12-25 for BOTH
BRANCHES (_wip_tP10SYSROW.md F16-F18; rig scripts/tP10SYSROWW_session.py,
runs dbg-tP10SYSROWW2-20261225-094157 / -W4-20261225-101636 / -W5): register-
grade cold stops on a scratch copy, x86dbg-MCP legs.
(a) PLANET BRANCH (press x=300 on a STATPLANLST row, STATUS screen state 10
save-axis-verified): fn 0x56ad4 fires ebx=0x11 edx=1 ecx=1 ret0=0x51a9f (the
planet-branch call site's return address, F13), mouse X ds:0x484ec=300 (>150
side of the 0x51a78 split); then fn 0x56e10 fires edx=0x11 with
[mgr+0x4228]=10 BEFORE the store, ret0=0x55ea8 (INSIDE the fn 0x55df1 drain
body — the drainer RUNS at play time; the F12 "no in-span caller" question was
moot), and the save axis moves 10 -> 17 (r337 file_truth oracle). The screen
after is the PLANET ALLOCATION screen (run 2 29_C0_after.png, native vision:
"Oslo II Prosperity: 6 per day", square grid, build rail) = the windows.txt
state-17 PLANETALLOC family, exactly as F15(d) predicted from the id map.
(b) STAR BRANCH (press x=100, same list): fn 0x56ad4 ebx=0x10 ret0=0x51ad6
(the star-branch call site), DAT 0x43504 (star record) changed while 0x43508
stable; fn 0x56e10 edx=0x10, [mgr+0x4228] 10 -> save axis 16; the screen after
(run 4 12_C0_after.png, native vision) is THE STAR-SYSTEM VIEW (3-D grid, star
orbs with lanes, "Oslo" header + spectral key, planet list Oslo I/II/III) —
so the windows.txt state-16 BatControlWnd family (16battle.tmp) DOUBLES as the
system view in campaign play; t332's "battle map" label was a naming error and
F15's NAMING CAVEAT is CLOSED (F18.3).
(c) CONTROL: the STATUS rail button (553,145) fires fn 0x56e10 edx=0xa with
axis 1 -> 10 — the same function serving a known-good screen change, so the
witness rig's negative space is calibrated.
L1 AND L2 ARE BOTH WITNESSED; D46's withhold on the TRANSITION port is LIFTED.
PORT RULE NOW: port the whole flow — row press (hover-gated, fn 0x33320 gate
[list+0x8cd]>>16 != -1; xsend-style click alone sends no motion and fails it)
-> select record (DAT 0x43504/0x43508 by the 0x51a78 x>150 split) -> screen
change to 17 (planet) / 16 (star-system view). NEXT (tP10-SYSROW-DCLICK-B):
the port itself into rewrite/src, flow-map row = STATPLANLST row press.

(8) PORTED tP10-SYSROW-DCLICK-B 2026-12-25 (rewrite/src; flow-map row
STATPLANLST-row-press; law docs/re/_wip_tP10SYSROW.md F13/F15/F18/F19). THE
PORT NOW RUNS THE WITNESSED FLOW, NOT THE OLD SUN-ART SPLIT:
  - statuslist.h/.cpp gain StatusRowBranch + kStatusBranchSplitX = 150 +
    statusRowBranch(p) (0x51a78 `cmp dword [DS 0x484ec],0x96` / 0x51a82 `jle`:
    STRICT — x > 150 PLANET, x <= 150 STAR) and statusHoveredRow(p,topY,rows)
    (the fn 0x33320 hover gate 0x33344..0x33350: no hovered row -> NO post ->
    inert press; the posted param IS the hover row, 0x3337c/0x33386).
  - ui.cpp's status-row branch: hover gate first, then the x-split — STAR leg
    sets the selected-star datum (DAT 0x43504 analog) and pushes
    kScreenSystemView (screen 16, the msg-0x10 target); PLANET leg keeps the
    t406 planet-view route (screen 17, the msg-0x11 target). printf lines
    "ui status star %s -> system view (state 16)" / "ui status select %s ->
    planet view (state 17)".
  - SUPERSEDED (documented, not silently): the tSTARCLICK sun-art-bbox split
    (statusSunHit x16..145) was fitted to the fn 0x51cc7 KIND-jump-table
    reading; a whole-image dword census of save 49.sav finds EXACTLY ONE
    pointer to fn 0x51cc4 (class-table msg slot at DS 0x247fb8) while the
    STATUS list's parent class carries fn 0x51834 (DS 0x247fc8) — the handler
    the live witness proves (ret0 0x51a9f/0x51ad6 sit inside ITS 0x1c01 arm).
    statusSunHit stays as measured ART GEOMETRY (its geometry pin stands);
    routing no longer uses it. The sun (centre x=80) sits inside the measured
    STAR half, so planet.txt info12 ("click on either the planet or the star
    to go directly to them") still holds.
  - PINS rewrite/tests/test_starclick_tstarclick.cpp (sysrow_branch_split_tp10
    incl. the strict x==150 STAR side; sysrow_hover_gate_tp10 incl. the
    short-window/outside-table inert legs; sysrow_wiring_tp10 pins the gate-
    before-branch order, both legs, and that the superseded sun-bbox split is
    GONE from ui.cpp). Suite 1136/0.
  - LIVE PORT WITNESS scripts/tSTARCLICK_witness.sh VERDICT PASS: left-half
    press (80,121) -> "ui status star Amoroso -> system view (state 16)";
    right-half press (300,100) -> "ui status select Amoroso II -> planet view
    (state 17)"; the divider-strip press (300,50, no row hovered) opens
    NOTHING (the hover-gate leg); Escape from the star-opened system view
    returns to the status screen; zero laser01.
  - NAMED RESIDUE, NOT CLOSED HERE: the vendor's hover word is written by the
    list's MOUSE-MOVE message (fn 0x32f6c stores the row into [list+0x8cd]),
    so a press after a MOVE that left the row band posts the LAST hovered row,
    not the row under the click. The port resolves the hover row from the
    press point (SDL re-reads the pointer for a press, so a human click can
    never disagree). A synthetic motion-then-off-band-click sequence could
    disagree; no vendor witness of that sequence exists, so the port keeps the
    press-point resolution and this residue stays named, not closed.

## P10-FONTS (playtest-10 General-1: "Fonts are too small.") — CAUSE CLOSED AT MEASUREMENT + PORTED tP10-FONTS 2026-12-25 (law docs/re/_wip_tP10FONTS.md F1-F12); ROW STAYS OPEN for the unwitnessed small-face sites (list at the end).
CAUSE (a) FACE SELECTION, NOT (b) SCALE — the t728 rewrite-vs-original
composite is 1:1 in both halves (popup interior px-count identical 7803/4879/
3582/615 vs 7785/4892/3583/615; chrome bevels at the same rows), so the port
draws the 8-row smfont where the vendor draws the 11-row BIG face. PROOF
(F6): .fnt template IoU fit of four independent strings in the composite —
LEFT (port) fits smfont at IoU 1.000 (title "White Square" w60, body 56-glyph
line inter 563/union 563, "Build" 20, "Cancel" 30, "No Project" 51), RIGHT
(vendor) fits bigfont at IoU 1.000 (w67/282/23/33/57); near-miss offsets
score <=0.44. Ink band heights: port 7-8 rows (sm caps 0..6), vendor 10-11
(big caps 0..9 + descenders 3..10).
SECOND MEASUREMENT FROM THE SAME WITNESS (F10, the banked t298 notice popup
_raw_11_popup.png at scale 1.0, guest=img-(80,100)): popup body ink tops guest
250/263/289 -> LINE PITCH 13 (paragraph gap 26 = 2x13), bands 10-11 rows =
bigfont; button-label ink 345..354 = band y0 337+8, 10-row caps. The banked
kPopupLinePitch=12 came from the 512x398 refcap (10 rows / 0.829 = 12.06) —
a scale-converted reading that cannot separate 12 from 13; the scale-1.0
witness wins. Law 0x2fc42 pitch = faceH+2 with faceH=11 (bigfont, whose glyphs
F6 proves pixel-exact) now computes 13.
PORT (rewrite/src; PRESENTATION-only, no state mutation): face false->true
(smfont->bigfont) at the WITNESSED popup-family sites — planet-square popup
title/body (ui.cpp planetPopup loop + wrap lambda), planet popup button labels
(+ y b.y0+11->+8: vendor ink top 345 = band 337+8, the +11 sm draw sat 3px
low AND 3 rows short), notice (EVENTWIN) body (+ anchor y0+120->+130: the
scale-1.0 ink-top witness CLOSES the tP9-POPUPCHROME named seam "body ink
sits at win.y0+130 vs the port's +120"), notice button label (+8 stays, face
flips — the banked 345..354 witness bands ARE 10-row big caps), ability
dialog title/body/charge line (same 0x2fb38 family; NAMED RESIDUE: no direct
ability-popup pixel witness), project-box lines 1+2 (witness "No Project" ink
18..28 = PLBUILD y0 8 + 10, anchor unchanged), research-pane centred() lambda
(the vendor pane was ALREADY witnessed bigfont at 0.00 mismatch/char —
_wip_tP9RSHOVERETA_Q12 W2; the tP9Q12B residual "port pane is smfont where
vendor was bigfont" CLOSED). kPopupLinePitch 12->13 (layout.h, law arithmetic
restored). Caps of BOTH faces start at cell row 0 (fnt.md S1), so every cited
anchor is face-invariant — only the pitch and the +11->+8 button top moved.
PINS test_poplayout_tPOPUPLAYOUT popup_face_big_tP10fonts (statement anchors
+ retired-defect absences), kPopupLinePitch pin 12->13 with the witness
cited, test_projbox_tprojeta ln2 anchor updated; MUTATION-CAUGHT (flip one
draw back to false -> 2 CHECKs fail); suite 1137/0.
LIVE PORT WITNESS scripts/tP10FONTS_witness.sh + tP10FONTS_portmeasure.py
VERDICT PASS on the rebuilt binary: title band 11 rows, button-label band 10
rows, title "Research" template fit big IoU 1.000 vs sm 0.279.
STILL OPEN (unwitnessed small-face sites, NOT flipped this iteration): the
0x2fc42 popup-family law is face-11 MEASURED, but typography.md S2 says the
TEXTITEM face field decides face-per-site, so the remaining txt.draw(...,
false, ...) sites are per-surface questions: system-view header name rows
(ui.cpp 515/10 + 493/12 + class row; test_sysheader_tsysscr10 PINS the false
at 515/10 — the t728 composite's system-view header was NOT in frame), sys
hover text, cosmos readout, status detail rows, ability button labels
(br.y+5), ship-name edit, load list, intro wells. Each needs its own vendor
witness (the t728 composites + t298 banked shots cover the popup family;
typography.md S2 already proves BIG for rail labels/newgame labels by fit).

## OQ-PANECTRL — the system-pane control buttons Pass(807) / Auto(808) / Repeat(809) / OtherItems(805) — OPEN (all four arms MEASURED; REPEAT PORTED 2026-12-27 tP10-REPEAT-PORT with the F15-F17 raw-byte corrections below; OTHERITEMS PORTED 2026-12-27 tP10-OTHERITEMS — the mode-4 list painter is READ and SHIPPED (docs/re/_wip_tP10OTHERITEMS.md F1-F11: painter fn 0x16754 jump slot 4 = 0x16c17, the owner-INVERTED two-loop list; LOOP-B source is the star's FULL planet array incl. UNCOLONISED orbits, 26 vs 25 rows measured on the live ring; ctor seed = colonised-owner mask 72/72; row-click arm shared with mode 1; foreign-row paint = raw blit, no pips, white name, no flag; dead_table 3 -> 2); Pass/Auto UNBLOCKED 2026-12-29 tP19h — the round trigger is MEASURED (docs/re/_wip_tP19HTURNWRITER.md F3/F8: TRIGGER queued msg 7 dequeued by winmgr pump fn 0x54650 -> dispatcher fn 0x55df4 jump-table case 7 arm 0x55ecb; RESOLVER fn 0x24f24 inc at 0x252d7 through ebp=&day; tP19g's 'the button is not the trigger' corrected — msg 7 advances the day through the QUEUE, not the class handler). tP20-PASSAUTO 2026-12-29 CORRECTS tP19h's PREDICATE PARAPHRASE and reads the whole Pass/Auto pump (docs/re/_wip_tP20PASSAUTO.md F1..F11): the msg-7 HOLD is a WAR-ENCOUNTER NOTICE SWEEP over STAR records, NOT a planet-job drain (F7); [core+0x14], the Pass/Auto predicate-2 mask, IS the viewed star record's presence/sensed word (F6, MEASURED: [DS+0x43504]=0x256825 = star record 33 in 20/20 saves, +0x14=0x01/+0x15=0x00, actor bit 0 set); the pump's "[win+0xd8] ship list" is a RACE-INDEX list of races present at the star (refill fn 0x222a4), so Pass = one race's order round via the AI's own issuer fn 0x41260 (F8); the day>=5000 guard DS+0x10ba4 is a DEBUG-FILE flag ('flash.pop' exists) whose sole writer 0x2132b is measured and which is 0 in 20/20 saves, so the reset branch is DEAD in shipping conditions (F10); and the hold's notice carries a RESUME CODE — dismissal re-posts command 7 or re-arms the continuance latch (F11, refines tHALT-1 L3). STILL OPEN: the Pass/Auto EFFECT (fn 0x41260's per-race order round) has no port analog — the port commits player orders at click time and runs AI inside Campaign::advance(), so there is nothing for the pump to commit; the msg-7 hold has ZERO witnesses in the 20-save corpus (war mask 0 in all 20) and no port notice-sweep state, so under strict-close NOTHING SHIPS and the row stays OPEN. The auditor blind spot that hid the four buttons is FIXED and the dead_table ratchet is 4 -> 3 -> 2)
TRIGGERs were already measured (windows.txt BatControlWnd children msg ids,
user witness work/r1/evidence/windows-txt-button-labels.png). THE RESOLVERS
WERE "UNREAD" — they are now read from the SAVE's runtime code bytes
(instruments scripts/tP10PANECTRL_span.py + tP10PANECTRL_abs.py, saves
41..60.sav, H=0x88 P0=0x1bf450). CORRECTION TO BANKED PROSE: t339 S7 /
_wip_t339.md clause (6) "807..813 have NO branch" is WRONG — the dispatcher
fn 0x156d4 tree (runtime bytes 0x156ec..0x15735) branches 0x327->0x15998
(Pass), 0x328->0x15a0a (Auto), 0x329->0x15a8f (Repeat); only 0x32a..0x32d
beyond 0x325 share arms with the W/S/I/Z tabs. THE FOUR ARMS:
(1) PASS 0x15998: four predicates (BatModeWnd [w+0xb7]!=4; the actor's bit set
in [core+0x14] where core=[DS 0x43504] and the actor byte is [DS 0x7458e];
[win+0x104]==0; hi([win+0xd2])==0) then call fn 0x16e4c with edx=-1.
(2) AUTO 0x15a0a: the SAME four predicates, plus [win+0xd4]:=-1 and
[win+0x104]:=-1 BEFORE the same fn 0x16e4c call. So Auto == Pass + the auto
flag; fn 0x16f18 (the refill the pump calls when its cursor is spent) clears
[win+0x104] back to 0 as soon as no slot holds -1 — that flag IS help.txt
batauto's "continuous Repeat Move", not a separate code path.
(3) REPEAT 0x15a8f: predicates mode!=4 + [win+0xbf] non-null + [[win+0xbf]+0x58]
==4 (a SHIP) + [[win+0xbf]+0x59]==core (owner == the actor); then
[win+0xab]:=3, [win+0xb0]:=0, [win+0xb1]:=0, [win+0xac]:=[win+0xbf] and it
POSTS MSG 0x326 TO ITSELF with ecx=[win+0xc4] / ebx=[win+0xc0]>>24. THE
WRITER OF THOSE SLOTS IS THE 0x326 COMMIT TAIL ITSELF: 0x15e08 stores the
committed ship in [win+0xbf], 0x15e0e the target in [win+0xc4], 0x15e1b the
action byte in [win+0xc3] (all after the 0x15df0 kick and gated by the
0x15dfb test byte [ship+0x84],8). REPEAT IS A REPLAY OF THE LAST COMMITTED
ORDER (help.txt batrep corroborates verbatim), and because [win+0xb0]:=0 it
takes the 0x16378 dh==0 MOVEMENT-order path, not the 0x15e23 skip.
(4) OTHERITEMS 0x158f3: [win+0xb9]:=4 + child shape-redraw 0x16cf0 (string-id
0x13e) + self-post msg 0 — an object-list MODE switch, not an order.
THE PUMP fn 0x16e4c (F7): walks the window's ship list ([win+0xd8] hi-words,
count [win+0xd6], rebuilt by fn 0x16f18 via fn 0x222a4), asks the ORDER ISSUER
fn 0x41260 (the same door the AI's per-race routine 0x249b4 uses —
_wip_tP10SHIPL6.md) for each ship's pending order at DS 0x12e16 stride 0x1ee,
commits the first non-zero kind (kind 3 -> the 0x49f28 combat kick, else
0x39c10), and on edx==-1 ends through fn 0x17224, which sets BatModeWnd
[w+0x4f37]:=0xff, [w+0xb3]:=0, [w+0x5034]:=0, [w+0xb7]:=4 and POSTS MSG 0x52;
msg 0x52's consumer is fn 0x172a8 (BatModeWnd arm 0x1b66e), whose body selects
a WEAPON-CLASS ANIMATION/RESOLUTION STEP from the committed order's gizmo class
byte (0x34->3, 0x37->4, 0x20->5, 0x38/0x4a->6, 0x3a->7, 0x2e->8, 0x3c->9,
0x3b/0x44->0xa, 0x2d->0xb, 0x28/0x27->0xc, 0x24->0xd, 0x48->0xe, 0x26->0xf,
else the gizmo-table bit-0x40 test at 0x173ed) — i.e. PRESENTATION/RESOLUTION,
NOT a round scheduler.
WHAT STILL BLOCKS Pass AND Auto (strict-close, D46): the ROUND-ACTOR ADVANCE.
[DS 0x7458e] has exactly TWO writers in the whole code span (runtime-byte
census, 140,190 instructions): 0x21aa0 inside fn 0x21a82 (al==0xff -> byte:=0
and [DS 0x6774]:=0xff, else byte:=al and [DS 0x6774]:=1<<al) and 0x52cc6.
fn 0x21a82 has ZERO direct E8/E9 call edges (census: callers 0x21a82 -> 0), so
its caller is a table/thunk indirection that is UNRESOLVED. The mask
semantics of [core+0x14] are likewise UNMEASURED (live reads 44.sav..49.sav:
core=0x256825, [core+0x14]=0x26 bits {1,2,5}, actor byte 0, cached mask 0x1 —
consistent with "races present in this system" per the ctor arm 0x1582f that
picks object-list mode 1-vs-4 from the same expression, NOT proven). THE PORT
HAS NO PER-SYSTEM ROUND AND NO DEFERRED ORDER QUEUE (orders commit at click
time in Campaign::shipOrderMarchPhase, campaign.cpp:3097), so the pump has no
port analog. TRIGGER: UNKNOWN for Pass's "other species get a chance to act"
leg and for Auto's continuous leg — per the EVIDENCE-ROLE LAW (D46) the
resolver chain (F7/F8/F9/F11) does NOT license porting either button.
WHAT IS PORTABLE NOW: Repeat, whose whole chain is TRIGGER->PREDICATE->
RESOLVER with the replay pair measured (F13b) and whose port map is written
(F13c: record {ship, action, target} at the port's accepted-commit arms = the
vendor's [win+0xbf]/[win+0xc3]/[win+0xc4], then re-run the same commit).
OtherItems needs only the mode-4 LIST PAINTER leg (unread) — presentation.
AUDITOR: scripts/input_surface_audit.py could not see any of these four —
its detector only flags kPb*/kBtn*/kAbil*/kButton* constants with a label line
and zero USE lines, so table-dispatched kSysCtl rows swallowed by a catch-all
`default:` printf counted as covered (it reported DEAD AFFORDANCES: 0 while
four painted buttons did nothing). Added dead_table_controls(): a table row
whose enumerator's only appearances are the enum declaration, the table row and
PAINT code is a DEAD TABLE CONTROL, ratcheted by a new baseline key
dead_table (seeded 4 = Auto/Other^Items/Pass/Repeat at 2026-12-27, so the
number can now only go DOWN as each is implemented). Two detector bugs found
and fixed while building it: a row-count enum fallback mispaired
menulaw.cpp's NewgameControl[3] with an unrelated 3-entry enum (three FALSE
positives — the fallback is gone, the enum name must prefix-match the table's
struct type), and a paint call that wraps lines made OtherItems look handled
(the paint test now reads a 3-line window).

CORRECTION + PORT STATUS (2026-12-27 tP10-REPEAT-PORT, raw-byte re-decode
F15-F17 in docs/re/_wip_tP10PANECTRLS.md — READ THAT FILE INSTEAD of the
F13b/F13c sketch above where they disagree):
1. THE PREDICATE PARAPHRASE ABOVE IS WRONG at (3): 0x15ac6 is
   `mov ebx,[DS 0x43504]; cmp ebx,[ship+0x59]` — the STORED SHIP'S PARENT
   STAR == THE VIEWED SYSTEM's star record (ships.md S297-A: ds:0x43504 is
   the current-system star pointer while in a system view), NOT "owner ==
   the actor". The Repeat arm has NO owner gate; ownership is inherited
   because only the local player's own commits ever write the memo.
2. THE SLOT MAP IS {[win+0xbf] ship ptr, [win+0xc0].byte3 == [win+0xc3]
   action, [win+0xc4] target ptr} (one dword, not two slots — F15 item 1
   full register-scoped census: 0x15e08/0x15e0e/0x15e1b are the ONLY
   writers; 0x15aba/0x15add/0x15afa/0x15b00 the only readers).
3. THE MEMO LIFECYCLE (F15 item 2, F17): wiped at the ctor 0x157fd, at THE
   HEAD OF THE 0x322 TARGET-CLICK HANDLER 0x15bb2 (every target-mode click
   AND every target-mode hover posts 0x322 — hovering a target ERASES the
   repeat memory before validating), and at the OtherItems arm 0x162ce;
   written ONLY by the 0x326 commit tail 0x15e08 gated `test [ship+0x84],8`
   (bit-8 producer undecoded inside 0x49f54 — named seam). The 0x322
   ACCEPT path itself never reaches the refill (its tail 0x15c63..0x15d33
   returns; the follow-on 0x326 post takes the dh!=0 skip 0x15e23 because a
   weapon commit carries the rail system-row selected) — so THE VENDOR'S
   OWN WRITE PATH PARKS ONLY ACTION 5 (the point order, the dh==0 commit)
   IN THE MEMO. help.txt batrep corroborates: Repeat continues MOVEMENT.
4. THE 0x326 ARM IS 0x1632f (in-handler, guard 0x16320 [win+0xab]==3), NOT a
   separate handler: clears [ship+0x5d] (0x1636a) THEN dispatches on the
   stored action — 5 -> point order re-issued from the stored triple
   (0x16397), 4 -> lane march to the lane end AWAY from the viewed star
   (0x15d59 + the far-star law 0x15d6f..0x15d8c), 2 -> engage order routed
   through the MOVEMENT bookkeeping 0x49f54 (armed byte 0 on this path —
   a planet-action replay MOVES, it NEVER re-fires), 3 -> STOP.
PORT LANDED (tP10-REPEAT-PORT): Campaign::RepeatMemo + repeatLastOrder
(campaign.h, every leg cited), the ui.cpp button arm (case SysCtl::Repeat),
the memo refill at the point-order commit (the port's only dh==0 commit),
and the 0x15bb2 hover-wipe. Pins tests/test_repeat_tp10rep.cpp (6 tests:
point replay + idempotence, the 0x1636a clear + the kind-5 reject negative,
the far-star law both directions, the planet-engage replay never re-fires,
every predicate reject-without-mutation incl. NO-owner-gate, and the march
teeth). dead_table ratchet 4 -> 3 (Repeat off the dead list). STILL OPEN IN
THIS ROW: Pass/Auto (round-actor advance TRIGGER UNKNOWN, D46 BLOCKED —
unchanged). OtherItems CLOSED 2026-12-27 (tP10-OTHERITEMS): painter READ
(0x16c17 jump slot 4 of fn 0x16754, runtime bytes saves 42..60) and PORTED
(systemRowListOther + sysPlanetNameInk in ui/sysview.h; mode state
sysPaneMode seeded per the F8 ctor law; foreign-row paint per F7/F10; suite
1181/0). Residual named seam INSIDE the closed leg (does not re-open it): the
vendor LOOP-B owner test is PER-PLANET [pl+0x57] while the port models one
colony per star (t406) — the 17/18 agreement on the live ring; the single
disagreement (Fomalhaut, a player star holding a foreign-owned orbit) is
unreachable in the port engine (no foreign-conquest-of-a-player-star path).
If a future build adds foreign colonies inside player stars, revisit with the
F9 table as the pin.

WITNESS PASS 2026-12-27 (tP14-PANEPIC, docs/re/_wip_tP14PANEPIC.md — no leg
re-opened, no leg closed): (a) PORT pixels measured on the shipped build
(Crell, day 391): mode 1 own ship+colony rows (team block, flag, green
(0,170,81) colony name), mode 4 = the one uncolonised orbit, name pure
(255,255,255) 61 px, ZERO flag pixels in the flag column — F7/F10 arms hold
in the shipped pixels. (b) ORIGINAL-side mode-4 pixels FOUND in the t338
corpus (dbg-t338-20261107-224027, Icarus = fully-owned star): after the 805
press the list is PIXEL-IDENTICAL to mode 1 for two consecutive frames
(diff 0 over 158x252) and goes EMPTY at the next repaint — LOOP-B-excludes-
owned-orbits CONFIRMED from the original side; button pressed face measured
(16,69,77) vs unpressed (12,32,48). Two NEW named seams (presentation-only,
do not re-open closed legs): (i) the port paints NO pressed face on 804/805
(both buttons lum-identical before/after the press — F5); (ii) the original's
LIST repaint lags the press until the next list-window repaint (flusher NOT
identified), the port repaints synchronously — timing-only divergence, NOT
ported. (c) CORRECTION to t338 evidence labels: ROWS_A w/s/z/i_btn at
(494/533/572/611,118) fall INSIDE the My^Items/Other^Items rects — those
A-phase "gizmo button" clicks were pane-button clicks (button luminance flips
exactly with them); re-read any t338 conclusion built on them. (d) RULING
PAGE: Question 6 posted on the playtest-13 page (port Crell pair vs original
Icarus pair, served :8613, POST round-trip self-tested on scratch port 8699,
real DECISIONS.md untouched) — the uncolonised-worlds-in-Other^Items content
law awaits the USER's memory as final witness; row stays OPEN for Pass/Auto.

tP14-HOTFACE 2026-12-28 — the WITNESS-PASS seam (i) above ("the port paints
NO pressed face on 804/805") is CLOSED AT MEASUREMENT, and the (b)-clause
reading it rests on is CORRECTED. docs/re/_wip_tP14PANEPIC.md F7..F10.
CORRECTION FIRST (F8/F9): the 2026-12-27 note "button pressed face measured
(16,69,77) vs unpressed (12,32,48)" MISREAD the evidence. A full 40-frame
census of work/r1/dbg-t338-20261107-224027 (every console rect, palette-indexed
against game.pal) shows the teal face tracks the POINTER, not the pane mode and
not a press: exactly one rect is warm per frame and it is always the rect
containing the parked pointer (13 (513,118) My^Items, 15 (591,118)
Other^Items, 29 (486,418) BATROTLEFT, 31 (533,410) BATZOOMIN, 45/47/49
Pass/Auto/Repeat in turn, 27/28 (572,418) TOGGRID). Decisive: frames
25-32/39-40/43-44 hold pane mode 4 (list EMPTY at fully-owned Icarus; mode 1
there paints 912 green list px) with the pointer OFF the pane and BOTH pane
buttons COLD — a mode-keyed pressed face must show Other warm there. And
BATROTLEFT/BATZOOMIN (msg 50/54, momentary hold-axis, no displayable state) go
warm too, ~60 s after their click, with no button held (xsend leaves no button
down). The t338 driver parks the pointer exactly where it clicks, so the two
frames F4 sampled could not separate hover from press. THE ASSIGNED TASK
("draw the pressed face for the ACTIVE pane button, mode 1 -> 804, mode 4 ->
805") IS THEREFORE REFUTED and was not built — EVIDENCE-ROLE D46: the fill is
PRESENTATION whose TRIGGER is the pointer.
CLOSED (what the evidence does license): THE CONSOLE HOT-FACE LAW. The button
under the pointer repaints its SHAPEFRAME through the palette-TRANSLATION
blitter so well idx 242 renders as palette 150 (12,32,48 -> 16,69,77); every
other index in the face is byte-identical hot-vs-cold (frames 12_precheck ->
13_ewc0, list content identical: 1127/2170 px change, all of it 242->150 plus
the 102-px mouse arrow; hot->hot across a mode switch 13->33 = 0 px). TRIGGER
0x317d4 (DAT_0007d35e == [win+0x41], the window-under-mouse global — each
console button is its own windows.txt record, so exactly one is under the
pointer); PRESENTATION FUN_00031a30 remap blit FUN_0005cf77/0x5cf96, cold arm
FUN_000317bc plain blit FUN_0005caac (_wip_t631SHIPBUILD2R2 F5). A TYPE-25
toggle that is ON takes the OTHER hot arm — TOGGRID (BUTTONSTATE 1) is maroon
idx 80 (89,24,56) 730 px cold and idx 202 (77,60,85) 660 px in the only two
frames whose pointer is inside its rect: first LIVE pixel witness for
0x31a30's [win+0xab]==-1 arm (slot [pal_base+0xf2] = 0xca), previously
[inferred] from the decompile alone. PORTED: ui/sysview.h
kSysCtlWellHotIdx=150 / kSysCtlWellOnHotIdx=202, ui.cpp blitFace + the wide-row
composite frame blit (pointer-keyed; sysPaneMode absent from the path).
LIVE WITNESS scripts/tP14HOTFACE_witness.sh + tP14HOTFACE_census.py (WARP-only,
pane mode never leaves 1): exactly one hot rect per frame, always the hovered
one, all cold with the pointer away; cold counts match the vendor EXACTLY on
three rects (Other 1476 navy, TogGrid 730 maroon, RotLeft 293 navy), hot
counts differ by exactly the vendor's mouse-arrow box (Other delta 93 px inside
bbox 590,117..601,132 at the (591,118) click — the same arrow residual
t631SHIPBUILD2R2 F4 measured; the port draws a real hardware cursor).
MUTATION-TESTED: removing the hot-arm selection fails 2 unit pins AND the live
witness (7 of 9 hover frames lose the face). Pins
rewrite/tests/test_hotface_tp14hotface.cpp (P1 palette indices, P2 the painted
control sets are geometrically mutually exclusive so at most one control can be
hot, P3 wiring + sysPaneMode absent). Suite 1184/0.
STILL OPEN INSIDE THIS LEG (named, not closed): (a) TYPE-25 toggle OFF+hover is
UNWITNESSED (both toggles were ON all session) — the port's 242->150 for
OFF+hover is an [inferred] reading of 0x31a30's else-arm, no pixel witness;
(b) ABANDON/RECENTER/BATROTRIGHT/BATZOOMOUT/TOGELEV were never hovered in any
capture corpus (a scan of every 640x480 PNG under work/r1/ for teal in those
rects returns ZERO frames) — ported on the generic vtable mechanism, not on a
per-button witness; (c) the My^Items cold-count delta (port 1167 vs vendor
1317 navy px) is the pre-existing tSYSSCR-1 seam S1 (the dynamic emblem glyph
the port does not model), not a hot-face delta; (d) the list-repaint LAG in
seam (ii) above stays NOT ported (timing-only).

tP15-HOTFACE-MAP 2026-12-28 — the generic-widget hot face is PORTED to the
STRATEGIC-MAP control row (COSMOSWnd ROTLEFT..TOGCOLONIES, the 11 kMapCtl
controls). docs/re/_wip_tP15HOTMAP.md F13..F18. OFF+hover is now DIRECTLY
witnessed on the vendor (t434b f09/f10 TOGSHIPS: maroon 708 px -> teal 637 px
with the mouse arrow inside the rect), which closes the seam F9.2/F11 named
("OFF+hover has no witness"); ON+hover (idx 202) stays a class transfer from
TOGGRID t338 f27/28, stated as such. A 4241-PNG corpus sweep
(scripts/tP15HOTMAP_sweep.py) found 136 candidate frames; classification
shows the only map-row hover witness in the corpus is t434b f10 (the rest are
the same-coordinate system-view trap frames F12/F16 warned about). PORT:
mapchrome.h mapCtlWellIdx(on,hot) pure picker {242,80,150,202} + ui.cpp
map-cluster leg reads the pointer at paint time and blits EVERY kMapCtl
control through blitShapePalSwap (TYPE-0 spin/zoom records take the OFF
column — they have no BUTTONSTATE; windows.txt ln223-325). Live witness
scripts/tP15HOTMAP_witness.sh + census tP15HOTMAP_census.py CENSUS_EXIT=0:
9/9 frames exactly-one-hot-and-correct, cold well counts EXACT vs vendor
(707/705/708/638). Pins test_maphotface_tp15hotmap.cpp P0 (the four well-table
cells as VALUES) + P2 (TYPE-25 subset = enum tail; BUTTONSTATE 1/0/1/1; rect
overlap) + P3 (wiring); mutation A (arms deleted) and D (150<->202 swapped)
killed by P0, mutation C (hot forced false behind a (void) decoy) initially
SURVIVED a text-grep P3 — pin weakness found and fixed (law moved into the
function; P3 now pins the exact assignment text), C then fails P3 + census
7/9. Suite 1188/0. NOT ported, named in F18 with reasons: RACECONTROLS (TYPE
3, third vtable), NEXTTURN/NEXTTURNCONT pair (TYPE 0/25; map-screen hover
UNWITNESSED and NEXTTURNCONT's [win+0xab] state has no port model; behaviour
stays D46-BLOCKED TRIGGER-UNKNOWN), the rail buttons (no SHAPEFRAME at all —
different mechanism, largest remaining unpainted-by-this-law surface, next
census starts there), fleet rows (different law, 0xf3 hover-ink).

tP16-HOTFACE-RAIL 2026-12-28 — THE RAIL BUTTONS DO HAVE A HOT FACE, AND IT IS
THE POINTER'S HOVER: PORTED + WITNESSED. docs/re/_wip_tP16HOTRAIL.md F1..F10.
The corpus could not answer the question (F4/F7: teal rows appear ONLY in
sessions whose xsend-warped click left the pointer parked on the row — warps
deliver no SDL-accepted motion, so the vendor's leave-repaint never fires and
the face LOOKS sticky; dbg-t330 f19-22 even shows two teal rows at once for
this reason). The answer came from the LIVE vendor session
(scripts/tP16HOTRAIL_live.py, RFB->XTEST motion — the one channel SDL accepts,
r287 law): moving onto STATUS/FLEET/RESEARCH/SPECIALAB/RACES swaps the WHOLE
rect fill pal242 navy (12,32,48) -> pal150 teal (16,69,77) with NO click
(3810/3664/3757/3400/3145 teal px), moving off restores navy, one row max;
SPECIALAB's live 3400 == the corpus census value exactly (same face).
Intelligence draws NO fill on the map at all (no navy, no teal at (553,325)) —
no hover face there, and its species-menu (screen 7) hover is UNMEASURED
(named seam, port excludes it). TRIGGER mouse-move / PREDICATE railActive &&
in-rect / PRESENTATION fill colour — chain complete, portable per D46. PORT:
hudlayout.h railFillColour + ui.cpp paint leg (SDL_GetMouseState at paint time,
same pattern as tP14/tP15 legs). PINS test_railhover_tp16hotrail.cpp P0-P3,
mutations A (hot forced false, killed by P3), B (colour swap, killed by P0),
C (Intelligence exclusion removed, killed by P0). Suite 1192/0 (was 1188/0).
PORT WITNESS scripts/tP16HOTRAIL_witness.sh + census CENSUS_EXIT=0 9/9: parked
= zero teal rows, each hover lights exactly its own row, Intel band never teal.
STILL OPEN: (a) Intelligence hover on the SPECIES MENU (screen 7) — unmeasured;
(b) the vendor map draws no Intel-row fill while the port draws chrome there —
a chrome question, not a hover question; (c) NEXTTURN/NEXTTURNCONT stay
D46-BLOCKED (unchanged from tP15 F18).

tP17-HOTFACE-INTEL 2026-12-28 — THE INTELLIGENCE ROW DOES HAVE A HOVER FACE
ON THE SPECIES MENU: MEASURED + PORTED + WITNESSED. docs/re/_wip_tP17INTEL.md
F1..F6. Closes tP16 STILL-OPEN (a). LIVE vendor witness
(scripts/tP17INTEL_live.py, display :9, RFB->XTEST motion only, ONE click the
whole protocol — the RACES rail at (553,295) to open screen 7, MOVE-only
inside it): cold navy n=4756 / hover teal t=4691 over the full Intel rect
474,303-632,333 at TWO pointer points (553,325) and (500,320), leave clears
(n=4756 again); vision-verified (the button reads "Intelligence" navy cold,
teal with the arrow on it hot). AMBIGUITY KILLED TWICE: (a) table control —
among all 132 windows.txt records, Intelligence is the ONLY window whose STATE
list contains 7 AND whose rect overlaps 474,303-632,333; (b) band control —
the pokes sit in the Intel-exclusive band y317-333 that no other rail rect
covers (RACES ends y316), and that band censuses teal t=2399/2361 hot vs
n=2612 cold. LAW: TRIGGER mouse-move into the rect on screen 7 (no click);
PREDICATE railActive (STATE "1 7") && pointer in rect; PRESENTATION whole-
rect fill pal242 (12,32,48) -> pal150 (16,69,77), label unchanged, no icon
(WINITEMS 0). THE RAIL HOVER FACE IS UNIVERSAL across all six rail buttons;
what differs per button is WHICH SCREEN it draws on (the STATE list), already
modelled by railActive. The tP16 exclusion railHasHoverFace(Intelligence)==
false was an over-generalisation of the MAP-side absence (no fill at all on
screen 1 — a railActive fact, not a hover fact). PORT: hudlayout.h
railHasHoverFace -> always true (railActive unchanged); pins
test_railhover_tp16hotrail.cpp P0 flipped to hover-TRUE with the witness
cited, P2 gains the screen-7 geometry arm (Intel-band pokes hit exactly one
active row on screen 7, zero on the map; (553,295) hits zero active on screen
7 — RACES inactive there — and one on the map). MUTATION: re-adding the
exclusion -> 4 P0 kills; restored -> suite 1192/0. PORT WITNESS
scripts/tP17INTEL_witness.sh + tP17INTEL_pcensus.py CENSUS_EXIT=0 (Xvfb :97,
warp-only): cold n=4380 -> hover INTEL-only t=2512 + overlap t=1868 -> leave
cleared; map frames show no Intel-band fill (matches vendor). STILL OPEN from
tP16: (b) the vendor map draws no Intel-row fill while the port draws chrome
there (a chrome question, not a hover question); (c) NEXTTURN/NEXTTURNCONT
stay D46-BLOCKED. Next unmeasured hover surface per tP15 F18: the RACECONTROLS
species rows (TYPE 3, third vtable).

tP18-HOTFACE-RACECONTROLS 2026-12-28 — THE RACE-CONTROL STRIP HAS A HOVER FACE
AND IT IS THE FACE FAMILY'S +3 MEMBER, NOT THE 242->150 FILL: MEASURED + PORTED
+ WITNESSED. docs/re/_wip_tP18RACECTRL.md F0..F11. Closes tP15 F18(a) (the
TYPE-3 surface tP15/tP16/tP17 all named as the largest unmeasured hover surface).
TASKING CORRECTION FIRST (F0): the assignment placed these rows at "y=50..290,
right above the Intelligence row" citing a t436 sighting of "four large circular
race portraits" — those are the RACE_1..RACE_7 RAIL rows (windows.txt ln725-826,
TYPE 6, STATE "1 7", 474,7-632,271, SHAPEFRAME -1), a different surface. The
RACECONTROLS strip is ln415-435: TYPE 3, PARENT COSMOSWnd, STATE "3 1 7 13",
rect 474,442-632,472, SENDMESSAGE 62, with seven 17x17 RACEnCONTROL sub-rects on
a 22 px pitch (x0 479/501/523/545/567/589/611, y 449-465) — the sidebar BOTTOM,
BELOW Intelligence. Because STATE contains 1 the strip is on the MAP screen the
production session already sits on, so the whole measurement needed ZERO clicks
(stricter than tP17's one click: a click on a slot sends msg 62 and toggles a
race filter).
LIVE WITNESS (scripts/tP18RACECTRL_live2.py, display :9, RFB->XTEST motion only,
frames work/r1/tP18RACECTRL2/, census scripts/tP18RACECTRL_census.py, ref
BASE_park0): hovering a VISIBLE slot's rect centre changes 208 of its 289 px —
191 face px plus 17 mouse-arrow px — with the hue PRESERVED and luminance up
~+31: slot1 (0,85,41)->(0,142,66), slot2 (74,40,74)->(132,69,140), slot3
(115,48,0)->(198,97,0), slot4 (165,101,0)->(231,190,66); leave-clears next
frame on all seven. n242 == n150 == n202 == 0 in EVERY slot in EVERY frame, so
the tP14/tP15/tP16 flat-fill law does NOT apply here — tP15 F18(a)'s TYPE-3
prediction CONFIRMED. FILTERED slots 5-7 (the +4 grey member, cold mean lum
33.2): the only change under the pointer is the 48 px arrow overlay, FACE PIXELS
UNCHANGED — so the predicate is `visible && pointer-in-rect`, not pointer alone.
NEGATIVE CONTROLS: the 5 px gap between slots and the strip backdrop each light
NOTHING, so the predicate is per-slot-rect, not strip-level.
MECHANISM IS A STATIC ART SWAP, NOT A RUNTIME RAMP (scripts/tP18_face_family.py
+ tP18_memberid.py + tP18_perpixel.py, canonical t425b row-walk over
extracted/ascend01/data/1starmap.shp): every measured cold colour is the family's
+2 member dominant index and every hot colour the SAME family's +3 member
dominant index, within the live x11 drift (L1<=5) — +2 idx16 (0,85,40) -> +3
idx18 (0,142,69); idx20->idx22; idx40->idx42; idx24->idx26. Per pixel (slot 1,
family base 20, sprite aligned rect origin minus (1,1), 289/289 agreement between
the live dark mask and the +2 member's idx16 mask): cold = 191 px idx16 + 98 px
bright, hot = 144 px idx18 + 81 px bright + 64 px arrow, and 144+47(arrow-cover)
== 191, 81+17 == 98 — every face pixel moved members. PORT: mapchrome.h
kRaceSlotFrameHover(i) = base+3 + the pure picker raceSlotFace(i,visible,hot)
(!visible -> +4 always, visible&&hot -> +3, else +2); ui.cpp:5703ff reads the
pointer at paint time (SDL_GetMouseState, the tP14/tP15 pattern) and calls it.
PINS test_racehothover_tp18racectrl.cpp P0 (three picker cells + the +3 identity
and distinctness), P1 (the measured colour pair pinned against game.pal, incl. a
negative pin that the hover colour is NOT kMapCtlWellHotIdx 150), P2 (per-slot
rect geometry incl. the two measured negative controls + inclusive edges), P3
(leg wiring, two-state ternary gone). Mutations: A (hot arm deleted) 7 failures
via P0; B (visible guard dropped) 7 failures via P0. Suite 1196/0 (was 1192/0).
PORT WITNESS scripts/tP18RACECTRL_pwitness.py (Xvfb :98, scratch saves, WARP-only
since a click would toggle a filter): exactly ONE slot shows its family's +3
dominant colour per hover frame and it is the hovered one, all seven leave frames
return to cold 191 px (docs/re/_wip_tP18RACECTRL.md F10 table).
NEWLY OPEN, NAMED, NOT FIXED (all three measured, none guessed): (F8.1) the
vendor draws a 19x19 idx103 ((190,255,255)) 1-px ring at each VISIBLE slot's rect
+/-1 — 72 px (= 19*4-4) in the 19x19 band of each of the 4 visible slots and 0 in
each of the 3 filtered ones, on the COLD frame, surviving hover — and the strip's
own backdrop k19 contains ZERO idx103 px (decoded indices {0,44,104,193,195,196,
197,200,242}), so the ring is a SEPARATE draw whose producer is UNMAPPED: D46
BLOCKED, not ported. -- CLOSED BY DELETION tP19d-2 2026-12-28: it is NOT a
separate draw. The face record IS 19x19 with signed bbox L=T=-1 carrying its own
72 idx103 PERIMETER px, and the port's blitShape composes dst{x,y,w,h} and
IGNORES the signed bbox — so the port drew the ring at rect+0 and 33 of its
perimeter px fell INSIDE the 17x17 slot, over the face. blitShapeScaleF (the
tRS-V2p anchor law, vendortext.cpp:228-232) composes anchor + lround(scale*bbox)
and puts it at rect-1 = the vendor span. WITNESS: vendor ring x478..496
y448..466 px=72 == port ring x478..496 y448..466 px=72, port slot interiors now
clean two-colour with ZERO cyan (scripts/tP19d_raceslot_pwitness.py,
/tmp/p19drace3; docs/re/_wip_tP18RACECTRL.md F15). (F8.2) the +2/+3 members each
carry 33 idx103 px whose STATIC palette colour is (190,255,255) but the live slot
renders those 33 positions in the race's BRIGHT tone (slot1 (0,170,82) == pal
idx19; arithmetic exact: live bright px 98 = 65 own-idx19 + 33 idx103 positions,
all one colour) and NO 1starmap record carries the live {191,98} two-colour shape
(census over all 68 records: zero hits), so the vendor remaps idx103 at blit
time; the port's plain blitShape renders those 33 px white. Pre-existing since
t425b, mechanism UNMEASURED. -- REFUTED tP19d-2 2026-12-28: the census that found
"zero hits" was the PYTHON walk in scripts/t425b_face_census.py, which decodes
record 22 as 16x16 {16:191, 19:65} and is WRONG. The PORT's decoder
(rewrite/src/formats/shp.cpp, the shp.md canonical walk) decodes the same record
as 19x19 L=-1 T=-1 {16:191, 19:98, 103:72}, and its INNER 17x17 IS EXACTLY the
live {16:191, 19:98} with ZERO cyan (scripts/tP19d_family_decode.py over all 35
family records + a per-pixel dump of recs 22/27). There is no blit-time remap:
the 33 cyan px were the port's own mis-anchored ring, and they are gone. (F11, PORT DEFECT — CLOSED AT MEASUREMENT + PORTED tP19-CORNERPROBE
2026-12-28, docs/re/_wip_tP19CORNERPROBE.md F1-F5) the t419 corner "Exit <ESC>"
popup (kCornerProbePx = 24, an explicitly labelled PORT DEFAULT) fired at slot
7's centre (619,457) and its 78x47 glyph at (562,433)-(639,479) covered
slots 5-7. THE VENDOR'S PROBE EXTENT IS 1 PIXEL, MEASURED TWO WAYS: (a) STATIC —
fn_0x54650 0x5473b..0x54783 computes the corner index [core+0x24da8] by EXACT-
PIXEL EQUALITY (`test X,0` / `cmp X,0x27f` / `test Y,0` / `cmp Y,0x1df`, no
subtraction and no threshold immediate anywhere in the block) so it is nonzero at
exactly four pixels of 640x480: (0,0)=0 (639,0)=1 (0,479)=2 (639,479)=3, and the
three guards [core+0x24da4]==0, [core+0x489e]==0, [core+0x4226]>>16 != 0 only
suppress it; scripts/tP19CORNER_probe.py decodes the span from SAVE runtime
bytes (tNOTATION-1 law). (b) LIVE — scripts/tP19_corner_index_live.py parks the
pointer (RFB->XTEST, MOTION ONLY: a left PRESS with index != -1 pops a screen
state, 0x549d1..0x54a1c -> fn_0x57020) and reads [core+0x24da8] out of the next
ring autosave: 13/13 probes match the exact-pixel prediction with all three
guards clean — the four exact corners read 0/1/2/3, (639,460) and (620,479) (one
axis exact) read -1, (619,457) = slot 7's centre reads -1, (638,478)/(637,477)/
(633,473) read -1. PORT: kCornerProbePx 24 -> 1 (exitpopup.h, measured not
defaulted); with probe=1 exitCornerFor IS the exact-pixel predicate, so the
glyph box exists only when the cursor is ON a corner pixel and the race strip is
reachable everywhere the vendor's is. Pins test_research3d_t419.cpp
exitpopup_corner_t419 (pins kCornerProbePx==1 plus the four exact corners and
the measured negatives incl. slot 7's centre and the one-axis-exact probes);
MUTATION-CAUGHT — restoring 24 fails 7 checks (1196/0 -> 1196/7).
EFFECT MECHANISM — CLOSED AT MEASUREMENT + PORTED tP19E-CORNERCURSOR 2026-12-29
(docs/re/_wip_tP19E_CORNERTRIG.md F1-F4 + docs/re/_wip_tP19E_SUPPRESSOR.md
F1..F9; supersedes this row's earlier "PAINT TRIGGER UNKNOWN / D46-BLOCKED"
framing, which was the wrong hunt: THERE IS NO PAINT SITE). The index's effect
is 0x5479d `lea edx,[eax+4]` -> fn_0x5a1e4 -> fn_0x30a60, i.e. it selects
MOUSE.SHP SHAPE corner_index+4 = k4..k7 (the four byte-identical 78x47
"Exit <ESC>" planes, shp.md S27/S28) — a corner-anchored CURSOR SHAPE, not a
painted overlay. THE TRIGGER IS THE CORNER-INDEX CHANGE EDGE IN THE INPUT PUMP:
0x54788 `cmp eax,[core+0x24da8] / je 0x547ab` skips the set entirely when the
index is unchanged, and the effect fn_0x64ea9 keeps ONE (cursor-object,
shape-index) pair in globals 0x2e408c/0x2e4074 and re-applies only on change
(0x64ec1..0x64ece) — so nothing repaints per frame, which is exactly why the
capture sweeps that watched for a per-frame glyph paint saw nothing. THE
SUPPRESSOR IS NAMED: [core+0x24da4] (0x5a1e8) is the SHIFT-HELD CURSOR LATCH,
not a modal mode — all four writers and all five readers are inside the input
pump fn_0x54650 (writers 0x54532 init 0, 0x546a5 := -1 ENTER, 0x546d0 := ebx=0
EXIT, 0x54b10 := 0 on the right-button leg; readers 0x54687/0x546b6 gates,
0x5470e the CORNER GATE that forces the index to -1, 0x54a88 the msg-0xc poster
gate already law'd by t319, 0x5a1e8 the setter), and its INPUT is the global
word DS+0x484ac written by fn_0x2a5f0 = INT 16h AH=2 KEYBOARD SHIFT FLAGS
(0x2a611 bit0 right-shift / 0x2a61e bit1 left-shift -> 0x2a629 store -1, else
0x2a635 store 0), which agrees with the BINDING tMSG45GESTURE field map
(SHIFT -> 0x484ac; the older t320 "button-held" reading is refuted there). The
corner SETTER's other two callers are FUN_0001be10 and FUN_00028bd8 (Ghidra
get_function_callers total 3) — the 8-address list the assignment carried was a
BYTE-GREP PHANTOM LIST (tP19EC_callers.py decodes 0x1b7aa as `mov ebp,eax`,
0x27c3b as `push 0`, etc.): a third confirmation that E8-scan-by-immediate over
the code span invents callers. PORT (tP19E-CORNERCURSOR, this iteration):
exitpopup.h gains exitCursorRec() = corner+4; ui.cpp sets the OS cursor shape on
the corner-index CHANGE EDGE only, gates BOTH the cursor and the corner click on
`SDL_GetModState() & KMOD_SHIFT` (SDL's OR of exactly the two BIOS bits
fn_0x2a5f0 reads; the click leg 0x549de reads the STORED index, which the latch
forces to -1, so shift-held suppresses the click too), gives the corner priority
on the ONE shared installedCursorRec slot (mirroring the vendor's single shape
pair), and RETIRES the t419 painted overlay; makeShapeCursor's size bound 64 ->
128 because the old bound silently refused every corner record (mouse.shp k1 is
27x23 and k4..k7 are 78x47 — measured from the file; SDL 2.32.4 accepts 78x47
and 128x128 and rejects only an out-of-bounds hotspot, /tmp/sdlcur4.c under
xvfb-run on the x11 driver). LIVE WITNESS (Xvfb :79, x11 driver, an OUTSIDE
XFIXES observer XFixesGetCursorImage — it asks the X server, so the game's own
log lines cannot fool it; scripts/tP19EC_cursorwitness.c): interior (320,240) ->
16x16 hotspot(7,7) nonempty=176; the four exact corners -> 78x47 with hotspots
(0,0)/(77,0)/(0,46)/(77,46) = (-L,-T) of the four measured bboxes, nonempty=3666
and the SAME colour sum 7824a6a5 at all four — and 3666 is EXACTLY the
written-pixel count of the decoded k4..k7 planes read straight from
extracted/ascend01/data/mouse.shp with the shp.h row grammar; one pixel in
(638,478) -> the 16x16 arrow (the 1-px extent holds in the port); and HOLDING
SHIFT_L at (639,479) -> the 16x16 arrow, released -> the 78x47 glyph again, so
the latch is witnessed end to end. Pins rewrite/tests/
test_cornercursor_tp19ec.cpp (5 tests; MUTATION-CAUGHT three ways: shape index
+4 -> +5 fails 14 checks, dropping the click-leg shift gate fails 2, dropping
the shared-slot guard fails 1). NOT PORTED (named deltas, in exitpopup.h): the
latch's own shape-1/shape-0 swap on shift press/release (0x546af/0x546d6 — a
separate affordance with its own trigger chain), the modal-pump gate
[core+0x489e] and the nesting-counter gate [core+0x4226]>>16 (high word == 1 in
20/20 saves read, so it never suppressed in any captured state), the SDL
window-pixel cursor scale delta (already inherited by the shipped
tGIZMO-TARGETMODE cursors), and the vendor's modal-abort/index-reset legs at
0x549e9/0x54a12. NOT WITNESSED: pixel-identical ink against a DOSBox-rendered
vendor cursor (the 3666 sum is compared against the decoded FILE, not against a
vendor grab). The earlier capture sweeps' "no glyph at any corner" observation is
NOT contradicted: those sweeps watched for a painted glyph, and there is none —
the glyph was on the cursor layer, which RFB/pressure-style capture of the
framebuffer does not show.
THE ONE ITEM OF THAT "NOT PORTED" LIST IS NOW CLOSED AND PORTED — tP19E-SHIFTSHAPE
2026-12-29 (docs/re/_wip_tP19E_SHIFTSHAPE.md F1..F8), and closing it CORRECTS two
claims this row carries:
 (1) THE LATCH'S OWN k1/k0 SWAP IS LIVE, NOT DEAD. An E8-rel32 call-site scan of
the save's runtime code span finds EXACTLY THREE callers of the inner shape
setter 0x30a60 — 0x546af (latch ENTER), 0x546d6 (latch EXIT) and 0x5a1e4's own
body — so the ENTER leg `mov edx,1` / `xor ebx,ebx` / `call 0x30a60` at
0x546af..0x546af reaches the setter DIRECTLY and never passes the SUPPRESSING
setter 0x5a1e4, whose gate (0x5a1f0..0x5a1f7: latch != 0 && ecx != -1 -> return
without setting) therefore never sees it. Shape 1 IS applied while SHIFT is
held. The suppressor governs the OTHER writers — the corner edge (0x547a6) and
the per-window chooser fn_0x1be10 (0x1be54), both of which pass `xor ecx,ecx`,
so ecx != -1 and the gate is absolute there. The EXIT leg 0x546d6 goes THROUGH
0x5a1e4 but clears the latch FIRST (0x546d0), so its shape-0 write lands; that
clear-before-call order is why releasing SHIFT over a corner pixel nets the
GLYPH (shape 0 at 0x546d6, then the now-unblocked corner edge writes corner+4 at
0x547a6 in the same pump pass).
 (2) THE SUPPRESSOR'S CALLER LIST. This row's "the corner SETTER's other two
callers are FUN_0001be10 and FUN_00028bd8 (Ghidra get_function_callers total 3)"
is right about the SETTER 0x5a1e4, but the byte scan (not a byte grep — it walks
E8 opcodes and decodes the rel32, so it cannot invent a caller) resolves those
three sites as 0x1be54, 0x28c63 and 0x547a6, all inside the three functions
Ghidra names. Both methods agree; the earlier phantom list was a raw-immediate
grep, and this scan is the disciplined version of it.
k0/k1 MEASURED with the shipped shp.h row grammar (scripts/tP19ES_k0k1.py): k0
bbox (-1,-1)-(10,14) 12x16 hotspot (1,1) 102 written px palette
{0,5,7,8,10,11,13,14,15}; k1 bbox (-1,-1)-(25,21) 27x23 SAME hotspot (1,1) 208
written px palette {0,4,5,6,7,8,10,11,13,14,15,242} (a strict SUPERSET of k0's).
k1 IS k0 plus a mark: the shared 16x12 overlap has IDENTICAL written-MASK rows
except row 15, and FIVE pixels differ in COLOUR there (two 8->6, one 8->4, one
0->15, one unwritten->15), with the remaining 96 written px in k1's 7 extra rows
at columns 7..26 / rows 16..22. THIS CORRECTS the earlier note (suppressor doc
F10) that "decoded rows 0..13 are colour-identical, rows 14 and 15 differ" — the
mask is identical in 15 of 16 shared rows and the colour differences are five
pixels, not whole rows; F10's bbox/hotspot/superset/written-count claims all
hold. The shape table the latch indexes IS the shipped library: in 20/20 saves
the global shape object DS+0xa208c == the cursor object's [obj+0x733] and the
shape INDEX DS+0xa2074 == 0, and that handle resolves through the pointer law
(member = value + 0x88) to a 10435-byte blob byte-identical to
extracted/ascend01/data/mouse.shp.
PORT: ui.cpp gains a latch block that runs BEFORE the corner block (the vendor's
pump runs the latch legs 0x54673..0x54709 before the corner edge 0x5470e..0x547ab
in one pass, and that order is what the release-over-corner witness depends on);
the corner edge's SHAPE WRITE is gated on the latch while its INDEX UPDATE is
not, exactly as the vendor stores [core+0x24da8] at 0x54792 and only then calls
the suppressing setter at 0x547a6; the tGIZMO-TARGETMODE chooser writer and the
every-frame restore are gated on the latch too (they reach the slot through the
chooser path, which the suppressor blocks); and NAMED DELTA (iii) OF
exitpopup.h IS RETIRED — the REST shape is now mouse.shp k0 via setRestCursor(),
because the vendor's shape-0 restore at 0x546d6 and the corner edge's own
else-branch 0x54790 `xor edx,edx` both index this same library (SDL's default
arrow remains only as the mouse.shp-failed-to-load fallback).
LIVE WITNESS (Xvfb :79, x11 driver, outside XFIXES observer
scripts/tP19EC_cursorwitness.c): interior (320,240) -> 12x16 hotspot(1,1)
nonempty=102 sum=c35d5d34 (= k0; BEFORE this change the same probe read SDL's
arrow, 16x16 hotspot(7,7) nonempty=176 sum=8bffffc4); (320,240) WITH SHIFT_L ->
27x23 hotspot(1,1) nonempty=208 sum=906d9555 (= k1, SAME hotspot so the swap
does not move the pointer); (639,479) -> 78x47 hotspot(77,46) 3666 sum=7824a6a5
(the corner glyph, unchanged); (639,479) WITH SHIFT_L -> 27x23 208 sum=906d9555
(k1 wins the slot, the corner glyph is suppressed); released at the same pixel
-> 78x47 3666 again (the intra-pass order). THE SUMS ARE INDEPENDENTLY
RECONSTRUCTED, not merely self-consistent: replaying the shp.h grammar over the
FILE and colouring each written pixel through game.pal's DOSBox 6->8 conversion
c=(v<<2)|(v>>4) reproduces c35d5d34 / 906d9555 / 7824a6a5 exactly. Pins
rewrite/tests/test_shiftshape_tp19es.cpp (4 tests: the two shape indices, the
k0/k1 measured pair incl. the 96-px mark and the shared hotspot, the latch
wiring + suppressor gates, and that SDL_GetDefaultCursor() survives ONLY inside
the data-less fallback). NOT PORTED (named): the ENTER leg's second predicate
[core+0x489e] (no nested-modal-pump analogue in the port, already named
unported); the right-button leg 0x54af9..0x54b1a, which clears the latch and
applies record 0 via fn_0x309d4 ([obj+0x737] is stored 0 at 0x30a32 and read at
0x30a41 — a disp-census of 0x737 finds EXACTLY those two sites corpus-wide) AND
thereby swallows that pass's msg-5 right-press broadcast at 0x54b21..0x54b36 —
porting it would change right-click semantics other tasks witnessed; and the
EXIT leg's msg 6/7 pair at 0x546f3/0x54709, now NAMED: fn_0x56ca4 with edx =
[core+0x3002] (THE MOUSE-CAPTURED WINDOW INDEX, flowmap-fleetlist.md) posts msg
6 (LEAVE) then msg 7 (ENTER) to that window, skipped entirely when nothing is
captured (-1 in 20/20 saves read) — a HOVER-STATE REFRESH on the skin change,
NOT a repeat/march leg, so the tP10-SHIPCMD march/rotate seams are unaffected
(the march road is the right-button msg-5 broadcast, a different branch of the
same leg) and the port has no capture-window hover enter/leave model to post to.
scripts/tP18_corner_collision_live.py is superseded by
scripts/tP19_corner_extent_live.py / _index_live.py / _glyph_live.py /
_glyph_confirm.py (it detected the glyph by navy px, which the map chrome also
contains: navy=6 is the baseline, so it could not discriminate). (F6) windows.txt's frame column 20/25/.../50 is indexed by RACE and
the live strip order is a PERMUTATION of it (live slot 3 paints family base 50 =
RACE7CONTROL's face, live slot 4 paints base 30 = RACE3CONTROL's), so the port's
slot-indexed kRaceSlotFrameBase(i) is right only when the save's race order
matches the table; the win+0xd8 bit->race binding is UNMEASURED. -- CLOSED AT
MEASUREMENT + PORTED tP19d 2026-12-28 (docs/re/_wip_tP18RACECTRL.md F12/F13/F14/
F15): the family index is the race record's COLOUR BYTE at row+2 of the stride-
0x1ee race table (runtime 0x12e16), producer 0x32000 `word[i*0xe + ctrlbase +
0xc] = 20 + 5*row(i)[+2]` with the loop bound = the race-count word
word[state+0xd88]; the colour byte's own producer is FUN_000232ec (row0 = the
picked chip, rows 1..count-1 = DISTINCT rand()%7 draws), which the port already
implements as assignRaceColours (rewrite/src/ui/menulaw.cpp) — the strip just
never read it. kRaceSlotFrameBase(i, colourByte) now takes the colour byte and
raceSlotFace(i, visible, hot, cbyte, raceCount) returns the +4 grey member for
i >= raceCount. MEASURED: 20 saves of the t=1086 sitting give row+2 =
[0,1,6,2,2,0,0] with count word 4 and live families [20,25,50,30] + slots 5-7
grey (scripts/tP19d_raceslot_race.py); the +4 member is byte-identical across all
seven families so grey is family-independent. PORT WITNESS
scripts/tP19d_raceslot_pwitness.py (Xvfb :99, scratch saves, warp-only): the
port's cold strip now paints dark idx [16,24,28,40,32,36,20] = colour bytes
[0,2,3,6,4,5,1] — a NON-identity permutation, where the pre-fix slot-index law
could only ever emit [16,20,24,28,32,36,40]. NAMED SEAMS, NOT closed: (a) the
port's LCG seed for assignRaceColours (title.cpp:275, no cited initial value) so
the port's colour ORDER need not equal a given vendor save's; (b) the grey
(count-bound) arm is CODE+PIN only — no port campaign with ownerCount < 7 was
run, the port's default is aiCount+1 = 7; (c) whether the vendor's grey comes
from the unwritten frame word or a cleared [win+0xd8] bit: SEPARATED, AFTER A
CORRECTED FALSE NEGATIVE — the control array IS in the save (member 0xfd5e3c, 8
stride-14 records, byte0 = the filter bit 1<<i = 1/2/4/8/16/32/64/0 matching
windows.txt ln429-435, rect at +2/+4/+6/+8, frame word at +0xc —
scripts/tP19d_ctrlarray_readout.py). An earlier draft of this entry claimed
"stride-14 scan ... zero hits": that was the STRIDE-2 scan's result
(tP19d_ctrlarray_scan.py searches consecutive u16s and cannot hit a stride-14
layout) restated as if it covered the stride-14 scan, which hits. Slots 0..3
carry frame == 20+5*colour EXACTLY (20/25/50/30 for colour [0,1,6,2]) and slot
4's frame word is 25 — neither the formula value (30) nor the windows.txt
template (40), i.e. stale residue — yet slot 4 renders GREY live (tP18 F4), so
grey keys off the per-slot +0xa field (5 for the four in-count slots, 0 for the
three out-of-count ones), NOT off the frame word's value. [win+0xd8] (the FILTER
mask) "remains unread" because the back-pointer hunt searched for the array's
MEMBER INDEX; the stored form is the GUEST-PHYSICAL value (member - 0x88, the
POINTER-VALUE LAW), and with the conversion the pointer resolves and the mask IS
read — see (c2) below, which also supersedes "the value 5 is unexplained".
docs/re/_wip_tP18RACECTRL.md F16 (the false negative) and F19/F21 (the fix);
(d) THE BOUND IS THE OWNER COUNT — tP19d's "FIVE live owner rows" PREMISE WAS A
MISREAD, AND THE PORT'S ownerCount() IS THE RIGHT QUANTITY. REOPENED BY tP19e
2026-12-28 AND CLOSED AT MEASUREMENT (docs/re/_wip_tP18RACECTRL.md F17..F20;
scripts/tP19e_d88_writers.py, tP19e_callers.py, tP19e_dump.py,
tP19e_racecount_census.py, tP19e_winmask_read.py — all capstone over the SAVE's
runtime code bytes, tNOTATION-1 protocol, B via r1_sav_scan.find_base).
THE PREMISE WAS WRONG: row 4's owner byte is NOT a live fifth owner. Planet
census over 153 planets (owner byte name+0x33, the t248 law) = {0:80, 1:11, 2:13,
255:49} — OWNERS 3 AND 4 OWN NOTHING; ship owners in the same save = {0:11, 1:7,
2:8} + 4 free slots; row 4's self relation cell [+0x1c0] is 0 (rows 0..3 read
256/1/257/258) and its colour byte duplicates row 3's. THE LOADER SETTLES IT: of
the THREE record writers of [reg+0xd88] in the whole code span
(tNOTATION1_writes.py, 140190 runtime-decoded insns, 0 undecoded gaps;
tNOTATION1_field.py 0x255b98 finds ZERO absolute-notation stores, so the census
is complete) the one that sets it to a value is 0x26122 `mov word [edi+0xd88],ax`
fed by `call 0x20b44` (the buffered SAVE-STREAM read, ebx=4), and 0x26129..0x26150
then reads EXACTLY `count` race records (imul i,0x1ee off 0x12e16) — rows beyond
the count are NEVER RESTORED, so row 4 is unreached image residue. The other two
writers are the state-reset zero (0x226c3, in the block that zeroes [ebp+0x3335]/
[+0x49c3]/[+0x3067b]) and a window-message ARGUMENT store (0x22d05, callers
0x52d9b/0x52e8d both `mov eax,0x254e10` + `edx=[ebp+0xb7]>>16`). NOTHING
decrements it on elimination — owner 3 has zero planets and zero ships and is
still inside the count. So the word is the SETUP race count, which is exactly
what t423-newgame-law.md already banked from the Begin wheel ("species word ->
word[state+0xd88] = TOTAL races INCLUDING the player => port owners = species,
aiCount = species-1"), what the windows.txt loader loop 0x58ae6..0x58b3e uses to
enable one control per slot, and what the relation matrix n = u32[0x13b96]>>16 = 4
agrees with. NO major/minor concept exists in the vendor and NONE should be
invented in the port: raceSlotCount = camp.ownerCount() is CORRECT, and the
vendor would paint seven coloured buttons in a seven-race game. Census: 140 saves
(20 ring + 120 banked, one lineage) give ONE distinct (count, rows, species)
triple, so the saves alone cannot separate "setup count" from "live owners" —
the loader code does. HONEST LIMIT: one campaign, and a mid-game elimination is
unobserved (F20's caution).
(c2) THE GREY MECHANISM AND THE MASK QUESTION — CLOSED AT MEASUREMENT tP19e
2026-12-28 (docs/re/_wip_tP18RACECTRL.md F19/F21). THE +0xa FIELD IS NOT AN
ENUM: the strip painter 0x322f4 computes frame = control.shapeframe + J[control
+0xa] through the jumptable at code 0x1f1744 (all eight entries read out of the
save and decoded against P0; 0x32381 `cmp ax,7` / 0x32385 ja -> error reporter
0x2a438 #0x48a at DS+0x186b): J = {0:+4 GREY, 1:+0, 3:+1, 5:+2 VISIBLE, 7:+3
HOVER}, 2/4/6 ASSERT. So the measured value 5 = bit0|bit2 maps to +2, and 0 maps
to +4 — the grey — which is why slot 4's STALE frame word 25 is harmless
(25+4 = 29 = family 1's +4, and all seven +4 members are byte-identical per
tP14(3)). BIT SEMANTICS FROM THEIR WRITERS (tNOTATION1_writes.py 0xa; of 27
record writes of [reg+0xa] only five are control-table functions): bit0 ENABLED
is set as a whole word by fn 0x31d58 (0x31dd0) which the windows.txt loader loop
0x58ae6..0x58b3e calls with id=1<<k, value=1 for k < word[state+0xd88], and read
as a presence test at 0x31fa1/0x320a2; bit1 CURRENT is set/cleared only inside
the current-control setter fn 0x31f30 (0x31fab set-if-enabled / 0x31f7b clear on
the old index) whose trigger is the pointer message case 0x321ca + rect hit-test
fn 0x31e74 — i.e. bit1 IS the hover face tP18 measured; bit2 is toggled only at
0x320bf/0x320c5 inside fn 0x32048, whose sole caller 0x32224 sends the child
message 0x56ca4 exactly when the bit becomes SET. THE MASK QUESTION IS SETTLED
THE OTHER WAY THAN F16 FRAMED IT: the strip painter reads ONLY [edi+0x18]/+0xaf/
+0xab/+0xc..+0x14 and the control's +0xa/+0xc — ZERO reads of +0xd8 in the
decoded body — so the race-visible mask cannot grey a slot. AND THE MASK IS READ
NOW: the F16 back-pointer hunt failed because it searched for the array's MEMBER
INDEX; the stored form is the GUEST-PHYSICAL value (member - 0x88, the
POINTER-VALUE LAW), and with that conversion [win+0xab] = 0xfd5db4 points at
base+0xb8 of the RACECONTROLS record (member 0xfd5d84, magic 0x12345678 + NAME
at +0x20) — THE CONTROL TABLE IS EMBEDDED IN THE WINDOW RECORD, which also means
base+0xd8 is NOT a mask byte but control record 2's rect x1 (539 = 0x21b,
windows.txt RACE3CONTROL x1); an earlier draft of this entry reported 0x1b as the
mask and is corrected in F21. The mask the STAR/SYSTEM/SHIP legs read (0x29976)
is COSMOSWnd's, and it measures 0xff (all seven visible) in 140/140 saves
(scripts/tP19e_winmask_read.py) — so grey-with-mask-0xff is MEASURED, not
inferred. NAMED DIVERGENCE, NOT PORTED (D46): the port uses ONE quantity for the
two jobs the vendor keeps apart — ui.cpp:5725 `visible = raceVisibleMask & (1<<i)`
feeds raceSlotFace AND the map legs (ui.cpp:5335/5360/5486) — so a filter click
GREYS THE PORT'S BUTTON while the vendor's button stays coloured (nothing clears
control bit0 after load) and only that race's MAP CONTENT disappears. The vendor
click path to the mask (msg handler 0x27824..0x27846, per-bit toggle + repaint
call 0x27856) has no witnessed TRIGGER message id, and no capture in the corpus
has ever clicked a race button, so the click effect stays BLOCKED rather than
being guessed either way; fn 0x31d58's other caller 0x32284 passes the hit INDEX
where the function matches its argument against the record's BIT id (rec+0),
which cannot match for slot > 0 — read that before porting the click leg.
-- CLOSED AT MEASUREMENT + PORTED tP19f-CLICKTRIGGER 2026-12-28 (same day): the
TRIGGER is the strip's own SENDMESSAGE 62, the "hit INDEX vs BIT id" mismatch is
a mis-read of fn 0x32048 (it compares the argument against rec+0 BIT id and the
click case passes 1<<slot), and the port's grey-on-filter is a DEFECT now
replaced by the measured ring-off law. Full chain, face family, and port
witness: docs/re/_wip_tP19FCLICK.md F1..F7 and the tP19f entry below.
HARNESS NOTE: r1_game_health.py's NOWATCHER check matches the watcher's cmdline
against the ABSOLUTE OUT path (scripts/r1_game_health.py:50 OUT=ROOT/work/
playcap, matched at :156), so relaunching the watcher with a RELATIVE OUT path
leaves health RED while the feed itself banks fine — restart it with the absolute
path (the way r1_playcap_vnc.sh:186 does).

tP19f-CLICKTRIGGER 2026-12-28 — THE RACE-FILTER CLICK TRIGGER IS CLOSED END TO
END (TRIGGER -> PREDICATE -> RESOLVER -> PRESENTATION) AND THE PORT'S
GREY-ON-CLICK IS REPLACED BY THE MEASURED RING-OFF LAW. docs/re/_wip_tP19FCLICK.md
F1..F7; flow map docs/re/flowmap-racecontrols.md rows R1..R6. This closes the
D46 "no witnessed TRIGGER message id" block the entry above left open.

TRIGGER (measured, no guess left): windows.txt ln415-435 RACECONTROLS carries
`SENDMESSAGE 62` (= 0x3e) with `PARENT COSMOSWnd`; the message id is DATA (the
window record's +0x43 high word, tP19f_chain.py), which is why no `mov dx,0x3e`
exists anywhere in the payload (tP19f_imm.py: 0 sites). The strip's click switch
0x3210a (jump table 0x1f1524) case 3/4 hands the id to the deferred queue push
0x56ad4 (writes window slots +0x422c/+0x422e/+0x4232, count +0x44ac); the pump
0x56b5c dispatches it through the PARENT's class vtable slot +8 = 0x26b34, whose
case body 0x26b75 is `cmp dx,0x3e / jb / jbe 0x27824`. RESOLVER 0x27824 toggles
COSMOSWnd's mask at +0xd8 per bit and repaints (0x27856). PARAM = 1<<slot, and
the toggle fires on EVERY click of an ENABLED slot — both bit2 paths in fn
0x32048 return -1, correcting tP19e F19's "set-edge only". The mask window is
COSMOSWnd, NOT the strip: base+0xd8 of the RACECONTROLS record is control 2's
rect x1, already corrected in F21 above.

PRESENTATION (the part that changed the port): the jumptable arms tP19e F19 read
as +2 VISIBLE / +3 HOVER / +4 GREY left +0 and +1 unwitnessed. Decoding all five
1starmap face members per race family (rewrite/tests/probe_tp19f_faces.cpp over
the port's own shape decoder, all 35 members across 7 families) shows +0/+1 are
REAL COLOURED ART — the same hue as +2/+3 — and the +4 member is the only grey.
So a FILTERED slot loses its WHITE RING and keeps the race's colour; it does not
grey. The port had one quantity (raceVisibleMask) feeding both the face and the
map legs, so clicking a race greyed its BUTTON — a defect, not a divergence.
PORT: mapchrome.h raceSlotFace now keys the face pair on the hover bit only and
suppresses the ring for filtered slots; ui.cpp's hover gate is the race-count
bound (ownerCount), not filter visibility. Pins test_raceslotface_tp19d.cpp P1 +
test_racehothover_tp18racectrl.cpp P0 re-cut to the measured law; suite 1203/0;
MUTATION-KILLED 2/2 (revert to grey-on-filter -> 29 failures; re-gate hover on
visible -> 2 failures).

PORT WITNESS scripts/tP19f_CLICKpwitness.py (Xvfb, scratch saves, warp-only)
exit 0, runs /tmp/p19fclick2: clicking slot 1 changes the face's dominant tone 0
px and drops the white-ring count 72 -> 0, a second click restores 72; the
filtered slot still brightens under the pointer (hover face is not filter-gated),
and the grey +4 member never appears (grey px 0 in every frame). Slot 2 is the
control: its tone is not slot-index-coloured, so the witness measures the
dominant tone rather than a fixed palette index.

HONEST LIMITS, still open: (i) the vendor side of the click is STATIC-only — no
vendor capture has ever clicked a race button, so the toggle's effect on MAP
content is unobserved in the vendor and the port's map-side leg is unchanged by
this iteration; (ii) the mask's own initial value is 0xff in 140/140 saves, so a
filtered state has never been witnessed at all; (iii) flow-map rows R4/R5 (the
strip's child message 9 and the right-click leg) stay UNKNOWN.


### tP19g 2026-12-28 — THE ROUND-ADVANCE TRIGGER MEASURED, AND IT IS NOT THE BUTTON (row STAYS OPEN, honest negative)

The row's last leg says "Pass/Auto stay BLOCKED on the round trigger per D46".
That trigger is now measured end to end for the two round-advance buttons, and
the measurement says the button is NOT the trigger. Full derivation
`docs/re/_wip_tP19GNEXTTURN.md` F1..F6; scripts
`tP19g_winrec.py`, `tP19g_turnctr.py`, `tP19g_turnctx.py` (all exit 0, reads the
save's runtime bytes, P0 0x1bf450 / H 0x88 on save 51.sav).

MEASURED (TRIGGER): a click is framework message 1 into dispatcher fn 0x2f27d
(`dec eax; cmp ax,9; jmp cs:[eax*4+0x1ee6a8]`, arms read with
`tP19f_probe.py jumptable 0x1ee6a8 10`); its id-1 arm at 0x2f31b..0x2f32c posts
`[record+0x43]>>16` — windows.txt's `SENDMESSAGE` word — to the winmgr object
0x2bc35c through the QUEUED sender 0x56ad4 (slots +0x422c/+0x422e/+0x4232, count
+0x44ac). NEXTTURN's record carries `+0x43 = 0x00070000` and NEXTTURNCONT's
`+0x43 = 0x00080000`, measured in the save, matching windows.txt ln 545/566
verbatim. tP19f's SENDMESSAGE-is-data law therefore generalises beyond
RACECONTROLS.

MEASURED (RECEIVER — this REFUTES the assignment's premise): the queued message
is dispatched by the pump 0x56b5c to the RECORD'S OWN class vtable slot +8, and
each button has its own class: NEXTTURN class 0x247cb8 -> handler 0x336b4,
NEXTTURNCONT class 0x247ca0 -> handler 0x31760, COSMOSWnd class 0x247a4c ->
0x26b34 (`tP19f_vtbl.py slots`). COSMOSWnd does have arms for 7 and 8 (0x27c2c,
0x2773e) but both are map-geometry arms guarded by `[esi+0xc0] & 0x15 == 0` and
`[0x2e10f8] == 0` and both end in the distance-test fn 0x28bd8 — neither touches
the day counter. In NEXTTURN's own handler id 7 -> 0x30de2 = three flag tests
(`[+0x39]`, `[+0x35]`, `[+0x3d]` all non-zero) then a repaint with edx=3 and
return -1; NEXTTURNCONT forwards 8 to 0x336b4, whose id-8 arm 0x30f46 tests
`cmp dx,0xc` and RETURNS 0 — id 8 is unhandled.

MEASURED (THE REAL ROUND ADVANCE — CLAIM CORRECTED, DO NOT OVERREAD IT): the
day counter DS+0x12e10 (t249b "day == turn") has 67 references in the code span
0x14bb0..0x82bb0, and **ZERO of them is a DIRECT write to the absolute
operand** [0x254e10] — scripts/tP19g_turnctr_access.py classifies all 67 with
capstone operand-access bits: 40 are absolute memory operands (12 `cmp
dword ptr [0x254e10], imm` threshold tests at 0x3f7a0/0x40752/0x40774/0x40970/
0x4098b/0x409ae/0x40bf5/0x40c21/0x40c58/0x40fe0/0x40ff0/0x41029, the rest reads)
and 27 are `mov eax, 0x254e10` — that is opcode B8, loading the counter's
ADDRESS, not its value. Those 27 are pointer escapes: the address is handed to a
callee (0x21a6b -> `mov edx,1; call 0x22574`, 0x52a6c -> `call 0x2351c`, 0x53f89
-> `call 0x25d30`, 0x55f01 -> `call 0x24f24`, and others) or stored into a
global (0x45759 -> [0x2b6734], 0x45805 -> [0x2b6738], 0x458a4 -> [0x2b673c]).
So the honest statement is NO DIRECT WRITER, NOT "no writer": the increment is
reached INDIRECTLY through one of those escaped pointers, and naming which one
is the remaining work. (A naive capstone slide-window walk reports only 13 refs
because it stops at the first undecodable byte — that is how a stronger "no
writer" claim nearly got asserted from an incomplete scan; the sweep must step
instruction-aligned over the span.) The only DIRECT writes nearby are to the
ADJACENT words DS+0x12e08/+0x12e0c (fn 0x218b2). The
per-turn body is fn 0x20fc0 (it reads the counter at 0x21427/0x21433/0x214a3/
0x214b5/0x2150f/0x2152b/0x21564 and calls 0x226e4 / 0x238e8 / 0x232ec / 0x23388
on it), and it is reached ONLY through a registered-callback pump: table base
DS+0x2e4724 with count DS+0x2e47a4 and capacity 0x20, registrar fn 0x78060
(`mov [ecx*4+0x2e4724], ebx` at 0x78080) whose ONE caller in the payload is
0x21041 registering `mov eax,0x1e0410` = P0+0x20fc0, iterator fn 0x78029
(`mov ebx,[0x2e47a4]; mov [0x2e47a4],0x20;` then `call dword [esp]` in reverse
order). Neither button message reaches it: a depth-4 call-graph walk from the id-7
arm 0x30de2 and from the ENTER/SPACE arm 0x1af65 both fail to reach 0x20fc0 or
any counter site.

D46 VERDICT: TRIGGER measured, PREDICATE measured, RESOLVER NOT REACHED FROM
EITHER MESSAGE. The coupling between the armed button (flags +0x35/+0x39/+0x3d,
set by id 1 at 0x30d37, cleared by ids 2/3 at 0x30d63 which then post record
+0x41 = 0x1b/0x1c to the winmgr via 0x56730 / 0x56434) and the callback pump is
the named open seam. The port's click-advances-the-turn behaviour is NOT changed
by this: t302 already witnessed the turn advancing on the NEXTTURN click live
(`btn_hdlr ... edx=0x7`, run work/r1/t299-leg-20261105-004605), so the behaviour
is right and only the vendor's internal coupling is unnamed. Pass/Auto therefore
STAY blocked on D46 — the block is now named as "the button->pump coupling", not
"the trigger".

CLOSED AS A SIDE RESULT (tP15 F18(b), the hover question): NEXTTURNCONT has a
press/face word — ids 4/5 take rect-checked arm 0x31781 which does
`not dword [esi+0xab]` and repaints through its own paint virtual
`[class+0x10]` = 0x1f0e7c; NEXTTURN has NO such arm (its ids 4/5 path 0x30e0e
only forwards +0x45/+0x47/+0x4b to the winmgr). So the two round buttons are NOT
a matched pair on hover, and the port's single shared hover model for both is a
named delta (not ported — no pixel witness).

### tP19h 2026-12-29 — THE DAY COUNTER'S WRITER AND ITS TRIGGER CHAIN ARE MEASURED (row's D46 block CLEARED; port still owed)

The round advance had no named writer. It does: **`inc` at 0x252d7 inside fn
0x24f24**, through `ebp = &day` (the counter's ADDRESS arrives as the Watcom
first argument in eax, `mov ebp,eax` at 0x24f30). That is why every absolute
sweep found zero writers — DS+0x12e10 has 40 absolute READS and 27 address-of
loads, and every WRITE goes through the escaped pointer. Instruments:
`tP19h_writer_scan.py` (coordinate-law-pinned sweep of the whole code span:
zero absolute stores, zero segment-override stores — the span uses `cs:` only on
jump tables), `tP19h_taint_walk.py` (interprocedural walk from the 27 address-of
sites; the rule that made it work is that **eax/edx/ecx are caller-saved under
Watcom cdecl, so a `call` KILLS the caller's tainted arg registers** — without
the kill the walk reports 23 hits, 20 of them false, the worst being 0x78265
which reloads eax from the LCG state DS+0x9730 at 0x78249),
`tP19h_day_diff.py` (adjacent-day save differential: 109 distinct day values
across 699 readable saves; the day 1235->1236 pair has 21 u32 words that ticked
+1 and **all 20 co-movers have ZERO code references**, so there is no shadow
counter — the day lives at DS+0x12e10 only), `tP19h_callers_up.py`.

Three writers through the escaped pointer, all measured: 0x252d7 (day += 1),
0x24fd5 (day := 0 on the `cmp [eax],0x1388` day>=5000 path, same fn), and
0x25e5c inside fn 0x25d30 (day := value from the serialised accessor 0x20b44 —
the SAVE-LOAD path, not the round advance). fn 0x24f24 has exactly ONE caller,
0x55f06.

TRIGGER -> PREDICATE -> RESOLVER, complete (full derivation
docs/re/_wip_tP19HTURNWRITER.md F3, F8): queued msg id 7 (NEXTTURN, tP19g F1)
-> winmgr pump fn 0x54650 loop head 0x54b3b drains `[rec+0x44ac]` (queue count,
exactly two writers: push `inc word [esi+0x44ac]` at 0x56b4e, clear at 0x55e3b)
-> dispatcher **fn 0x55df4** copies the 0x140-byte queue block and switches on
the msg id WORD [ebp+0x436c] through the table at runtime 0x215220 — **case 7 =
0x55ecb is the NEXTTURN arm, case 8 = 0x55f93 is NEXTTURNCONT** -> PREDICATE fn
0x24dd0 (race-count mask DS+0x7458e over the planet job array [game+0xdb5]
stride 0x60, busy bit `or byte [...+DS+0x48304],1`): pending jobs -> re-queue
via 0x55a60 with edx=0x13 and the day HOLDS; no pending jobs -> 0x55f01
`mov eax,0x254e10; call 0x24f24` -> day += 1.

CORRECTION TO tP19g: msg 7 is delivered by TWO mechanisms and tP19g read only
one. The class-handler broadcast 0x56b5c -> NEXTTURN class slot+8 handler 0x336b4
does indeed only repaint (id-7 arm 0x30de2), but the winmgr QUEUE path above is
the advance. "The button is not the trigger" is wrong as written — the button
posts msg 7 and the queue's case-7 arm advances the day. t302's live witness
(turn advancing on the NEXTTURN click, run
work/r1/t299-leg-20261105-004605) is consistent with the queue path, not with
the class handler.

NAMED SEAMS (do not re-derive): writer of the guard DS+0x10ba4 (read `==-1` at
fn 0x24f24 entry to select the day>=5000 branch, read again at 0x252de and at
0x5529d); the repost arm's edx=0x13 semantics in the generic poster 0x55a60; fn
0x24dd0's return-value tail 0x24ea0..0x24f11; the `rep movsd/stosd` class is
address-free and not attributable statically (covered for the &day-receiving
fns by the taint walk, not covered globally). NEXT: port Pass/Auto on the
measured triple — TRIGGER msg 7, PREDICATE all-jobs-drained, RESOLVER day += 1
with the 5000-day reset — and pin it.


ADDENDUM 2026-12-29 tP20B-PASSPUMP — THE Pass/Auto EFFECT IS NOW FULLY READ AND
IT IS **NOT PORT-REPRESENTABLE TODAY**; the row STAYS OPEN as a NAMED
ARCHITECTURAL SEAM with its real dependency named (docs/re/_wip_tP20PASSAUTO.md
F12/F13, all addresses decoded from save-runtime bytes, 51.sav P0=0x1bf450).
  MEASURED THIS ITERATION:
  * fn 0x41260 (the order issuer) has EXACTLY TWO CALLERS — the Pass/Auto pump
    0x16eb0 AND **THE DAY ADVANCE ITSELF** at 0x2554f, reached fn 0x24f24 (the
    day writer, sole caller 0x55f06 = the msg-7 round arm) -> 0x2501c call
    0x25400 + 0x25023 call 0x255a4 -> 0x2547c per star. The two sweep drivers
    partition the stars on the scratch word [star+0x5c]: driver A skips stars
    where the LOCAL race's bit is set in the presence word and passes ebx=0
    (which makes 0x254bb skip the local race); driver B takes exactly those
    stars and passes ebx=-1, which INCLUDES the local race. SO THE DAY ADVANCE
    RUNS THE LOCAL PLAYER'S STANDING ORDERS TOO — it is not an AI-only sweep,
    and the port's Campaign::advance()/shipOrderMarchPhase() models that leg.
  * THE MODE FLAG IS THE COMMIT GATE: fn 0x49f28 passes edx THROUGH to the
    movement leg fn 0x49f54, where 0x4a2d4 `cmp edi,1; jne 0x4a342` gates the
    ENTIRE commit — [ship+0x9e..0xa6] position, [ship+0x88] power spend,
    [ship+0x94] moves, and the arrival hooks 0x49880/0x49a34. Mode 0 writes ONLY
    the aim triple [ship+0x78/0x7c/0x80] (0x4a2ba..0x4a2ca). THE PASS PUMP CALLS
    BOTH KICKS WITH edx=0 (0x16edf, 0x16eec) = VALIDATE ONLY; the day sweep
    calls them with edx=1 (0x25560 kind 3, 0x25570 kind 2) = the real commit.
    So a Pass press MOVES NO SHIP, SPENDS NO POWER, FIRES NO ARRIVAL.
  * What a Pass press DOES change: fn 0x41260's own order-state machine — the
    act jumptable at RUNTIME 0x200694 = PAYLOAD 0x41244 (a RUNTIME-linear
    immediate; reading it as a payload offset yields zeros — cost three probes)
    dispatching [ship+0x5d]-1: 1->0x419cf lane, 2->0x41bb3 engage (posts notice
    0x10 via 0x55a60 at 0x41c17), 3/4/5 and default->0x41ded completion
    ([ship+0x94]:=[ship+0x88]:=0), 6->0x41c56, 7->0x41cc6 THE COLONIZE ARM
    ([planet+0x42]:=2, [planet+0x57]:=race, [planet+0x67]:=day, [ship+0x88]-=1,
    [star+0x14] |= 1<<race) — plus the armed-weapon pass 0x41562..0x415ea
    ([ship+0x62]:=1, [ship+0x63]:=&[ship+0xab+7*slot], [ship+0x67]:=5, kick
    mode 0), and the LOCAL-RACE leg 0x41928..0x419ba (no standing order +
    shipping guard -> return 0; else fn 0x40178 re-decide per order-less object,
    then dispatch the MINIMUM-[ship+0x88] ordered object). Then the pump copies
    the 5-byte out block to [win+0xab] and calls fn 0x17224 — presentation only
    ([win+0xb7]:=4 + msg 0x52 repaint).
  * D46 REINFORCED, not weakened: the colonize trio's TRIGGER is the STANDING
    ORDER BYTE [ship+0x5d]==7 reaching the act-7 arm through a round, never the
    arrival event. The commit d665f08f error stays corrected.
  VERDICT (the assignment's option (b), honest negative — NOTHING SHIPS): the
  vendor's Pass is a VALIDATE-ONLY per-race order round, so porting fn 0x41260
  onto the port's click-time commit would be a FIDELITY BUG, not a win — the
  port has no mode-0/mode-1 split and ShipInTransit (campaign.h:236) carries no
  power word, no moves word and no aim triple by its own GAP-ROW-16 boundary.
  The seam is therefore renamed from "no port analog" to: **a mode-0
  (validate-only) per-race order round requires the per-ship power/moves/aim
  model — same family as OQ-019** — and it is NOT closeable by a plausible
  default. The Pass/Auto buttons stay seam-logging (ui.cpp default arm).
  DO NOT: port fn 0x41260 as a Pass handler; add a "pending jobs" gate to
  advanceOnce() (REFUTED, REFUTED-ROUTES tP20); re-derive the pump/refill
  (tP20 F6/F8/F9), the msg-7 hold (tP20 F7) or the guard DS+0x10ba4 (tP20 F10).
