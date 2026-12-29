# REFUTED ROUTES — do not retry (knowledge transfer from v1)

Read the matching section before starting any research action. Each entry:
what was tried, how it died, what evidence killed it. Re-running a FORBIDDEN
route costs a turn and is itself a contract violation (docs/GOAL.txt
constraints). Sources: v1 turn log (archive/ralph-v1/STATE.md),
docs/OPEN-QUESTIONS.md, docs/re/*.md, gate stages 3q/3r.

## R1. Static absolute load base for the Watcom LE image — FORBIDDEN (5th attempt)
Four independent scripted tests, all refuted (v1 2026-10-04):
- vtable plateau vote 25/169 vs 0.4 expected
- ebx-relative vote 71 < spacing control 82
- zero anchor-valued operands over 604k disassembled insns
- high-coverage-immediate->ASCII 4/52 vs 1.0 control
Pattern each time: plausible vote, dies to its control. Details docs/re/loader.md §4.
THE ANSWER instead: runtime pointer law, OQ-011 CLOSED — runtime_u32 =
P0 + payload_file_offset(target); P0 = B - H per-run from r1_sav_scan.py;
work/ascend_restored.bin is the Ghidra-ready artifact. Never hard-code a base.

## R2. Blind .shp pixel-codec sweeps — FORBIDDEN (7th sweep)
Six static angles exhausted, all negative (OQ-005): (1) 5 RLE grammars x hdr
offsets exact-span sweep, 0 survivors; (2) tokenisation-grammar BFS, 100/100
negative (scripts/shp_tokenize.py, docs/re/shp-tokenize.md); (3) u8-len-per-
line tiling 3/1530 = noise; (4) rec1+ +16 'base dims' refuted (33.9% == rec0);
(5) cos_ship same-box diff: only colour bytes [3,6,11] vary; (6) nested-sublib
/ metadata-slot negatives. Entropy 3.4-3.9 b/B => light RLE. Container is
CLOSED 208/208 (docs/re/shp.md). Only sanctioned route: find the exe shape
loader via call graph + live image (W3).

## R3. LE header field-map / 'page table' readings — CLOSED NEGATIVE
le_tables_anchored.py: no object parse sums cbObject==cbImage; the +0x100
stride 'page table' is code-pattern-ambiguous (0x90c300cd int3 run). Header
image size 0xa7710 is NOT summed-object memory (obj1 mem size >= 0xa28e3 from
stored maxima — identity open but NOT via the LE header). docs/re/
r1-savestate.md lists the trail. Pointer-law decoding of live RAM is the route.

## R4. External ptrace on dosbox-x — DEAD ON THIS BOX
dosbox-x 2025.02.01 self-blocks: PTRACE_ATTACH/SEIZE EPERM within 2 s,
/proc/pid/maps EACCES, while probes on a plain child succeed (harness
self-check). No gdb stub in the binary (strings: 0 markers). Do not hand-roll
tracer probes; scripts/r1_tracer.py is kept for the record only.

## R5. dosbox-x -break-start pilot — DO NOT PILOT
Superseded by the save-state route (captured the same state without a
debugger) and it walks straight into the DOSBOX RULE EOF-spam trap. v1
BLOCKED.md records the do-not-pilot decision.

## R6. gam_probe.py bare run — TRUNCATION FOOTGUN (not a research negative, but
it bit v1): running scripts/gam_probe.py without --out overwrites/truncates
hand-written docs/re/savegame.md sections (hit 2026-10-05k; restored via git
checkout). Always pass --out or read the script first.

## R7. Encoding-garbage readings recorded so they are not re-believed
- u32 0x343FD at a code site = coincidental CALL rel32, NOT an MSVC LCG
  constant. (Real LCG: hand-rolled glibc-constant at 0x7825b, unmapped.)
- 'mid-turn u16 table' claim = UTF-16 text misread.
- immediate-encoding frames: trust rel32 edges + rewritten-site immediates
  ONLY (worked refutation at 0x7478b, v1 attempt 3).
- +0x68/+0x69 in planet records are generation constants, NOT the turn clock
  (refuted same-minute in v1). The turn counter is u16 phys 0x254e10.
- member-offset H: compiled-header estimate 104 was 32 B short; measurement
  says 136 (size census exact + unique BDA signature). Re-derive per build.
- t108 BOUNDARY LAW (supersedes any pattern-census accept rule): the
  containing function's sequential objdump chain is AUTHORITATIVE for
  instruction boundaries — never seed objdump at or above the candidate
  (base==addr self-verifies every byte pattern), merge wrapped-tail lines
  into the previous insn length, and mid-insn coverage = definitive reject
  with no fallback vote. Prefer whole-span decode for disp32 questions
  (generator-free; also covers mod=00 rm=101 absolute-direct + moffs forms
  the r1_t106/t107 generators never produced). docs/re/census-audit.md S7.

## R8. Comparison-method traps in refcap (docs/re/refcap.md)
1:1 blit row search passes on black-row dominance; logic.flc palette control
is vacuous (shared engine palette); bbox-normalised frame ID unscored. The
live law: movie shots >=85% in intro65a union palette, menus far <2%.

## R9. Font readings corrected (do not re-adopt)
NOT a bit format (1 byte/pixel, 0xFF bg). Higher byte = BRIGHTER ink (the
'255-value=intensity' phrasing inverted rendered brightness; direction now
asserted by fnt_probe every gate run). Row-major geometric law dies on
smfont; 'AA core = stroke width' dead; font ink cannot be palette-relative
(only index 0 is grey in intro65a).

## R10. Media/misc dead ends
- radare2: not in Debian 13 repos. No LE-capable Python pkg cached offline.
- dosbox-x -help hangs without guards — strings on the binary instead.
- .tsv are NOT text-.bin (seed claim falsified; see docs/PLAN.md erratum).
- FLIC 'Ascendancy-specific payload' verdict was a chunk-NAME-TABLE bug
  (missing 0x0007 DELTA_FLC) — stock FLC with three measured quirks
  (docs/re/flc.md); do not re-open OQ-002 from old notes.
- .cob offset table is N not N+1; the old extractor silently dropped each
  archive's last file (fixed; gate asserts counts now).
- 2026-10-04h "contract complete" claim covered v1's contract ONLY; under
  v2's strict policy the open ledger still has 15 items — that sentence is
  not evidence anything in the ledger is done.

## R11. Terrain preset-row == 0x744f4[+0x16] as GENERATION row — REFUTED (t29b)
*** RETRACTED t35 — the refutation was the t33 raw-slot-array bug. ***
Re-running the SAME first-save battery with the corrected array
(+0x10 stored ptr + 0x88; 29 runs, ~150k cells, scripts/r1_terrain_authored.py
--runs 'work/r1/*'): barren% tracks the row's w0 monotonically, every row —
row0 w0=100 -> 99.3% barren; w0=50 -> 48.1%; w0=40 -> 41.3/37.8/40.3%;
w0=20 -> 20.9/22.8/20.8/20.8%; w0=0 -> 0.7% and 0.2%. The old "preset-0
planets show 51% barren" was a misaligned grid window. The save-time +0x16
ROW IS the generation row for the barren draw. Also settled same run:
AUTHORED-vs-GENERATED = GENERATED (410 planet names carry multiple grid
hashes across capture runs vs 13 identical — the identical ones are the
all-barren row-0 style grids that hash-collapse; 0x37d80 runs on every new
game, never mid-game). Residual residue: the ~0.7% barren leakage on w0=0
rows and full class-chain shape for classes 2..7 (only the barren leg is
w0-predicted by this battery). See income-law.md T35.
--- original text (kept for provenance) ---
The class-draw law itself is verified instruction-level (barren iff
rng<scaled(w0) @0x37e51..0x37ea4, cumulative chain @0x37eb7..0x37ee0,
rng 0..32767 @0x78269). But a 13-run first-save battery (~70k surface
cells binned by the SAVE's +0x16) refutes the row as the generation
source: preset 0 row [100,0,0,0] predicts all-barren, preset-0 planets
show 51% barren; no monotone reading fits. Do NOT wire rewrite cell-class
generation off the save-time +0x16 row. Sanctioned route: +0x16 writer
census post-world-gen, else scenario data-file lift (docs/re/income-law.md
S10 OPEN RESIDUE t29b).

## R12. Scenario-template PRESET SOURCE for the +0x55 seed deviation — REFUTED (t106)
The "[inferred] residual = scenario/preset-row worlds" reading of the seed-law
1.4% is dead as an attribution and the file-search route with it. Evidence
(docs/re/income-law.md T106, tools r1_t106_*): deviations are run-local (7/15
runs zero-deviation, 41/424 names ever deviate, none consistently), frozen for
the run (constant d + single grid fingerprint across 20 saves), not array
aliasing (6/322), and the contiguous slot-block join finds deviating grids in
NO data file at a rate BELOW the law-holding control (3/29 vs 12/72) — with
T54b (preset blocks are EXE constants) every file-loaded-grid variant is dead.
Do NOT re-census scenario files / RESUME.GAM for a per-world grid or seed
table, and do not re-test per-name consistency (grids are per-run instances;
R11). The residual's remaining question is WHICH event dispatch mutates +0x55
between generation and the first banked save (41..56.sav = mid-campaign) —
capture-class, alongside the rest of the OQ-016 open set.
## Meta-lessons (how v1 self-corrected; keep doing this)
- Verify the number, THEN write the sentence. Controls on every vote/census.
- Ambiguous windows don't vote (fake-base incident).
- Catch claims before they leave the tree; when wrong, correct the doc the
  same turn and record the episode (pointer-law retraction whiplash).
- Behaviour tests catch wrong inference even when constants are uncheckable
  (stockpile starvation, fortify-on-wrong-star oscillation).
- RNG discipline: features must never add/skip draws on the campaign stream.

## R12. Direct-reference scans for string/DAT sites in ascend_restored.bin — DEAD METHOD (t51)

- Proven-blindness demonstration: `planitem.txt` string @0x84888 has ZERO
  u32-immediate references and Ghidra `get_xrefs_to(0x84888)` == 0, yet its
  loader FUN_00037fc0 is CLOSED (OQ-014) — references are LEA-computed or the
  restored image lacks the reference metadata. Same for `resume.gam` (five
  string copies, all zero-xref), `cosmos.txt`, `DAT_00074508`.
- The 12 byte-scan hits for packed u32 0x857de (and kin) are MID-INSTRUCTION
  false positives: Ghidra reports 'No instruction at address' for every one.
  The lone contextable hit 0x38205 is PUSH EAX inside the item-table parser —
  unrelated bytes.
- DO NOT re-run: u32 scans of string addresses, search_byte_patterns on these
  VAs, get_xrefs_to on the same DATs. To find a field WRITER use runtime
  memory-modification capture or controlled save mutation instead.

## R13. Screenshot-reading for UI geometry — UNAVAILABLE (t55); AMENDED t196
- vision_analyze returns 500 'image input is not supported' for this
  deployment's model group (measured 2026-10-11). UI button geometry comes
  ONLY from windows.txt X0/Y0/X1/Y1 offsets (file evidence) + the banked
  click law (root = window + 40); verify every new click target by a RAM
  signal (turn counter / grid hash / needle), never by looking at pixels.
- AMENDMENT t196 [verified]: vision_analyze NOW WORKS on this deployment but
  INTERMITTENTLY (5 successes + 1 retry-after-500 in one session). The
  substantive bans above STAND: never self-grade our codec's correctness by
  pixels, never derive UI geometry from screenshots. Identification-by-context
  of vendor/external art is legitimate (t193 law; t196 delivered real IDs).
  NEW PITFALL: vision misreads small label digits on contact sheets — trust
  the generated report file's numbers, never the vision transcript's.

## R12 amendment (t60): file-provenance law for image scans

u32-immediate scans over ascend.exe MUST use work/ascend_restored.bin (the
Ghidra image with reconstructed VA immediates), NOT work/ascend_payload.bin
(same length 576643, 6244 differing bytes in 1069 clusters). The t59
"shp-string u32 scans zero hits" negative was a wrong-file artifact and is
VOID; corrected restored-image scan hit 6 of 16 shp/asset strings at base 0
(LGRACE/SMSHIP registration, planal, planets->FUN_0001fe20 chain, suns x2).
Absence remains uninformative (R12); presence is a lead.

## R13. "The 0x8c90 jump table ties order-KIND to SO NAME" — REFUTED (t96)
The table at cs-relative 0x8c90 (= FILE 0x1d840 restored; static and clean,
6 pointers to batmode.cpp panel bodies) is the SHIP-PANEL STATUS-text
dispatcher: each case builds a static.txt TEMPLATE string ('Sun %s',
'Planet %s', '\nMoving to Star Lane', 'Star Lane'/'Red Link', shared
POWER/MOVES/INTEGRITY tail). No case pushes an SO-name; the string getter
(FUN_00021a20) indexes game/static.txt (191 quoted strings), NOT the SO
block. Chasing kind->name through this table is dead (killed aicode.md §2h
disasm). Related banked trap: cs-relative immediates need the code-object
intra base (+0x14bb0), NOT member-index or section-base arithmetic;
t95's "0x8c90+0x1d4000 fixup decode" and "img 0x8dd9 case bodies" are VOID.

## R14. "WLINK ID-Info / LE symbol records will tie the SO name block" — REFUTED (t98)
ascend.exe was shipped WITHOUT debug info: DEBUG INFO OFF = DW(le+0x98) = 0
and LEN = DW(le+0x9c) = 0 (IBM LX spec rev 11 §2.2: zero offset = table
absent; header reads sealed by byte-exact tiling objtab(2x24B)->obj-page-
table(121x4B)->resident-name 'corn'->entry table, and loader-section end ==
DATA PAGES OFFSET 0x17600). Whole-file signature scan: NB03/NB00/NB02/
ODIAG/DWARF/OS21001 all ZERO; each SON* name occurs exactly once (the block
at exe-file 0x8b8b0 itself); no non-resident name table; no module-name
vocabulary. Tool scripts/r1_t98_wlink.py RC=0 prints the verdict. Do NOT
re-parse LE tables hunting for symbols — there are none; the SO block is
demand-page image data consumed by nothing (t97 censuses). A5 closes as
debug-only identifiers per the t97 rule (docs/re/aicode.md §2i). Related:
t97c's "object table at DW(le+0x30)" was FIXUP SECTION SIZE misread — the
correct offsets are DW(le+0x40)/DW(le+0x48) header-relative.

## R15. "0x79950..0x79c20 is the starmap key dispatch" + file-image dword
## hunts for handler bindings — REFUTED/DEAD METHOD (t191)
The t85f leaf table (0x79ace "s reveal", 0x79c35 "c overlay" ...) is inside a
vprintf FORMAT-SPEC engine (width/precision/sign/zero-pad; disasm
0x798de..0x79d26) — every leaf address in it is void. Separately: searching
the payload file for a dword == a code address to find dispatch-table
bindings is STRUCTURALLY DEAD — Watcom LE fixups patch those slots at load,
so the file image holds unrelocated offsets (t191: ZERO dwords == 0x26b34
(cosmos msg handler) or any reveal-block head, yet 60.sav RAM member 0x247adc
holds P0+0x26b34). THE ANSWER: (1) enumerate branch edges (linear decode
e9/eb/jcc8/jcc32) to find cascade entries; (2) scan RAM with the OQ-011
pointer law (member == P0+X). Char-immediate key compares do not exist in
this engine family — cheats are RAW AT SCANCODE keyed (debugflags.md t191:
0x1f S / 0x26 L / 0x2e C / 0x13 R, handler 0x26b34 DX==3). Full census banked:
'l'/'L' compare immediates exist ONLY as printf length modifiers
(0x79694/0x796b4/0x7a4b1/0x7a4bf). Do not re-hunt `cmp al,'l'`.

## t213 — RE-TRACING THE al-form [ship+0x62] VALUE SOURCE IS CLOSED WORK
The al-form writers 0x15c6d/0x15d98 (batcon order-commit dispatcher
0x156d4..0x17c25) were the last named static residue. t213 measured them
DOMINANCE-PROOF: site 1 writes phase==1 on every execution ([esp+0x50] has
exactly one byte-def 0x15c34/bl=1; cutting init block 0x15c14 makes the store
unreachable — 641->564 blocks), site 2 writes phase==0 on every execution
(reaching def 0x16385 `mov [esp],dh` under gate 0x16376 `test dh,dh`
zero-side; the dl=2 def 0x16361 is straight-line-overwritten; the 0x15e23
def-1 jumps to the tail and never reaches the store). Combined with t211's
constant-writer census, the static writer population of [ship+0x62] is COMPLETE
and BINARY {0,1}. Do NOT re-trace [esp+0x50]/[esp] defs, do NOT hunt another
">=2 phase producer", and do NOT treat 0x49f28's cl>=2 arm as a live route
(defensive dead code in the original — docs/re/_wip_t213.md S5/S6). Note the
order-arg codes {5,1,0,2} land in the DAY byte [ship+0x67], NOT +0x62 (t211
mis-locate, corrected) — do not re-read the switch as a phase-value ladder.

## t260 — HEADLESS (=-nogui) SAVESTATE RESTORE IS DEAD; THE GUI MENU IS THE ONLY PATH
dosbox-x 2025.02.01 has no loadstate CLI flag (--help verbatim: only
-conf/-savedir/-erasemapper/-startmapper/-defaultmapper/-nogui/-nomenu), no
autoexec command, and no [hotkeys] conf section (reference.full.conf grepped:
zero hits). CONF-ONLY LOAD IS REFUTED: saveslot=60 + forceloadstate=true sets
"Active save slot: 60" and never loads — forceloadstate is documented
(reference.conf L182) as a MISMATCH-BYPASS flag ("load even if it finds there
is a mismatch in the version, machine type, program name and/or memory size"),
not a trigger. HOTKEY ROUTES ARE REFUTED FOR tools/xsend: the menu prints the
chords Save state F12+S / Load state F12+L, but xsend sends keys with state=0
(no modifier support — xsend.c: "state=0 intentionally: synthetic modifiers
unverified"), and bare F12 is the hostkey. MAPPER-EDITOR BINDING IS REFUTED
WHILE THE GAME RUNS: the editor refuses with "Another program is already
running." (observed dialog). What WORKS (measured, docs/re/selfplay.md t260):
launch WITHOUT -nogui and click Capture -> Load state via xsend synthetic
BUTTON events (SDL2 accepts those), with -savedir pointed at a scratch copy of
the banked ZIP. Do NOT re-attempt: conf-only load, bare-F12, mapper-editor
binding mid-program, or any -nogui loadstate.

## t261 — THE t1255 BANK STATE IS NOT DRIVABLE: loadstate RESTORES IT INTO AN INPUT-DEAD GAME
Measured 2026-11-01 21:02-21:20 (docs/re/_wip_t261.md S1): the t260 load
sequence reproduces exactly (Loaded. (Slot 60), watcher row t=1255 V=14) but
the loaded game NEVER accepts input — 6 NEXTTURN presses no-advance, Escape
and 'c' legs 0 px, screen md5-frozen across minutes, ring core-state identical
across slots — while the SDL menu bar still responds to the same xsend path
(Capture dropdown opens, pixel-diff 0.043) and autosave churns. The t1254
softlock class is INSIDE the save. Do NOT plan any drive on a loadstate of
bank-t251-live1255; a restored state must first pass an INPUT-LIVENESS PROBE
('c'-toggle delta > 50 px). Structural decode of a round-trip re-save (t260's
verification) cannot see this.

## t265 — MINING st4 MID-TURN DISPLACEMENT FROM AUTOSAVE CORPORA IS DEAD
The OQ-019 "live in-system march" residue (t190/t193 form) is NOT observable
at 10 s autosave-ring granularity, corpus size notwithstanding: on the t261
DRIVE corpus (~150 real turn advances, healthy regimes isolated), every st4
run spanning turn advances has net displacement 0.00 with constant [+0x59],
every big mover is a 4<->5 frame switch, and same-turn st5 deltas are exactly
0 (ships.md S24). A ship resolves its in-system move inside one turn boundary.
Re-running this census on a bigger corpus wastes an iteration. The residue
needs a sub-ring instrument (runtime watchpoint class) or is dropped. Related
zero-census: magnetron landings leave an OFF-32-GRID st4 row (rng%200 on both
axes, 0x21f58) — 0 witnesses in 6,184 st4 rows; a player-activated use is the
only remaining witness route.

## t266 — DO NOT TRUST playcap ROWS 2026-11-01 21:38-23:06 AS PRODUCTION EVENTS: TWO-WRITER RING COLLISION (campaign-fingerprint law)
The t261 "production :9 softlock at 21:38" narrative is CONTENT-REFUTED: the
flip slot-pair (bank-t261-t1255 53->54, mtimes 21:38:12/22) changes CAMPAIGN
(md5 of the star->planet-owner table: f8bf068b76 -> e1d3bdc128), production's
dosbox.log has ZERO "Loading state from slot" lines, and the post-flip ring
holds only the restored-t1255 campaign. A stray second dosbox (savedir
redirected to playcap/save) wrote those slots; production's own autosave went
silent at 21:38:12 (its own silent guest hang is real, but every "t1255/V=14"
event attributed to production that evening — incl. the t265 slot-30 tail-
running feed — belongs to the RESTORED campaign's ring). LAW: fingerprint a
slot's campaign (star->owner-table md5, see selfplay.md t266) before trusting
ANY cross-session timeline claim; multi-writer windows look exactly like
engine anomalies otherwise. Evidence + quantified ~150 s oscillation:
docs/re/selfplay.md t266 block.

## t271 — WIRING the T39b Terraforming/Automation completion branches into the rewrite NOW — DEAD (zero-witness class)
*** AMENDED tSYSSCR-13 (2026-12-04): REOPEN CONDITION (a) IS SATISFIED — the
human build-order UI SHIPPED (t406 PROJECT SET + tPLACE-1 cell click,
ui.cpp orderProject), so the ITEM-36 branch was wired verbatim per this
entry's own terms (T39b: byte1:=0xFF slot freed + byte0:=1 cell->class 1;
picker barren-only leg per checker 0x38554; pins test_terraform_tsysscr13;
docs/re/income-law.md tSYSSCR-13 block). WHAT REMAINS DEAD HERE: the
item-35 Automation word2|=2 + 0x39545 x3-days leg (needs per-SLOT word
state the port does not model — deferred by size, not refuted), and the
zero-witness framing: still ZERO vendor completions of item 36 witnessed
corpus-wide (the wire is law-driven from the cited branch table, not
witness-driven; a live witness stays a nice-to-have). AI-unreachability
*** AMENDED AGAIN tSYSSCR-14 (2026-12-04): the item-35 DEFERRAL IS RETIRED —
it rested on a misread that has now been measured out. The 0x39545 x3 leg
keys on bl == 0x23 = 35 = AUTOMATION at the PRICED SLOT (bl is the slot's
item-id byte, loaded 0x394f4), and the `cmp si,[ecx+0x52]` guard is
SATISFIED AT ALL SIX CALL SITES of FUN_000394d8 (0x390a3, 0x39573, 0x3bf78
and 0x3c669 gated on hovered==pending, 0x3dd8b, 0x3e08f where bl is preset
0xff so the leg cannot fire) — the resolver only ever prices the PENDING
slot, so NO per-slot word vector is needed; the port's pendingItem IS the
guard. The word2|=2 completion write (0x3920d) has ZERO consumers (all 27
slot-word2 sites read bit0, the upper charge byte, or the whole word != 0) —
dead state, same class as the T271 S4 shield byte. WIRED: game::buildCostWord
(completion gate 0x390a3 + the three days readouts); income-law.md
tSYSSCR-14 block carries the census and corrects S8's "item 23 (Ship) ...
TRIPLED" conflation (Ship takes the separate 0x17 design branch and is never
tripled). WHAT STILL STANDS HERE: the zero-witness framing (no vendor
item-35 or item-36 completion has ever been witnessed in the corpus — both
wires are law-driven from cited branch tables), and the AI-unreachability
(scorer excludes rows >= 22) stands — the branch is human-UI-only by
construction. ***
The route "OQ-016 per-cell residue: implement item-36 completion (word2:=0,
byte1:=0xFF, byte0:=1 terrain mutation) and item-35 completion (word2|=2) in
buildPhase" is dead until re-open conditions hold. MEASURED (scripts/
r271_cellreach.py + r271b_tfdrill.py + r271c_pendctx.py, 1074 saves x 66 runs,
slot array via STATE locator law): item 35 appears in ZERO slots anywhere;
item 36 appears 78x ALWAYS as a player mid-progress queue (+0x54==36, word2
bit0 CLEAR, +0x50 acc 32..48 of COST 50, turn frozen on idle production
captures) — ZERO completions ever witnessed corpus-wide. Static: the original's
own AI can never buy either (scorer loop 0x3f528..0x3f592 excludes rows >=
[0x73e3c]==22 verbatim; emergency chain purchase sets {38,18,19,11}+{12,13,14,
15,37}, ai-dossier.md S10) — they are human-UI-only items and the rewrite has
no build UI (kBuildOrder documented stand-in). Wiring them adds behaviour the
captured original never exhibited (t256c principle). RE-OPEN CONDITIONS: (a) a
human build-order UI ships in the rewrite (then wire the T39b branch table
verbatim), or (b) a capture witnesses an ACTUAL item-36 completion (then the
mutation law gets its first live confirmation + a pin). Related banked facts
(pending reserves its slot byte1:=id/word2-clear; per-slot shield byte has no
mapped consumer; AI orbital shipyard-tail template {28,29,30,0,26} @0x89360):
docs/re/income-law.md T271.

## t272 — DOSBOX-X WRITE WATCHPOINT ON THIS BOX IS DEAD (instrument does not exist)
The installed dosbox-x 2025.02.01+dfsg-3 SDL2 has NO debugger command set
(strings -n 2: zero "bpm"/"bph"/"clrbp*"/"bplist"/"dbgcon"/"breakpoint"/
"watchpoint"; the DEBUGBOX internal errors "Bad command or filename"; the GUI
has no Debug menu despite en_US.lng carrying dead debugger strings; -break-start
is accepted and IGNORED — game boots to title, measured, screenshots in
work/r1/wp-t272/). /usr/bin/dosbox 0.74-3: zero debugger strings. No
bochs/qemu/valgrind on the box; ptrace stays dead (R4). DO NOT re-census this
binary and do NOT pilot -break-start again (GOAL.txt standing decision, now
empirically vindicated). Full trail docs/re/score.md S15. Related keeper: a
title-screen scratch boot does NOT have the ascend.exe image resident in guest
RAM (scripts/r272_scratch_resident.py) — any future debugger-class session must
click into a campaign first. If the user ever supplies a debugger-enabled
dosbox-x build, this route re-opens (S15.5).
SUPERSEDED 2026-11-02 (t282): the user authorised a build; upstream master with
--enable-debug=heavy (work/r1/bin/dosbox-x-dbg) ACCEPTS BPLM/BPPM/BPM over its TCP
MCP control channel and a BPLM MEASURED FIRED (docs/re/dosbox-debugger.md LIVE
VERIFICATION). The negative below holds ONLY for the dfsg /usr/bin/dosbox-x, which
production :9 still uses. DO NOT re-census either binary — t282 measured both
sides. Watchpoint work now runs on dosbox-x-dbg on a scratch copy.

## t277 — DETECTING A DOSBOX-X -time-limit DEATH FROM ITS LOG IS IMPOSSIBLE (KEEPER)
The t277 queue row asked for "the exact farewell line in the log or strings" for
the time-limit exit. IT DOES NOT EXIST, measured three ways: over the 290 MB
production log work/r1/vnc/dosbox.log `grep -c 'Shutting down'` == 0 and
`grep -c -i 'kill'` == 0; /usr/bin/dosbox-x holds only the help text ("Kill the
emulator after 'n' seconds") and the conf variable name; and the golden witness
on disk — work/r1/selftest-t111-playcap/dosbox.out, the t111 TL=90 self-test —
expired silently (9 saves == 90 s, last line `LOG: [21:10:42]: Saved.
(Slot 49)`, EOF right after the `Active save slot: 1 [Empty]` slot-list refresh).
DO NOT author another task that greps for a TL/shutdown marker, and do not treat
the trailing `Extracting: Program_Name/Time_Stamp/Save_Remark` churn as exit
evidence (it is the SAVE-path slot-metadata refresh, same misread class as the
t266 note). Liveness is /proc-polled from the recorded pid:
scripts/r1_game_health.py (T:WARN at 14400 s, T:EXPIRED after). Death CAUSE is
still diagnosable offline, but from the RING, not the log: ~2880 autosaves per
8 h of life == TL 28800 expiry (docs/re/selfplay.md t277 Law 1).

## t284 — CLASSIFYING A STORED POINTER BY (p - (B+0x82bb0)) MOD STRIDE IS DEAD (the 0x88 trap, third sighting)

While testing whether ship+0x59 can hold lane-pool pointers, decoding stored u32s
as X = p - (B + 0x82bb0) put every target "in the data segment but congruent to
NEITHER pool" — a false negative that nearly killed the contest-gate decode.
The stored-pointer law (OQ-011, and score.md S2's runtime-relocation note) is
X = p - (B - 0x88 + 0x82bb0): DIRECT data reads use B+0x82bb0+X, POINTERS decode
with the -0x88. Re-decoded, kind-5 orders land EXACTLY on lane records and
kind-4 exactly on star records (scripts/r284_deref.py's head classifies both
conventions side by side — keep it as the canonical reader). Any future
pointer-class census MUST decode via ptrX()-style -0x88 arithmetic or it will
manufacture "no such structure" negatives.

## t284 — "V (DAT_482fb) IS A LINEAGE/HISTORY FUNCTION" IS SUPERSEDED (do not mine history again)

S10 #3 read the same-turn V=14-vs-23 pair as requiring history. t284's replay
(scripts/r284_vreplay.py) reproduces EVERY banked V from the save's OWN snapshot
(state object + visibility masks + relation cells + ship order pointers):
295/409 EXACT, the 114 misses exactly the pre-first-end-turn slots whose stored
value is 0, and the predicted visited-lane set matches the persisted +0x21
marks 409/409. The lineage lives IN THOSE FIELDS, not in a hidden accumulator
of the past. Do not author V-tasks that diff turns looking for "carried state";
the closure route for the remaining residue is the THRESHOLD witness only
(selector arm + V>=25 + end screen).

## t285 — NAIVE DRIVE PROBES ARE DEADLY: Escape AT THE GALAXY MAP EXITS TO THE TITLE MENU, AND THE RING NEVER NOTICES (full chain + Nov-1 reattribution)

WITNESSED 2026-11-03 04:38 (screenshots banked, work/r1/bank-t285-flip1255/):
one Escape at the bare campaign map ejects to the TITLE MENU while autosave
keeps writing the RAM campaign — in_game stays True, so ring/watcher-based
title-menu guards are STRUCTURALLY BLIND (the ring_in_game() gate added today
catches death, not this). A subsequent popup-drain click hits the white title
rows; a Load Game click makes the game replace the RAM campaign (fp
3a189896 -> 39614c7c measured 20/20 both sides). Pixel-diff "input ALIVE"
during the ejection is the t266 starfield false positive. DEAD ROUTES: (a) any
driver that probes with Escape-first (the pre-t285 r1_t261_drive.py input_alive
— patched 'c'-first); (b) any campaign-identity claim from fp EQUALITY ACROSS a
load (the name-anchor locator drifts, recs 152->156; use the r1_slot
ship_records census across loads); (c) treating the t261/t266 RAM campaign swap
as a stray-second-dosbox event — the Nov-1 flip slots carry the SAME loaded
campaign fp as today's self-inflicted load, and the Nov-1 drive log shows the
identical probe/drain tell (docs/re/driver-selfharm-t285.md §3). The two-writer
RING law itself STANDS (ring-content corruption is still a second-writer
phenomenon). Every future drive row must satisfy the STATE.md DRIVE-CLASS
PRECONDITION (screen-based title-menu detection, STOP-AND-LOOK on 2
no-advances, no Escape at the map).

## t288 — THE DEBUGGER BUILD (work/r1/bin/dosbox-x-dbg) CANNOT RESTORE A 2025.02.01 SAVESTATE ZIP
Measured 2026-11-03 (work/r1/t288-probe-dbg-a0-20261103-104330): GUI-mode dbg
session (2026.10.01 master), BREAK lottery WON at the title screen, BPLM armed
('00. BPLM 0028A4C6 (00)'), EXEC RUN, Capture->Load state clicks delivered
(xsend rc=0): pty shows 'Loading state from slot: 60' then glibc
'corrupted size vs. prev_size' — process ABORTED mid-restore, 'Loaded. (Slot
60)' never printed. The abort is in the LOAD path (BREAK had already survived).
Mechanism [unverified]; do not retry dbg-restoring bank states for watchpoint
work. Route that WORKS for the input-global questions: release /usr/bin/dosbox-x
(2025.02.01, same version as the bank) + offline ring census of the game's own
globals (scripts/r288_softlock_probe.py, docs/re/selfplay.md t288). Writer-EIP
ambitions on restored states need a DIFFERENT instrument (e.g. same-version dbg
build), not this binary.

## t286b — A RING-MEMBER INDEX FED TO BPLM AS A LINEAR IS ALWAYS THE WRONG BYTE
Measured 2026-11-03: t286's entire zero-fire thread (runs 1/4/10, incl. the
run-10 "refill happened in the ring, bp armed, zero fires" puzzle) was ONE
bug: sig_hits/pointer scans over a save-zip Memory member return MEMBER
indices; guest-linear == member - 0x88 (H). Arming the member index watches a
byte 0x88 too high — run 10's armed byte is 0 in all 20 of its own slots
(dead byte, unfireable by construction), while the corrected byte flipped
0->80 across the observed refill. SILENT by nature (arm succeeds, BPLIST
lists it, nothing errors). DEAD: (a) any BPLM/linear consumer fed a
member-scan finding without -0x88; (b) the t286 candidate readings "BPLM
blind-heap arms unreliable", "the write path escapes the heavy check", "the
fire path dies post-restore" — all SUPERSEDED by the corrected positive
(wp-heap-planets-blind-20261103-114454 fired on attempt 1). Related trap: the
ring FREEZES at the last autosave before a fire (CPU stopped), so stack dumps
read from the ring around a fire are STALE — bank registers via EV over the
socket. Full account docs/re/_wip_t286b.md + dosbox-debugger.md t286b.


## t296 — CLICKING STAR DOTS TO SELECT A SHIP IS DEAD, AND NOW PROVEN SO
t293's three launches (dot-clicks navigate, never select) were OBSERVATION;
t296 cites the mechanism (ships.md S24): the orbital bright dots are kind-3
PLANET clips, and BOTH selection legs test `cmp BYTE [clip],0x2; jne skip`
(0x1b6fc msg-0x53, 0x1b9f6 mouse msg-4) — a planet clip can NEVER select.
Second binding negative from the same pass: in mode 2 (ship selected) a PLAIN
MAP CLICK DESELECTS — 0x1b0d6 reads WORD [win+0xbc], 0xffff ->
`mov BYTE PTR [win+0xb7],0x0` @0x1b114. DEAD: (a) any route that aims at
star/orbital dot pixels to select; (b) any choreography that plain-clicks the
map after selection expecting destination entry. Ship selection requires the
SHIP SPRITE clip, which exists only for kind-4 (in-system) ships (0x1d6bb).

## t298 — FLEET-ROW-BY-ARRAY-RANK NAVIGATION IS DEAD; UNBOUNDED SCREEN FINDERS DEAD
Row->ship mapping law was inferred, never measured; run-3 vision on the open
FLEET window: rows top->bottom = slots 18/7/16/22 (Sparrowhawk/Erebor/
Erchamion/Ignatz) — NOT array order, NOT name order, NOT kind order (sort law
UNKNOWN; the only reliable row identifier is the NAME rendered in the row).
Any future fleet-row automation must read the row name (vision or the ship
name field record+0x34 matched against a screen read), never its position.
Separately: screen finders without the BatModeWnd client-rect bound (x 7..465,
y>=112) return sidebar chrome as "sprites" (run 3: (597,140),(612,259)) —
every click aimed at them hits the sidebar. Fixed in r298_order_session.py.
The scripted MOUSE session class is also budget-spent by standing law
(t293 three + t297 one + t298 three): the next witness on the selection/order
legs is the debugger class (t299), not launch #4.

## t299 — THE STATIC BATMODE MSG LAYER IS NOT EXECUTED BY SYSTEM-VIEW CLICKS
Claim tested (t297 static reading): system-view ship clicks walk msg-4
router 0x1b070 -> batcon 0x1b91c -> select/publish legs, so a debugger BP
on those legs witnesses selection. MEASURED FALSE (3 debugger sessions
work/r1/t299-leg-20261104-{205111,205500,205849}, 8 code BPs armed incl.
handler ENTRY 0x1aef8 and router 0x1b070, MEMDUMPBIN control byte-exact,
pty 'Memory breakpoint' count 0): clicks on the validated ship sprite
(48,151), planet (439,331) and empty (236,200) in the Icarus system view
executed NONE of the eight addresses — IN SESSIONS WHERE FLEET-button,
row-jump and End-Turn clicks demonstrably changed game state (ring diffs
122756 / view change / t 1086->1087). windows.txt VERBATIM: BatModeWnd rect
7,7-465,472 contains all three click points; every named child button sits
x>=479, so no child intercepted them. Static cross-check: 0x1aef8 and
0x1b070 have ZERO E8 callsites and ZERO u32 refs in the payload image.
DEAD: any plan that witnesses system-view selection/orders by arming the
STATIC legs 0x1b91c/0x1ba39/0x1ba5e/0x1baa7/0x1bad3/0x1b114 (or the router)
and clicking ship/planet/empty pixels. NOT claimed: that selection is not
msg-dispatched SOMEWHERE (window-manager hit-test vs wrong handler
attribution is separated by the t301 TOGGRID control-click probe; see
docs/re/_wip_t299.md S8). t298's 'not refuted' is hereby a CITED negative.
T301 AMENDMENT (binding): the t301 control-click probe ran (2 full sessions,
t299-leg-{213540,214042}) and ZERO-FIRED, but the control was INVALID — rect
557,403-587,433 is pixel-BLACK in the Icarus view (uniq=2, mean~0) and
windows.txt assigns the same rect to TOGSHIPS/COSMOSWnd as to
TOGGRID/BatModeWnd (sibling windows, identical 7,7-465,472 rects). The probe
therefore separates NOTHING, and DEAD is now also: any control-click test at
a rect not pixel-verified non-black in the current view screenshot. The
underlying question was resolved OFFLINE instead (ships.md S28): dispatch =
`mov ecx,[win+0xa7]; call [ecx+4]` into the active window's class table, slot
1 = universal dispatcher file 0x30d08; the t299 zero-fires are an
ARMING-FAILURE (wrong class table), not evidence of a click bypass. The
stronger t300 claim 'system-view clicks never reach the batmode msg layer'
is downgraded: they may well reach BatMode/BatControl class legs — none were
ever armed (tables 0x2478e8/0x247850 slots 0/2/3). Witness route = re-armed
r299_leg_session.py (router+cos_*+btn_* legs; stops dump the window-record
NAME via magic 0x12345678 + +0x20).

## t302 AMENDMENT (binding): the t299-entry zero-fires are now FULLY
## re-attributed and the class-witness question is OPEN AGAIN (route proven,
## residue moved). Measurements (run work/r1/t299-leg-20261105-004605 rc=0 +
## pty re-scans of all 12 pre-t302 runs with the CORRECTED fire pattern):
(1) Pre-t302 zero-fires were REAL non-executions (corrected-pattern re-scan:
zero code-view renders for the old leg sets in every pty) — but the detector
itself had been DEAD until t302 (pattern `0160:001E5F84` never matches this
build's DrawCode form `1E5F84 56 push esi`), so any fire in t299-t301 runs
would ALSO have frozen the guest unnoticed. The t299/t300 state-advancing
clicks prove their guests stayed alive => genuinely no fire. Consistent.
(2) DEAD is now also: "map clicks dispatch through a class-table SLOT" —
sprite/planet/empty clicks (Icarus view, live guest, 5 un-witnessed legs
armed: cos_entry/cos_s5/btn_entry/router/batmode_dead) fired NONE (pty census
0 each). Equally DEAD: "clicks bypass the class msg layer" — End-Turn fired
btn_hdlr (table 0x247cb8 slot 2) on record NEXTTURN edx=0x7 == windows.txt
SENDMESSAGE 7 verbatim; the turn-advancing click fired COSMOS slot 3.
(3) Live law: msg edx=0x3b pumps COSMOS slot 2 (cos_hdlr, file 0x26b34) ~1/s
with eax=window record magic 0x12345678 NAME='COSMOSWnd' (3 samples) — any
armed hot leg guarantees re-stops; instrument must drop witnessed legs
(BPDEL-before-RUN protocol, docs/re/dosbox-debugger.md t302 block).
(4) Route forward (NOT refuted, t303): census edx at cos_hdlr entry per click
(census mode: same-leg re-arm every stop) + the five call-[ecx+4] sites
(img 0x26eda/0x30d02/0x7a7eb/0x7aa3e/0x7b020), then read the cos_hdlr
msg-switch statically. BatControl legs (0x15630/0x156d4/0x16420) remain
unarmed-and-untested; add only if the census points there.

## t303 AMENDMENT (binding): T301 S6.2 UNIVERSAL-SLOT-1 LAW IS REFUTED. The
## "every click (working or not) walks slot1 0x30d08" claim died on two
## independent witnesses (docs/re/_wip_t303.md S4-S5):
(1) t303 census (2 full sessions, runs work/r1/t299-leg-20261105-{015611,
020416}, instrument control MATCH=True x5, ZERO freezes — the arm/click/
disarm census cycle beats the t302 resume bug): whole-log pty census
{cos_hdlr: 15, disp_26eda: 0, disp_30d02: 0, disp_7a7eb: 0, disp_7aa3e: 0,
disp_7b020: 0}. The 0x3b pump delivers msg 0x3b to cos_hdlr (slot 2) WITHOUT
ever executing a single `call [ecx+4]` site. Slot 1 == P0+0x30d08 in every
class table remains [verified]; it is NOT the universal msg dispatch point.
(2) t302 run 004605's OWN log: 00:48:10 're-armed 7 legs ok=True' (BPLIST
contains 0160:1F0158=router) then 00:48:21 STOP endturn-p1 leg=btn_hdlr —
the positive-control End-Turn click reached slot 2 with router armed+silent.
(3) A WORKING map click that opens the ship dialog (sprite (48,151), pixel-
proven landed 66717 px, vision: modal "Ship 'Sparrowhawk'" Leave Orbit/
Abandon/Cancel) fired NONE of cos_hdlr + 5 slot-1 sites inside its 45 s
window. Map-click entry is NOT cos_hdlr and NOT slot-1 — the t303 assignment
premise ("map clicks must branch INSIDE the cos_hdlr slot-2 handler") is
DEAD as stated.
(4) Static (payload): indexed indirect calls ff 14 modrm = ZERO everywhere;
`mov r32,[r32+0xa7]` = 21 sites (cluster 0x14de8-0x14f14 x6 + 0x1d82c,
0x2cb4a, 0x3c941, 0x49556, 0x495c4, 0x4982f, 0x4eabd + the 2 ff5104
predecessors); dialog strings 'Leave Orbit'/'Abandon'/'Scientist Takeover'
NOT in payload plaintext. Route forward (t304, NOT refuted): at ANY cos_hdlr
stop dump [esp] — ret0 names the real dispatch caller verbatim (bank_stop
PATCHED for this, ret_stack.ret0/ret0_file_off); arm the census there.
DEAD too as a control design: planet/empty/NEXTTURN clicks taken while an
unclosed modal dialog is up (t298 law re-broken in t303 — close_eventwin
BEFORE every control click; and a NEXTTURN control needs btn_hdlr ARMED).

## t304 AMENDMENT (binding): (1) T302/T303 'MAP-CLICK ENTRY IS NOT THE CLASS
## MSG LAYER' IS RE-SCOPED: btn_hdlr msg 0x1 NAME='Leave Orbit' fired for the
## pixel-proven working sprite click (48,151), reached via pump call site file
## 0x56cda (ff 56 08 call [esi+8]; [esp] ret0=0x21612d witnessed 41+12 times,
## run work/r1/t299-leg-20261105-033648). Slot-1 stays dead (t303 stands);
## 'not cos_hdlr, not slot-1' stands; 'not the class msg layer' is DEAD.
## (2) THE PRE-t304 SITE-ZERO-FIRE LOGS ARE A CORE ARTIFACT, NOT GAME
## EVIDENCE: `core` is a [cpu] setting (canonical dosbox-x-2026.10.01.conf
## L494-497) but sat under [dosbox] in every session conf (inert) -> all
## t299..t304 runs ran the DYNAMIC core (pty warning verbatim); dynrec checks
## heavy BPs only at run-loop top (core_dynrec.cpp:268) = indirect-branch
## targets, so mid-block call-site BPs CANNOT stop. Do not re-read those logs
## as dispatch evidence; do not re-arm site legs under a conf whose [cpu]
## section is missing.
## (3) UNDER THE FIXED CONF ZERO STOPS BANK EVEN FOR cos_hdlr (runs
## t299-leg-20261105-051904/-052925, guest alive) — UNRESOLVED instrument
## anomaly (STATE t305). Do NOT conclude handlers stopped being called.

## t305 AMENDMENT (binding): THE t304-(3) "NORMAL CORE BANKS ZERO STOPS"
## NON-ANOMALY IS RESOLVED AS AN INSTRUMENT DEFECT — the stops were happening
## unbanked (fire-pattern blindness). SOURCE LAW (debug.cpp DrawCode): the stop
## line is the unique PAIR_BLACK_GREEN (ESC[30m ESC[42m) prefixed render, and
## its address token is the full 0160:0021612A form OR a LEADING-ZERO-STRIPPED
## SUFFIX of variable length ('1612A', '60C4') — no fixed-width regex works.
## Run t299-leg-20261105-061825 (rc=0, fixed FirePat detector) MEASURED the
## click->dispatch map under the correct core: baseline pump 0x56cda msg 0x3b
## COSMOSWnd; sprite msg 0x8 PLIND (+btn_hdlr); planet msg 0x8 PLANETALLOC
## (t304's planet 'Cancel residue' SUPERSEDED — drain was applied); empty ONLY
## site 0x56c74; NEXTTURN msg 0x8 PLSQUARE (+btn_hdlr); 20 other slot-2 sites
## cited ZERO. Do NOT re-run the census to re-confirm this map; the writer of
## the SELECTION STORE (DAT_000482fb) is the remaining datum (OQ-019 open).
## Any debugger-log reading pre-t305: apply FirePat regression first
## (docs/re/dosbox-debugger.md t305 block).

## t306 AMENDMENT (binding): THE BATMODE STATIC-GATE ROUTE TO THE LIVE
## SELECTION WITNESS IS DEAD. Run t299-leg-20261105-101054 (rc=0, corrected
## core + FirePat, positive control btn_hdlr alive): the working sprite click
## fired ZERO at BatModeWnd entry 0x1aef8, msg-4 router 0x1b070, and effect
## writers 0x1b71f/0x1ba39 (ships.md S32). Do NOT re-arm these four legs for
## map clicks and do NOT re-derive the t296 gate map (it stands statically —
## the click layer simply never dispatches into BatModeWnd from the system
## view). The selection-writer hunt continues ONLY at the non-batmode members of
## the t296 cited store census (ships.md S24/S32): DAT_43508 {0x51a8e, 0x51fc2,
## 0x55bbd} and DAT_43504 {0x28ec2, 0x28ef6 cosmos star-click, 0x36b01
## diplomacy row, 0x52003 ship order-target, 0x55d35} — or by naming a
## DIFFERENT live-witnessed trigger for msg 0x53/0x50 (t296's widget imm
## census found none outside the batmode family; re-derive only from a
## witnessed poster, not another click battery).

## t308 AMENDMENT (binding): THE BRIGHT-DOT GALAXY-MAP PIP LAW IS DEAD. The
## sum(r+g,b)>380 nearest-first rule (r293 enter_system legacy) selects purple
## UI-text fragments and field dots at the campaign map, and its one hit was
## Icarus's own pip twice (same-value store = invisible datum). Do NOT reuse
## it for star selection. Use the GREEN-ANNULUS law (ships.md S34: green
## family {(0,85,40),(0,113,56),(0,142,69)} BFS clusters >=10px, centroid,
## >=50px from the known Icarus pip (238,282)). Also binding: the sav Memory
## member is +0x88 off guest linear — any "DAT address" quoted WITHOUT that
## conversion is void (t307 S1); the oracle at B+SL.OFF+X is CORRECT and the
## DAT-base question is CLOSED, do not re-open it.

## t309 AMENDMENT (binding): THE RING SELECTION CHANNEL IS DEAD AS AN
## EXPLANATION AT MAP IDLE — do NOT arm the 0x55ae8 consumer family (or the
## 0x55a60/0x56ad4 post fns) hoping map/star/turn clicks light them up.
## Measured run t299-leg-20261105-161711: post-fn ENTRY legs (gate-free
## prefixes) fired ZERO whole-log incl. two hot holds; ringB count/widx
## snapshots 0 in every window; the star-click RING-A post body never ran
## (idx stayed 0). Selection is RENDER-DIRECT (direct DAT_43504/08 stores).
## Also dead: (1) the t296 'selection posts ring code 0x10' reading — the
## star click posts RING-A {code=edx=1, param=ebx=0x10}, and RING-B's two
## 0x10 posters {0x41c17, 0x499e0} are never called at idle; (2) ringA_resolver
## 0x55df4 AS AN IDLE POSITIVE CONTROL (caller gate ([core+0x44aa]>>16)>0 is
## itself unincrementable at idle — a zero there proves nothing); (3) any
## whole-log count computed as fire_pats(LEGS[name]) — the harness form is
## fire_pats(P0+LEGS[name]), bare offsets count ZERO.

## t310 AMENDMENT (binding): (1) ds:0x484ec IS LAST-MOUSE-X, NOT A TURN
## COUNTER (measured 2/2: 0x30 after an x=48 click, 0x1b7 after x=439) — the
## t296/ships-S24-era 'turn-gated ds:0x484ec>0x96' label on the 0x51a8e store
## is DEAD; the fn-0x51834 msg-0x1c01 branch selects on screen-X>150. Do not
## schedule or gate anything on 0x484ec as a turn proxy. (2) FILE-IMAGE u32
## scans for class-table membership are STRUCTURALLY BLIND (relocated entries:
## fn 0x51834, cos_hdlr, btn_hdlr all 0 hits in the file, 1/1/4 hits in the
## sav Memory member at rebased value entry+P0) — the RAM scan of a run's own
## .sav is the ONLY class-table route; do not re-run file scans to 'confirm'
## zero membership. (3) fn 0x51834 IS THE STATUSWND MSG HANDLER (class grid RAM
## 0x248040, instance [win+0xa7]=0x5fc0 rebased->0x247FC0, sole magic-bearing
## referrer named 'STATUSWND') — a destination-widget hypothesis must go
## through STATUSWND focus + msg 0x1c01 (senders: 0x16168 relay, 0x35696 digit
## keys), not through generic map clicks: whole-log zeros at all five writer/
## relay legs with btn_hdlr x4 alive (run t299-leg-20261105-173627).

## t311 AMENDMENT (binding): "STATUSWND-FOCUSED DIGIT KEYS SEND 0x1c01 TO THE
## DESTINATION WRITER" IS DEAD AS A LIVE TRIGGER. Run
## t299-leg-20261105-182822 (rc=0, ENTRY leg fn51834_entry armed FIRST,
## control btn_hdlr x4 alive): the fn 0x51834 entry fired ZERO whole-log —
## the entry BP fires for ANY caller, so STATUSWND received NO msg of ANY id
## on the bare-map/key/fleet/planet/NEXTTURN battery. Measured focus datum:
## digit keys on the bare map hit btn_hdlr window 'NEXTTURNCONT' (button-
## family class, edx=0x3, ret0 file 0x3177d) — the map's key-focused window
## is NOT STATUSWND, so the digit sender's call [esi+8] structurally cannot
## reach fn 0x51834 from map focus. Do NOT re-arm fn51834_entry hoping a map
## battery messages it; the writer hunt continues ONLY via the order-
## placement choreography with fn 0x51b68's writer legs {0x52003, 0x51ac9,
## 0x51fc2} armed (t309 S3.4 inventory). Also banked: DAT_43508 churns
## 0x26fe77<->0x26f00d across autosaves with ZERO armed writers firing — a
## DAT delta is never a witnessed store (t298-C law re-observed).

## t312 AMENDMENT (binding): (1) "SPRITE-PIXEL CLICK SELECTS THE SHIP" IS DEAD.
## Run t299-leg-20261105-192246 (rc=0 attempt 1, fn 0x51b68's writer pair
## {w43504_52003, w43508_51fc2} armed whole-battery, control btn_hdlr x4
## alive): sel43510 = 0 in EVERY oracle snapshot including sprite_before AND
## sprite_after at the validated sprite (48,151), and mode4226 0x1->0x11 is
## the map->system VIEW id (t309 law), not a selection mode. The click
## dispatches msg 0x8 to 'PLIND' (repaint, t305 law) and selects nothing —
## identical in t305/t306/t311/t312. The t311 amendment's "writer hunt
## continues ONLY via the order-placement choreography" is therefore ITSELF
## now spent: without selection there is no order, so do NOT re-run this
## battery shape with fn 0x51b68 legs armed again. (2) BOTH in-image msg-
## 0x1c01 SENDERS ARE MEASURED DEAD: s2_1616f zero (t311) AND s2_356a5 zero
## (t312) even though digit keys demonstrably reach a window (btn_hdlr
## 'NEXTTURNCONT'). Do not arm either sender hoping another battery shape
## fires it. The OQ-019 residue is ONE hole (per-ship select); the next
## route is the fn 0x51b68 CALLER hunt via the t310 class-grid RAM scan
## (grid containing 0x51b68+P0: slot index FIRST, then which table the game
## consults) or a FLEET-window selection path — not another map battery.

## t313 AMENDMENT (binding): (1) "fn 0x51b68 IS A FUNCTION / ORPHAN" IS DEAD.
0x51b68 is mid-body of fn 0x51b64 = FLEETWND class-grid slot 3 (grid base RAM
0x248030, cp 0x247fa8 named 'FLEETWND' via magic rec 0xfe7a90). The writer
pair {0x52003 DAT_43504, 0x51fc2 DAT_43508} + the 0x52037 block are the
msg-0x1c01 continuation of FLEETWND's handler fn 0x51cc4 (je 0x51f3b exact),
reached via the SYSTEM-STATE jump table (file 0x3d100 unrelocated; RAM
instance 0x211188 {0x51fb5 x3, 0x51ff6, 0x52037}, runtime-composed, whole-RAM
unique). Do NOT re-run offline caller censuses on these targets: E8/jcc/u32
censuses are all measured zero AND the live edge is the runtime table —
offline is EXHAUSTED (t313 S8). (2) THE DESTINATION-WIDGET HUNT IS FLEETWND,
NOT STATUSWND: STATUSWND's 0x1c01 path exists (t310) but FLEETWND has its own
(0x51f3b), and the t312 dark-writer datum is explained by focus: digit-key
0x1c01 landed on 'NEXTTURNCONT' (btn class), never FLEETWND. Any future
0x1c01 trigger attempt MUST establish FLEET-window focus first (open_fleet
route exists in r299_leg_session.py) and arm fn51cc4_entry as census leg[0];
re-arming STATUSWND legs or bare-map senders is spent (t311+t312 stand).
(3) CLASS-GRID LAW FIXED: grids are stride-6 at grid_base; cp = grid_base-0x88
(magic rec: magic at rec+0x00, NAME rec+0x20, cp rec+0xa7); dispatcher =
0x30d37 call [cp+0xc]. t310's '0x248040 slot 4' = 8-byte-shifted read — use
r313_class_scan.py / r313_name_b.py, not hand walks.

## t314 AMENDMENT (binding): (1) "A DIGIT KEY UNDER FLEET-WINDOW FOCUS REACHES
## FLEETWND's 0x1c01 PATH" IS DEAD. Run t299-leg-20261105-212402 (rc=0, focus
## VERIFIED at arm: rails=188 + popup-closed reguard): fn51cc4_entry (armed
## 10x, all windows incl. fleet_keys) fired ZERO whole-log — FLEETWND receives
## NO msg of any kind from the keyboard with its window open. The only
## fleet_keys stop was btn_hdlr win='STATSHIPLST' msg 3 (ret0 file 0x32943,
## inside STATSHIPLST's own slot-2 fn, cp 0x247c70). Do NOT re-run the
## open_fleet->digit-keys shape expecting FLEETWND traffic; the sender (fn
## 0x35696, gated on [ebp+0xaf], call [esi+8] on ITS OWN window [ebp]) talks
## to the key-handler window family, and that family is NOT FLEETWND. (2) The
## live 0x1c01 hunt is NOT dead — it re-scopes: FIRST name the digit-handler
## window offline (fn containing 0x35696 -> class grid via the r313 RAM route
## -> magic rec). Re-arming fn51cc4_entry for keys is
## spent; a future LIVE attempt must trigger whatever UI the handler window
## actually is, or find a non-key sender (relay 0x1616f stays t311-dead on the
## tested battery). (3) DRIVE LAW: the fleet rowjump click (200,93) CLOSES the
## FLEET window (rails 188->0 measured) — any FLEET-focus phase runs BEFORE
## rowjump and re-asserts fleet_open at arm.

## t315 AMENDMENT (binding): (1) "A DIGIT KEY CAN REACH AN IN-GAME WINDOW'S
0x1c01 PATH" IS DEAD BY CONSTRUCTION. The handler fn containing the sender
0x35696 is fn 0x354f8 = class 'LOADSCREEN' (grid base RAM 0x247da8 slot 2, cp
0x247d20, magic rec 0xfd705c, 3/3 saves, controls 1-hit exact; loadwin.cpp
strings 'loadscr'/'LOADLIST'/'%02d.sav'). Digit->0x1c01 is the save-slot-pick
mechanism of the load screen. Do NOT design any further key-driven capture
shape expecting in-game 0x1c01 traffic. (2) THE 0x1c01 SENDER INVENTORY IS
CLOSED (whole-payload literal census = 5 sites, one an E8-operand false
positive): LOADSCREEN sender 0x35697, BatControlWnd receiver-site 0x1642c
(fn 0x16420 grid slot 3, cp 0x247850), relay 0x16169 (t311-dead), msg-emit
builder 0x33375 (via fn 0x56ca4). NO in-game-window sender exists — re-sweep
for senders is spent. (3) WINDOW-BASE LAW: the magic rec (0xfe7a90 FLEETWND)
is the accessor window; rec+0xab = instance block (0xfe7ac0, 'fleetwin');
gate chain = [rec+0xab] then [inst+0xc7+idx*8] -> record; FLEETWND gate byte
= GUEST 0x600058 (const 0, 212/212 valid-chain saves; datum 0x600059..c
const 0). A stale probe using 0xfe7ac0 as the window reads name-string bytes —
wrong base. (4) P0 LAW: bytes at B+off, POINTER VALUES at P0=B-0x88; data
absolutes read from patched code bytes (DAT_7e582=0x2c0582 at B+0x35561).

## t316 AMENDMENT (binding): (1) "THE WINDOW REGISTRY CAN BE WITNESSED FROM A
SAVE" IS DEAD BY MEASUREMENT: [obj(0x7a35c)+0x4226]==0 AND [obj+0x3000]==0 in
685/685 saves (u32+u16 reads; corpus = all work/r1/t299-leg-*/save/*.sav +
playcap/save/*.sav), whole-RAM u32 census finds no pointer to the FLEETWND
magic rec, yet 126 magic recs persist and registration fn 0x5712c (sole
0x12345678 writer, file 0x57173) is ctor-wired. The registry is rebuilt
in-session and NOT persisted — do NOT design any further save-scan witness
against the registry, mode4226, or slot tables; only LIVE legs count.
(2) THE EMIT OWNER IS NAMED, DO NOT RE-HUNT: fn 0x33320 (0x1c01/0x1c02 pair
builder, sole E8 caller 0x32778 in STATSHIPLST slot-2 fn 0x32664 in-rect
msg-0xc branch); target edx=[w+0x63]=95=FLEETWND slot-id (rec+0x41 law, ctor
fn 0x3264c writes fn 0x5712c's return to rec+0x41). The t315 branch question
("map/HUD pump vs table excludes FLEETWND") is RESOLVED: STATSHIPLST emits AT
FLEETWND. (3) t315 S6's mode4226 RAM value 0x23c7969f was a cmpl-disp32
mis-parse — the true value is 0; do not cite it. (4) NEXT LIVE shape for
OQ-019 (t317): FLEET open (rails=188 reguard, NO rowjump) + click INSIDE
STATSHIPLST rect (7,46,632,472 per 60.sav; fn 0x33320 guard [w+0xbf]=28 means
the msg arg must exceed 28 — verify arg semantics in fn 0x33058 before
picking coordinates), legs {fn 0x56ca4 entry, fn51cc4_entry, w43508_51fc2,
w43504_52003}. Key-driven shapes stay dead (t314/t315).

## t317 AMENDMENT (binding): (1) "A STATSHIPLST GUTTER/ROW CLICK POSTS MSG
0xc (or 4/5) INTO fn 0x32664" IS DEAD BY LIVE MEASUREMENT: 4/4 clicks at
x=620 y{250,120,453,300} (run work/r1/t299-leg-20261106-012002, strip law
604<X<=632 verified from saves [w+0xb3]=-1 [w+0xbf]=28) arrived at fn 0x56ca4
AS MSG 8 DISPATCHED ON STATSHIPLST'S OWN REGISTRY ENTRY (edi=edx=0x8,
eax=0xfe7ac0 NAME='STATSHIPLST', ebx=620/ecx=ebp=Y verbatim; baseline window
0 stops). fn 0x32664's msg-8 arm -> fn 0x33058 (row bookkeeping; gutter
sub-branch self-sends 0x193 + clearers fn 0x56730/fn 0x56434). Do NOT design
another click-shape run expecting the t316 emit chain to fire from fn 0x56ca4.
(2) THE 0x1c01 DELIVERY NEVER HAPPENED: fn51cc4_entry ZERO whole-log,
w43508/w43504 ZERO, gate guest 0x600058=0 datum 0 after every window.
(3) THE msg-0xc/4 INTAKE ROAD IS THE BROADCAST PUMP fn 0x56b5c (slot-2
dispatch call *[tgt+0xa7+8] @file 0x56c74; posters 0x54aa9/0x54ab2 from the
click record ds:0x484ec/0x484f0; suppression ds:0xa2024). A run that arms
s2_56cda but NOT s2_56c74 CANNOT see msg-0xc/4 deliveries — t317's zero is
an ARMING SCOPE fact for msg 0xc/4, not a measurement of them.
(4) [w+0x4f] HAS NO BYTE-ADDRESSED WRITER (payload-wide census, disp8+disp32,
movb/movw/movl imm+reg: sole store movb $0,[r+0x4f] @0x30bdb); the measured
0x66 is template/record-copy written — do not hunt a setter instruction.
(5) NEXT LIVE SHAPE (t318): legs {s2_56c74, s2_56cda, fn51cc4_entry,
w43508_51fc2, w43504_52003} + the proven --shipclick choreography
(_wip_t317 S8).

## t318 AMENDMENT (binding): (1) "THE BROADCAST PUMP DELIVERS THE VENDOR
## CLICK (OR ANY MSG) TO FLEETWND VIA 0x56c74" IS DEAD FOR THE OBSERVED
## ROAD: run work/r1/t299-leg-20261106-021602 (rc=0, 9 armed windows, legs
## {s2_56c74, s2_56cda, fn51cc4_entry, w43508_51fc2, w43504_52003,
## btn_hdlr}) — s2_56c74 ZERO whole-log while s2_56cda fired 26x (18 msg
## 0x3b COSMOSWnd, 4 msg 8 STATSHIPLST at the x=620 gutter clicks, msg 8/6
## PLIND, 2x msg 8 PLANETALLOC). fn51cc4_entry ZERO a 2nd whole-run time;
## 0x1c01/0x1c02 literal absent from every banked reg/stack. Do NOT design
## another run betting the pump dispatch closes the destination-fire
## residue. SCOPE (do not overclaim): legs are deleted between census
## windows and during fire-cycle re-arm gaps — the zero is "nothing
## observable delivered", NOT "fn 0x56b5c never called".
## (2) THE NAMED BLOCKER MOVED TO THE POSTER GATE: static re-read
## (t91_code_disasm 77195-77245 verbatim) — pump call 0x54ac5 is reached
## past cmp edi,ds:0x484a4 @0x54a3f (equal road: fn 0x5be9b query, msg-0x3f1
## dispatch @0x54a83, pump ONLY if [[esi+0x21d92]+0x39]!=0) and cmp
## edi,[esi+0x24da4] @0x54a88 (equal AND [esi+0x489e]==0 -> msg 0xc, else
## msg 4). fn 0x56b5c has NINE E8 callers (0x53fa3 d, 0x54976 3, 0x54ac5
## 4/0xc, 0x54b36 5, 0x5531e f, 0x5548c e, 0x55f82 d, 0x56f0f 2, 0x57003 1).
## (3) NEXT LIVE SHAPE (t319, one run): legs {pump_entry_56b5c=0x56B5C
## (bytes 56 57 55 83 ec 10 89 c7 66 89 54 24 08), p54a47=0x54A47,
## p54a88=0x54A88, s2_56c74, s2_56cda} + the proven --shipclick 4 + standard
## tail; bank ret0 (caller) + edx (msg id) at the entry. fn51cc4_entry and
## the writer pair DROP (zero twice, downstream). If the entry never fires
## while p54a88 fires, the poster-gate equalities are decodable OFFLINE from
## saves (ds:0x484a4, [obj+0x24da4], [obj+0x489e] reads) — do not spend a
## second capture on the same legs.

## t319 AMENDMENT (binding): (1) THE THREE-WAY PUMP QUESTION IS RESOLVED —
## DO NOT RE-ARM {pump_entry_56b5c, p54a47, p54a88} TO ASK IT AGAIN: run
## work/r1/t299-leg-20261106-030727 (rc=0 attempt-1) banked the POSTER CALL
## SITE LIVE — pump_entry stop edx=0x4 (msg 4), esi=eax=0x2bc35c,
## edi=0xffffffff, ret0 file 0x54aca = E8 0x54ac5, 6 s after gutter click
## y=453. caller-never and pump-entry-never are DEAD readings; gate-never-
## equal CONFIRMED. (2) THE NAMED BLOCKER IS NOW THE EXACT EQUALITY: msg 0xc
## requires [core+0x24da4]==-1 (measured 0 in every save read via
## scripts/r319_gate_read.py; edi at the fire = [core+0x24da8] = -1 so the
## 0x54a88 cmp is unequal -> msg 4 @0x54ab0); the equal road requires
## ds:0x484a4==-1 (measured 0). [core+0x489e]==0 already true — do NOT spend
## a capture on +0x489e. (3) THE MSG-4 POSTER HAS NO OBSERVABLE EFFECT:
## whole-run DAT_43508/43504 oracles unmoved, 0x1c01/0x1c02 literal absent
## all 108 banked stops — betting another capture on "msg 4 eventually does
## the destination store" is dead until a writer census says otherwise.
## (4) BLOCK-ENTRY CONJUNCTION (law, do not re-derive): the poster region
## runs iff ds:0x484dc==-1 AND ds:0x484d0!=0 AND [core+0x24da8]==-1; the -1
## is set by mouse-state recorder fn 0x2a7a4 (0x2a7a8-0x2a7bb: arg2 !=
## ds:0x484d0 -> store arg2, set 484dc=-1). Fired ONCE in 28 min.

## t320 AMENDMENT (binding): (1) "A CLICK PULSE TRAIN MAKES THE POSTER PASS
## FIRE MSG 0xc" IS DEAD: run work/r1/t299-leg-20261106-041522 (rc=0
## attempt-1, legs {pump_entry_56b5c}, --shipclick 4 + --pulse-clicks 30) —
## 27/27 banked poster stops edx=0x4 (msg 4), zero msg 0xc, despite pulses
## logged inside the armed windows seconds before stops. DO NOT re-run any
## short-press click-train shape betting on the 24da4 gate. (2) ds:0x484ac IS
## THE BIOS BUTTON-HELD WORD (fn 0x2a5f0 = int 16h AH=2 poll; -1 @0x2a629 iff
## AL&1 or AL&2, else store 0 @0x2a635 — t91_code_disasm 24853-24866
## verbatim): the word is set ONLY while a button is physically held at poll
## time, and ms-scale polls clear it seconds after a 50-ms press. t319's
## "mouse-active flag" reading survives only as HELD-button. (3) THE POSTER
## BLOCK IS CLICK-TRAFFIC-DRIVEN, NOT RARE (corrects t319 S4.2 scope): 27
## fires in 18 min under traffic vs 1 in 28 min idle-ish; baseline windows
## still bank 0 (idle conjunction law holds); control_nextturn windows fired
## 3x with no pulses (484dc=-1 persists after traffic). (4) THE NEXT (t321)
## SHAPE IF PURSUED: press-only Button1 HOLD across the armed window (xsend.c
## press_only machinery; add clickhold/clickrelease, ALWAYS release before
## the run tail) — premise: DOSBox int16 AH=2 reports a parked synthetic
## ButtonPress as held. xdotool absent + SDL rejects synthetic MotionNotify:
## motion-shaped levers are dead on this host, full stop.

## t321 AMENDMENT (binding): (1) THE MSG-4/0xc -> DAT-STORE ROAD FROM
## FLEETWND DOES NOT EXIST — CLOSED STATICALLY, VERBATIM: fn 0x51cc4 has NO
## dedicated msg-4 or msg-0xc branch (dispatch cmp dx,2 @0x51ce5 / cmp
## dx,0x1c01 @0x51cf5; everything else falls through 0x51d00 -> tail-call fn
## 0x336b4), and fn 0x336b4's full tree (0x30f55/0x30de2/0x30f46/0x30dbb/
## 0x30dd2/0x30fa9/0x30f26) contains ZERO stores to ds:0x43508/0x43504 — msg
## 4 goes rect-gated ring-post-or-registry-forward, msg 0xc goes rect-gated
## ring post code 5 ONLY. DO NOT bet any further capture (incl. the t320(4)
## Button1-HOLD shape) on poster msg 4/0xc reaching the destination store:
## HOLD is now dead for OQ-019 regardless of whether it flips the poster
## gate. (2) MSG-0x50 HAS NO SENDER OUTSIDE fn 0x1aef8 (BatModeWnd): whole-
## image `mov edx,0x50` census = 3 sites (0x1519d nullified by `sub edx,eax`
## @0x151a2; 0x3a9e7 -> call fn 0x2fb38 103-caller generic; 0x71af3 -> fn
## 0x782be), none a msg dispatch; sole publish-block entry jbe 0x1b7d7 (cmp
## dx,0x50 @0x1b7cd). The t296 "destination-entry widget" framing is DEAD as
## a search target — publication is reachable ONLY via batcon msg-0x1c01
## legs (0x51fc2/0x52003 window-side) or the batcon click state machine fn
## 0x1b91c @0x1baa7 / fn 0x1aef8 @0x1b5e6. (3) HARNESS BLIND-SPOT (fix
## before any writer capture): r299_leg_session.py NEVER armed 0x1b5e6/
## 0x1baa7 (the LEGS dict lines 224-231 lists ONLY w43504_{28ec2,28ef6,
## 36b01,52003,55d35} + w43508_{51a8e,51fc2,55bbd}; 0x1b5e6 appears in
## scripts/ solely as r296_selection_note.py offline documentation, never
## as a leg). All "DAT writer zero whole-log" negatives t307..t312 are statements
## about the OTHER eight sites, NOT the batcon click road. (4) t297's "msg-4
## router 0x1b070 routes EVERY click to batcon 0x1b91c" is INTERNAL to fn
## 0x1aef8 (callers 0x1b0cc/0x1b1de inside it) — it is NOT a global router;
## do not cite it as a way for a galaxy click to reach fn 0x1b91c without
## BatModeWnd first receiving the msg.

## t322 AMENDMENT (binding): THE BATCON MOUSE ROAD IS DEAD IN-CAPTURE — DO
## NOT RUN A THIRD MOUSE BATTERY. The t321(3) blind spot was closed by the
## first-ever live arming of legs {batmode_dead 0x1AEF8, fn1b91c_entry 0x1B91C,
## w43508_1b5e6, w43508_1baa7} over the full t298-shape battery (run
## work/r1/t299-leg-20261106-055549 rc=0, census-ctl MATCH=True, btn_hdlr 3):
## pty whole-log ZERO at all four batcon legs; BatModeWnd received no msg at
## all, session-wide (t306 = second independent entry-zero). (1) DEAD: any
## further capture whose theory is "click the right pixel / in the right order
## and fn 0x1aef8 wakes" — the window is composition-shielded (windows.txt
## 1178 STATE 1 16 never active in captured sessions); no click can hit-test
## into it. (2) The ONLY remaining OQ-019 select/destination route is the
## OFFLINE activation decode (_wip_t322 S6: who writes the window-record STATE
## field / fn 0x1d7dc / fn 0x1be10 / registry instance 0x247978 neighbourhood);
## a capture is justified ONLY after that decode names a concrete activator
## widget or keypress. (3) Harness defect banked (fix before any future
## click-window capture): census_click closes popups BEFORE arming, so a
## popup that opens/persists after the reguard spends the armed window
## (t322 planet stop banked 'Cancel' instead of the map click).

## t323 AMENDMENT (binding): BATMODEWnd ACTIVATION HAS NO IN-SESSION TRIGGER
## — THE t322(2) ACTIVATION-DECODE ROUTE IS NOW ITSELF CLOSED (negative), AND
## WITH IT EVERY IN-CAMPAIGN ROUTE TO THE OQ-019 SELECT/DESTINATION RESIDUES.
## Census-complete static evidence: docs/re/_wip_t323.md S0-S6 + ships.md S49.
## (1) DEAD: any future attempt to "activate/show/switch BatModeWnd" from
## inside a captured campaign session (click, key, msg, or menu). The STATE
## line is the state-RECORD table (loader fn 0x31d58 / sizing fn 0x32000),
## runtime state = WORD [win+0xb1]; the image-wide [win+0xb1] writer census
## (14 sites) yields ONLY constructors (fn 0x31c54/0x3377c/0x33d08/0x33c34),
## the char-input cycler fn 0x339a4 (no char handler exists in BatModeWnd's
## cited msg tree), a table-not-window store (fn 0x364d2), and fn 0x31f30
## reachable EXCLUSIVELY through fn 0x32100 (generic state-rect-click msgs
## 0..8), which is NOT in the cited BATMODE class table (t296). The window's
## state is PINNED at construction.
## (2) DEAD as a search target: "the BatModeWnd name in code" as evidence of
## a control path. All three fn 0x2351c call sites (0x21530 boot-gated by
## fn 0x78283("resume.gam"), 0x24f96, 0x52a76) pass the name immediate as a
## DEAD assert-string arg (overwritten @0x23558 before use; body = layout
## bookkeeping at ds:0x48c44 + [wmgr+0x32dda]); fn 0x156d4 (BATCTRL) stores
## the fn 0x56d1c(0x5e="BatModeWnd") result UNREAD and resets BatListWnd
## instead. Do not re-open these as activator candidates.
## (3) DISPOSITION: OQ-019 select/destination residues (msg-0x50 destination
## publication, live DAT_43508/0x43504 stores via fn 0x1b5e6/0x1baa7, the
## kind-2 kind-clip per-ship select) = UNREACHABLE-BY-CAPTURE from the
## t=1086 sitting corpus; law stands static-cited (t296 S5 four gates, t321
## S1-S4). RE-OPEN CONDITION (narrow, explicit): a RAM class-table census
## showing any [rec+0xb1] writer (e.g. fn 0x32100) installed at
## BatModeWnd's [rec+0xa7] table, OR a DIFFERENT save/sitting where a
## kind-4 owner-0 ship exists AND BatModeWnd is witnessed live (entry leg
## fires) — absent either, no capture spends on this residue are justified.
## (4) fn 0x1d7dc (repaint/teardown) and fn 0x1be10 (cursor chooser, keyed
## on ds:0x7d35e==[win+0x41]) are NOT activators — t322 S6 candidate list
## retired.

## t331 AMENDMENT (binding): t326b's MSG-0x51 CONSUMER CLOSURE IS REFUTED — THE
## MODE-1 ARMING ROAD IS ALIVE-IN-IMAGE; and three route-framings die with it.
## Evidence: docs/re/_wip_t331.md S2-S7 (fresh whole-code objdump 139,026 insns,
## zero badbar; live-record reads via pointer law, 20/20 saves).
## (1) REFUTED: "BatModeWnd fn 0x1aef8 does not consume msg 0x51" (t326b S8(3)).
##     Dispatch tail bytes: 1b7cd 66 83 fa 50 (cmp dx,0x50); 1b7d1 jb 0x1af4e;
##     1b7d7 jbe 0x1b5ba; 1b7dd c6 85 b7 00 00 00 01 (BYTE[+0xb7]=1 MODE-1).
##     dx==0x51 fails jb AND jbe -> falls through onto the mode-1 store.
## (2) DEAD: reusing the t329 disposition-packet argument "no arming trigger
##     exists" for residue (1); replaced by the cited chain (msg 0x1c01 ->
##     BatControlWnd slot 61 -> RAM jump table member 0x1d4b04 entry[1] -> gate
##     0x15fed -> poster 0x1615d/0x161d1 -> slot 63 BatModeWnd -> 0x1b7dd).
##     Do NOT re-walk the 0x4c/0x4d/0x4e indexing family (t326b indexing half
##     STANDS) and do NOT re-derive the gizmo flag words: sole writer fn 0x49074
##     (gizmos.txt flag_list loader; Phase^Bomb flags = bit0x8 only).
## (3) DEAD: raw-reading a cs:[disp32] JUMP TABLE from the file image (t331 hit
##     the false-zero: file 0x836b4 holds the "...cosmos.cpp" assert string; the
##     live table is REBASED at member 0x1d4b04). Always RAM-scan by target-range.
## (4) DEAD: "no BatModeWnd window record is resident in the corpus" (t324
##     caveat). Records store RAW ASCII NAME at +0x20 (magic 0x12345678 at -0x20):
##     BatModeWnd rec runtime 0xfdc89c, slot-id[+0x41]=63, registry slot 63 MATCH,
##     20/20 t=1086 saves; state [+0xb1]=0, state-table [+0xab]=NULL (setter
##     fn 0x31f30 bounds-asserts any id>=0 with count 0 — construction-pinned).
## (5) SCOPE: t322's BatModeWnd armed-zero does NOT test the BatControlWnd chain
##     (fn 0x156d4 slot 2 never armed in ANY capture; no battery ever clicked
##     My^Items screen-rect (559..628, 203..233)). A t332 capture MUST arm
##     fn 0x156d4_entry before claiming any negative on this road.

## t332 AMENDMENT (binding): THE BatControlWnd CHAIN IS INSTRUMENTED-AND-MEASURED
## ZERO; NO FURTHER MOUSE BATTERY MAY TARGET IT, AND THE OBSTACLE IS THE ACTIVE
## SCREEN STATE. Evidence: work/r1/dbg-t332-20261107-124717 (rc=0, tool
## scripts/r332_batctrl_session.py), docs/re/_wip_t332.md S4-S8, docs/re/ships.md S51.
## (1) CLOSED-BY-MEASUREMENT (negative): t331 correction C4's blind spot. With the
##     entry leg fn156d4_entry 0x156D4 armed (dedicated sub-battery) AND the item
##     rects clicked — (513,118) My^Items and (591,118) Other^Items in text space,
##     on the strategic map and in the entered view — the pty whole-log census is
##     ZERO at all eight chain legs {0x156D4, 0x15EF1, 0x15FED, 0x1615D, 0x1616F,
##     0x161D1, 0x1B7DD, 0x1B180} with the control btn_hdlr firing 8x. BatControlWnd
##     received NO message of any id; the mode-1 store 0x1B7DD has never fired in
##     any capture. Do NOT re-run this battery to "catch it this time".
## (2) DEAD: any click-road route to the state-16 window family. Fresh windows.txt
##     census: STATE 1 16 is EXCLUSIVELY the 19-window battle-map family
##     {BatControlWnd, BatListWnd, BatModeWnd, TOGGRID, BATROTLEFT, BATROTRIGHT,
##     BATZOOMIN, BATZOOMOUT, RECENTER, TOGELEV, ABANDON, My^Items, Other^Items,
##     Repeat, Pass, Auto, W, S, Z, I}. Measured states in captures:
##     NEXTTURN/NEXTTURNCONT 1, PLIND/PLBUILD/PLANETALLOC 17, FLEETWND 18,
##     COSMOSWnd {1,3,7,13} — ZERO overlap with 16. Banked stops name the owning
##     window at the pixel: (513,118)/(591,118) -> NEXTTURNCONT (map) / PLIND
##     (rowjump view); (553,200)/(593,218) -> PLBUILD. The t253 FLEET rowjump
##     enters the PLANET/orbital state, NOT a battle screen — do not treat it as
##     reaching state 16.
## (3) THE ONE NAMED EDGE LEFT is ZERO-CAPTURE: the GLOBAL active-screen-state
##     writer (the id the windows.txt STATE-line composition law consumes: fn
##     0x31d58, composition loop 0x5898e..0x58b3e). Do not spend further captures
##     on residue (1) until that decode names an activator.
## (4) MECHANISM FOUND (not a refutation, the reason an imm census was blind): the
##     msg-0x1c01 delivery is fn 0x156d4's OWN shared tail 0x16162..0x1616f —
##     `mov ebx,[ebp+0xa7]; mov edx,0x1c01; mov eax,ebp; call [ebx+0xc]`, a
##     class-table SELF-RELAY. Immediate censuses cannot see table calls; do not
##     re-open "who posts 0x1c01 to slot 61" as an imm-census question.
## (5) LAW: click coordinates are GAME/text space (windows.txt numbers; NEXTTURN
##     (511,67), FLEET (553,184)). The (80,100) origin is a GRAB-TIME crop offset
##     (r293_move_session.py:73/:121). Screen-space forms like "My^Items screen
##     559..628,203..233" or "(593,218)" must be converted back (-80,-100) before
##     being used as click targets — measured: (513,118) and (593,218) hit
##     DIFFERENT windows (NEXTTURNCONT vs PLBUILD).

## t333 AMENDMENT (binding): THE ACTIVE-SCREEN-STATE ROUTE IS A CATEGORY ERROR,
## fn 0x31d58 IS A CONTROL-FLAG WRITER, AND FIXED-0x88 ds: READS ACROSS SAVE DIRS
## ARE INVALID. Evidence: docs/re/_wip_t333.md S0-S9, docs/re/ships.md S52,
## scripts/r333b_state_layout.py (exit 0, 372 saves / 42,780 window records).
## (1) DEAD: "the +0xa set / fn 0x31d58 names or selects the active screen
##     state". [win+0xab] is the per-window CONTROL table — byte-proved:
##     RACECONTROLS rec[0] `01 00|df 01 ef 01|c1 01 d1 01|05 00|14 00` ==
##     windows.txt:429 `RACE1CONTROL 1 479 449 495 465 0 20`; ids across recs are
##     the RACEnCONTROL bitmasks 1,2,4,8,16,32,64. fn 0x31d58's only store
##     0x31dd0 writes control flags. Do not re-open this as a screen-selection
##     question.
## (2) DEAD: hunting a GLOBAL active-screen-state datum. Zero store forms to
##     ds:0x13b98 over the entire code image (r331 disasm 0x14bb0..0x826a5 +
##     fresh 0x0..0x14bb0 objdump). Active screen is a parse-time property; the
##     windows.txt keyword literals (PARENT/NUMCONTROLS/SHAPEFRAME/HELPINDEX/X0/
##     BACKGRNDCOLOR) occur ZERO times in ascend_restored.bin, ascend_payload.bin,
##     ascend_raw.bin, t73c_obj1slab.bin — only in game/ascend00.cob. Do not hunt
##     the STATE-line consumer inside the RE image on keyword evidence.
## (3) LAW: [win+0xb1] is the CURRENT CONTROL INDEX (0/0xffff when no controls),
##     never a state id; [win+0xaf] is the control COUNT; the interleaved-u16
##     layout means u16@+0xad and u32@+0xad>>16 are DIFFERENT quantities. t333's
##     own S3 "layout contradiction" was this misread — do not cite it.
## (4) LAW: the .sav-member = linear + 0x88 delta is NOT constant across save
##     dirs. The +0x88 probe on playcap saves yields jump-table entries
##     0x1d5349/0x1d543d/0x1d55d1 where t332 (dbg-t331 run) measured
##     0x15ef9/0x15fed/0x16181. Re-derive per save (r1_slot.base_of) and validate
##     with a known needle IN THE SAME SAVE before reading any ds: global.
## (5) UNINFORMATIVE SHAPE: scanning window records for byte encodings of
##     OR(1<<state_id) matches 1-2 spurious offsets for EVERY window (~60
##     candidates each); small-int records defeat 2-byte value search.

## t334 AMENDMENT (binding): THE STATE LINE'S RUNTIME HOME IS win+0x6d (STRIDE
## 13, counter [win+0xa1]) AND IT IS WRITE-ONLY IN THE RE IMAGE; THE 0x3000-RANGE
## PARSER CONSTANTS ARE DATA-SEGMENT FORMAT STRINGS, NOT windows.txt OFFSETS.
## Evidence: docs/re/_wip_t334.md S0-S13, docs/re/ships.md S53,
## scripts/r334_parse_map.py (exit 0, 152 call-sites), scripts/r334_state_array.py
## (exit 0, 196 needle-verified saves).
## (1) CORRECTION (not refutation) of t333 amendment-(2) wording: "the STATE line
##     is consumed at parse time and its runtime home is NOT in the window
##     record" is WRONG as written — parse loop 0x57ee6..0x57ff5 (fn 0x575e4)
##     writes a per-window inline array at win+0x6d, stride 13, compacted by
##     fn 0x31690 (asserts [win+0x9f]>>16 >= 4; dst = win + 13*[win+0xa1] + 0x6d;
##     exactly 13 bytes via movs; [win+0xa1]++), non-zero ids != 1 hit vendor
##     assert winmgr.cpp:0xcd6 (0x5804c). The VALID part of t333's conclusion
##     survives on new evidence: the array's ONLY literal +0x6d operands are
##     0x57f06 and 0x316de (fresh 0x0..0x14bb0 objdump adds none), and the ONLY
##     in-image WALKER is paint fn 0x31384 (via `add ebp,0x6d`/`add ebp,0xd`
##     pointer arithmetic, callers EXACTLY 0x3117f/0x3135a inside paint fn
##     0x30fb8) which renders slots as TEXT/HANDLES (byte0 0/1/>1 -> format
##     0x7d3aa / fn 0x1fc34 / assert) — never a screen selector; and 196 saves
##     show battle-window counters [win+0xa1]=0 with agreement only on
##     count==0 windows. Do NOT re-open "the STATE line selects a screen at
##     runtime" and do NOT re-run the win+0x6d flag-array census unchanged —
##     [win+0xa1] is the slot counter, not the flags. (Interim retraction: an
##     earlier S12 reading "ds:0x6fda8 is a global stride-13 STATE array" is
##     WRONG — fn 0x315c4/0x31660 body is a `repnz scas` NAME INTERNER over a
##     0x400-byte string pool, counter ds:0x701a6; _wip_t334 S13.)
## (2) DEAD: treating the parser's 0x3000-range pushed constants as windows.txt
##     file offsets. Save-probe cited: ds:0x3008 at B+0x82bb0+0x3008 reads
##     `%s %d\0..\winmgr.cpp\0...` (scan FORMAT STRINGS in the loaded DATA
##     segment); the readable-ASCII coincidences in windows.txt at those numbers
##     are coincidences. Keyword matching lives in the scanner machinery
##     (0x7a1f7 + handler 0x77f64 + table 0x63402), consistent with t333's
##     keyword-literal ZERO result.
## (3) MEASURED: WORD ds:0x13b98 = 4 in 196/196 needle-verified saves (turns
##     1086-1087). This cites t333's [inferred] per-player-slot enablement bound
##     (ids 1,2,4,8 set / 16,32,64 clear). The value has NO writer in the code
##     image (t333 amendment-(2) stands) — it is initialised outside the
##     disassembled code. ds: READ LAW for obj1 data offsets is
##     member_addr = B + 0x82bb0 + X (r1_slot.py); using B + X rejects 196/196
##     saves — that is a harness error, distinct from t333 amendment-(4), which
##     governs pointer-value -> member conversions.
## (4) DEAD: hunting an allocator at the control-table attach sites. 0x57d56/
##     0x57e48 are fallthrough-only sequential parse code (whole-body
##     branch-target scan: no jump lands on the guard blocks); the stored value
##     is the scanner's parsed u32 copied verbatim under status [esp+0x3a6]>>16
##     == 15 (poison -1 under == 25 when parsed != 0); no imul-14 exists in the
##     2,328-insn parse fn.

## t335 AMENDMENT (2026-11-08) — BINDING. THE win+0x6d STRIDE-13 ARRAY IS THE
## WINDOW-ITEM ARRAY; FOUR ROUTES DIE HERE (evidence: docs/re/_wip_t335.md S1-S5,
## docs/re/ships.md S54, scripts/r335b_item_array.py exit 0, 196/196 saves).
## (1) DEAD, SUPERSEDING t334 amendment-(1): ANY further "STATE-line consumer at
##     win+0x6d" work. MEASURED: [win+0xa1] == TEXTITEM+SHAPEITEM line count
##     22398/22398 exact (STATE-count test fails 3844/18554); byte0 == item kind
##     4900/4900; tag0 u32@+1 -> interner ds:0x6fda8 string == file item NAME
##     verbatim 3528/3528; record-bearing windows == exactly the 15 item-line
##     windows. The block 0x57ee6..0x58062 (entry fn 0x575e4) is the
##     WINITEMS/TEXTITEM/SHAPEITEM builder: 0x3101 "%s %d" scans WINITEMS,
##     0x3107 "%s %d" scans the item kind, 0x310d/0x3119 "%s %d %d %d" the
##     name+triple. t334's STATE-array reading is RETRACTED (mis-attribution).
## (2) DEAD: the `STATE 1 16` assert-paradox line of attack (t334 handoff item
##     B). The branch tests the ITEM KIND (file values {0,1} only, 18+7 lines),
##     so else-assert 0x5804c (-> 0x2a438 eax=0 -> 0x76c79 -> int3 0x2a424) is
##     unreachable for shipped data; STATE ids never enter this block. Re-deriving
##     it further is exhausted.
## (3) DEAD: hunting resident windows.txt text in .sav Memory members. MEASURED:
##     `NUMCONTROLS` occurs in 0 of 284 save dirs; `STATE \d+` hits are C-literal
##     fragments (e.g. "BatModeWnd\0" beside "..\batcon.cpp" at 0x2420e6 in
##     41.sav). t333's "text IS resident (member 0x39db51)" does NOT reproduce in
##     the playcap corpus. File-vs-RAM diffs take truth from the ON-DISK
##     extracted/ascend00/windows.txt joined by window NAME (magic+NAME law).
## (4) LAW (not a route): fn 0x31690's `cmp ([eax+0x9f]>>16), 4` gate IS the u16
##     item counter at +0xa1 (same 16 bits) — a max-4-items cap, NOT a
##     window-type check; do not re-read it as a type assertion.

## t337 AMENDMENT (binding): (1) THE STATE-TABLE READER WALK IS DONE — the
complete reader inventory is docs/re/_wip_t337.md S1/S2 + ships.md S56 (16
functions over displacements +0x3066/+0x3068/+0x306a/+0x4226 and every
`imul *,0x8e` in the 139,026-insn image). Do NOT re-sweep for readers.
(2) DO NOT RE-ASSERT t333's "there is NO global active-screen-state datum":
the datum is u16 core+0x4228 (CURRENT STATE ID), sole runtime writer 0x56f66
inside SET-STATE fn 0x56e10, MEASURED 537 saves {0:122,1:236,16:5,17:174}.
Every `mov r32,[X+0x4226]; sar r32,0x10` site reads the CURRENT STATE, not the
group count (LOW u16 = count; inc 0x57207 / dec 0x5711e only).
(3) NO IN-IMAGE BROADCAST EVER TARGETS STATE GROUP 16: all nine fn 0x56b5c
call sites pass fixed immediates {1,2,3,4,5,0xd,0xe,0xf} (verbatim-cited
_wip_t337 S4). Hunting "a group-16 broadcast" is spent; state-16 traffic is
hit-test/post-to-handle routed (fn 0x56890 / 0x56ca4).
(4) t326/t331's "research leg vacuous"/"mode-1 armed-zero" re-reads stand, but
t332's zero-witness capture is now KNOWN to have run entirely in states
{0,1,17} — any future arming witness MUST run with core+0x4228==16 (resident
state-16 saves: work/r1/t299-leg-20261105-112859/save/43..47.sav); a zero log
from a non-16 state is NOT evidence of unreachability.

## t338 AMENDMENT (binding): THE STATE-16 LIVE DRIVE IS EXECUTED AND MEASURED
## ZERO; "THE OBSTACLE IS THE ACTIVE SCREEN STATE" IS SUPERSEDED; BatControlWnd
## CAN NEVER BE A MOUSE HIT TARGET. Evidence: work/r1/dbg-t338-20261107-224027
## (rc=0, tool scripts/r338_state16_session.py), docs/re/ships.md S57,
## docs/re/_wip_t338.md S0-S4.
## (1) CLOSED-BY-MEASUREMENT (negative): with the game DRIVEN INTO state 16
##     (SET-STATE fn 0x56e10 witnessed live with edx=0x10; 13 save-oracle reads
##     state==16; hit_test fn 0x56890 x2; btn_hdlr x17 on the state-16 family
##     rows), the pty whole-log census at all eight chain legs {0x156D4, 0x15EF1,
##     0x15FED, 0x1615D, 0x1616F, 0x161D1, 0x1B7DD, 0x1B180} is ZERO and
##     BatModeWnd +0xb7==1 appears in ZERO oracle reads. t332 clause (3)'s
##     obstacle-claim (captures sat in the wrong state) is SUPERSEDED — state 16
##     was reached, state-16 hit-testing ran, the chain stayed zero. Do NOT run
##     another mouse battery at this chain in ANY state; the closure-class is now
##     the fn 0x156d4 intake decode (who posts 0x1c01 to registry slot 61) or a
##     user ruling (D2-c).
## (2) LAW (trigger, measured + reproducible): state 16 is entered by the
##     galaxy-map Icarus-pip click (238,282) (enter diff 94504; the five
##     state-16 saves of t299-leg-20261105-112859 sit exactly inside that click's
##     census window; Escape exits). The FLEET rowjump enters state 17 (t332
##     stands). Do not re-hunt "how does play reach state 16".
## (3) LAW (geometry): BatControlWnd is TYPE 19 PARENT with rect 0,0-0,0 — it has
##     NO own hit rectangle; every state-16 row click lands on a CHILD button
##     record (banked names My^Items/Other^Items/Auto/Pass/TOGGRID/BATZOOMIN).
##     Any claim that a click reaches fn 0x156d4 must cite a POSTER to registry
##     slot 61, not a pixel.
## (4) INSTRUMENT NOTE: xsend click = ButtonPress+ButtonRelease at one
##     coordinate; focus_56aa4 (the [esp+4]==-1 arm) fired ZERO while hit_test
##     fired x2 — do not treat the focus leg as a generic mouse-traffic witness.

## t339 AMENDMENT (binding): THE BatControlWnd INTAKE IS DECODED; "SOMETHING
## POSTS 0x1c01 TO SLOT 61" IS DEAD BY CONSTRUCTION; THE 804..813 PARENT-POST
## ROAD IS STRUCTURALLY BLOCKED. Evidence: docs/re/ships.md S58,
## docs/re/_wip_t339.md S0-S7, scripts/r339_intake_census.py +
## r339_cfg156d4.py + r339_xreach.py (exit 0).
## (1) DO NOT DESIGN ANY FURTHER INTAKE/POSTER HUNT FOR SLOT 61 IN ANY FORM.
##     The whole-image 0x1c01/0x1c02 literal census (18 sites) + windows.txt
##     SENDMESSAGE census (39 values, max 1006) + CFG (gate block
##     {0x15fed,0x16147,0x16181} reachable ONLY via the rebased 0x15ef1 table
##     from the 0x1c01 branch; b9==0 external arrival exits at 0x15b39; b9 2/3
##     writers are inside the gate; 0x320 posters target BatModeWnd's NULL
##     state table) leave NO feed. Residue-(1) leg count = EIGHT, all named.
## (2) LAW (router): generic msg router fn 0x30c9c arms 4/5 (0x30e0e) and 0xc
##     (0x30f46->0x30edc) parent-post the child's SENDMESSAGE WORD ([w+0x45])
##     + SENDPARAM1 to [w+0x63]; arms 7/8 NEVER parent-post. LAW (parser):
##     [child+0x63] := parent slot-id at parse time (0x59012/0x5961d/0x5972b).
##     LAW (pump): fn 0x56b5c 0x56c34 skips delivery to any window with
##     [w+0x63]!=0 when msg>2 — parented children never receive 4/0xc; with
##     BatControlWnd rect 0,0-0,0 the bubbled msg dies in fn 0x336b4's
##     rect-test. Do not re-derive these.
## (3) SAVE-CLASS LAW (directly re-confirmed): the t299-leg-20261105-112859
##     saves 41..49 contain ZERO window-record name strings and ZERO magic
##     0x12345678 — window records are NOT in the save image AT ALL. Any
##     future question about window fields ([w+0x63], slot-ids, class ptrs)
##     is LIVE-LEGS-ONLY (t316 clause (1) extended from the registry table to
##     the records themselves); scripts/r339_rec_census.py exit 1 is the
##     reproduction, do not re-run save scans for records.

## t340 AMENDMENT (2026-11-08) — binding clauses, OQ-016 residue-(4) class
## (1) SHIELD COMPLETION LAW CLOSED (docs/re/income-law.md S-T340, live
##     witness + static cross-check): slot byte+3 (=15) is a ONE-TIME
##     completion marker written by FUN_00038f68 0x3928b word2 |= 0x0f00 at
##     the completion turn ONLY; while pending no slot byte moves at all
##     (sole mover = acc word += stored IND). Do NOT re-census byte+3 as a
##     progress value and do NOT spend another launch on residue-(4).
## (2) INSTRUMENT VERDICT on the t325 zero-fire launches (t325-shield-
##     20261107-005947/-013553): their stalls at turn 1087 were the
##     pre-fix headerless (rgb:-) popup detector, NOT the game — the
##     committed detector clears the exact stall popup (t340 drained 23 OK
##     clicks across 7 drain calls; t325's detector closed 0 on the same class).
##     Any future claim "t325 showed the game blocks turn advance" is VOID.
## (3) MEMDUMPBIN SYNTAX TRAP: `MEMDUMPBIN 0000:<8hex-linear> len file` ->
##     "Invalid memory dump arguments" on this dosbox-x-dbg build (t325's
##     byte-at-arm and t340's code/stack dumps all no-op'd). Use EXEC EV for
##     registers; do not trust a MEMDUMPBIN hdr=OK BEGIN as a file landing
##     without checking the file exists.

## t341 AMENDMENT (2026-11-08) — binding clauses, OQ-016 residue-(6) class
## (1) GRIDSOR I IS OWNER-1 (AI) — MEASURED in all 20 ring saves of
##     work/r1/t340-shieldc-20261108-014705 (owner byte [rec+0x57]==NAME+0x33
##     per the t248 law; named-pool census {0:80,1:11,2:13,255:41}). The t340
##     "item 0 FACTORY auto-reserved on the HUMAN planet" lead is a
##     MISATTRIBUTION, resolved in docs/re/income-law.md S-T341. Do NOT treat
##     Gridsor I as a human planet in any future witness, and do NOT re-open
##     residue-(6): the vendor NEVER auto-queues for the human (local-race
##     gate 0x3eabf..0x3eacd on [p+0x5a]!=0, all 104 owned planets read 0;
##     13/13 empty owner-0 queues persisted 7 turns while AI empires queued).
## (2) QUEUE-WRITER CENSUS CLOSED: the ONLY in-image stores of the planet
##     queue pair (+0x52 WORD cell / +0x54 BYTE item) are fn 0x38840
##     0x38af5..0x38b26 (chain 0x38818->0x3875c->0x38718->0x38753; 17 direct
##     callers incl. UI leg fn 0x3aa0a; selector legs in fn 0x3f130). Resets
##     live at 0x37f8d/0x3a153/0x39290; the 0x3a596..0x3a6b9 block is the
##     record COPY ctor, not a queue op. Reproduction:
##     scripts/r341_queue_writers.py + scripts/r341_writer_paths.py (exit 0).
##     Do not re-census.
## (3) STATIC STAR-TABLE READ TRAP: the data-seg star base 0x13bc5 does NOT
##     resolve in heap-moved scratch saves (owner-mask corroboration returned
##     garbage). Star-record claims need an anchor verified per-save (name
##     law), not the static base.

# t342 AMENDMENTS (binding, 2026-11-08; evidence docs/re/income-law.md
# S-T342 + work/r342_census_pinned.out, tool scripts/r342_queue_census.py):
## (1) RESIDUE-(5) "HUMAN BUILD-ORDER MINUTIAE" IS DISPOSITIONED
##     PLAYER-INPUT CLASS — do NOT re-census the human build queue looking
##     for a missing vendor law. 4891 pending owner-0 rows over the pinned
##     corpus: selector statically excluded ([p+0x5a]==0 4891/4891,
##     netplay==0 60/60, gate 0x3eabf..0x3eacd), complete-then-requeue
##     signature 0/247+8 while the AI control fires 3/3, and every row
##     class = UI order / governor 33-35 / frozen ship (t27 design-cost).
##     A future "anomaly" in these fields MUST first be tested against:
##     flag-bit1->0xffff cell law (t341), orbit-slot cap=cells+10 (t340),
##     governor acc-growth (t45), ship COST=design value (t27).
## (2) COST WORD == 1 IS NOT A COMPLETION BOUNDARY for governor values:
##     acc keeps accruing +IND/turn while +0x54 holds 33/34/35 (measured
##     45->60->75 at IND 15). Do not model a governor queue as a
##     cost-1 build.

# t344 AMENDMENTS (binding, 2026-11-08; evidence docs/re/shp.md S27 +
# docs/re/_wip_t344.md + run work/r1/dbg-t344d-20261108-161132):
## (1) MOUSE.SHP REFERRER IS NOT "ZERO-REF": do NOT scan for u32 == 0x84314.
##     Under the pool-relative-immediate law the imm is 0x1764 and the sole
##     code site is fn 0x309d4 0x309f9. Any future .shp "no referrer" claim
##     MUST scan (str_off - 0x82BB0) first — the t328 negative was a scan
##     artifact, not a fact about the image.
## (2) MOUSE k5/k6/k7 "ZERO-COMPONENT DIMS" IS REFUTED: the canonical slot
##     is a SIGNED bbox pair (int32 +8/+c/+10/+14); W=+10 - +8 +1,
##     H=+14 - +c +1 (fn 0x61058 verbatim), hotspot = (+8,+c). All 12 mouse
##     records agree bbox == u16-pair+1. Do NOT re-file them as invalid-dims
##     or re-open the "which slot is THE dims slot" dispute for this lib:
##     both slots are law'd (gate reads the pair, geometry reads the bbox).
## (3) CORNER-CURSOR FALSE ZEROS: the mode chain compares cursor coords to
##     EXACT values {0,639}x{0,479}; DOSBox maps guest 640x480 -> root
##     800x600 (scale 1.25), so root clicks must be at {0,799}x{0,599}.
##     A root click at 788 measures guest ~630 and fires NOTHING — that is
##     a calibration miss, not evidence the selector is dead.


# t345 AMENDMENTS (binding, 2026-11-09; evidence docs/re/income-law.md S-T345 +
# docs/re/_wip_t345.md):
## (1) STATIC BYTE CENSUS OF A HEAP-COPY TABLE IS A FALSE INSTRUMENT. The
##     Ghidra bytes at 0x73e40 (item table) returned a 40-item "bit8 set" list
##     that is pure code-shape noise; the live census is {18,19,26,27} 48/48.
##     Any FLAGS/class/count census of 0x73e40, 0x3a095, or 0x12e16-family
##     tables MUST read saves via the pointer law (r345_gate_word_census.py is
##     the template). A static result on these tables is never evidence.
## (2) "byte3 IS NOT A SHIP INDEX" IS REFUTED FOR ITEM-23 SLOTS: word2 high
##     byte is a UNION by slot class - ship-record index on item-23 rows
##     (setter fn 0x39760, corpus circle 360/360), constants 15/35 only on
##     completed gate-bit8 items. Do NOT re-litigate t340's shield-marker
##     reading (it holds) and do NOT model byte3 as a single-meaning field.
## (3) PLANET-RECORD WALKS WITHOUT THE +0x88 MEMBER HEADER find ZERO records
##     (measured this session: 0 stats over 60 saves). Slot-array pointer
##     [rec+0x10] is guest-physical; the ZIP Memory member starts at +0x88
##     (t33 law). Use IL.load_slots/find_records which carry the correction.

## t346 — (1) fn 0x2a838 TYPE-3 ARM (0x2a911/0x2a91d, "DOSBox event record"
##     reader) IS NOT THE LIVE WRITER of WORD ds:0x484c4/0x484c6 for injected
##     keys: legs armed, guest alive, keys 'c'/'1' delivered (xsend rc=0) —
##     whole-log census ZERO while the sibling INT16h drain leg 0x2a72a fired
##     twice with the injected pair in EAX/EDX (run
##     work/r1/dbg-t346-20261109-024828, docs/re/selfplay.md t346 block). The
##     aicode.md §8.4 "record+0xc/+0x10 readers 0x2a875/0x2a8fe" lead
##     describes the MOUSE arms' shape (0x2a875 is the type<2 arm); do not
##     re-arm 0x2a91d for key-witness work.
## (2) arm_census MEMDUMPBIN ctl MATCH FAILS BY CONSTRUCTION on any leg whose
##     instruction encodes a data-seg immediate (payload FILE bytes vs
##     REBASED RAM: dump at 0x1e9d6d = 66 89 15 c4 a4 28 00 vs file 66 89 15
##     c4 84 04 00). MATCH=False there is NOT an arming failure — trust the
##     BPLIST count + the fire census. Do not "fix" the control by rebasing
##     payload bytes globally (it is the correct check for code-only legs).

## t348 — (1) PLANET-RECORD +0x0a IS NOT A POINTER TO THE RACE SHP FILENAME.
##     The high-band DS+V landing on 'data\smraceNN.shp' strings is a numeric
##     coincidence that holds ONLY for owner 0 (owner1 V=50151 = smrace05
##     string MINUS 7; low-band V land MID-string in the AIL_* debug pool,
##     never at starts). The value's correct characterization: per-race
##     runtime constant, run-random allocator shape (48-save census
##     scripts/r348_planet0a_census.py; run wp-lin-0x26D061-20261109-042523).
## (2) Self-offset battery for +0x0a is DEAD: low16(+0x10 phys), low16(arr
##     member), (arr-base)&0xffff, data-seg offsets of p10/rec, star*40,
##     bit15-complement — ALL measured, max hit 36/7401 (coincidence). Do not
##     re-run arithmetic framings; only a witnessed writer site can name it.
## (3) The corpus 'churn' of +0x0a is TURN-PROCESSING work, NOT idle repaint:
##     the idle wp session held rec0 V=17414 constant across 20 saves while
##     the self-play run churned 50/50 star-slots. A future watch session MUST
##     advance turns (and must fix the click path first — every xsend in run
##     042523 logged 'window died before release', turn never moved off 1086).

## t367 — (1) A BLANKET SIGNED-BBOX DIMS READ IN shp.cpp IS REFUTED BY
##     CENSUS: canonical dims == bbox-diff (R-L+1,B-T+1) in only 3 of 1,349
##     k>=1 records (208 libs measured); the t344 '12/12 mouse records agree'
##     law is MOUSE-LIBRAL ONLY. Do not replace the canonical read; the only
##     admissible shape is the shipped corner-anchor GATE FALLBACK (canonical
##     gate failed AND bbox >=2x2 AND (L<0||T<0) AND walk completes -> admits
##     EXACTLY mouse k5/k6/k7). (2) A naive 'gate-fail -> bbox walk' fallback
##     is REFUTED on blast radius: it rescues 17 records, 14 of which the
##     vendor provably cannot draw (cos_star k40..k51 zero headers, 1starmap
##     k1 zero stream, sg50expl k9 1x1) — resurrecting them contradicts the
##     blit -1 gate law (shp.md S25.2). (3) r1_shp_unifiedlaw.py must STAY on
##     the t197 both-components law (it models blit FUN_0005caac); the C++
##     1516/188 vs Python 1513/187 divergence is intentional (two-consumer
##     law, shp.md S28) — do not 're-unify' the validator onto the fallback.


## t405 — (1) "KEEP THE RAIL LIVE INSIDE SUB-SCREENS" IS DEAD. The t405
##     queue premise contradicted the tables; three measured lines refute it
##     (docs/re/_wip_t405.md F1-F3): every plain rail button is STATE "1 1"
##     (windows.txt re-parse, 136 records — no sub-screen id 10/14/18/20 in
##     ANY rail list); 10status.shp k0 is a FULL-WIDTH backdrop whose right
##     column is standings-panel + scrollbar ART (decoded + native-vision,
##     zero button faces at the rail y-bands); the t3 live capture of the
##     original shows the same. Screens SWAP; Esc is the cited way back.
##     Do not re-add rail buttons or a "rail rects evaluated first" path.
## (2) THE 'Esc: return to galaxy' HINT IS NOT VENDOR DATA — CP437
##     byte-sweep of every extracted file + ASCII/UTF-16 strings of
##     ascend.exe: zero occurrences; the t3 capture's bottom-left strip has
##     no text. Do not hunt for a string table to "restore" it; the port's
##     own hint is a labelled affordance.
## (3) STATUS ARROW RECTS ARE NO LONGER UNCITED: MEASURED on the 10status k0
##     pixel plane (up x619..638 y48..94, down x620..638 y425..476). Do not
##     revert to the 566-wide PORT rects or widen rows past x618.
##     [t417b ANNOTATION: the rects STAND (independently corroborated on the
##     t3 capture's own pixel plane, _wip_t417.md F4 — navy (8,32,49) well
##     fills at those boxes); the block's PREMISE that "k0 IS a FULL-WIDTH
##     backdrop" is REFUTED — the vendor never paints k0 (registration 4.5%
##     exact, TYPE-100 census binds no lib to state 10). Status chrome is
##     code-drawn per ui/statusbg.h; do not re-add a k0 blit.]

## R-t421. THE 0x892ac PER-TILE-CLASS TILE-COLOUR LAW — REFUTED. Do not
##     re-open and do not schedule a live esp+0x310 witness for it: the copy
##     at 0x3c2a3 is an UNINDEXED mov $0x892ac (13-insn esi lifecycle: the
##     load is the only write), the whole-image operand census finds exactly
##     ONE referrer, callee 0x61770 never reads the caller stack, and the 8
##     bytes are byte-verbatim in 178/178 saved runs. All four vertex colour
##     slots take the same immediate 0x960000 = pal[150] for every class:
##     the port's uniform fill IS the vendor law. Trail docs/re/_wip_t421.md
##     + planets-ui.md §12.

## R-t422c. THE VENDOR CHROME NOISE-GENERATOR DECOMPILE ROUTE — EXHAUSTED.
##     Do not re-open a "find the noise generator in the exe" row: the only
##     RNG is the Borland C-runtime LCG 0x7824f (state*0x41C64E6D+0x3039,
##     (state>>16)&0x7fff; srand 0x78273; MSVC constants absent image-wide),
##     and NONE of its 59 rel32 call sites is a paint path (all sim/init/
##     save-restore — clusters walked 0x24f4b new-game init, 0x3f67a
##     planitem picker, 0x2caec position pair, 0x463xx diplomacy). The
##     hinted blitter FUN_0005d5a1 is an affine shape-record stretch blit
##     (vertex table 0x8408..0x8457, cache 0x9f10c, 255=transparent key) —
##     no noise math. No pattern table exists on disk (single 13-byte run
##     of the chrome colour set image-wide). The stretched-noise-buffer
##     hypothesis is measured-dead: row-identity id(k) has NO plateau for
##     k=1..440 on the pinned left band (scripts/t422c_rowperiod.py). The
##     statistical field law (chrome.md SS1.5) is the CEILING; do not swap
##     the fresh draw for an uncited neighbour-skew rule (D17 law (1)).
##     Trail docs/re/_wip_t422.md F11-F16.

## R-t423c — finding window-class paint via STRING POINTER refs is DEAD
(t423 cycle 2). Whole-image dword census: the class/window name strings
("RACELIST" 0x857e9, "..\winmgr.cpp" 0x85806, "HBDATA\SMRACE%02d.SHP"
0x83702, "windows.txt" 0x85bac) have ZERO pointer references anywhere
(data or code) — the vendor matches windows by strcmp chains inside the
0x52xxx handler family (and loads files via sibling-offset sprintfs, e.g.
FUN_00023388's inlined calls reach SMRACE at base+8 off the LGRACE
string). Do NOT re-run data-ref/imm censuses on these strings; the paint
route is the vtable chain [win+0xa7]+0xc (STATE.md cycle-3 row).

## R-t425c — MEASURING RACE-STRIP/SLOT PIXELS IN original-strategic-map.png IS
DEAD (t425 cycle 3). That png is 640x480 with png = screen + 40 (rows 0..39
pure black; TURNCOUNT 474,7-632,43 measures at png y52..80), so the strip
(screen y 442..472 => png 482..512) is CLIPPED OUT of the file. Every
"refcap slot" colour anyone has read from it (t425 cycle 1's "runtime ramp",
t425b cycle 2's "slot1 maroon / slot3 navy") was read from the TOGGLE BUTTON
row instead — png rows 443..473 are screen 403..433 = the four TYPE-25 toggles
at pitch 39 (x 479/518/557/596; "pitch 44" was RACE1/3/5/7 x0s, a
mis-attribution). Use scratchpad/galaxymap-original.png (642x481, identity
mapping) for the strip, and the 640x480 png ONLY for the toggle/cluster rows
where it is the exact-diff authority. Trail docs/re/_wip_t425.md F7-F10.

## R-t426 — THE t411 TWO-LINE COSMOS BEVEL IS DEAD (t426 border pass). The
kBevelMid/kBevelIn rect pair (mapchrome.h, ui.cpp 2026-11-16..18) was built
from scans of scratchpad/galaxymap-original.png — a capture that is NOT
palette-pure (t425c caveat; off-table colours + blends). The palette-PURE
refcap shows NO line at the field edge: chrome texture runs INTO the window
edge (top rows 0..6, left cols 0..6, right col 466+, bottom rows 473+) and
the interior is pure black to 7,7..465,472 (col 7 is BLACK, not (49,54,53)).
Do not repaint any bevel/edge line at COSMOSWnd; the border is the four
chrome bands + black field. Trail docs/re/_wip_t426.md F1.

## R-t428f — THE k5 REGISTRATION PEAK (224,107) IS DEAD AS A PORT SIGNAL, AND
## "PIN THE k5 ORIGIN" IS DEAD AS A TASK (t428f). Live BP witness
## (work/r1/dbg-t428f-20261119-210504): the paint body REACHES the k5 gate
## 0x3c7cd every paint, and the gate FAILS (PLANLIST widget head 0xfe6814,
## magic+name verified, DWORD[+0x35]==0 != -1) -> the 0x1fc34 fetch + 0x5caac
## blit NEVER execute on the planet-detail screen; offline corroboration:
## PLANLIST+0x35==0 in 20/20 bank-t251-live1255 slots and 0/126 RAM
## magic-records hold -1. Therefore the t428c peak (1566 px at screen
## (224,107)) is palette coincidence, NOT k5 pixels: DO NOT port 17np record 5
## anywhere, and do not spend an iteration "resolving" its origin — on every
## witnessed state the blit does not run, so there is no origin. k5 law is
## FINAL (docs/re/planets-ui.md S13+S14): fourth paint blit, record-5
## immediate, gate widget+0x35==-1, gated off. The only live sub-question is
## what SETS +0x35=-1 (writers 0x3ab24/0x3d3a7; no captured screen shows the
## state) — chase it only if a witness of that state ever appears.
## Harness corollary: cold-leg censuses MUST poll-by-BREAK (BPDEL * releases a
## pending halt unbanked — t428f attempt-1). Trail docs/re/_wip_t428f.md.


## R-t429. THE "DRIVE CLICKS AT 0x17488/0x1749b" OQ-027b CAPTURE PLAN IS DEAD
(t429 static census). The two cited FUN_000500e0 callers are KEYBOARD
gizmo-fire sites in batmode.cpp: index = 4*(key charcode) over the batfx.txt
table (loader 0x1acd0, sscanf "%d %d %d %d" -> columns 3/4 = sfx1/sfx2 at
+0x1bcc/+0x1bce, read via `sar edx,0x10`). Mouse clicks never reach them, so a
click-driven BP census banks nothing, and "capture diff of +0x1bcc across
control classes" is unmeasurable as written (batfx has no control classes).
Do NOT re-run this plan and do NOT re-derive FUN_000500e0 (cited
work/coswnd_decomp/500e0.c). Live residue + law: docs/re/audio.md S6.8, trail
docs/re/_wip_t429.md. The strategic-UI question moved to the record-field
route: per-record sfx id at record+0x57 HIWORD (-1 = silent), 6 call sites
(0x30e75/0x3220f/0x3336f/0x3af9e/0x4e453/0x4e512); windows.txt keyword "SOUNDCHANNEL" has ZERO literal in the
payload (case-insensitive MEASURED) — find the windows.txt parser's store
(0x575e4 region, opened via pool-rel 0x2ffc) before assuming +0x57 == SOUNDCHANNEL.


## R-t424b. THREE RACE-INTRO PREMISES ARE DEAD (t424b census).
(1) "The intro art needs the vendor palette transform the gif/cine path
applies" — there is NO cine path: b'.cine'/'CINE'/'.FLI' = 0 hits in
work/ascend_payload.bin (MEASURED); the three .gif string sites are logo
(0x834d8), Alt-G screenshot scr%03d.gif (0x8473f, debugflags.md), and the
0opening title (0x835be). The title TSV palette stays title-only
(title-art.md §4). Do not re-open "cine palette" for the intro.
(2) "The intro background is the bright chrome page full-screen" (the t415
F4/F5 reading that shipped in t415) — REFUTED by boundary census
(docs/re/_wip_t424b.md F1): chrome-family pixels exist ONLY in the margins
outside the outer frame (x0..6, x634..639, y0..6, y474..479); the entire
frame interior is the DARK speckle {game.pal 0/1/200/196}. 17np k0 is also
refuted as the interior source (its decode = frame art: 83.8% black + 8.8%
teal-242 + chrome-family lines).
(3) Pixel-level GRAIN-PARAMETER fitting of the intro speckle from
scratchpad/species-introduction-original.png is dead: the shot is
1041x780 = 640x480 x 1.6266 (upscaled), and simulating iid vs the 5/25
chain through the same scale pipeline collapses their lag profiles to
0.30-0.33 vs 0.35-0.36 — the scaling erases the discriminator (MEASURED,
docs/re/_wip_t424b.md F2 corollary). Only the COLOUR census + the
correlated-vs-iid sign are gradeable from this shot. Exact chain
parameters (if any) need a pure capture: t433's memory-surface census or a
native 640x480 Alt-G shot (debugflags.md Alt-G writes GIF SCRATCH in the
ascend dir — scratch copies only). Trail docs/re/_wip_t424b.md.


## R-t436. THE 7RACESEL ROW-FACE PREMISE IS DEAD (t436 census).
"7racesel.shp k0..k7 are eight records of exactly the 158x30 row size, so
they are the species-row faces" (the t393 size-match witness) — REFUTED by
decode: k0..k6 are BYTE-IDENTICAL (md5 e1c2578c0645 over the 4740-px index
plane) and 100% palette idx 242: solid navy panels, zero art. k7 is the
RACECONTROLS-strip face (rect 474,442-632,472). Second, decisive: the navy
(12,32,48) occurs ZERO times in work/screens/t252/species_menu_game.png AND
in its own baseline_game.png ((8,32,49) is the DOSBox-displayed navy,
22150/25890 px), so blitting those faces cannot reproduce this capture.
Do NOT blit 7racesel k0..k6 as row art. The vendor state-7 layer law is
chrome + dark-speckle wells + flat navy populated rows (docs/re/ui-runtime.md
t436 block). Trail: docs/re/_wip_t436.md F2/F4.


## R-t433. THE "EXTRACT THE CHROME MEMORY SURFACE" ROUTE IS DEAD (t433).
The premise that ONE canonical vendor chrome pattern sits in guest RAM (or on
disk) waiting to be lifted by the pointer law is REFUTED by measurement
(docs/re/chrome.md SS7, docs/re/_wip_t433.md F2/F4b/F5/F7):
(1) the field has MANY instances tied deterministically to UI/repaint state
    (map / window-open / research / design / diplomacy instances, each
    reproduced byte-exactly across independent sessions — 49-shot census), so
    a single surface could not describe the UI even if found;
(2) instances are not phases of one buffer (shift sweep gains <=2.0 pts, no
    index-offset law);
(3) zero verbatim >=28 B band runs in all 471 extracted/ files and zero in the
    Memory+Vga members of 20 saves — and the saves demonstrably do not store
    the displayed frame packed at all (45 distinctive-content 64 B signatures
    score 0/45 in both members), so a save-scan successor is vacuous;
(4) the one real 640-pitch paletted buffer in Memory (member
    0x2f69f9..0x335979, pitch controls 639/641/632/648 = 0 vs 183 supports,
    null control 4) is NOT the backdrop (82% black, 6.2% chrome-family, 0/60
    of its rows appear in any refcap).
Do NOT re-run the save-corpus or extracted/ surface scan, and do NOT schedule
another "chrome surface" capture. What remains conceivable is a DIFFERENT
experiment — a live debugger session on the generator's seed/state for one
named instance (seam T433-C) — and R-t422c's static-generator exhaustion
applies to it. chrome.md SS1.5 (Markov law) stays the port's ceiling.
NOTE the census-comparison laws in chrome.md SS7.5 (refcap row = screen+40;
palette scale raw6*4+raw6//16; compare INDEX planes, uint8-cast) — t433 wasted
half its probe budget re-deriving them.

## R-t439: DO NOT ATTEMPT TO RESTORE THE PRE-DEATH CAMPAIGN STATE (turn 1254).
The session that died of TL expiry on 2026-11-11 had played to turn 1254
(ring census at t439: 20/20 slots 41..60 turn=1254, banked at
work/r1/bank-t438-ring-2200). That state is UNRECOVERABLE and any iteration
that spends probes trying to get back to it is wasted:
- the ring slots are dosbox-x Memory dumps (evidence), not game saves; the
  loadstate GUI path is input-dead (t261 law) and the softlock class lives
  inside the save;
- the vendor's own resume store work/r1/game/RESUME.GAM was never written by
  the drivers (md5 5b382afbb789186c3654f3cec085b2e2, the untouched Oct-29
  witness), so title "Return to Current Game" returns turn 1086;
- MEASURED at t439 after a clean relaunch + title resume: ring reads
  turn=1086 on 20/20 slots. The 168 turns (1086 -> 1254) are gone and the
  correct posture is to bank new evidence forward from 1086, not to mourn it.
Corollary for every future capture driver: if a sitting's evidence depends on
a particular campaign state, TAKE AN IN-GAME SAVE (Save Game, Alt-S) during the
sitting. Autosave-ring depth is ~200 s and does not survive the process.

## R-t440. THE "TUNE TABLE IS HEAP-RELATIVE / NOT STATICALLY DECIDABLE" CLASS IS DEAD.
docs/re/audio.md S6.1 (and the OQ-027 closure bar built on it) claimed the
DIGITALMUSIC tune table is reached via [handle+0x8868] and is therefore
heap-relative, "same limitation class as S3.4's +0x48a6 fields". FALSE twice
(t440, instruction-verified + 20/20 banked-save census):
- 0x2ee3b (the real type-0x1e target) calls FUN_0004f86c on eax = a Watcom
  FIXUP SLOT (file 0x78638 -> runtime linear 0x2ba638); FUN_00074a88/[handle+
  0x8868] is a PIT/timer-slot path (0x74307 scans static 0x87e8/0x8868; 0x742f5
  eax = tuneid*10000/8380 -> PIT 8253) that the cue NEVER calls. Its "tuneid"
  is a sample-rate value, not a music index.
- The name table is read at obj+0x37a + tuneid*28 (0x4f929..0x4f945) from RAM
  that sits in every banked save at member offset linear+H.
DO NOT spend a debugger session, scratch tree, or INT 21h AH=3D breakpoint on
"the table needs a live open" — scripts/t440_music_table.py answers it from a
bank (VERDICT PASS 20/20, 0 mismatched). GENERALISE before arming a debugger on
a live game: is the target (i) named by a fixup-addressed operand and (ii)
resident in a banked save? Both true here; the live route was the second choice.
SECOND DEAD END: grepping work/ascend_payload.bin for the object's
bytes — the audio object is .bss (data-seg base 0x242000 + 0x78638, payload is
0x8cc83 B), so it exists ONLY in save states; payload bytes at the naive
"same offset" are unrelated garbage (measured t440).

## R-t441. "SPECIES PORTRAITS SIT ON THE PROJECTED HOME STARS" IS DEAD (t441).
t436 read four ringed portraits on the species screen, found "a star marker
within 12 px" under each, and concluded they are home-star projections with the
player excluded — t436b shipped that. MEASURED (t252 pair, campaign
fingerprinted to bank-t251-live1255 turn 1255): the four blob centres are
(235,68) (64,239) (404,238) (234,407) — an r=170 circle at the cardinals about
the cosmos centre (234.2,238.0); the baseline band under every slot is 90% pure
black (star markers are 64-105 px from three of four slots), and the race home
stars' map-y signs (+214.7 vs -234.4 landing at the SAME screen row 238) are
impossible under any projection. The player HAS a portrait (row 0 = top slot).
DO NOT re-project homeStarFor() on this screen, DO NOT re-derive "player has no
portrait", and do not index the ring by owner%7 (Ungooma row2 colour 6 = orange
ring; gold belongs to row3). Law + evidence: docs/re/ui-runtime.md "t441
SPECIES-SCREEN PORTRAIT LAW CLOSED", docs/re/_wip_t441.md.
METHOD LAW banked: on a capture PAIR (baseline + overlay screen), census the
REPAINT DIFF, not blobs in the overlay image — the diff says exactly what the
screen adds and where, and it is what exposed the phantom star markers.

## R-tNGS3c. "THE DBG BUILD CAN WITNESS THE NEWGAME FIELD" IS DEAD (cycle 3c).
MEASURED (runs c3-20261122-214652/215511 vs dbg runs 155718/165042): the
SAME RFB channel (x11vnc+LD_LIBRARY_PATH, offsets 80/100) that is input-DEAF
on dosbox-x-dbg at a fresh Xvfb FIRES the title menu on the PRODUCTION
/usr/bin/dosbox-x (orange 0.679 -> 0.006 on the second click). The dbg build
at a fresh unfocused Xvfb never activates rows (hover repaints only; clicks,
1-s holds, RFB key Return, xsend key Return all failed — S17-S20). DO NOT
spend another session arming debugger legs to answer a question the
production binary can answer with screenshots: for any NEWGAME-screen
dynamic question, launch production on scratch game-wp + private Xvfb +
own x11vnc and measure FRAMES (scripts/r_tNGS3c_c3_session.py is the
template; rung ladder A-E records which channel fires). The debugger legs
(w1_writer/w1_pump/w1_hdlr) stay valid for the COSMOS MAP (state==3), which
is reachable in-game where input works.

## R-tNGS3c-B. "REFCAP NEWGAME WELL = A STAR CENSUS" IS DEAD (cycle 3c).
scratchpad/newgame-original.png's cosmos well CONTAINS the summary text
block: a bright-pixel census yields 1124 "clusters" at median r 175 —
text-dominated, useless as a radial-profile pin for the preview starfield.
Do not re-run this census expecting stars. The shell law is pinned
code-exactly instead (tngs_p4_star_lies_on_its_shell).

## R-tNGS26. "A FLAT CHANGED-PX FLOOR AT 12 s SAMPLING = A STATIC FIELD" IS DEAD (S26).
A sparse star field sampled far past its decorrelation time shows a FLAT,
dt-independent changed-pixel floor whether it spins or not (vendor refcaps:
lag curve flat 856-889 px for lags 1..9 s; production run 215511: flat
~1150 px per 12 s step). The S22 W1 close ("does NOT auto-spin") read this
floor as twinkle — WRONG. Discriminators that work: (a) 1 s-cadence
matched-star displacement (vendor: median 3.16 content-px/s = motion),
(b) a lag curve checked for a DIP at the circuit period (none at lag 5 =>
no 5 s circuit). Any future at-rest claim on a sparse animated field MUST
use cadence well under the expected per-step displacement (<=1 s), never
12 s. S22's C3 verdicts (production fires via RFB; dbg input-deaf) are
unaffected and STAND.

## tNG-S S28 — POLL-LIMITED HIT-COUNTS ARE NOT CADENCE; 1 s BLOB MATCHING IS
## DEAD FOR >~100 px STEPS. The t302/t305/t318 "~1/s msg-0x3b" figure measured
OUR POLL LOOP (census windows bank max 6 stops at ~1 s poll cadence on the
campaign map), never the pump. And the S27-X5 rate fit (3.58 px/s) matched
twinkle coincidences at 1 s cadence against ~100 px/tick steps. Both produced
a 30x-slow rate law that the user's stopwatch beat. MEASURED TRUE CADENCE:
basis integration, run dbg-tngr-20261123-103130 (stop->RUN->stopped azimuth
drift; fires = dtheta/2 exactly): 28-33 fires/s (~60-65 deg/s, 5.6-6.1 s
circuit). DO NOT re-cite the ~1/s figure or re-fit the tngs4 1 s frames for
rate. The pass-1 zero-fires lesson also binds: a hot-leg zero is only
evidence when BPLIST shows the leg armed AND a control leg fires.

## tNG-S S30 — "HOVERING kPreviewSpinZone SPEEDS THE NEWGAME SPIN" IS DEAD
## (2026-11-23). MEASURED on the original (run work/r1/dbg-tngh-20261123-130254,
## basis integration = the S28 channel, pump fire witnessed win 0xfd2310
## latch=1): cursor OUT (600,250) / INSIDE (436,446) / OUT again give unwrapped
## 58.5 / 57.5 / 59.5 deg/s (ratio 0.98, +-10% band never approached,
## reversible). The static chain agrees: the hover script (FUN_00056ad4 @0x69b8)
## only SETs the repaint specnum ds:0x7458e; the pump latch [win+0xc0] is set at
## init and has ZERO writers on the hover path. Do not re-measure an adder, do
## not re-port the superseded t423 cycle-1 "x6 while hovered" law. Instrument
## laws from this run: BREAK-caught stops at leg 0x27a18 may report eip=BP+6
## (accept BP..BP+6); basis windows >4.5 s at 60 deg/s wrap — unwrap before
## aggregating (see docs/re/_wip_tNGS.md S30-X5).

## R-tPF1c. "THE DAY-20 EXIT IS checkVictory FIRING ON A BEGIN-BUILT GAME"
## IS DEAD (tPF-1c, 2026-11-26). MEASURED, both binaries, user's verbatim
## flags ('--data ROOT --ui', NO --campaign, seed default 1, Begin wheel
## defaults 50/5/1): scripts/tPF1c_repro.sh runs 45 REGISTERED NEXT TURN
## presses (per-press 'ui click next-turn' assertion — a run without that
## assertion is VACUOUS, self-caught) and HEAD is ALIVE with zero VICTORY
## lines; scripts/tPF1c_escape_test.sh reproduces the user's symptom line
## VERBATIM — 'ui ok: turn 20' with the process exiting rc=0 — after 20
## presses + ONE Escape at the map (stack bottom), with ZERO victory
## conditions firing. The exit leg is doEscape's else-branch (era ui.cpp:573
## == HEAD ui.cpp:683, identical code): Escape at the stack bottom quits.
## The steering's suspects are refuted at construction: pickHomeStars
## (cited t295 law) gives EVERY owner a distinct home star before any
## consumer, and checkVictory is byte-identical era(656ce2e)..HEAD. 'day 20'
## = how many presses the user made, not a law. No fixing commit exists or
## is needed; c68e8bd is NOT a rev in this repo (rev-parse/reflog/fsck all
## negative — it lives in the user's own clone). Do not re-open Extinct/
## LastAlive setup defects for this report.
## >>> SUPERSEDED BY D31 (2026-11-26): the ESCAPE-AT-BOTTOM EXPLANATION
## >>> WITHIN THIS ENTRY IS REFUTED by user testimony ("I did not click
## >>> escape ... the mouse never moved from the next day button"). What
## >>> STANDS: the checkVictory refutation and the repro-script laws. What
## >>> IS DEAD: closing the day-20 report via Escape attribution. The exit
## >>> is an UNREPRODUCED defect; tPF-1d shipped the quit-cause instrument
## >>> (ui.cpp 'ui quit cause=' before 'ui ok') and the Chamachi-exact soak
## >>> SURVIVED 45 presses (docs/re/_wip_tPF1d.md). Do not re-propose any
## >>> user-behavior closure (D30/D31 law).

## R-tPF6b — "FREE-POP IS AN ORDER GATE, NOT A LIST FILTER" IS DEAD (tPF-6b,
## 2026-11-26). The tPF-6-era bank (planetview.cpp comment, _wip_tPF6) claimed
## the vendor PLANLIST shows pop-short rows and only 0x38840 cmd0 rejects
## them. The fill loop 0x3b6f3 (fn 0x3aa0a msg 0x33) calls checker 0x3830c
## per row, and the checker body CONTAINS the free-pop leg 0x383b3..0x38416
## (acc = word+0x42 - word+0x4c + SBYTE UPOP(pending) >= UPOP(item); item 23
## replaced by 0x39a9c at 0x38422). Rows whose UPOP exceeds free pop NEVER
## appear in the vendor list. Also dead: "the PLANLIST fill is per-ARMED-cell
## for human play" — PLBUILD SENDPARAM1==1 (windows.txt ln1615) forces
## word[widget+0xae] := 0xffff before the loop (0x3b70d); cell -1 bypasses
## ONLY the cell legs (0x3843a jae), legs A/B still run. Law + port delta:
## docs/re/planets-ui.md S15; pins planlist_fill_law_tpf6b.

## R-tPF6b AMENDMENT (tPF-6a, 2026-11-26) — the 0x38422 "replacement" is a
## REVOCATION, NOT AN EXEMPTION. 0x3834b xor ebp,ebp clears the verdict on
## every in-domain item; the pop test sets -1 on PASS (0x38418); 0x3841d jne
## 0x38430 SKIPS the item-23 comparison entirely on pop-FAIL. So a pop-short
## Ship NEVER passes the checker (the 0x39a9c call can only REVOKE a
## pop-PASSING ship row). Any future port or analysis treating item 23 as
## pop-exempt at list/popup time is refuted by these bytes; pins
## planlist_fill_law_tpf6b (leg 2) + planlist_popup_leg_wiring_tpf6b
## ('item != 23' absence) + build_button_implies_nonempty_fill_tpf6a enforce
## it (mutation-verified M1/M2). Law: docs/re/planets-ui.md S16.

## R-tSELGREY (tSEL-GREY, 2026-11-30) — "GREY THE SELECTED TILE" IS NOT A
## DERIVABLE VENDOR LAW; DO NOT RE-DERIVE IT AND DO NOT SHIP IT UNRULLED.
The planet tile paint body contains NO selection-gated grey. Binding bytes:
the grey-ramp FILL selector 0x3bbd6..0x3bc52 is gated ONLY by widget byte
+0x18b bit0 (0x3bbc3 je 0x3be53) and pairs ramp+edge by CLASS (default 13/12;
0->7/0, 2->8/117, 3->9/146, 4->10/255); the per-cell prologue 0x3c29c..0x3c318
calls the legality checker 0x3830c with the ITEM arg pinned to $0xff (0x3c2c7)
and jumps to the NORMAL path unless widget WORD[+0/ac]==cell AND BYTE[+0xab]
==0xff AND class==0xff AND verdict==-1. The one selection-gated channel
(0x3bf2f..0x3c118) installs translation TABLE 21 = [ds:0x48c33]+0x1500 via
0x5cf77 (= memcpy(ds:0x8308, arg, 256)), and TABLE 21 MEASURED over 40 banked
saves is 21[150]=150 / 21[242]=193, 87 distinct outputs, grey_frac 0.258 —
BRIGHTER, not grey, while neighbour blocks 20 (4 outputs, grey_frac .996) and
22 (pure grey ramp, 1.000) prove grey tables were available and unused here.
So: (i) any route that hunts a "grey-on-select branch" in 0x3b900..0x3c700 is
exhausted — the answer is the table swap above (docs/re/planets-ui.md S21, log
docs/re/_wip_tSELGREY.md F0-F16); (ii) shipping a grey selected-tile is a
NAMED DEVIATION that requires the user's ruling (page row q8, label
"ADJ D38-1 selected tile") — under strict-close it must not be coded first.

## tSYSSCR-4 (2026-12-01) — S2b GLOW-ROUTINE ROUTE IS DEAD (do not re-trace)
The tSYSSCR-3 lead "the header sun disc is the field-sun glow routine
re-invoked via the sun-lift call pair 0x2840f/0x28419 into FUN_00053374" is
REFUTED AT THE DISASSEMBLY (docs/re/_wip_tSYSSCR4.md F0): 0x283e4..0x28422 is
the tNGS-NAMED dial ORIENTATION WRITER (radian factor [0x9f108], matrix
[win+0x14e], edx==-1 -> FUN_00053584 world-Y else FUN_00053554 world-X,
RET 0x4, no drawing side effect). FUN_00053374 is the pinhole PROJECTOR, never
called for the header. ALSO DEAD THIS ITERATION: (a) any STATIC census route
to the header disc / list sphere — the slot words and colour tables the only
table-capable header blit reads ([lib+0x6fd44+4*(race+1)], lib ptr
[0x4846a+4*race], table 0x48c44 / 0x4a233) are RUNTIME FIXUP globals, zero in
the restored image (F8); (b) the raceflag ramp FUN_00053e58 as the disc source
— it builds a 4-byte DESCENDING ramp pal[race*0x1ee+8]*4+0x13-k, cannot produce
the measured 3-family pair pattern {82..87}/{113..119}/{228..233} (F2/F9);
(c) windows.txt child-window source for the disc rect (full 133-block census,
F5). CAUTION for future censuses (shp.md S30): a single-value-per-index
ramp-map model CAPS any dithered sprite at ~50% — "49.7% best" is NOT a sprite
refutation; use the pair model (scripts/tSYSSCR4_sundither.py).
tSYSSCR-5 (2026-12-01, docs/re/_wip_tSYSSCR5.md F8-F10) REFUTES the blit-site
route itself: DEAD (witness-level, control-leg-verified) — (d) header-disc
blit at 0x2837d/0x283cd, child-dispatch 0x26eda, list blit 0x2cdcc, and
0x26b8f-entry as the VIEW-ENTRY/REPAINT painter: 7-leg armed debugger session
(control leg 0x28ec2 fired 2x proving arms+detector+view-entry; dial-key and
re-click forced repaints) — all five legs ZERO both attempts; (e) data-seg
0x48c44 as a 256-byte TRANSLATION TABLE: it is a 640x480 GIF87a image whose
pixels at the disc rect are {248,251,252,253}, not the ramp; (f) slot table
[0x6fd44+2i] as a selector worth resolving: IDENTITY map (save + live).
LIVE route now = tSYSSCR-6 pointer-dispatch witness at blob entry 0x26b34
(msg dx + window esi dump; 60 pointer entries into the blob, entry 0x26b34
from data-seg 0x88604) — blit sites are branch targets the entry/repaint
messages never take.
tSYSSCR-6 (2026-12-01, docs/re/_wip_tSYSSCR6.md F4/F6/F7, runs
dbg-tSYSSCR6a/b/c) EXECUTES that witness and REFUTES the remaining in-blob
routes: (g) painter 0x284bc, slot3 handler 0x27e80, emblem loop 0x28264,
arm1a 0x271da and msg-0xc sub-block 0x271ed as the VIEW-ENTRY painter — with
ALL of them armed simultaneously, 3 independent view-entries (screen diff
94712 each) fired ONLY msg-8 sub-block 0x2773e + msg-6 sub-block 0x27ca0 +
tail 0x28bd8 + ctrl 0x28ec2 (fire_pats census, 1 fire each); the msg-8
sub-block calls only 0x5bf71/0x55208/tail 0x28bd8, and 0x28bd8 calls only
out-of-blob 0x5a1e4 x2 + 0x2fb38 x2 (static call census, disasm 0x28bd8..
0x28e70). LIVE route = witness 0x5a1e4/0x2fb38 at view entry + read the
[win+0xbb] clip rect struct. Also DEAD: (h) 0x26b34-entry-armed census as a
measurement technique — the entry leg STEALS every downstream stop (run a1:
15 cosmsg stops msg=0x3b ret0=0x21612d, arm3b starved to 0; arm entry legs
alone, never with downstream legs).
  SUPERSEDED SCOPE NOTE tSYSSCR-10 (2026-12-04): the OQ-SYSSCR S2 header
  owner emblem was NEVER in this blob — it is fn 0x16420's own tail call
  0x16672 -> 0x53dd8 (raceflag rec T17[owner] at (615,10), CLOSED + PORTED,
  docs/re/_wip_tSYSSCR10.md F1-F7). Do NOT re-arm 0x28264/0x2837d for S2;
  those legs stay dead AND irrelevant.

tSYSSCR-9E/9F (2026-12-03, docs/re/_wip_tSYSSCR8.md F45-F49, runs
dbg-tSYSSCR9eA-a1/-a2/-a3 + dbg-tSYSSCR9fA-a2/-a3) REFUTE two witness routes
for the S3b ship-row arm 0x14d07 of painter fn 0x14bc0: (i) IN-VIEW ROW CLICK
AT VEGA as the [ebp+0xb9]=2 trigger — both writers 0x15b1e/0x15f35 and
ship_arm fired ZERO x3 under view-entry + row-click (the writers belong to
another window class's msg pump); (ii) THE ICARUS SYSTEM VIEW as the natural
ship-row witness — OFFLINE SHIP-TABLE CENSUS (ds:0x3a095 stride 0x162, fn
0x22304 bound [0x43489]>>16=30, [rec+0x58]==4, owner=[rec+0x54]>>16, system
=[rec+0x59]): the player race owns EXACTLY ONE ship record (rec33 @0x3ce37)
AT STAR CRELL 0x256945; Icarus has ZERO kind-4 records (its t338 'Icarus II'
row is PLANET[1] 0x26fe77 — t9F fn_entry edx PROVES it), so LOOP A inserts
nothing there and the ship arm is structurally unreachable. DO NOT re-drive
Vega or Icarus for ship_arm. The live sign-clear mode writer IS the third
site 0x16c0d (build-slot-array arm in fn 0x16741's mode-2 branch, fires on
row click, chain ret 0x16c12). LIVE witness route = CRELL system view
(t9G), or a repaint AFTER the mode-0 build-slot write.

tSYSSCR-9G (2026-12-03, docs/re/_wip_tSYSSCR8.md F50a) REFUTES rest-camera
projection as a pip-identification route: the t416 rest pinhole (standoff
1500 zoom 35) maps only 1/24 green-annulus candidates to its nearest star
(the two VERIFIED pip<->star pairs t308 Vega/Icarus are both off-model by
tens of px — the RESUME.GAM camera basis is NOT at rest). WORKING ROUTE
(reusable): leg-free ORACLE SCAN — click star_candidates nearest-first,
confirm each entry via the autosave oracle DAT_43504 name (new .sav newer
than the click), escape_to_map between misses (scripts/tSYSSCR9g_session.py;
15 stars named in ~2.5 min, Crell found at candidate #19 (377,124)). The
t9G CRELL witness itself CONFIRMS route (the CRELL system view) from the
t9E/9F entry above: ship_arm 0x14d07 FIRED 2/2 with esi = ship rec33.

tSYSSCR-9M (2026-12-03, docs/re/_wip_tSYSSCR9m.md F1-F2b) REFUTES porting
the S3c planet-name ink RAMP as data: T18 = byte[0x12e18+494*race] is a
PER-GAME RANDOMISED team colour, not a species attribute — census
scripts/tSYSSCR9m_t18.py 642 saves / 34 runs: slot 4 is specnum 9 in every
run yet carries SIX values {1..6}; seven banks with the IDENTICAL star-name
grid (md5 e2b1e53f at guest 0x255bc5+H) carry slot4 = 5,3,4,1,3,4,1 (same
map, different colour); stable within a run (0/34 internal disagreements).
Writer census: every 0x12e18 reference in the restored image is a READ (the
only 0x12e1x write is the current-race mirror byte 0x12e17 at 0x52ccc) — the
value enters via the scenario load, above the static image. DO NOT bake the
census vector (0,1,6,2,?,0,0) into the port (not a law; not stable at slot 4)
and DO NOT re-census T18 expecting save-stability. The port constant green
game.pal[0*4+0x13] stands (census value for 622/622 default-scenario player
rows; tutorial blue 5 = unmodelled scenario). S3c CLOSED-INELIGIBLE.

tRES2-2 (2026-12-06, docs/re/_wip_tRES22.md T3/T5) REFUTES TWO research-tree
edge premises. (1) THE UNSIGNED PROJECTED WORD: reading 0x53374's stored word
as uint16 (the pre-tRES2-2 port u16wrap) is WRONG — every consumer loads the
dword two bytes BELOW the word array and `sar 16` (0x48327/0x4832f draw,
0x48496..0x484a5 blit, 0x474fd/0x47503 hit), so the word is a SIGNED int16;
a node above the window is negative (-556), not +64980. The unsigned reading
was the direct cause of both D43 item-2 symptoms. (2) THE ON-SCREEN EDGE GATE:
skipping a prereq edge because an endpoint is off-screen (the port's
`!centres[pr].visible` skip) is INVENTED — the vendor edge loop gates ONLY on
the 0x46d3c draw scope (0x48566 outer, 0x48298 per-prereq) and lets the line
primitive 0x5bf71 clip it per-pixel to the window rect (its only reject 0x5bffb
tests rect degeneracy, never the segment). DO NOT re-add a visibility skip to
the edge loop and DO NOT read the projection words unsigned. Mutation-proof:
scripts/tRES22_mutate.py M1/M2 CAUGHT.


tSYS2LANES-2 (2026-12-08, docs/re/_wip_tSYS2LANES.md F18/F19) REFUTES THE
LANE-SPRITE-AT-THE-STUB ROUTE. The system-view renderer really does carry a
kind-3 (lane) shape blit (fn 0x1a4f8 arm 0x1a6d8, gate WORD[item+5] != 0xffff,
shape slot item+7, scale dword item+0xf) and lanes.shp really is batfx table
index 2 with 4 records - but NO lanes.shp record paints the disc at a lane
dropline's top end. Proof (scripts/tSYS2LANES2_witness5.py): the t338 capture
work/r1/dbg-t338-20261107-224027/10_state16_screen.png is a TRUE PALETTISED
frame (203 distinct screen colours, 203/203 exactly present in game.pal under
(v<<2)|(v>>4), L1 distance 0), so a blit's palette indices must be a subset of
its source record's; the 28x29 disc at probe5's solved streak top (141,170)
carries 27 foreground indices that NO record of lanes.shp (best rec2 26/27),
suns.shp (14/27), nebulae.shp (24/27) or planets.shp (26/27) covers, and the
size-matched lanes.shp rec2 template reaches only 21.6% exact-index agreement
at scale 0.250 over 686 painted px (rec1 2.1%, rec3 0.5%). DO NOT port "draw a
lanes.shp marker at the dropline's far end to make the line clickable" - the
size coincidence (118x119 at scale 0.25 = 29.75 px) is a coincidence. DO NOT
re-try footprint/mask matching to identify a sprite either: with a near-black
background a sparse mask agrees with anything (witness4 scores lanes 0.86 AND
nebulae 0.75 on the same disc). Use palette-index provenance instead.

AMENDED 2026-12-08 tSYS2LANES-3 — THE "SPRITELESS BY DESIGN" INFERENCE IN THE
PARAGRAPH ABOVE IS REFUTED; THE PIXEL MEASUREMENT STANDS. Read (A) of that
iteration (docs/re/_wip_tSYS2LANES-F20.md, F21) shows the kind-3 lane item gets
a REAL sprite: builder 0x1ce1c takes class in EBX / record in CX and resolves
slot = WORD[obj+0x19c6 + 2*class] (0x1ce4d), and 0x1a270 stores
WORD[item+5] = that slot (0x1a318) and DWORD[item+7] = the record (0x1a321); the
lane call site 0x1d638 passes class 2 = lanes.shp (batfx.txt line index 2, the
loader at 0x1ae24 parses the names under config key 1000, NOT 982 as F12 said —
982 parses the count) with record = lane+0x23 & 3 (0x1d612..0x1d627, matching
lanes.shp's exactly-4 records). The 0xffff at 0x1d3e1 belongs to item[0] (kind
6), a DIFFERENT item that never reaches the builder, so its slot legitimately
stays 0xffff and only ITS sprite is skipped; the lane item is a later slot in the
same 0x35-stride array and does get a real slot (index walk verified
0x1d3c8..0x1d434: esi += 0x35 at 0x1d3f0 then 0x1d406, so the 0x1d434 builder
call acts on item[2] = the kind-0 star, class 1 = suns.shp). The other
cross-check that pins the class->library mapping: the planet call site 0x1d460
passes class 0 with record 5*TYPE+SIZE (0x1d4cf/0x1d4d4) — independently
confirming the CLOSED tSYS2-PLANETART record law from the builder side.
AND NOTHING IN THE PRODUCER/UPDATER SUPPRESSES THE BLIT
(docs/re/_wip_tSYS2LANES-F21.md S2): the sprite gate is item+0x33 bit3, bit2,
then slot==0xffff (0x1a575/0x1a585/0x1a5a7), and a scan of writes to
[reg+0x33] over the producer/updater range 0x1a000..0x1e000 finds ONLY
0x1d3b8 (clear all), 0x1d52f (clear bit0), 0x1d662 (set bit0) and the producer
tail's &= 0xfb — so within that subsystem a lane item's +0x33 is 0x0 or 0x1 and
its slot is lanes.shp. SCOPE CAVEAT: 23 further `or BYTE [reg+0x33],N` sites
exist at 0x178c7..0x19f1f (t429 attributes those to the batmode.cpp
battle-control window, a different class at the same offset); whether any of
them can touch a system-view item is UNMEASURED, so "the gate is open" is a
producer/updater-scope finding, not a whole-image law.
Scale is likewise not an excuse within this subsystem: the only two writers of
item+0xf in 0x1a000..0x1e000 are 0x1c349 (=0x10000) and 0x1c77d
(clamp(dist)*[item+0xb]) and the kind-3 arm 0x1c607 flows into the latter.
SO WHAT IS ACTUALLY REFUTED HERE is narrower: not "the lane sprite route" but
"the 28x29 disc at probe5's streak top is a lanes.shp record rendered at scale
0.25". Three untested holes keep the sprite route ALIVE and each is cheap
(F21 S4: rec0 untested; scale fixed at a guessed 0.25 instead of the measured
distance law; and the blit anchors at the PROJECTED STUB POINT WORD[item+
0x25/0x27]>>16, which per F14's dropline geometry may be the streak's BOTTOM
end, not the top end probe5 solved for). DO NOT re-run footprint/mask matching
(that half of this entry stands). DO NOT re-assert "lane items are spriteless by
design" — it is now a measured negative.


AMENDED 2026-12-08 tSYS2-LANES-4 — THE PIXEL REFUTATION ITSELF IS VOID: THE
LANE SPRITE EXISTS, IS lanes.shp REC 0, AND IS NOW PORTED. The paragraph above
refuted a measurement made with THREE WRONG PARAMETERS, all three named by
tSYS2LANES-3 and all three confirmed wrong by tSYS2-LANES-4
(docs/re/_wip_tSYS2LANES-F21.md F22/F23/F24, scripts/tSYS2LANES4_rec0.py +
tSYS2LANES4_witness6.py + tSYS2LANES4_witness8.py):
  (1) witness5's loader DROPPED rec0. Its k==0 branch read the dims from the raw
      u32 pair at rec+0 (the law tA1 already REFUTED) and kept a record only if
      the RLE walk consumed the directory span exactly, so rec0 failed the
      walk and was silently absent from the tested set — hence "lanes.shp 3
      decodable recs". Under the SHIPPED law (rewrite/src/formats/shp.cpp:
      161-183: k==0 stream at rec+0x08, bbox quad at stream-0x10 == rec-0x08,
      the spare final directory slot) rec0 walks 10276/10276 EXACT at 118x118,
      bbox L-59 T-59 R58 B58, 10949 opaque px. And the live save SELECTS rec0:
      lane+0x23 & 3 over 56.sav's 58 lanes is {0: 50, 1: 8}, and all three
      viewer-admitted Icarus lanes are 0 -> rec 0. rec0 covers every index of
      the disc except pal144 (the dropline colour the disc sits ON).
  (2) the scale was fixed at a guessed 0.25; the measured value is scale16
      16100..16112 (0.2457), which renders 29x29 where 0.25 renders 30x30.
  (3) THE POSITION WAS WRONG BY 15 PX. probe5's "solved streak top" (141,170)
      is INSIDE the line: measured with palette index 0 as the only background,
      the marker is a SOLID 30x30 disc at x125..154 y125..154 and the pal-144
      dropline's first pixel is (141,155). witness5/witness6 searched around
      (141,170) +-20 px (y 150..190) and clipped the sprite's top half. (The
      "29.7% coverage, therefore dithered" reading was witness2's
      luminance-threshold background class swallowing the marker's dark
      shading; with pal0 as the only background the disc is 672/900 = 75%
      filled, a solid disc.)
  RESULT AT THE CORRECT PARAMETERS: rec0 at scale 0.2457, nearest sampling,
  phase 0, bbox top-left (125,125) reproduces the marker with 664/664 painted
  pixels at IDENTICAL palette indices; unique (exactly four scale16 values in
  16100..16112 reach 1.0, one phase, one placement); runner-up rec2 55.0%
  (rec0's blue family plus the 796-px pal218 overlay), rec1 2.7%, rec3 0.8%;
  and it reproduces on the SECOND streak (disc x383..412 y189..218, same scale
  band, 664/664). The sprite is CENTRE-ANCHORED on the projected stub point,
  which CONFIRMS F18/F20's placement claim that F19 had retracted.
  WHAT STILL STANDS IN THIS ENTRY: the footprint/mask-matching ban (witness4's
  0.86/0.75 both-"pass" result is a real property of a near-black background);
  the palette-index-provenance method (it is the method that produced the
  664/664 match once its inputs were right); and the msg-0x326 EFFECT still
  being unread (virtual dispatch, needs live RAM). DO NOT re-run witness5 or
  witness6 as a refutation of the lane sprite — their parameters are the ones
  this amendment voids; re-run tSYS2LANES4_witness8.py if the claim needs
  re-checking. DO NOT re-litigate "lane items are spriteless by design" (still
  a measured negative) and DO NOT re-derive the rec0 header law (shp.cpp:161-183
  already had it; the lesson is to apply the shipped decoder law before
  declaring a record undecodable).

## 2026-12-11 tSYSVIEWBANK-1 — "THE SYSTEM-VIEW WINDOW OBJECT IS NOT RESIDENT
## IN THE BANKED SAVES" IS REFUTED (it was a scan bug), AND "A SAVE BANK WITH
## THE SYSTEM VIEW OPEN WILL YIELD THE PROJECTED KIND-4 ITEM ARRAY / THE
## PER-CAPTURE CAMERA YAW" IS NOW MEASURED DEAD ACROSS THE WHOLE TREE.
(1) REFUTED: tSYS2-BG2 F14's claim that the BatModeWnd system-view window
object is absent from the saves. Cause, precisely: scripts/tSYS2BG2_nebwin.py
built its candidates from a u32 VIEW (`np.frombuffer(mem,'<u4',offset=CAP_OFF)`)
and then treated the returned ELEMENT INDICES as BYTE OFFSETS — `base =
int(c) - CAP_OFF` (line 124) instead of `base = 4*int(c)`, wrong by
CAP_OFF + 3i. It read an unrelated site, got count 0 / focal 0.0, and concluded
absence. With the corrected base the object is at ds-relative 0xd9a89c in
786/786 readable saves across 403 save dirs: magic 0x12345678 at +0x00, the
literal class-name string "BatModeWnd" at +0x20, capacity 0x80 at +0x1d2e,
nebula draw gate 0xffffffff at +0x504a, and the seam-BG-2 focal [win+0x4e6e]
= 726.2952270507812 (a constant, 14 copies in game/ascend02.cob). DO NOT re-run
nebwin.py's signature scan trusting its base arithmetic (it is fixed in place
now, with the bug documented at the site) and DO NOT re-assert that the window
object is absent. scripts/tSYSVIEWBANK1_pass2.py is the corrected scanner
(locates blocks by CLASS NAME, not by a value signature).
(2) STILL DEAD, NOW MEASURED CORPUS-WIDE: the projected kind-4 item ARRAY is
resident in NO save in the tree. F14's needle test (kind byte 4 at p-1 with
dword[p] == 0x4348d+13*i, the producer's literal store at 0x1d740+0x1d748)
finds ZERO runs in all 786 blobs. The 54 dirs whose [win+0x1d32] count is
non-zero (17..27) are NOT hits either: [win+0x1d36] holds u32 POINTERS whose
deltas are multiples of the 0x35 item stride, and they dereference into shape-
library NAME TEXT ("data\nebulae.shp"), yielding zero plausible items (kind 1..8
with sane screen coords). So queue row BG2-B (the vendor's per-capture camera
yaw) and queue row 2 (the per-planet field-position law) CANNOT be unblocked by
scanning more saves, any bank, ever — they need a LIVE capture with the view
open. Stop spending iterations on save-tree hunts for this.
(3) [win+0x4f20]/[win+0x4f22] ARE NOT THE CAMERA YAW/ELEVATION. elev is the
constant 15204581 (=232.0035 as 16.16 degrees) in ALL 786 saves — including the
147 whose focal is 0.0 and whose view was therefore never initialised — and
232.0035 lies far outside the pinned visible elevation band -32.5..-0.65 deg
(_wip_tSYS2BG.md F16). yaw varies over just 15007744..15050663 (0.66 deg)
across the corpus. Reading either field as a camera angle is refuted; do not
port them, and do not treat the focal-0 saves' yaw 0xe50000 (= 229.0000
exactly) as a meaningful default heading.
(4) REFUTED: the nebula height band 52..588 that tSYS2-BG2 F3 derived from two
tables. The ring table ds:0x4348d is resident in EVERY save, so the tree yields
40 distinct vendor tables / 360 records: heights span 0..597 (23 of 40 tables
contain a height below 52, 7 contain one above 588; extremes 0 and 597 both
observed). The port constant kBgNebulaHeightMin/Max was corrected 52/588 ->
0/597 (pin nebring_height_band_tsysviewbank1). Also refuted by the same census:
any azimuth-spacing RULE — the circular gap between consecutive azimuths ranges
12..68 deg over the 360 gaps, so the generator has no >= 20 deg floor. What the
census CONFIRMED: n=9 in 400/400 dirs, radius exactly 1000.0000 in 360/360,
azimuth an exact integer degree in 360/360, row byte == row index in 40/40,
strictly-descending-with-wrap azimuth order in 40/40 with no duplicates.
docs/re/_wip_tSYSVIEWBANK1.md F1..F10.

## 2026-12-11 tSYS2FOCAL-5 — "0x5bf71 IS A RAMPED (ANTIALIASED) LINE, PORT ITS
## RAMP" — REFUTED, DO NOT RETRY. The tSYS2FOCAL-3/4 residual note named the
## ~2450-px grid gap "the 0x5bf71 AA ramp". A full static read of 0x5bf71..
## 0x5c972 (work/r331_disasm.txt lines 86296..87310) shows THREE draw modes
## and NONE antialiases: mode 0 (the mode BOTH grid call sites 0x1e318/0x1e65d
## push) writes the colour byte VERBATIM (0x5c4b8 `mov [edi],al`); mode 1 is a
## 256-entry palette-MAPPING xlat keyed on the destination pixel with the table
## pointer passed IN THE COLOUR ARG (0x5c4e9 `xlat ds:[ebx]`); mode >1 is a
## per-pixel callback (0x5c537). The "ramp core" cited at 0x5c06c..0x5c08c is
## the dx/dy-abs + minor*2^32/minor-major `div ebx` setup of a plain integer
## line walker. Measurement (scripts/tSYS2FOCAL5_gapcensus.py): 1707/2310
## residual px are EXACTLY palette 97 and 1695 of those sit <=1 px from a line
## the record render already draws — a shift, not a gradient; the other 603 are
## NOT pal97 at all (lane-ramp/nebula scene art inside the is_blue scorer mask).
## No rasterizer convention closes the shifted remainder
## (scripts/tSYS2FOCAL5_rasterizer.py: bresenham 0.8499, python-round 0.8503,
## a faithful transcription of the vendor 0x5c455 accumulator 0.8412, floor
## 0.8410, ceil 0.7782 on the pal97-only mask), a float32 replay of 0x53374
## changes nothing, and a forward|reversed double-draw moves F1 by 0.0003. The
## residual drifts 0 -> +1..+2 px toward the FAR end of each chord = endpoint
## precision = seam FOCAL-4a (capture-blocked), not renderer law. Also refuted
## by the same census: tSYSSCR2_fidelity.py's is_blue mask as a GRID metric —
## it admits the lane/nebula blues; score grid fidelity against EXACT palette
## 97 (12971 px on t338). docs/re/_wip_tSYS2FOCAL5.md F1-F3.

## R-tNEBRNG-2 (2026-12-11): "[game+0x48a6] is the saved RNG seed field;
## cross-check the 40 witness seeds at DS 0x176b6" is FALSE TWICE OVER. (1)
## Static: exhaustive displacement census finds exactly THREE writers
## (0x5454b, 0x5988f, 0x598c9), every one storing the CONSTANT 0 or 0xffffffff;
## the cited 0x54f0d site only READS the field as a gate around srand(edx) with
## edx from the caller. (2) Measured: DS 0x176b6 == 0x0 in 40/40 witness saves
## and the witness seed DWORD (and its LCG predecessor under the TRUE inverse
## 0xEEB9EB65 — the assignment's 0xB9B33993 fails round-trip) appears NOWHERE
## in any of the 40 Memory blobs (scripts/tNEBRNG2_seedscan.py,
## work/tNEBRNG2_seedscan.json). The seed source is cosmos.txt's SEED field via
## the 0x21472 sscanf (fmt "%s %d %s %d %s %d", third %d, -1 sentinel at
## 0x21489 falls back to the srand(CLOCK) already done at 0x213fc). Do NOT
## re-scan saves for a persisted ring seed; there is none.
## docs/re/_wip_tNEBRNG2.md F1-F4.

## R-tSTYLEBLOCK (2026-12-13): "DAT 0x6978 reads all-zero in every banked save,
## so the design-readout style block is runtime state and its pixel anchor
## needs live RAM / D41" is FALSE — it is an ADDRESSING BUG. The immediate at
## 0x4eb46 (`mov esi,0x6978`) is a LOAD-TIME FIXUP SITE: measured in banked
## saves 41/55/60 (B=0x1bf4d8 unanimous 6/6, P0=B-136=0x1bf450) the runtime
## immediate is 0x248978 = P0 + 0x82bb0(obj1 storage) + 0x6978, and 8 further
## immediates/disp32s in the same repaint function carry the same +0x242000
## (obj1 data base) rewrite while a code-object ref (0x76c89 -> 0x620b6)
## carries +0x1d4000 (obj0 base) — the OQ-011 pointer law applied to CODE-SIDE
## immediates (scripts/tSTYLEBLOCK_fixup.py). Guest-linear 0x6978 is DOS low
## memory; reading it proves nothing. The fixed-up target holds the orbiter
## STATE-NAME strings (InVoid/InShipyard/InShipdock/InOrbit/InSystem/
## InStarLane/BOGUS), NOT a style template, and absolute 0x6978 has exactly one
## referrer (0x4eb46) and ZERO writers in the whole image — the FUN_00020e28/
## FUN_00020f74 chain the tSTYLEBLOCK assignment pointed at is a boot-once
## 5-name/500-byte name-list loader on a DIFFERENT object (the static object at
## 0xa0f8, sole caller 0x2073f behind the [0xa0f4] boot guard). The readout's
## anchor is static after all: literal box {7,7,304,102} + flags-2 centring +
## big face + pal-0x13 ink, pixel-witnessed centre 155.5 == 7+297/2 EXACT
## (work/screens/t253/design2_defenses_game.png). GENERAL LAW BANKED: any
## earlier "reads zero in every save" that addressed guest-linear == the
## STATIC immediate measured DOS low memory, not the variable — re-check such
## rows under P0 + obj-base + imm before citing them.
## docs/re/_wip_tSTYLEBLOCK.md F1-F9.

## R-tFIXUPAUDIT (2026-12-13) — AMENDS t316 clause (1) and t339 clause (3);
## both were ADDRESSING ARTIFACTS, measured with scripts that never read
## memory correctly. Full evidence docs/re/_wip_tFIXUPAUDIT.md F0-F6.
##
## CALIBRATION (F0, scripts/tFIXUPAUDIT_calib.py, positive controls turn/
## race/stars on save-bank-20261213 41+58, unanimous base vote):
##   member(static obj1 offset X) = B + 0x82bb0 + X            [the r1_slot.OFF law]
##   member(pointer value read FROM memory) = value + 0x88     [t308 law, re-derived]
##   a .sav is a ZIP: read zipfile.read("Memory"); raw-file byte search sees
##   compressed noise (magic-rec count in raw file = 0, in member = 126).
##
## (1) t316 clause (1) "THE WINDOW REGISTRY CAN BE WITNESSED FROM A SAVE IS
## DEAD / registry rebuilt in-session, not persisted" — REVISED: the registry
## IS persisted and readable. At the correct base (B+0x82bb0+0x7a35c) it holds
## count=124, 123 valid named entries in 789/789 saves, slot 95 = FLEETWND in
## 789/789, mode4226 in {0x12,0x10012,0x110012,0x100012} (high word >= 0, so
## fn 0x56ca4's bail test never fires). The 685/685 zeros came from reading a
## GUEST-LINEAR value as a member offset (0x88 low, into zeroed BSS) —
## scripts/r316_registry_dump.py (B+0x7a35c) and r316_registry_probe.py
## (mem[0x2bc35c]). DO NOT re-run r316_registry_dump/probe; use
## scripts/tFIXUPAUDIT_registry.py. The LIVE-LEG requirement for the 0x1c01
## DELIVERY witness stands for its own reasons (t297-A: DAT_43508/43504 move
## without input); only the "saves are blind to the registry" premise dies.
## (2) t339 clause (3) "window records are NOT in the save image AT ALL" —
## REVISED: r339_rec_census.py opened the .sav with open() instead of
## zipfile; the Memory member holds 126 magic recs + all family names in 20/20
## of the exact cited saves (t299-leg-20261105-112859). Window FIELDS
## ([w+0x63], slot-ids, class ptrs) ARE save-readable at member = guest+0x88.
## (3) WHAT SURVIVES: t315's gate byte 0x600058 == 0 in every save (zero under
## both spellings, 120/120); the registry slot-id law ([w+0x63]=95, rec+0x41);
## everything measured via r1_slot.OFF, magic+NAME anchoring, or signature-
## self-verifying reads (the t205, t437, tSYSSCR9i, t402, tPF8, tRES21 zero-
## claims are class-A/content-anchored — audit table F6).
## (4) t315's gate-chain DERIVATION is flagged: FLEETWND rec+0xab = 0xfe7ac0 in
## 398/769 frozen saves — but 0xfe7ac0 is the guest address of registry slot
## 96's record (STATSHIPLST), so "[0xfe7ac0+0xc7]=0x600000 = the FLEETWND gate
## record" reads STATSHIPLST's body, not a FLEETWND instance. Re-derive the
## gate's owner from fn 0x51cc4's disasm before spending a live leg on
## watchpoint 0x600058.
## (5) tSTYLEBLOCK F6's "the fixed-up 0x6978 block IS the state-name pool" is
## REFUTED (same 0x88 class): the pool sits at obj1+~0x68f0; the +0x6978 block
## reads zero at the correct address; the shipped readout anchor is unaffected
## (it rests on the static draw-site disasm + pixel witness, not the block).
## GENERAL LAW: before citing any save-census zero, check the script's
## addressing class first: (a) member = B+0x82bb0+X for static offsets,
## (b) member = value+0x88 for pointers read from memory, (c) zipfile.read
## ("Memory") always. A zero read under any other addressing measures nothing.

## 2026-12-15 t631-ABILCHARGE — TWO DEAD ROUTES (ability-dialog collapse)
## (1) "THE CHARGING COLLAPSE IS PRESS-LATCHED" IS DEAD. _wip_tABILUSE2.md
## W4/W6b concluded "the opener 0x37b14 never probes readiness, so a dialog
## OPENED while charging shows BOTH bars; the collapse is reached by PRESSING
## Use". Wrong on the WHEN, and the user's screenshot was right. The probe does
## not live in the opener, it lives ONE CALL LATER: the pump's open path
## (0x56010 call 0x37b14) is followed immediately by 0x56029 call 0x5526c, the
## window-realize routine, which dispatches msg id 1 to the window's own handler
## slot UNCONDITIONALLY (0x553e5 `mov edx,1` / `call dword [window+0xa7+8]`).
## msg 1 is ABILITYWIN's readiness leg (0x37b90/0x37b9a -> 0x37bab -> probe
## 0x43b50), so the hide-child[0]+relabel-"OK" resolver 0x37bc5 runs before the
## first paint. DO NOT re-derive an "open shows both faces" port law, and DO
## NOT look for the open-time probe inside the opener 0x37b14 or the paint slot
## 0x37cf8 — neither contains a 0x43b50 call (0x43b50 has exactly THREE call
## sites in obj0: 0x37baf, 0x37cb1, 0x3eb3c).
## (2) "A BUTTON'S help.txt `msg N` IS THE WINDOW MESSAGE ID" IS DEAD. A
## button's `msg N` lands at child+0x47 (loader 0x3450f) and is posted as
## PARAM1 of the windows.txt SENDMESSAGE 50 (0x2f326..0x2f32c: `mov ebx,
## [esi+0x47]`, `mov edx,[esi+0x43]>>16`, call 0x56ad4 = the global-queue
## poster; the pump 0x55df0 dispatches ids 0..8 through the jump table at
## 0x41220 and asserts above 8). So `msg 1` on the Use^Ability button is
## param1, and the message the handler sees for a press is 50 = its FIRE leg
## 0x37b9c/0x37c9c. Any argument that "the Use press delivers msg 1 therefore
## the press collapses" is refuted by that routing.
## PITFALL THAT ALMOST COST THE ITERATION: a disp32 census that masks modrm with
## `(b1 & 0xC7) == 0x80` MISSES mod=10 rm=5 (`[ebp+disp32]`) — it demands rm==0.
## The first census of window+0xcd0 (the countdown text buffer) using that mask
## found 1 site and looked like a proof that only one formatter existed; the
## correct mask `(b1 & 0xC0) == 0x80 and (b1 & 7) != 4` finds 4 sites / 2
## formatters. Use the correct mask for disp32 scans.

## 2026-12-16 t631-SHIPLISTALIGN-B — TWO DEAD ROUTES (the restored image lies
## at UNALIGNED immediates; and 0x25d4c is not the PLANLIST row painter)
## (1) "AN IMMEDIATE READ OUT OF work/ascend_restored.bin IS THE VENDOR'S
## VALUE" IS DEAD AT UNALIGNED OFFSETS. r1_restore_sites.py rewrites only
## ALIGNED differing u32s, so a link-time code pointer stored at offset%4 != 0
## keeps its PRE-RELOCATION value in the restored image. Measured (scripts/
## t631SHIPLISTALIGN_b2_delta.py, identical in 41/46/60.sav, over payload
## 0x1000..0x62000): 348 aligned differing u32s all decode to
## live-P0 == file value (true by construction — the restore wrote them), and
## 71 sites decode to live-P0 == file value + 0x14bb0, ALL of them at
## offset%4 != 0 (mod4 28@2, 27@3, 16@1), 58 distinct targets, 20 of them
## `mov r32,imm` callback targets. H1 (target = live-P0) beats H2 (target =
## the file value, i.e. "the base is off") 20/71 vs 0/71 on "target begins
## with a function prologue". DO NOT re-derive a callback/art law from an
## unaligned immediate in the restored image; re-read the LIVE dword at
## B+offset from a save and decode d = live - P0 (pointer law,
## docs/re/r1-savestate.md). Symptom to recognise: the cited target disassembles
## as `and byte [eax],al` padding or a struct-validation prologue instead of a
## function entry, while a target exactly +0x14bb0 away begins with a prologue.
## (2) "0x25d4c IS THE PLANLIST TYPE-10 ROW PAINTER" IS DEAD (it was F6/F8's
## reading in docs/re/_wip_t631SHIPLISTALIGN.md, and F8's honest negative —
## "a data-refresh callback with 23 record-reader calls and no blitter" — was
## an ARTIFACT of (1)). The install site 0x3b71d is `mov edx,imm32` with the
## imm32 at 0x3b71d (offset%4 = 1); file 0x25d4c, LIVE 0x1f9d4c in all 20
## saves, decoding to 0x3a8fc = 0x25d4c + 0x14bb0. 0x3a8fc (122 bytes, live
## bytes read by scripts/t631SHIPLISTALIGN_b3_livepaint.py) is the real row
## painter: prologue, row-rect convention, selection band 0x3a916->0x5e940,
## item-0xff art skip 0x3a924, shape resolver 0x3a94b->0x3c84c, the item-23
## scale-0.5 predicate 0x3a954..0x3a95e, anchor 0x3a986->0x2fed0, blit
## 0x3a9b8->0x5d5a1, label 0x3a9fb->0x2fb38. Corroboration that H1 is right:
## the TYPE-10 ctor's default-painter site 0x32613 is in the same class (file
## 0x1d8e8 -> live 0x1f6a48 = 0x32498) and a live TYPE-10 widget's +0x8fa read
## out of the save via the window registry is exactly 0x32498
## (scripts/t631SHIPLISTALIGN_a3_livecb.py). The GIZLIST (0x4d6c4) and FLEET
## (0x50d10) installs sit at 4-ALIGNED sites and are UNAFFECTED — the fleet
## immediate reads live P0+0x50d10 exactly, so tSHIPYARD4b F2's conclusions
## stand except its "generic painter 0x1d8e8" constant, which is 0x32498.

## R-SHIPBUILD-R3. "The ship-design screen has a bottom button row (LOAD SCHEME /
## SAVE SCHEME / BUILD DISH / CLEAR GRID / DONE)" — REFUTED (t631-SHIPBUILD2-R3,
## 2026-12-17). Three independent negatives, all measured:
## (1) PIXELS: the user's own comparison screenshot's bottom band (guest
## y445-470, right/original half) holds ZERO text pixels — the only marks in
## y434..470 are the class-0 diamond at (43,453) and the backdrop frame band
## starts at y471 (scripts/t631SHIPBUILD2R3_bandcensus.py row profile,
## ..._bandbmp.py bitmap, ..._bandcmp.py colour census: 93% of the band's
## non-black px are the backdrop fill (12,32,48)).
## (2) WINDOW MANIFEST: full 135-record windows.txt census
## (scripts/t631SHIPBUILD2R3_wincensus.py) — the STATE '1 8' tree is exactly 9
## records (SHIPDESSCREEN 7,114..476,472 + GIZLIST + six rail buttons at y
## 7..76/x>=485); NO design-screen record falls below y430, and NO design
## record carries a TEXTITEM (the 16 TEXTITEM buttons in the file are title/
## rail/newgame/battle buttons — the design rail buttons are SHAPEFRAME art,
## never text). So "the census keyed them under another STATE" is also dead.
## (3) STRINGS: SCHEME/DISH/CLEAR/'LOAD '/'SAVE '/DONE-label have ZERO hits in
## game/ascend.exe, work/ascend_payload.bin, work/ascend_restored.bin, all
## three .cob archives and extracted/ascend00/static.txt, under a CONTROL-TESTED
## search (scripts/t631SHIPBUILD2R3_control_strings.py: control SHIPDESSCREEN
## 4 hits 0x83aae/0x84aa8/0x84afb/0x8571b, 'gizmo' 2 hits — plaintext IS
## readable in the image, so the zeros are true negatives). The only 'Done'
## hits are special-ability confirmation prose in help.txt.
## The rewrite-side grey strip the screenshot shows at guest x7.0..474.2
## y469.5 is OUR OWN retired vector stand-in rect 7,114..476,472 bottom edge
## (tPLN2-5), already removed by t631-SHIPBUILD2-A (commit 76a62e2e).
## DO NOT implement the row: EVIDENCE-ROLE LAW — no TRIGGER, no PREDICATE, no
## RESOLVER exists for those five labels anywhere. Detail docs/re/
## _wip_t631SHIPBUILD2R3.md F1-F7.

## R-tGATEOWNER (2026-12-17) — SUPERSEDES R-tFIXUPAUDIT clause (3)/(4) on the
## gate byte; the "0x600058 gate byte reads 0 in every save" line is DEAD and
## the watchpoint-on-0x600058 live-leg design is DEAD. Full evidence
## docs/re/_wip_tGATEOWNER.md F1-F7 + docs/re/ships.md S77.
## (1) "gate byte guest 0x600058 == 0 (both spellings) in 120/120 saves"
##     (t315, kept alive by tFIXUPAUDIT F5) measures NOTHING: 0x600000 came
##     from reading member 0xfe7ac0+0xc7 WITHOUT the +0x88 member correction.
##     The corrected read yields 0x27d979 = the STATSHIPLST row-0 SHIP RECORD
##     (save 41.sav; scripts/tGATEOWNER_chain.py). The REAL gate — byte +0x58
##     of the row item the msg-0x1c01 accessor fn_0x32fa4 returns — is the
##     SHIP KIND byte (ships.md S76) and reads 3/4/5 (5572 rows, 398 saves),
##     never 0. DO NOT re-census 0x600058, DO NOT design a live leg around a
##     watchpoint on it.
## (2) "the jump table cs:[eax*4+0x3d100] is a system-state TABLE at file
##     0x3d100" (t313 label) is DEAD: the five targets are the code's INLINE
##     template at file 0x51cb0..0x51cc4 {0x51fb5 x3, 0x51ff6, 0x52037}
##     (measured bytes in work/ascend_restored.bin); the save-resident copy is
##     the relocated instance at member 0x211188 (signature
##     {a,a,a,a+0x41,a+0x82}, unique hit).
## (3) SURVIVES and is now MEASURED: the tFIXUPAUDIT addressing laws (member =
##     B+0x82bb0+X static; member = ptr+0x88) — the F5 flag "rec+0xab is
##     STATSHIPLST's record" was correct and BY DESIGN (fn_0x51cc4 msg-1
##     lazy-init find-by-name "STATSHIPLST", 0x51d32..0x51d43).

## tMSG45GESTURE (2026-12-18) — (1) THE t320 S2 MECHANISM READING OF
## ds:0x484ac IS REFUTED: fn_0x2a5f0 is INT 16h AH=2 (KEYBOARD SHIFT FLAGS),
## not a mouse poll. The address/mask pair t320 recorded is exact (AL&1|AL&2
## -> 0x484ac at 0x2a611..0x2a635) but the service has NO button bits: the
## full decoded field map is bit0/1 SHIFT -> 0x484ac, bit2 CTRL -> 0x484a8,
## bit3 ALT -> 0x484a4, bits 4..7 scroll/num/caps/insert -> 0x484b8/b4/b0/bc
## (0x2a63d..0x2a6de, canonical BIOS order). THE MOUSE BUTTON STATES come
## from a DIFFERENT source: the driver sampler fn_0x650ec 0x65128..0x65198
## samples the button byte at guest 0x4f0 (bit0 LEFT -> [0xa20f8] ->
## [ds:0x484d0], bit1 RIGHT -> [0xa2120] -> [ds:0x484d4], bit2 middle ->
## [0xa20ec]) and fn_0x2a744 maintains the changed-flags 0x484dc/0x484e0.
## Consequence that COST THREE CAPTURES (t319/t320/t321): the msg-0xc road
## (pump 0x54a88 cmp [core+0x24da4], the SHIFT latch from 0x484ac at 0x54687..
## 0x546af) needs SHIFT HELD + LEFT HELD; no capture ever held SHIFT, and
## t320's "Button1 HOLD" shape was rejected for the WRONG REASON (duration was
## never the missing half). DO NOT re-derive the 0x484ac semantics from the
## int-16 call site; DO NOT re-run any msg-0xc capture shape WITHOUT holding
## shift (a shift-held left press is the only shape that can ever fire 0xc).
## (2) "ALT held gates msg 0xc" is a near-miss of the same road: ALT
## ([ds:0x484a4]) is tested at 0x54a3f and its equal-road DIVERTS to msg 0x3f1
## posted to the window under the cursor (0x54a74..0x54a83) and JUMPS OVER the
## 0xc/4 test entirely — ALT+left never yields 0xc. Full law:
## docs/re/_wip_tMSG45GESTURE.md F2/F3. (3) THE t319 AMENDMENT (3) reading
## "[core+0x24da8] measured 0 in every save so the equal road needs
## 0x484a4==-1" mis-names 0x24da8: it is the SCREEN-CORNER INDEX (0x54739..
## 0x54792: 0 at (0,0), 1 at (639,0), 2 at (0,479), 3 at (639,479), else -1),
## and a left-press IN A CORNER pops the screen instead (0x549e9..0x54aca,
## fn_0x57020) — it posts neither 4 nor 0xc. The corner index being -1
## (cursor off-corner) is the NORMAL case every capture measured.

## tFLEETMAP (2026-12-18) — THE STATEMENT "[w+0x8cd]>>16 IS THE SELECTED ROW"
## (tFLEETROWCLICK F3/F5, tMSG45GESTURE F6) IS REFUTED AT THE FIELD-ROLE
## LEVEL: the dword at list-record +0x8cd is TWO words — LOW [w+0x8cd] = the
## SCROLL OFFSET, HIGH [w+0x8cf] = THE HOVER ROW. Full evidence
## docs/re/flowmap-fleetlist.md F1. (1) [w+0x8cf] is written ONLY by the
## msg-8 MOUSE-MOVE road fn_0x33058 (0x3326a := the row under the cursor,
## 0x33132 := 0xffff off-band) plus 0xffff clears at init 0x325d5, mouse-leave
## msg 6 0x326fa, and the scroll setter 0x32f8f. (2) The paint loop 0x32a48
## seeds di = word [w+0x8cd] (the FIRST VISIBLE ROW) and passes the painter
## `ecx = (di == word [w+0x8cf]) ? -1 : 0` (0x32a81..0x32a9c); the FLEET
## painter 0x50d10 turns that flag into white ink (0x50d7e, the t434 0xf3
## law) — the WHITE ROW FOLLOWS THE MOUSE, there is no persistent selection
## highlight. (3) fn_0x33320 0x3337c forwards [w+0x8cd]>>16 = THE HOVER WORD,
## and its 0x3334d gate is "cursor off any row -> post nothing", not "nothing
## selected". DO NOT re-read the 0x8cd high word as a selection or design a
## selection-persistence feature around it. Related refutation: the msg-8 road
## is HOVER/DRAG, not selection — poster fn_0x56890 (TARGETED via fn_0x56ca4,
## gated on the mouse-MOVED flag [ds:0x484e8] at 0x547b1; msg 7 = capture/
## enter, msg 6 = leave), and the setter family offsets in the tFLEETMAP
## assignment were transposed: 0x33458 writes +0x8fa (the ROW PAINTER slot —
## the FLEET install at 0x51d86 installs the row PAINTER 0x50d10, not a click
## callback), 0x33460 writes +0x8f6 (row-width callback, single zero writer
## 0x32620), 0x33468 writes +0x8fe (row sort comparator; FLEET = 0x155c4).

## tFLEETLIST-R8 (2026-12-18) — the fleet-list scrollbar page-jump and the
## "repeat rate differs by button" reading are both DEAD (docs/re/
## _wip_tFLEETLISTR8.md F1..F10; flowmap-fleetlist.md R7/R8 corrected in
## place). (1) PAGE-JUMP: fn_0x33058's track branch 0x332ad..0x33312 posts
## NOTHING — its only call is the scrollbar painter fn_0x32af8; the drag
## latch [w+0x8e5] feeds only that painter (0x32b94..0x32bb5: latch 2 pulls
## the thumb's bottom edge to the trough midpoint, latch 3 its top edge) —
## trough-half shading, presentation only. The 0x193 self-send at 0x33178 is
## on the LEAVING pass and its arm 0x32786 is repeat teardown. Do not port a
## page-jump. (2) RATE-BY-BUTTON: the `cmp eax,5 / mov ebx,2` at
## 0x3342f..0x33434 is the ebx ARGUMENT TO fn_0x5669c (0x3344a, the msg-0x193
## input-change subscription: ebx -> [entry+0x4614], pump fn_0x56798 tests it
## at 0x56826 against the button-change flags) — it selects WHICH RELEASE
## CANCELS, not the rate; both button paths push the same period 0x1e
## (0x333f2/0x3340f). The real law is the per-fire RAMP max(floor(2p/3)-1,0)
## (0x327ca..0x327f5) with the pump re-arming by ADDING the current period
## (0x5663b): 30,19,11,6,3,1,0,0… ticks, period 0 firing every pass (0x5666c
## `jb skip` never taken). (3) ARROW HIT BOXES: the glyphs at x 606..635 are
## painter decoration (fn_0x32af8 shapes 0x96/0x98 at 0x32b86/0x32bb5); the
## press road splits the gutter at x >= [w+0x10]-[w+0xbf] = 604 (0x3333e)
## and the trough midpoint y 259 (0x333c1..0x333da) — a pixel-read of the
## glyph bands is NOT a hit map.

## tFLEETLIST-R9 (2026-12-18) — "A KEY POSTS 0x191/0x192 TO THE FLEET PAGER"
## IS DEAD (docs/re/_wip_tFLEETLISTR9.md F1..F4; flowmap R10 rewritten). The
## full immediate census over code [0x14bb0,0x82bb0) (scripts/
## tFLEETLISTR9_keys.py, 140,149 insns, linear sweep per flowmap F0) shows the
## ONLY posters of msg 0x191/0x192 are the mouse gutter self-sends 0x333de/
## 0x333fb; every other 0x191/0x192 immediate is a stack-frame or struct
## offset (add eax,0x192 at 0x25bb8/0x2627a/0x26670 etc.). The key road ends
## in the MSG-3 broadcast (fn_0x53d46 0x54976, ebx=scancode ecx=char) after
## the game key dispatcher fn_0x54d18 declines the scancode, and BOTH the
## STATSHIPLST handler (0x328da -> 0x3292b -> fn_0x336b4 -> 0x30fa9 ret) and
## FLEETWND (fn_0x51cc4 -> fn_0x336b4) DROP msg 3 — no scancode compare
## exists on either path. Do not port a keyboard fleet scroll and do not
## re-hunt a key->pager translator; the vendor has none. (Residue, different
## surface: whether ANY OTHER window consumes msg 3.) Also dead: "the key
## road arms the hold-repeat timer" — fn_0x56374's pager arms are 0x333f2/
## 0x3340f (mouse only); key repeat is BIOS typematic (INT 16h).

# tP10-SYSROW-DCLICK-A AMENDMENTS (binding, 2026-12-25; evidence
# docs/re/_wip_tP10SYSROW.md F0-F12, instruments scripts/tP10SYSROW2_lin.py +
# tP10SYSROW2_xref.py + tP10SYSROW2_dispx.py, save 49.sav runtime bytes).
## (1) THE SYSTEM-VIEW PLANET LIST IS STATPLANLST, NOT BatListWnd. BINDING for
##     every future planet-row question. windows.txt:1034 STATPLANLST TYPE 10
##     PARENT STATUSWND STATE `1 10`; the BatControlWnd/BatListWnd/BatModeWnd
##     family is STATE `1 16` = the BATTLE MAP (t332 clause (2): never active in
##     captured campaign play). Any chain reasoned from BatControlWnd fn 0x156d4
##     is the battle-map item list, NOT the strategic planet list. The handler
##     that matters is STATUSWND's fn 0x51834 (class table 0x247fc0), and
##     STATPLANLST/STATSHIPLST/PLANLIST/BatListWnd ALL share class table 0x247c70
##     (msg slot fn 0x32664) — they differ only by parent slot.
## (2) REFUTED (register error, not a re-run of a dead battery): t321 clause (2)
##     "MSG-0x50 HAS NO SENDER OUTSIDE fn 0x1aef8 — whole-image `mov edx,0x50`
##     census = 3 sites". fn 0x56ca4 takes the MESSAGE ID IN EBX (0x56ca8
##     `mov edi,ebx`), the param in ECX/stack, and EDX carries ONLY the target
##     slot id — so an edx-form census cannot see a post at all. Correct-register
##     census (mov ebx,0x50/0x51 over 0x14bb0..0x82bb0) = 9 sites, of which
##     0x16147/0x161b8/0x51a9a/0x51ad1/0x5200f are window posts. The t306..t322
##     conclusion "DAT_43504/0x43508 publication is reachable ONLY via batcon
##     msg-0x1c01 legs" is VOID: 0x51ac9 writes DAT_43504 and 0x51a89 writes
##     DAT_43508 from STATUSWND's msg-0x1c01 arm, in campaign play.
## (3) t339 clause (3) ("window records are NOT in the save image AT ALL") is
##     SCOPE-LIMITED to the t299-leg corpus. In playcap/save/*.sav the records
##     ARE resident (magic 0x12345678 at rec+0, name at rec+0x20, slot id at
##     rec+0x41, CLASS TABLE POINTER at rec+0xa7 read with NO bias). Do not
##     re-claim "records absent" for a playcap save, and do not re-derive the
##     rec+0xa7 law.
## (4) DEAD (static, both pointer biases): "find who calls fn 0x55df1 / 0x56e10
##     / 0x56fdb / 0x56ad4 / 0x56ca4 by scanning for their address". ZERO E8/E9
##     callers in 0x14bb0..0x82bb0 AND in 0x1000..0x14bb0, and ZERO address-taken
##     occurrences anywhere in the save blob — checked under guest = P0+addr AND
##     guest = P0+addr+H (the second is the wrong bias for a code pointer; the
##     first is right, and F4's earlier +H claim applies to jump-table BLOB
##     indices only, not to entry values). The consumer is reachable only from
##     the sub-0x14bb0 main loop or a vtable: instrument it LIVE.
## (5) DEAD: "the planet-row action is a DOUBLE-CLICK". No tick/timer compare
##     exists in fn 0x32664, fn 0x33320, fn 0x51834 or arm 0x51a67. The vendor's
##     two outcomes come from the split `cmp dword [DS 0x484ec], 0x96` at
##     0x51a78. Do not port a click-count or a double-click interval here.
## (6) UNVERIFIED, DO NOT PORT AS FACT: that [DS 0x484ec] is the live mouse X.
##     It reads (320,240) — the screen resolution constant — in 20/20 playcap
##     saves; its writers (0x2a786/0x2a78f plus 0x59ac4/0x59ad0) do store an
##     (x,y) pair with a same-position counter at DS+0x484e8, and the same 150
##     is the half-width split the layout code at 0x505cd uses, so it is a
##     position that these captures froze. Read it AT A BREAKPOINT before
##     asserting a mouse-X rule.
## (2026-12-29 tP20-PASSAUTO) DEAD: "the msg-7 day-advance PREDICATE fn 0x24dd0
## is an all-planet-jobs-drained gate, so the port's click->advance needs a
## jobs-pending gate". tP19h's F8 step-4 paraphrase was wrong. fn 0x24dd0
## (docs/re/_wip_tP20PASSAUTO.md F1/F7, read whole 0x24dd0..0x24f21) is a
## WAR-ENCOUNTER NOTICE SWEEP over the STAR records (count word DS+0x16145 ==
## star count 50/50): it clears bit0 of the DS+0x48304 mark array, marks one
## unmarked star per pass (0x24e84), and returns nonzero ONLY when a star's
## presence byte +0x15 holds the actor's bit AND a race at diplo state 2 (war)
## with the actor (fn 0x439f4 war mask), and an object there (fn 0x22304) owned
## by the actor or that hostile has dword +0x88 > 0; the repost edx=0x13 is a
## NOTICE CODE into the ring-B notice queue (fn 0x55a60), popped one per pump
## pass into EVENTWIN. There is no job queue anywhere in it. Do not add a
## "pending jobs" gate to the port's advanceOnce(); in the corpus the war mask
## is 0 in 20/20 saves so the predicate returns 0 and the plain advance is
## already faithful.
## (2026-12-29 tP20-PASSAUTO) DEAD: "the day>=5000 reset branch in fn 0x24f24
## is scenario state that needs porting". Its guard DS+0x10ba4 has exactly ONE
## writer in the whole code span — 0x2132b, a startup file-exists probe on the
## string 'flash.pop' (call 0x77ece at 0x21322, corn.cpp block at DS+0x937) —
## and 0 in 20/20 saves (its sibling 0x10ba0, the 'nougat.lf' flag, is -1 in
## 20/20). Debug flag, not scenario state: the day only ever takes the inc
## path 0x252cd/0x252d7. Do not port the >=5000 reset.
## (2026-12-29 tP20-PASSAUTO) DEAD: reading save DATA at mem[DS+off]. Data
## reads need mem[DS+H+off] (H = the save-header offset the pointer law
## already derives) — an H-less read of DS+0x12e10 reads 0 and looks like
## "state absent", which nearly produced a false "the day counter is zero in
## every save" claim this iteration. tNOTATION-1 covers code bytes; this is the
## same trap on the DATA side.
