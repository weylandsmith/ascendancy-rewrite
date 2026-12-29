# STATE — machine-readable working memory for the closeout loop (v2)
# A fresh session must be able to resume from THIS file alone.
# Patch discipline: ONE patch per region, read_file verify after. t347
# specifics: the patch tool DROPS the trailing newline of old_string when
# old_string ends with one — never end old_string at a bare newline; for
# multi-line insertions use execute_code's patch() with explicit \n.
# HISTORY (ROTATED 2026-12-07): every LANDED block older than the 10 most
# recent lives in docs/LANDED-ARCHIVE.md (append-only, newest-first, verbatim —
# rotate with scripts/rotate_landed.py --keep 10, verify with
# scripts/verify_rotation.py; gate FAILS if this file exceeds 250 KB so it
# cannot silently re-grow). Earlier archives: every LANDED block t1..t292, the
# full per-iteration narrative, and the pre-slim copy of this file live in
# archive/state-v2-full/2026-11-03/STATE.md (md5 a2faccfb648418045b2647be66364f10);
# v1: archive/ralph-v1/STATE.md. A LANDED block is written once per iteration and
# is working memory only AFTER its task closes — the durable laws were distilled
# into docs/re/*.md at landing time, which is why the archive copy costs nothing.
# USER-FACING asks live in docs/DECISIONS.md (read it; do not answer FOR the user).

phase: P7-closeout
milestone: 6  # keep 6: gate.sh keys build/test/boot stages off milestone >= 3; lowering it silently guts the gate
updated: 2026-12-29T13:05
policy: strict-close  # FINAL-DEFAULT never closes an OQ; only cited measurement does (docs/GOAL.txt)
## LEDGER (statuses mirror docs/OPEN-QUESTIONS.md — that file is the record;
## this is the fast index. RE-DERIVE via scripts/ledger_index_check.py, never
## hand-edit; gate 3t runs both audits every gate.)
ledger:
  closed:
    - "OQ-021 end-ctrl threshold CLOSED 2026-11-03 t292 (evidence: grep this id in docs/OPEN-QUESTIONS.md)"
    - "OQ-027 intro TUNEID index base per-button (evidence: grep this id in docs/OPEN-QUESTIONS.md)"
    - "OQ-026 visibility layer CLOSED 2026-10-29 t195 (evidence: grep this id in docs/OPEN-QUESTIONS.md)"
    - "OQ-001 cob offsets N not N (evidence: grep this id in docs/OPEN-QUESTIONS.md)"
    - "OQ-002 FLIC codec both vendor videos (evidence: grep this id in docs/OPEN-QUESTIONS.md)"
    - "OQ-023 relation-state enum semantics CLOSED 2026-10-29 (evidence: grep this id in docs/OPEN-QUESTIONS.md)"
    - "OQ-022 music span-vs-check contradiction CLOSED 2026-10-07 (evidence: grep this id in docs/OPEN-QUESTIONS.md)"
    - "OQ-024 planet GOVERNOR assignment law CLOSED (evidence: grep this id in docs/OPEN-QUESTIONS.md)"
    - "OQ-007 text encodings CP437 (evidence: grep this id in docs/OPEN-QUESTIONS.md)"
    - "OQ-008 loader model usable for control (evidence: grep this id in docs/OPEN-QUESTIONS.md)"
    - "OQ-009 AI data side 21 raceNN (evidence: grep this id in docs/OPEN-QUESTIONS.md)"
    - "OQ-011 POINTER LAW runtime u32 P0 (evidence: grep this id in docs/OPEN-QUESTIONS.md)"
    - "OQ-017 vendor fnt codec wired into (evidence: grep this id in docs/OPEN-QUESTIONS.md)"
    - "OQ-013 RESTREE LIVE TABLE LAW in (evidence: grep this id in docs/OPEN-QUESTIONS.md)"
    - "OQ-014 PLANITEM LAWS loader FUN 00037fc0 (evidence: grep this id in docs/OPEN-QUESTIONS.md)"
    - "OQ-004 TABLE LOADING COB GRAMMAR pool-relative (evidence: grep this id in docs/OPEN-QUESTIONS.md)"
    - "OQ-018 soundfx txt header pairs VOC (evidence: grep this id in docs/OPEN-QUESTIONS.md)"
    - "OQ-010 combat application law CLOSED t89 (evidence: grep this id in docs/OPEN-QUESTIONS.md)"
    - "OQ-006 headerless sample rate CLOSED 2026-10-07 (evidence: grep this id in docs/OPEN-QUESTIONS.md)"
    - "OQ-012 mapgen CLOSED t78 a size (evidence: grep this id in docs/OPEN-QUESTIONS.md)"
    - "OQ-015 DA template selection order full (evidence: grep this id in docs/OPEN-QUESTIONS.md)"
    - "OQ-020 ability charge days CLOSED t100 (evidence: grep this id in docs/OPEN-QUESTIONS.md)"
    - "OQ-025 mapgen non-default-density POSITION law CLOSED (evidence: grep this id in docs/OPEN-QUESTIONS.md)"
    - "OQ-003 gam packed-entropy residue CLOSED t181 (evidence: grep this id in docs/OPEN-QUESTIONS.md)"
    - "OQ-005 shp pixel codec CLOSED 2026-11-09 (evidence: grep this id in docs/OPEN-QUESTIONS.md)"
  open:
    - "OQ-016 campaign per-turn constants — scope NARROWED t29: income,
      growth, cadence, build order, AI SELECTOR LAW (S9) and POP-CAP SEED LAW
      (S10) closed (income-law.md S6..S10). STILL OPEN: per-cell
      terrain/nuke wiring, home-placement verification, +2 residual minutiae
      (0.4% samples). (scenario-template preset source CLOSED t294 — file
      table planitem.txt, income-law t294 block) (t326 preflight census
      2026-11-07: known-tech mask field LOCATED ds:0x7478e+0x4b*i; Phase
      Bomb tech ALREADY owned by races 0+2; launch-msg post hunt narrowed to
      the fn(0x17c54)/fn(0x16147) walk — income-law.md S-T326.)"
    - "OQ-019 ship design model (hull+gizmo inventory, cost hack, Orbital
      Docks); per-ship combat application = OQ-010 aggregate caveats S2i"

## WHAT IS IN HAND (tools + laws — start here, not from scratch)
Full pre-slim text + all measurement provenance: archive copy above + docs/re/.
- DEBUGGER LIVE: master-built dosbox-x with C_DEBUG+C_HEAVY_DEBUG (BPLM/BPPM/
  RUNWATCH/mcp_server verified in binary; source work/r1/dbx-build/dosbox-x-master,
  autotools env work/r1/localprefix/autotools.env.sh). Operating rules + build
  recipe: docs/re/dosbox-debugger.md. It CLOSED OQ-021 (t290/t292). NEVER
  replaces /usr/bin/dosbox-x; scratch sessions only.
- POINTER LAW (OQ-011 CLOSED): runtime_u32 = P0 + payload_file_offset; P0 = B - H;
  guest linear == physical. Save-ZIP member index for Ghidra address X of
  runtime data = B + 0x82BB0 + X; member byte -> physical = member - 0x88.
  H=136 for dfsg 2025.02.01 (re-derive per build). OFF-BY-H DISCIPLINE (t286b):
  anything found BY A MEMBER SCAN is a member index — convert before BPLM or any
  linear consumer. B via scripts/r1_sav_scan.py, NEVER hard-coded. POINTER-VALUE
  LAW (t298, ships.md S26 c.1, BINDING): u32 values STORED in RAM are guest-
  PHYSICAL — read the target at member index value+0x88; scan patterns must be
  (member-0x88), never the member value (t297-B false zero-refuted by this).
- V LAW (OQ-021 CLOSED): V = DAT_000482fb controlled-systems count, producer
  FUN_00024274 replayable via scripts/r284_vreplay.py [dir...]; victory
  comparator V >= floor(2T/3)+1 (FUN_00024a34; docs/re/score.md S18-S20).
- CAPTURE: scripts/r1_savestate.sh + r1_deepcapture.sh + r1_playcap_vnc.sh
  (production session, TL default 172800) + r1_playcap_watch.py (ring writer) +
  r1_game_health.py (self-heal) + r1_t261_drive.py (drive class, t289/t285 laws
  implemented) + r287_title_nav/r287_vncinput (title recovery) + r290_poke_session.py
  (debugger poke skeleton) + r1_wp_session.py (watchpoint sessions).
- TURN COUNTER u16 guest-phys 0x254e10; day == turn (t249b). STAR TABLE stride 96
  name-anchored (battery r1_star_table.py, gate 3s); planet records NAME+0x33 ==
  owner race, star+0x14&0x7f == OR(1<<owner) (t248), star+0x5a = colonized count;
  PLANETALLOC header = screen-open snapshot u16[list+0x8c7] (t249) — ring
  planets_mine counts STARS, header counts PLANETS (t247 law: 102 = 100 sole + 2
  co-owned). Full tables: docs/re/r1-savestate.md + docs/re/selfplay.md.
- RESTORED IMAGE for Ghidra: work/ascend_restored.bin (r1_restore_sites.py);
  ghp5 1,144 functions (work/functions_full.tsv); module attribution
  scripts/attribution_scan.py + gate 3r. Static trust boundary: rel32 edges +
  rewritten-site immediates ONLY; t212/t213 verdict: offline static EXHAUSTED.
- Gate: bash scripts/gate.sh is the single verification command (~2-3 min); R1
  attempts are NEVER gate stages. Ledger: python3 scripts/ledger_audit.py AND
  scripts/ledger_index_check.py must print OK (both in gate 3t).
## NEXT ACTION (exactly one)
NEXT tALTCHORD-F-PORT (ACCEPT '-' AND '=' WITH ALT HELD ON THE THREE PUMP-SPEED
SCREENS -- the measurement is DONE, this is the code half, ~10-15 probes).
ORDERING: it is the only open row that needs NEITHER a capture (playcap FROZEN
at turn 1086) NOR a user witness (PLAYTEST-13 STILL UNANSWERED -- grep
docs/DECISIONS.md for "P13 " returned ZERO lines as of 2026-12-29
tALTCHORDG-PORT) NOR the per-ship power/moves/aim model (OQ-PANECTRL / OQ-019
family). Everything else open is capture-only, user-gated, or an architectural
seam. tALTCHORDG-PORT shipped the Alt-G screenshot key this iteration, so this
is the next-cheapest measured-and-unported chord delta.
THE LAW (re-verified THIS iteration from save 51.sav runtime bytes with
scripts/tALTCHORDX_dis.py, PAYLOAD notation; sc 0x0c = '-' and 0x0d = '='):
  0x54d18 dispatcher: `cmp ax,0x20 / jb 0x2143ff`  -> 0x54faf  (0xc/0xd < 0x20)
  0x54faf: `cmp ax,0x12 / jb 0x214441`             -> 0x54ff1  (0xc/0xd < 0x12)
  0x54ff1: `cmp ax,1 / jb 0x2142fd / jbe 0x2142e6` -> neither fires for 0xc or
           0xd; `cmp ax,0x11 / je 0x214242` -> no; FALLS THROUGH to
  0x5500b: `mov eax,0xffffffff; ret` = UNCLAIMED (the 13-arm ALT table has no
           '-' or '=' arm, so the chord is NOT claimed).
  Back at Gate B, 0x54956 `cmp eax,-1 / jne 0x213dcb` does NOT jump on -1, so
  control falls through to the msg-3 broadcast at 0x5495b (edx=3, ecx=scancode)
  -- Alt+'-' and Alt+'=' take the SAME road as the bare keys and reach the
  pump-scale arms. THE VENDOR SCALES THE PUMP WITH ALT HELD.
THE PORT IS STRICTER (that is the whole fix): ui.cpp:1928 and ui.cpp:1930 (the
research screen's finer/coarser arms, tRESWINKEY-1) and ui.cpp:1964 (the map /
system-view pump-scale arm, tCOSPUMPSCALE-1) each require
`!(ev.key.keysym.mod & KMOD_ALT)`, so Alt+'-' does NOTHING there while the
vendor scales all three pumps off the SAME global (ds:0x9f108; HI 10.0 /
MULT_UP 1.25 / LO 0.1 / MULT_DOWN 0.8, guards evaluated BEFORE the multiply --
scripts/tCOSPUMPSCALE_f4.py, 40/40 saves unanimous).
DO:
(1) DROP the `!KMOD_ALT` condition at those THREE sites only. Do NOT touch the
    ALT-letter chain at ui.cpp:1989 -- the letters are the separate CLAIMED
    table; '-'/'=' are not in it, which is exactly what 0x5500b proves.
(2) PIN THE GATE, not the arithmetic (pumpScaleStep is already the shared law
    helper): follow the source-pin pattern of
    tests/test_altchordx_taltchordx.cpp (it greps the arm out of ui.cpp) and
    assert no `!KMOD_ALT` guard remains on the '-'/'=' arms, so a future
    tidy-up that re-adds it dies. Name the pin tALTCHORD-F.
(3) ONE CHANGELOG.md line under `## YYYY-MM-DD` in PLAYER terms ("the pump-speed
    keys work with Alt held too, like the original"). Cite this row and
    docs/re/_wip_tALTCHORDG.md in the commit BODY; the subject stays plain
    English.
(4) WITNESS if cheap: scripts/tALTCHORDG_witness.sh is the working
    Xvfb+xsend skeleton from this iteration (RESUME click 318,335, then
    `xsend "Ascendancy" keyalt g`); `keyalt minus` / `keyalt equals` are the
    same channel, and the port already prints
    "ui pump scale finer|coarser <value>", so the witness is a grep.
DO NOT: re-derive the ALT table, Gate B, or the 13-arm set (CLOSED,
OQ-ALTCHORD); re-derive the pump constants (CLOSED, tCOSPUMPSCALE-1); touch the
research scroll-to-top/bottom keys (Kp7/Kp9/Kp1/Kp3, a DIFFERENT arm of the same
tree); start a capture; re-run the Alt-N reader census (leg (b), found NO
reader).
NOTATION TRAPS: (i) printed addresses are PAYLOAD in scripts/tALTCHORDX_dis.py
and RUNTIME in older docs (runtime 0x2142b9 == payload 0x54e69); (ii) a DS data
immediate reads at member index `imm + H`, NOT `imm - P0 + H` (self-test:
DS+0x1ca1 must read `abres%02d` -- scripts/tALTCHORDG_PORT_probe.py runs that
self-test on every run); (iii) a naive byte-grep for a displacement finds
PHANTOMS, and the capstone binding here aliases op.mem.disp onto the imm union
slot, so `op.type==2 and op.mem.disp==X` silently drops every REAL memory hit --
use scripts/tALTCHORDG_disp.py, which prints every decode carrying the disp with
its role and its start address (tALTCHORD-G F10, cost that iteration two false
"no readers").
NOTE FOR ANY UI RUN: `--intro 0` HANGS before the title screen on this machine
(pre-existing, unrelated to audio; tALTCHORD-M F11) -- use the default intro.

FLAT QUEUE (one row each; superseded text deleted — git history is the archive):
- PLAYTEST-13 ANSWER PICKUP: grep docs/DECISIONS.md for "P13 " lines (page
  scripts/tP13_ruling_page.py, live 2026-12-26; Question 6 OTHER^ITEMS LIST
  ADDED 2026-12-28; STILL UNANSWERED as of 2026-12-29 tALTCHORD-G — grep
  returned ZERO P13 lines). Any "no" on P13 select/attack/orders -> that leg
  becomes the next measure task WITH the user's witness attached.
- OQ-ALTCHORD legs still open and NOT closable statically: (b) Alt-N effect
  (persisted as ascend.cfg dword 0, whole-image census found NO reader — do NOT
  re-run it), (e) RETURN/SPACE next-turn (USER call: removing a shipped
  convenience key is the user's, and the vendor's map-screen next-turn is the
  NEXTTURN BUTTON per flowmap-keyboard F2).
- tALTCHORD-M RESIDUE (named, not ported): ascend.cfg dword 2 (core+0x24dac,
  float 1.0) has NO cited reader — the port round-trips dwords 0 and 2 verbatim
  rather than inventing semantics; and the port's unmute lets the music cycle
  pick a NEW tune, whereas the vendor's stop fn 0x4f9bc does NOT clear its
  last-tune word (a named delta, documented at the call site).
- OQ-PANECTRL REMAINING LEG: NAMED ARCHITECTURAL SEAM, NOT closable by static
  measurement (tP20B-PASSPUMP): the vendor's Pass runs a VALIDATE-ONLY per-race
  order round (kick edx=0; the commit at 0x4a2d4 is gated on edx==1, which only
  the DAY-ADVANCE sweep 0x25560/0x25570 passes), so Pass moves no ship and the
  port's ShipInTransit (campaign.h:236) has no power/moves/aim word to model it
  — same family as OQ-019. Repeat and OtherItems are SHIPPED.
- tP19f RESIDUE (named, not ported): face jumptable 0x1f1744 has EIGHT arms and
  flags 1/3 (enabled with bit2 CLEAR) remain UNWITNESSED — 140/140 saves carry 5
  or 0; also unwitnessed any FILTERED state (COSMOSWnd mask +0xd8 is 0xff in
  140/140 saves) and the vendor-side MAP effect of a filter click.
- tP19f flow-map rows R4/R5 UNKNOWN (docs/re/flowmap-racecontrols.md): the
  strip's CHILD message 9 (fn 0x32048's sole caller 0x32224 sends 0x56ca4 when
  bit2 becomes SET — receiver and effect unread) and the right-click leg.
- tP19e-CORNERGLYPH MECHANISM (NAMED NOT PORTED): the vendor's corner effect is a
  corner-anchored CURSOR SHAPE (0x5479d -> fn_0x5a1e4 -> fn_0x30a60 selects
  mouse.shp shape corner_index+4 = k4..k7), not the painted overlay the port
  uses; PAINT TRIGGER UNKNOWN, do not re-shape exitpopup.{h,cpp} until measured.
- tP19g RESIDUE (named, not ported): NEXTTURNCONT has a press/face word (ids 4/5
  rect-checked arm 0x31781 does `not dword [esi+0xab]` + repaint via its own
  paint virtual 0x1f0e7c) and NEXTTURN has NO such arm (its ids 4/5 path 0x30e0e
  only forwards +0x45/+0x47/+0x4b) — the two round buttons are NOT a matched pair
  on hover, so the port's single shared hover model is a named delta (unported,
  no pixel witness). Also named: NEXTTURN's arm 0x30f55 (msg<7) repaints the
  whole COSMOSWnd via [0x2e10f8] with edx=7 while its 64x30 rect is 474,52-548,82.
- tP10-OTHERITEMS RESIDUAL: per-planet-owner model gap (F9/F11: a foreign colony
  inside a PLAYER star is unrepresentable). Live only if the user's witness shows
  a row-content mismatch.
- tP10-SHIPL6-TARGETS remaining named seams (docs/re/_wip_tP10SHIPL6TARGETS.md
  PORT section): power-afford gate (ShipInTransit has no power word — same seam as
  requestAttack (b); also blocks the gizmo power spend 0x4cbe3); [ship+0x9c]
  bit-4 budget doubler; design[+0x3a] name-vs-gizmos.txt mapping.
- tP10-SHIPCMD-L2 named seams (paint pass): child show/hide msg 0x53 via
  0x56ca4@0x15f6d; slot ACTIVE/charges dword (OQ-019); ship header rect pixel
  witness.
- tP10-SHIPCMD-L4 named residues (witness pass): march STEP RATE (vendor
  queue-consumer math undecoded); [win+0x1d22] plane-base reading (labelled
  inference F12); ghost-clip sort slot.
- tP15 F18(e) STILL UNMEASURED: the ABANDON button (BatModeWnd TYPE 31,
  SHAPEFRAME 8, never hovered in any corpus). F18(a) CLOSED by tP18+tP19d/e/f;
  F18(b) NEXTTURN/NEXTTURNCONT trigger CLOSED by tP19g, hover delta named;
  F18(c)/(d) closed by tP16/tP17 and flowmap-fleetlist R1.
- tP10-SYSVIEW(b) DEFERRED (cosmetic): a planet occludes a lane in front of it.
- tQ11-YAWRATE (DEFERRED — capture-only; recipe docs/re/_wip_tQ11YAWTRIG.md F8;
  rig scripts/tQ11NEB4_rig.py).
- tP10-SHIPORDER ISSUE-leg seam F5.2 (REFUTED-BY-CAPTURE for a live witness;
  waits on playtest acceptance).
- OPEN ledger rows OQ-SHIPLISTALIGN label-column arithmetic; OQ-016, OQ-019.


GUARDRAILS: RE tools run under /home/hrethric/tools/revenv/bin/python (capstone
lives there, not in the project .venv; the execute_code sandbox has NO
capstone). Derive H per save from the BDA scan and P0 from the window-class
vtable anchor (DS 0x5af0 entry0 == P0 + 0x2b3cc, entry1 == P0 + 0x30d08
selftest) — never hard-code. Do NOT mount the pristine game dir; scratch copies
only. No new affordances without a TRIGGER (D46). Ghidra headless is up on
127.0.0.1:8089. NOTATION LAW (docs/BLOCKED.md pitfall tNOTATION-1): never read
a data immediate out of work/ascend_restored.bin — decode from the SAVE's
runtime code bytes with scripts/tNOTATION1_field.py / tNOTATION1_writes.py /
tNOTATION1_sitetab.py (tP9MUSICCYCLE-PORT adds scripts/tP9MUSICPORT_decode.py
as the canonical pattern: BDA H + vtable-anchor P0 + capstone over the runtime
span). NEW NOTATION TRAP (tQ11-YAWTRIG, ships.md S78(5)): a ctor store
[w+0xa7]=0x5c40 is a CLASS INDEX into the DS class table, not a file-offset
vtable — read live vtables from save runtime bytes (scripts/tQ11YAWTRIG_vtbl.py).
DEBUGGER LAW (docs/re/_wip_tP9MUSICCYCLE3.md F7): at a code-BP fire, READ
REGISTERS WHILE STOPPED (cold-leg protocol); the r299 hot-leg resume_and_rearm
chain races the CPU and banks live-EIP garbage.

CLOSED — DO NOT RE-RUN (flat index; detail lives in the named docs/re file
and the ledger row, git history holds the old prose): tP19-CORNERPROBE
(THE "Exit <ESC>" CORNER PROBE EXTENT IS 1 PIXEL, NOT 24 — CLOSED 2026-12-28,
docs/re/_wip_tP19CORNERPROBE.md F1..F5: the vendor's corner index [core+0x24da8]
is computed at fn_0x54650 0x5473b..0x54783 by EXACT-PIXEL EQUALITY (test X,0 /
cmp X,0x27f / test Y,0 / cmp Y,0x1df — no subtraction, no threshold immediate)
so it is nonzero at EXACTLY (0,0)/(639,0)/(0,479)/(639,479) = 0/1/2/3; live
13/13 probes with all three guards clean (scripts/tP19_corner_index_live.py
reads [core+0x24da8] out of the ring autosave after parking the pointer, MOTION
ONLY); port kCornerProbePx 24 -> 1, pin exitpopup_corner_t419, mutation 7
failures at 24; do NOT re-measure the extent. The EFFECT is a cursor SHAPE
(mouse.shp k4..k7 via 0x5479d -> fn_0x5a1e4 -> fn_0x30a60), NOT a painted
overlay, and its PAINT TRIGGER is D46-BLOCKED (queued tP19e); the 24 px default
was what swallowed race slot 7, so tP18 F11 is CLOSED with this);
tP18-HOTFACE-RACECONTROLS
(RACE-CONTROL STRIP HOVER CLOSED 2026-12-28, docs/re/_wip_tP18RACECTRL.md
F0..F11: the seven RACEnCONTROL slots (windows.txt ln429-435, TYPE 3, strip
474,442-632,472) DO have a hover face and it is NOT the 242->150 fill — it is
the t425b face family's +3 member (base 20+5i, +3 = 23/28/33/38/43/48/53),
measured live: a VISIBLE slot's 17x17 rect swaps its +2 dominant index to its
+3 dominant (idx16 (0,85,40) -> idx18 (0,142,69); idx20->22; idx40->42;
idx24->26) on 191 face px, hue preserved, +31 lum, leave-clears; FILTERED slots
(+4 grey) have NO hover face (only the 48 px arrow overlay moved) so the
predicate is visible && in-rect; n242==n150==n202==0 in every slot frame so the
tP14/tP15/tP16 fill law does NOT apply (tP15 F18(a) TYPE-3 prediction
confirmed); port = mapchrome.h raceSlotFace(i,visible,hot) + ui.cpp:5703ff
pointer-at-paint-time, pins test_racehothover_tp18racectrl.cpp P0-P3, mutations
A/B each killed with 7 failures, suite 1196/0, port witness
scripts/tP18RACECTRL_pwitness.py one-hot-per-frame; the tasking's
"y=50..290 above Intelligence" geometry was WRONG (those are the RACE_1..7 RAIL
rows ln725-826 TYPE 6) — the strip is at the sidebar BOTTOM and is on the map
screen, so this needed ZERO clicks. Three NEW named seams stay open: the
idx103->race-bright-tone blit remap (F8.2), the 19x19 white ring at each visible
slot's rect +/-1 whose producer is unmapped (F8.1, D46-blocked), and the
slot->race PERMUTATION of the windows.txt frame column (F6). tP15 F18(a) is
CLOSED by this. do NOT re-derive); tP9-RSHOVERETA
(port SHIPPED 2026-12-21, OQ-P9RSHOVERETA CLOSED: hovering any UNOWNED
research circle draws its time-to-research (vendor gate 0x488ec = the row's
OWNED bit, NOT pane==studied — 0x486ab gates only the 'Current Project:'
header), days = FUN_00047010 verbatim (rate<=0 -> static #123 "(No Progress)";
else max(1,(rem-1)/rate+1) — the vendor NEVER renders "(0 days)"), rate =
FUN_00046de0 TRUNC((RESsum+1)^0.85) over the owner's planet RES words (the
fn's eax arg is ignored; the same shape as the tRS-V2w apply law, so the rate
shown IS the per-turn add); law doc docs/re/_wip_tP9RSHOVERETA.md F1-F12,
instrument scripts/tP9RSHOVERETA_decode.py + tP9RSHOVERETA_shot.sh (the
hover-true input is xsend `warp`, NOT the legacy click form); do NOT
re-derive); tP9-MUSICCYCLE-PORT
(port SHIPPED 2026-12-21, OQ-P9MUSICCYCLE CLOSED: the cycle law is
(tick+mouseX) MOD 5 — the "/5 mod 5" phrasing in older prose is a
mis-transcription of div-ecx remainder edx (audio.md S10, _wip_tP9MUSICPORT.md,
instrument scripts/tP9MUSICPORT_decode.py); port = musicCyclePick/pumpMusicCycle
in audio.{h,cpp} + campaign pump in ui.cpp, tune table vendor-index-aligned;
do NOT re-derive the law); tP9-MUSICCYCLE-3 capture (_wip_tP9MUSICCYCLE3.md + audio.md S9 — the music re-arm trigger is the stream-EOF leg 0x4fafd (4/4 stops, [esp+0x14]=P0+0x4fb02) and the mod-5 cadence law measured 4/4 at the play edge 0x54c7c; instrument scripts/tP9M3_music_session.py; do NOT re-run the capture); t631-ADVSPD
(_wip_t631ADVSPD.md — the vendor's continuous-advance pump 0x54b79..0x54ba3
has NO pace constant (zero wait instructions in main loop 0x20fd4..0x230d8);
its rate IS the main-loop pass rate, measured 29.25 +-0.5 passes/s (azimuth
integration, dbg-tngh-20261123-130254) and 34.8 turns/s peak (save-ring burst
windows, live-timeline.jsonl); port now pumps at kContAdvanceTickMs=32 ->
live witness 31.96 turns/s vs the old 4.0; do NOT re-derive the pump);
t631-SHIPINPROG-A2 (_wip_t631SHIPINPROG.md — design screen live while
building, ship costs its design); t631-SHIPBUILD2-R3
"missing bottom button row" (_wip_t631SHIPBUILD2R3.md F1-F7 + REFUTED-ROUTES
R-SHIPBUILD-R3 — the original's design-screen bottom band has NO buttons: zero
text px guest y445-470, no windows.txt record below y430 in the STATE '1 8'
tree, zero SCHEME/DISH/CLEAR/DONE label strings anywhere under a control-tested
search; the rewrite's grey strip there was its own retired vector rect, already
removed by sub-A); t631-SYSZOOM +
t631-SYSARTFLICKER half-2 (_wip_tSYSZOOM.md F1-F8 — the vendor field affine is
MEASURED and ported: czm = sin(30)*0.125*zoom + cos(30)*160*Yw + zoom, screen
x = 236 + f*Xw/czm, y = 239 + f*(cos(30)*0.125*zoom - 160*Zw)/czm, world unit
160/zoom, f = 726.2952271; the affine reproduces the t338 27-row ladder 27/27
with ZERO free parameters; items project at camera height (0x1c404 forces y=0),
plane height 0.125*zoom (0x1c780/0x1e068); do NOT re-derive), tEVENTBTN
(_wip_tEVENTBTN.md), tABILS1 (_wip_tABILS1.md), t631-POPUPQUEUE
(_wip_t631popupqueue.md + the surface's flow map
docs/re/flowmap-eventpopup.md rows EP-1..EP-8 — the three-predicate pump
gate 0x54b51/0x54b64/0x54b69, one-record-per-pass, consume-before-post,
ring cap 32, the port's eventPumpOpen(), AND EP-6's Escape input edge
(tEVQ-ESCAPE 2026-12-18, _wip_tEVQESCAPE.md P1..P8 — scan code 1 -> 0x484c4
-> Gate A 0x54823 + Gate B 0x54943 ESC-exempt -> dispatcher 0x54d18 -> arm
0x54e96 -> disarm 0x54ecb -> runner 0x5526c returns [core+0x48a2]=0 = the OK
value; the port already matches, no code shipped; do NOT re-derive the gate
or the Escape edge), tSYS2LANES-10
(_wip_tSYS2LANES10.md), tSYS2LANES-9 (_wip_tSYS2LANES9.md), tSYS2LANES-8
(_wip_tSYS2LANES8.md), tSHIPYARD-4c (_wip_tSHIPYARD4c.md), tORBIT-CELL-C
(_wip_tORBITCELLC.md), tORBIT-CELL-B / tORBIT-CELL (_wip_tORBITCELL.md),
tNEBRNG-2 / tNEBRNG-1 (_wip_tNEBRNG2.md / _wip_tNEBRNG1.md), tSYS2FOCAL-1..5
(_wip_tSYS2FOCAL*.md), tSYSVIEWBANK-1 (_wip_tSYSVIEWBANK1.md), tSYS2LANES-11
(_wip_tSYS2LANES11.md), tSYS2-SHIPART (_wip_tSYS2SHIPART.md), tFLEETROW-1
(_wip_tFLEETROW1.md), tFLEETROW-2-CLIP / tFLEETROW-2-WITNESS / tFLEETROW-2-ROW2
(_wip_tFLEETROW2.md F1-F11), tROSTERREADOUT (_wip_tROSTERREADOUT.md), plus
t631-GHOSTOUTLINE (_wip_t631GHOSTOUTLINE.md F1-F5 — the
surface loop's build arm 0x3bf34/0x3bf4c..0x3c08b, the value-bit-0x2 cell-less
census, and the 0x61770 clip census; do NOT re-derive), plus
tP15-HOTFACE-MAP (_wip_tP15HOTMAP.md F13..F18 — the map-row hot well table
mapCtlWellIdx {242,80,150,202}, the t434b f10 OFF+hover witness, and the
F18 census of surfaces the law does NOT cover; do NOT re-derive), plus
every older task in docs/LANDED-ARCHIVE.md.
# docs/TASK_CONTRACT.txt step (c); guard: scripts/gate.sh size check).

---
# Finished-work history lives in docs/LANDED-ARCHIVE.md; grep it there,
# not in STATE.md. This file keeps only the 10 most recent LANDED blocks (rotation law:
# docs/TASK_CONTRACT.txt step (c); guard: scripts/gate.sh size check).

LANDED tALTCHORDG-PORT 2026-12-29 (ALT-G NOW SAVES A PICTURE OF THE SCREEN:
`scr000.gif`, THEN `scr001.gif`, IN THE SAVES DIR -- A GIF87a THE PORT WRITES IN
THE VENDOR'S OWN BYTE ORDER AND ITS OWN LZW CODE-WIDTH LAW; AND THE ROUND-TRIP
PIN CAUGHT A REAL WRITER BUG IN MY FIRST DRAFT; docs/re/_wip_tALTCHORDG.md P1-P6
on top of that file's F0-F13 measurement; OQ-ALTCHORD leg (a) CLOSED AND SHIPPED;
CHANGELOG line added; 1220 tests 0 failed; witness PASS):
THE PORT (all four pieces): rewrite/src/formats/gif.{h,cpp} gains
gifEncodeFrame/gifCubePalette/gifQuantiseArgb/gifEncodeFile beside the existing
decoder (NO new dependency -- the writer and the decoder now share the file, so
the round-trip pin is one header away); rewrite/src/ui/ui.h gains
altChordShotName/altChordShotAdvance (the name + counter LAW as data, so a pin
tests it without a renderer); rewrite/src/ui/ui.cpp gains the Alt-G arm in the
existing KMOD_ALT else-if chain (an else-if, NEVER `continue` -- this loop
re-fetches its event at its TAIL, ui.cpp:4981 `have = SDL_PollEvent(&ev)`) plus
the frame grab in the paint tail. THE GRAB SITS BEFORE SDL_RenderPresent, not
after: SDL_render.h:1691-1693 documents ReadPixels on the MAIN TARGET as
"called after rendering and before SDL_RenderPresent", and reading a
double-buffered accelerated target AFTER the swap is undefined -- the content is
the same frame either way, so the documented side of the swap is the correct
one. THE COUNTER ADVANCES ONLY ON A SUCCESSFUL WRITE (vendor: read DS+0x2b21e0
at 0x36048, `inc esi` at 0x360cd AFTER the write+close pair), so a read-only
saves dir prints "refused, counter not burned" and the NEXT press names the SAME
number -- witnessed, both presses printed scr000.gif.
THE LAW THE VENDOR OWNS AND THE TEXTBOOK DOESN'T (F13, the finding worth the
iteration): fn 0x1f5114 EMITS the prefix code (0x35d09 call 0x1f5014) BEFORE it
bumps next-code (`inc` 0x35d15, `add eax,0x102` 0x35d24, `cmp eax,edx / jle ret`
0x35d30; the limit word DS+0x2b21d6 is initialised 0x200 at 0x35d9e next to the
width 9 at 0x35d9c, and the grow path 0x1f51ca doubles it / `inc ah`), so the
code width grows AFTER the code equal to 2^width has been emitted, and the CLEAR
code 0x100 goes out AT THE CURRENT WIDTH (0x35d3b) before width/limit/counter
reset. That is the SAME law this repo's decoder pins (`next >= (1<<width)`,
gif.cpp:172, measured against the vendor's own 0opening.gif plane at t390),
because the decoder adds its table entry one code LATER in the stream. A
giflib-style "early change" ENCODER is therefore ONE CODE EARLY and desyncs this
decoder -- the obvious implementation was wrong, and the round-trip pin is what
proved it rather than argued it.
THE PIN THAT PROVES THE PIN WORKS: tests/test_gifport_taltchordg.cpp carries a
hand-written early-change encoder whose ONLY difference from the shipped writer
is that width law (sub-block packing made identical on purpose, so the test can
pass or fail for the LAW and for nothing else). Our own decoder REJECTS it:
`mutation killed: gif: LZW code beyond table`. If that mutation ever starts
passing, gifport_roundtrips_* is vacuous and must be re-examined.
THE BUG THE ROUND-TRIP CAUGHT IN THE FIRST DRAFT: the first LzwWriter checked
`block.size() == 255` AFTER draining whole bytes from the bit accumulator. A
12-bit code emits TWO bytes in one call, so a 254-byte block reached 256 and the
writer then emitted length byte 0x00 for 256 pending bytes -- which IS the
sub-block TERMINATOR, so the decoder failed "truncated LZW sub-block" on any
image big enough to reach 12-bit codes (38400 px reproduced it; a 640x480 solid
plane did NOT, so the header-only test passed while real frames were corrupt).
Fixed by checking inside the drain loop, which is the vendor's own shape (it
patches the length byte the moment the pending block hits 0x100 bytes, 0x35c02
`cmp ebx,0x100` -> `mov byte ptr [ebx],0xff`). LESSON FOR ANY WRITER IN THIS
REPO: a header-only pin is not a pin; pin the round trip through the port's own
reader AND a second independent reader.
SECOND CATCH BY A PIN: the first draft's name helper used `counter % 1000`,
which recycles scr000.gif at press 1000. The vendor pushes the RAW dword
(0x3604e `push esi`) into "scr%03d.gif", so %03d is a MINIMUM FIELD WIDTH, not a
modulus -- its 1000th press names scr1000.gif. The pin killed the modulo.
MEASUREMENT RE-RUN THIS ITERATION (scripts/tALTCHORDG_PORT_probe.py, save
51.sav, POINTER LAW member = guest-linear + H, self-test DS+0x1ca1 ==
"abres%02d" PASS): DS+0x1b88 = `47 49 46 38 37 61 00` = "GIF87a\0"; DS+0x1b8f =
`73 63 72 25 30 33 64 2e 67 69 66` = "scr%03d.gif"; predicate const 0x9a6e8 =
632552 against obj+0x2ee8 = 12776128, so the dump predicate PASSES in a live
game; the counter word = 0, so the first press names scr000.gif. The header byte
sequence itself was re-read off the code (0x35f90..0x3605e) rather than trusted
from F8: `mov word[ebp],0x280` / `0x1e0` / `byte 0x87` / `0xff` / `0`, the
768-byte GCT loop at 0x35fe3..0x3600d scaling the DAC `imul 0xff / idiv 0x3f`,
then 0x2c + left/top/size + `byte 7`, then `call 0x1f51e8` at 0x36043 (min code
size 8 at 0x35db6), then the trailer `mov byte[ebp],0x3b` at 0x3605e.
WITNESS (scripts/tALTCHORDG_witness.sh + scripts/tALTCHORDG_verify.py, RUN this
iteration, live game under Xvfb :88, RESUME click 318,335 then `xsend
"Ascendancy" keyalt g` twice): the log prints `ui alt-g shot
/tmp/taltchordg_shot/scr000.gif (written)` then `.../scr001.gif (written)`;
verify prints `scr000.gif: 640x480 37601 bytes, 104 distinct indices, 89949
non-index-0 pixels, PIL decoded OK` and the same for scr001.gif, then `VERIFY OK
(2 file(s): vendor header layout, PIL-decodable, non-blank)`; both files are
BYTE-IDENTICAL (md5 e972febf...) because the frame did not change, which is the
determinism claim; Escape still ejects to the title afterwards, so the chord
does not quit; the unwritable-dir leg printed `gif-enc: cannot open
/dev/nope_cannot_write/scr000.gif (refused, counter not burned)` TWICE with the
SAME number. The verifier decodes with PIL 12.3.0 (the same reference rasterizer
the t390 decoder pins were generated with), so the evidence is NOT purely "our
reader likes our writer" -- that closed loop was the trap and it was avoided on
purpose. RUN THE VERIFIER WITH /home/hrethric/tools/revenv/bin/python (PIL lives
there; the project .venv is an empty stub).
NAMED DELTAS, NOT FIDELITY (stated at the call site and in gif.h, and the ONLY
two places the port invents anything here): (i) PALETTE CONTENT -- the vendor's
GCT is its VGA DAC scaled `imul 0xff / idiv 0x3f` (0x35fe3..0x3600d) over a
Mode-X INDEX PLANE; the port composites truecolour ARGB8888 through SDL and has
NO index plane and NO DAC, so the frame->256-colour mapping has NO vendor basis
at all. The port uses a deterministic 6x6x6 cube (0..215, level q*51) plus a
40-step grey ramp (216..255) so flat UI fills and white ink land on exact
greys, pinned so it cannot drift silently. PIXEL EQUALITY WITH A VENDOR
scr*.gif IS UNREACHABLE AND IS CLAIMED NOWHERE -- the header bytes and the
counter law are what is pinned. (ii) FRAME SIZE -- the vendor dumps its surface,
always 640x480; the port grabs the letterboxed content rect of whatever the WM
gave the window (SDL letterbox default, applyLogicalSize), so a 1280x720 window
yields 960x720. At the size the port requests they agree exactly, and the
witness confirms 640x480.
NOT PORTED, NAMED: the obj+0x2eec clear/restore bracket the Alt-G arm carries
around its work -- its ONLY reader in the whole image is the shipgiz.cpp:162
assertion (F5/F10 exhaustive disp census), so no behaviour depends on it and the
port has no such assert.
HARNESS NOTES FOR THE NEXT SESSION: (a) the gate was green BEFORE this
iteration's docs edits (GATE_EXIT=0, /tmp/gate_taltchordg.log) and the suite is
1220 tests / 0 failed with the 6 new gifport pins; (b) scripts/
tALTCHORDG_verify.py needs the the RE venv (/home/hrethric/tools/revenv/bin/python) (PIL), not python3; (c) leg (f)
('-'/'=' ALT-gating) was promoted to NEXT ACTION and its dispatcher half was
RE-VERIFIED from live save bytes this iteration (0x54d18 -> 0x54faf -> 0x54ff1
-> 0x5500b `mov eax,0xffffffff; ret` = unclaimed -> Gate B 0x54956 does not
jump -> msg-3 broadcast at 0x5495b), so it needs NO further measurement, only
the three `!KMOD_ALT` conditions dropped at ui.cpp:1928/1930/1964 plus a
source-pin.

LANDED tALTCHORD-G 2026-12-29 (ALT-G IS THE VENDOR'S SCREENSHOT KEY — IT WRITES
`scr%03d.gif`, AND THE 0/-1 FLAG EVERY EARLIER READING BLAMED FOR IT IS ONLY AN
ASSERT SWITCH; docs/re/_wip_tALTCHORDG.md F1-F12; MEASUREMENT ONLY, NO CODE
SHIPPED; OQ-ALTCHORD leg (a) CLOSED AT MEASUREMENT):
THE ARM, END TO END (F1, payload 0x54e69 = runtime 0x2142b9, reached through the
second-level dispatcher 0x54f90 `cmp ax,0x22 / je 0x2142b9`): `lea ebx,[ecx+
0x24db0]` then THREE calls — 0x1df4d0 (payload 0x20080), 0x1f52f8 (payload
0x35ea8), 0x1dece8 (payload 0x1f898) — then the claimed epilogue (xor eax,eax,
ret), and NO PREDICATE inside the arm, exactly like Alt-M and Alt-X. The earlier
"two further callees over core+0x24db0" framing undercounted: 0x20080 IS one of
the three calls, not a precondition.
THE MIDDLE CALLEE IS THE EFFECT (F2/F6/F7/F8): fn 0x35ea8 writes a GIF FILE.
`push 0x243b8f` at 0x36059 is the template DS+0x1b8f, read byte-for-byte as
"GIF87a\0scr%03d.gif\0"; the counter at DS+0x2b21e0 is read at 0x36048 BEFORE
the write and incremented at 0x360cd AFTER it, so the FIRST press is scr000.gif
and a failed write burns no number. The byte stream is built at 0x35fb7..0x36043:
"GIF87a", u16 640, u16 480, packed 0x87, bg 0xff, reserved 0, a 768-byte GCT
built by scaling the surface palette `imul 0xff / idiv 0x3f` (the VGA DAC 0..63
-> 0..255 conversion, 0x35fe3..0x3600d), separator 0x2c, u16 0/0, u16 640/480,
packed 7, then min-code-size 8 + LZW via 0x236ba2, terminated by 0x236fb6 (which
carries `mov ah,0x42 / int 0x21`) and 0x236c16 (`mov ah,0x3e / int 0x21` = DOS
CLOSE) — the same DOS file API family the ascend.cfg save uses, so this is a
real on-disk write. PREDICATE `cmp edx,0x9a6e8 / jl skip` on the surface's
ALLOCATION SIZE; measured 0xc2f2c0 = 12,776,128 in save 51.sav, so it PASSES in
a live game. SOLE-CALLER PROOF that Alt-G is the vendor's ONLY screenshot route:
fn 0x35ea8 has exactly ONE caller in the whole code span (0x54e82, this arm) and
its GIF-header writer 0x1f51e8 has ZERO E8 callers.
THE OBJECT BASE, CLOSED WITH NO FREE PARAMETER (F12): the arm's object is the
immediate 0x2bc35c (161 `mov eax,0x2bc35c` sites, the argument the ship-gizmo
accessors 0x1f8cb/0x1f8a4 take), so `lea ebx,[ecx+0x24db0]` = 0x2e110c and the
arm's [ecx+0x27c94] / [ecx+0x27c98] land EXACTLY on ebx+0x2ee4 / ebx+0x2ee8 —
the same two fields the gizmo allocator writes at 0x1f8f7 / 0x1f927 (surface
pointer, allocation size). Measured in save 51.sav: ebx+0x2ee4 = 0x39e9b8 (heap,
above the image), ebx+0x2ee8 = 0xc2f2c0, ebx+0x2eec = 0xffffffff.
THE 0/-1 FLAG IS AN ASSERT SWITCH, NOT A BEHAVIOUR (F5/F10 — this is the finding
that unblocks the row): exhaustive census, not a sampling claim — 0x2eec >
0x7fff so NEITHER disp8 NOR disp16 can encode it (both sign-extend), therefore
every access carries the literal bytes ec 2e 00 00; a whole-code-span scan finds
EXACTLY THREE instruction starts carrying it — 0x1f898 the -1 store, 0x1fc43 the
compare, 0x20088 the 0 store — plus a PHANTOM at 0x1fc44 (the cmp re-decoded one
byte late, printing `mov eax,0x2eec`), and the DS-absolute form (0x2e5ffc) has
ZERO. The same scan on the two SENSED fields returns the profile of an
allocation-backed buffer: +0x2ee4 has 10 MEM refs (0x1f8f7 stores the allocator's
result, 0x1f8b2/0x1f870 clear it, 0x1f968/0x1fa6e test before use) and +0x2ee8
has 7 (0x1f927 stores the size, 0x1fcf5 bounds-checks against it) — which is why
reading +0x2ee4 as "the drawing surface" is evidence, not guesswork.
The single reader 0x1fc43 is `cmp dword [eax+0x2eec],0 / jne 0x1df0ad` sitting
BEFORE `mov ebx,0xa2 / mov edx,DS+0x2754 ("..\shipgiz.cpp") / xor eax,eax / call
0x1e9878` (the reporter that prints file+line when eax==0), and BOTH legs
converge on 0x1df0ad — the flag selects WHICH assertion fires and gates NO
behaviour, so there is nothing to port on that field (D46: no TRIGGER->PREDICATE
chain terminates in a state mutation there).
NEW TOOLING (reusable, both fix traps the next disasm session will hit):
scripts/tALTCHORDG_disp.py (displacement census with INSTRUCTION-BOUNDARY
checking — a naive byte-grep finds PHANTOMS because capstone happily decodes
mid-instruction bytes into a different valid instruction carrying the same
disp32; that bug cost this iteration two wrong "zero references" readings before
it was caught) and scripts/tALTCHORDG_obj.py (object-base resolution plus the
code-AND-data reference census, since vtable/jumptable targets are data
references an E8 scan cannot see).
NOT SHIPPED, AND WHY (named, specced, queued as tALTCHORD-G-PORT): the vendor
dumps its Mode-X INDEX PLANE plus the DAC-scaled GCT, while the port renders
ARGB8888 through SDL with no index plane, so a frame->256-colour quantisation is
required and the vendor supplies NO basis for one — inventing it would be the
D46 error in pixel form. The port spec (arm shape in ui.cpp's KMOD_ALT else-if
chain, the filename/counter law, the exact header bytes, the cube-palette delta
to name at the call site, and "pin the header and the counter, never the
pixels") is in _wip_tALTCHORDG.md F8/F9/F11.
DO NOT RE-DERIVE: the Alt-G arm, its object base, the assert finding, the GIF
byte layout, or the 3-reference census. Also do NOT port the obj+0x2eec
clear/restore bracket — no behaviour depends on it (F10).
LANDED tALTCHORD-X 2026-12-29 (THE LOOP-EXIT TEARDOWN IS NAMED: THE VENDOR'S
Alt-X SAVES ascend.cfg, SAVES resume.gam, AND HANDS THE PROCESS BACK TO DOS --
SO Alt-X IS NOW ON THE CAMPAIGN RAIL AS A REAL QUIT, AND Escape STAYS THE
EJECT-TO-TITLE LEG; docs/re/_wip_tALTCHORDX.md F1-F5; SHIPS CODE + 5 PINS + A
RUNTIME WITNESS; OQ-ALTCHORD legs (c) AND (d) CLOSED):
TEARDOWN CALL 1 IS A SAVE, NOT A CLOSE (F1): `0x217ef call 0x53fe8` carries
eax=0x2429ea, which is a STRING-POOL OFFSET reading "resume.gam" (member
0x242a72) -- a FILENAME, not the message id / resource id / class index the
assignment hypothesised. Whole-payload immediate census: 0x2429ea appears at
EXACTLY ONE site, this call. fn 0x53fe8 (0x53fe8..0x5417b) opens it (0x20728),
serialises the TURN COUNTER [0x254e10], the per-race arrays at 0x254c29 /
0x254c2a / 0x254fd3 (stride 0x1ee, bound [0x255b96]>>16) and the player's own
race index [0x2b658e], writes via the SAME int-21 AH=0x40 writer 0x20c48 the
ascend.cfg save uses, then closes (0x20778). Four callers (0x217ef, 0x290c8,
0x35707, 0x52b80) so 0x53fe8 is a GENERAL snapshot writer, not a quit routine:
what the teardown uniquely decides is that the write happens ON THE EXIT PATH.
TEARDOWN CALL 2 (F2): `0x217fb call 0x20778` closes the pump's own 0x418-byte
file blob (flush 0x209b0, open-state flag [+0x110] == -1, handle release
0x2a50c) -- the same generic close the ascend.cfg handles use, 30 call sites.
THE CHAIN IS COMPLETE (F3, D46 roles): TRIGGER Gate B 0x54939 (ALT held,
UPSTREAM of the whole chord tree so the chord is live on EVERY screen) ->
dispatcher 0x54d18 -> second-level dispatcher 0x54f7b `cmp ax,0x2d / je
0x214217` (sc 0x2d = 'X'; NO jcc/jmp anywhere else in the tree targets that arm,
which is why a whole-payload target scan finds nothing -- it is reached only
through the scancode-range dispatch). PREDICATE: NONE inside the arm
(`xor ecx,ecx; mov [0x24860c],ecx; ret`). CORRECTION TO THIS ITERATION'S FIRST
READING: the six arms that DO gate `[0x252ba0] == -1` (0x54d5c/0x54dd7/
0x54df2/0x54e32/0x54ef4/0x54f4f — whole-span displacement census) are the DEBUG
arms -- that word is DS+0x10ba0, the already-named
`nougat.lf` flag (0 = off in 266/277 saves) -- so the guard marks DEAD arms, not
modals, and Alt-X having no predicate matches every shipped arm (Alt-M/N/G none;
Alt-S/L only the screen predicate `[core+0x4226]>>16 != 8`). RESOLVER clearing
[0x24860c] makes the pump guard 0x217d5 FALL THROUGH to its exit tail. TERMINUS:
caller 0x7b817 -> 0x780ba -> fn-pointer table DS+0x9724/+0x9728 -> tail-jump
0x785d8 -> `mov ah,0x4c / int 0x21` @0x785eb. CENSUS (scripts/
tALTCHORDX_exitscan.py): 74 int-0x21 sites in the code span, EXACTLY ONE with a
0x4C AX/AH loader, so the pump's return IS process exit and no second route
competes with it. THEREFORE Alt-X != Escape: the ESC arm 0x54e96 calls only the
pop FUN_00057020 with no exit syscall anywhere in its chain (tESC-1), which is
why the two keys must stay observably different.
SHIPPED: campaign-rail Alt-X = PROCESS EXIT (ui.cpp KMOD_ALT chain else-if, law
helper ascend::ui::altChordExit in ui.h) -- quitCause "alt-x-quit", quit=true,
and toTitle STAYS FALSE so the process ends instead of ejecting. RUNTIME
WITNESS scripts/tALTCHORDX_witness.sh A1-A5 on the real binary under Xvfb:
Alt-X on the campaign map EXITS the process (rc=0, cause line
`ui quit cause=alt-x-quit`), prints NO "ui to title", WRITES ascend.cfg (12
bytes) on the way out, and the Escape CONTROL still ejects with the process
alive -- the two exits are observably distinct. 5 pins
tests/test_altchordx_taltchordx.cpp, suite 1214/1214, 4-mutation kill (eject-
instead-of-exit killed by 2 pins, widened predicate 27 failures, no-op chord,
dropped modal guard). test_quitcause_tPF1d census 7->8 quits / 8->9 causes.
NAMED UNPORTED DELTAS: (1) the port's ALT chain sits behind !abilityOpen where
the vendor's Alt-X arm has no predicate at all -- kept, since carving a
chord-level exception into the port's own modal model is a bigger invention than
the delta and no witness shows the vendor firing Alt-X under a modal; (2) NO
resume.gam snapshot on the port's exit -- the port has no cited writer for that
format (REFUTED-ROUTES: the vendor RESUME.GAM lacks the reference metadata;
supply-your-own slots only) and does not invent one; ascend.cfg IS written,
AudioCfgGuard covers every return including this one; (3) DOS int 21/AH=4C
becomes returning from main().
TWO NOTATION TRAPS THAT COST PROBES (F0, both now fixed in scripts/
tALTCHORDX_dis.py): (i) whether a printed address is RUNTIME or PAYLOAD depends
on whether the disassembler subtracts P0 -- tALTCHORD-M quoted RUNTIME
(0x213438 == payload 0x53fe8), so convert before quoting; (ii) A DS DATA
IMMEDIATE READS AT MEMBER INDEX `imm + H`, NOT `imm - P0 + H`; the wrong form
reads ZEROS and looks like "the string is not there", which is exactly how the
resume.gam finding was nearly missed. Two-second self-test: DS+0x1ca1 must read
`abres%02d` and DS+0x2a14 must read `%d %d`.
STILL OPEN: OQ-ALTCHORD legs (a) Alt-G effect, (b) Alt-N effect (census done, do
NOT re-run), (e) RETURN/SPACE (USER call), (f) the '-'/=' ALT-gating delta --
whose DISPATCHER half this iteration measured (sc 0x0c/0x0d are not in the
13-arm set, walk to the unclaimed exit 0x5500b `mov eax,-1`, so Gate B 0x54956
does not jump and the msg-3 broadcast at 0x5495b fires: the vendor DOES scale
the pump on Alt+'-', the port's !KMOD_ALT guard is stricter). Also banked: the
leg-(f) chain, so that row needs no further measurement.

LANDED tALTCHORD-M 2026-12-29 (ALT-M MUTES THE MUSIC AND THE SETTING NOW SURVIVES
THE RUN THROUGH ascend.cfg; THE PERSISTENCE TARGET IS NAMED, THE DIRECTION WAS
BACKWARDS IN THE LEDGER, AND THE PORT WAS DROPPING THE SETTING ON ANY MACHINE
WITH NO SOUND CARD; docs/re/_wip_tALTCHORDM.md F1..F12; SHIPS CODE + 6 PIN TESTS;
OQ-ALTCHORD leg (d) SPLIT — Alt-M half CLOSED at measurement, Alt-X half OPEN):
WHAT THE FLAG PERSISTS TO (leg (d)'s blocker, previously unnamed): NOT a
save-game member. A 12-BYTE FILE, `ascend.cfg` (string verbatim at image offset
0x860e1), three little-endian dwords, no header, no key names — dword0 ->
AUDIO_OBJ(0x78638)+0x213, dword1 -> +0x22b (the Alt-M flag, runtime 0x78863),
dword2 -> core+0x24dac. The shipped game/ascend.cfg is exactly that:
00*4 | 00*4 | 00 00 80 3f (0, 0, float 1.0).
DIRECTION WAS BACKWARDS: the ledger cited 0x597cc/0x59838 as (save, restore);
MEASURED THE OTHER WAY — 0x5979c is the LOAD (three 4-byte READS via 0x20b44 ->
0x77a03 int 21 AH=0x3f), 0x59810 is the SAVE (three WRITES via 0x20c48 ->
0x77b1b int 21 AH=0x40). Direction is proven by the TRANSFER SYSCALLS, not by
open-mode bit arithmetic (0x7777e's `and eax,0x83` mask was chased and NOT
resolved — F6 says so explicitly; do not re-derive it as if settled). Both are
the SAME fn 0x20fd4: caller 0x216c4 on its BOOT path, caller 0x217e3 on its
LOOP-EXIT path (reached when `cmp dword [0x660c],-1` at 0x217d5 stops looping —
the same word Alt-X clears at 0x54dc7). So the file is READ ONCE AT BOOT, WRITTEN
ONCE AT EXIT, NEVER on the keypress: the Alt-M arm 0x54e16 is a bare RAM
`not dword [0x78863]`. A MISSING FILE IS THE DEFAULT — the load branches AROUND
its three reads when the open fails (0x597c2 `test eax,eax / jne 0x597fa`).
SCOPE OF THE FLAG: a GLOBAL music mute, not a campaign-pump-only mute — the pump
fn 0x54650 gates BOTH of its blocks on it (pick leg 0x54bb5, service leg 0x54cd9
-> stop 0x4f9bc / start 0x4fa54) and the AUDIO_OBJ play fn 0x4f86c refuses ANY
tune at its FIRST instruction (0x4f87a `cmp [eax+0x22b],-1 / je -> ret`).
MEASURED NEGATIVE: the subtitle-script music fn 0x67b85 (the DIGITALMUSIC path)
contains NO reference to +0x22b — that path is NOT muted. The vendor ships NO
'Alt-M' TEXTITEM (windows.txt grep -ci 'alt-' == 3: Alt-L/Alt-S/Alt-X only), so
nothing draws a label for this key.
SHIPPED: Alt-M on BOTH the title screen and the campaign rail (Gate B 0x54939 is
UPSTREAM of the whole 13-arm tree, so the vendor's arm is live everywhere); the
cfg read-at-boot/write-at-exit codec; the mute gate on playTune/playTuneOnce and
on both pump blocks. 6 new pins (tests/test_altchordm_taltchordm.cpp), suite
1209/1209, gate green.
THE PORT BUG THE RUNTIME WITNESS FOUND (F11): main.cpp did `audio.reset()` when
AudioEngine::init() failed and the cfg load/save sat on the SUCCESS branch, so on
ANY machine with no sound card the setting silently never persisted — a PORT
defect, not a vendor property (the vendor's load at 0x216c4 has NO dependency on
the device being up; ascend.cfg is a settings file, not a device resource). Fix:
keep the engine alive when the device open fails (every mixer call is already
`inited_`-guarded) and hoist the load out of the success branch. WITNESS (this
machine, no sound card, xvfb + tools/xsend keyalt): absent cfg -> Alt-M -> exit
writes `00*4 ff*4 00 00 80 3f`; boot from that file logs `music=OFF` BEFORE any
keypress; Alt-M again -> exit writes dword1 back to `00*4`; a no-toggle run
writes `00*4 00*4 00 00 80 3f`. Dwords 0 and 2 round-trip verbatim.
NAMED DELTAS (not fidelity claims): the port writes <savesDir>/ascend.cfg, NOT
the vendor's CWD-relative name beside ascend.exe (the gate P0-checksums game/
bidirectionally; --saves DIR is the port's only writable location); and the
port's unmute lets the cycle pick a NEW tune whereas the vendor's stop fn
0x4f9bc does NOT clear its last-tune word.
STILL OPEN: leg (c) — but its ENTRY is now measured (F12): after the cfg save
0x20fd4 makes EXACTLY TWO calls and returns, 0x53fe8(0x9ea, edx=0) at 0x217ef and
0x20778(esp+0x418) at 0x217fb; their EFFECTS are unnamed, so the campaign-rail
Alt-X stays unported (D46: no resolver-as-trigger quit path). Legs (a) Alt-G
effect, (b) Alt-N effect (now known to be PERSISTED as cfg dword 0, still no
cited reader), (e) RETURN/SPACE (USER call), (f) the '-'/=' gating delta:
untouched. Also noted, NOT fixed: `--intro 0` hangs before the title screen on
this machine (pre-existing, unrelated to audio — F11).

LANDED tP20B-PASSPUMP 2026-12-29 (THE PASS/AUTO ROUND IS THE DAY ADVANCE'S OWN
ORDER EXECUTOR RUN IN VALIDATE-ONLY MODE BY THE BUTTON — SO Pass MOVES NO SHIP,
AND THE PORT HAS NOTHING TO PORT ONTO; docs/re/_wip_tP20PASSAUTO.md F12/F13;
NO code shipped, strict-close honest negative, OQ-PANECTRL stays OPEN):
fn 0x41260 (the order issuer, 0x41260..0x419ce read END TO END from save-runtime
bytes, 51.sav P0=0x1bf450) has EXACTLY TWO CALLERS (e8 rel32 census over the
whole code span): 0x16eb0 (the Pass/Auto pump, tP20 F8) and 0x2554f INSIDE THE
DAY ADVANCE. THE DAY WRITER fn 0x24f24 (tP19h) calls fn 0x25400 at 0x2501c and
fn 0x255a4 at 0x25023; both loop the star array [campaign+0xdb5]/count
[campaign+0x3335] and call fn 0x2547c per star, and they PARTITION on the
scratch word [star+0x5c]: driver A (0x25400) builds mask 1<<DS+0x7458e, SKIPS
stars where the LOCAL race's presence bit is set, and passes ebx=0 -> fn 0x2547c
0x254bb SKIPS the local race; driver B (0x255a4) takes exactly the stars marked
-1 by A (0x255d9) and passes ebx=-1 (0x255ed) -> the local race IS included
(0x254b7 test edx,edx jne 0x254ca). Presence is checked in BOTH paths (0x254e3).
*** SO THE DAY ADVANCE RUNS THE LOCAL PLAYER'S STANDING ORDERS TOO — it is not
an AI-only sweep, and the port's Campaign::advance()/shipOrderMarchPhase()
(campaign.cpp:3098) already models that leg. *** THE SWEEP REPEATS THE WHOLE
RACE LOOP WHILE ANY RACE COMMITTED (0x25554 or edi,eax / 0x25525 jne 0x2550c) —
ships.md T4's "repeats sweeps while any ship reports work", now seen from the
caller's side; the race-list indexing that looked off-by-one is exact (store
[esp+count*2] 0x254f8, read as the HIGH HALF of [esp+i*2-2] 0x2553a).
THE DECIDING MEASUREMENT — THE MODE FLAG: fn 0x49f28 passes edx THROUGH to the
movement leg fn 0x49f54 (captured 0x49f61 mov edi,edx), and INSIDE fn 0x49f54
0x4a2d4 `cmp edi,1; jne 0x4a342` GATES THE ENTIRE COMMIT — [ship+0x9e/0xa2/0xa6]
position, [ship+0x88] power spend (0x4a307), [ship+0x94] moves (0x4a314) and the
arrival hooks 0x49880/0x49a34 (0x4a31a flag 8). Mode 0 writes ONLY the aim
triple [ship+0x78/0x7c/0x80] (0x4a2ba..0x4a2ca). THE DAY SWEEP KICKS WITH edx=1
(0x25560 kind 3 / 0x25570 kind 2, dispatch 0x25580, else assert 0x2a438 0x8f5);
THE PASS PUMP KICKS WITH edx=0 (0x16edf / 0x16eec). SO A Pass PRESS COMMITS NO
POSITION, NO POWER SPEND, NO ARRIVAL — it is a validate-only round, exactly as
combat.md's COMMIT LAW said for the weapon paths, now derived from the movement
arithmetic too. What a Pass press DOES change is fn 0x41260's own order-state:
the act jumptable RUNTIME 0x200694 = PAYLOAD 0x41244 (a RUNTIME-linear
immediate — reading it as a payload offset yields zeros; cost 3 probes, now a
DO-NOT below) dispatching [ship+0x5d]-1: 1->0x419cf lane (target==current star
-> order consumed [ship+0x5d]=0 + fn 0x40178 re-decide for a non-local ship
0x41a45; else lane resolve -> [ship+0x62]=0/[ship+0x63]=0/[ship+0x68]=lane rec/
[ship+0x67]=2 + OUT kind 3), 2->0x41bb3 engage (owner assert 0x9a6; kind 3 ->
[ship+0x5d]=0 AND posts NOTICE 0x10 via fn 0x55a60 at 0x41c17 when
[DS+0x7e582]>>16 != 0x10), 3/4/5 + default -> 0x41ded completion ([ship+0x94]:=0,
[ship+0x88]:=0, delta folded into the budget), 6->0x41c56 point-cancel, and
7->0x41cc6 THE COLONIZE ARM (needs [ship+0x28] assert 0x9f2 and [planet+0x57]
==-1 at 0x41ce3; fn 0x49768 edx=0x47 + fn 0x496e4, THEN [planet+0x42]:=2,
[planet+0x57]:=race 0x41d64, [planet+0x67]:=day, fn 0x38818 edx=5,
[ship+0x88]-=1, [star+0x14] |= 1<<race, [ship+0x5d]:=0). D46 IS REINFORCED:
those are the three stores commit d665f08f ported without a trigger; the trigger
is the STANDING ORDER BYTE reaching act 7 through a round, NEVER arrival. Plus
the armed-weapon pass 0x41562..0x415ea (kind-4 + power!=0 -> fn 0x49768 edx=0x24,
[ship+0x62]=1, [ship+0x63]=&[ship+0xab+7*slot], [ship+0x67]=5, kick mode 0,
al&1 -> OUT kind 3) and the LOCAL-RACE LEG 0x41928..0x419ba: local race with NO
standing order and the dead debug guard == 0 -> RETURN 0; else fn 0x40178
re-decides each order-less object (HOLD [ship+0x5d]=0 for a human ship at
0x401c4) and the ordered object with MINIMUM [obj+0x88] power (strict <, first
in list) goes to the 0x41e1e dispatch. The pump then copies the 5-byte OUT block
(kind byte + dword) into [win+0xab] (0x16ecd movsd+movsb) and calls fn 0x17224
(0x17224..0x17263: [win+0x4f37]:=-1, [win+0xb3]:=0, [win+0x5034]:=0,
[win+0xb7]:=4, msg 0x52 via 0x56374) — PRESENTATION ONLY.
VERDICT (the assignment's option (b)): porting fn 0x41260 onto the port's
click-time order commit would be a FIDELITY BUG, not a win — the vendor's Pass
must NOT move a ship, and the port has no mode-0/mode-1 split nor a per-ship
power/moves/aim word (ShipInTransit campaign.h:236, its own GAP-ROW-16
boundary). OQ-PANECTRL's seam is RENAMED from "no port analog" to its real
dependency: a mode-0 validate-only per-race round REQUIRES the per-ship
power/moves/aim model — same family as OQ-019, not closeable by a plausible
default. The Pass/Auto buttons stay seam-logging (ui.cpp sysview default arm).
NOTHING SHIPPED, so no CHANGELOG line. NEXT: tALTCHORD-M (the Alt-M music
toggle's persistence half 0x597cc/0x59838 + reader 0x54cd9, then port the key).

LANDED tP20-PASSAUTO 2026-12-29 (THE PASS/AUTO PUMP IS A PER-RACE ORDER ROUND,
AND THE MSG-7 DAY HOLD IS A WAR-ENCOUNTER NOTICE SWEEP — the assignment's
"all planet jobs drained" premise is REFUTED; docs/re/_wip_tP20PASSAUTO.md
F1..F11; NO code shipped, strict-close honest negative):
fn 0x24dd0 READ WHOLE (0x24dd0..0x24f21, save runtime bytes, 51.sav): it clears
bit0 of the DS+0x48304 mark array over all stars when the sweep word [day+4]'s
companion [ebp+2] is 0 (0x24e22..0x24e48), marks one UNMARKED star per pass
(0x24e84), and returns nonzero only where the star's presence byte +0x15 holds
BOTH the actor bit (DS+0x7458e) AND a bit of the WAR mask from fn 0x439f4
(alive races, diplo byte == 2, self excluded), AND an object at that star (fn
0x22304: kinds 1/2/3 via their own record's star index, kind 4 via the
parent-star pointer) owned by the actor or that hostile has dword +0x88 > 0;
the nonzero return bumps word [day+4] (0x24ef7/0x24efe) and returns the object
ptr. fn 0x24f24's normal path MEMSETS the mark array (0x25003 mov ebx,0x64 /
call 0x76e30) and zeroes [day+4], so the sweep restarts each day and holds the
clock ONE STAR PER PUMP PASS. The repost edx=0x13 is a NOTICE CODE: fn 0x55a60
is the ring-B notice poster (ring [core+0x4758] write idx, [core+0x475a]
read+count, 10-byte entries at +0x475e); the pump pops one per pass into
EVENTWIN (0x55b23 names the window). CORPUS: war mask 0 and marks all-zero in
20/20 saves of the sitting — the actor IS at war with race 3 (diplo row
[self,1,1,2] at the fn 0x439f4 row stride 248) but that race's exclusion dword
[RT+0x1ee*3+3] is -1 in all 20, so the sole belligerent is dead and the mask
comes out 0 — the predicate returns 0 and the port's
click->advanceOnce()->Campaign::advance() is ALREADY faithful — adding a
"pending jobs" gate would be WRONG (REFUTED-ROUTES tP20 entry).
CLOSED tP10PANECTRLS F6: [core+0x14] IS the viewed star record's presence/
sensed word — [DS+0x43504] = 0x256825 = star record 33 in 20/20 saves
(0x256825-(DS+0x13bc5) = 33*0x60), +0x14=0x01/+0x15=0x00, actor byte 0 -> the
Pass/Auto predicate PASSES; the same word pair the refill fn 0x222a4 ORs.
CLOSED the guard DS+0x10ba4 writer: 0x2132b, a STARTUP FILE-EXISTS PROBE on
'flash.pop' (call 0x77ece at 0x21322, strings from the corn.cpp block DS+0x937;
sibling 0x10ba0 = 'nougat.lf' is -1 in 20/20 while 0x10ba4 is 0 in 20/20) — so
the day>=5000 reset branch in fn 0x24f24 is DEAD in shipping conditions and
fn 0x55a60's guard-0 early return is a debug notice-suppressor. DO NOT port the
reset (REFUTED-ROUTES tP20 entry).
PASS/AUTO MECHANISM (F8, fn 0x16e4c + refill fn 0x222a4 read whole): the pump's
"[win+0xd8] list" is a RACE-INDEX list of the races present/sensed at the viewed
star (refill: `al=[rec+0x15]|ah:[rec+0x14]`, word[i]=i per set bit, count
[win+0xd6]); each press advances the cursor ([win+0xd4] hi half) and runs ONE
race's record (stride 0x1ee from DS+0x12e16) through the order issuer fn 0x41260
— the AI's own door — committing the first non-zero order (kind 3 -> kick
0x49f28, else 0x39c10); Auto pre-sets the cursor to -1 and arms [win+0x104]:=-1,
which the refill SELF-CLEARS when no slot [win+0xe8+4i] holds -1 (F8 = help.txt
batauto's "continuous Repeat Move" in code). Auto is NOT a toggle (predicate 3
[win+0x104]==0 rejects a second press while armed). THE PORT HAS NOTHING FOR
THE PUMP TO COMMIT (player orders commit at click time, tP10-SHIPL6) — named
architectural seam, row stays OPEN.
ALSO NAMED (F11): the notice consumer 0x55ae8's type tree ends at 0x55bd7/
0x55bf5 — a dismissed notice re-POSTS command 7 or ARMS the continuance latch
[core+0x24d9c]:=-1, which REFINES tHALT-1 L3 ("the popup disarms the latch"):
the 0x552a7 disarm is real but dismissal can re-arm; the port's notice queue
carries no type/param field to carry a resume code (named delta, unported).
DATA-READ TRAP BANKED (REFUTED-ROUTES): save DATA reads need mem[DS+H+off], not
mem[DS+off] — the H-less read returns 0 and reads as "state absent" (it nearly
produced a false "day counter is 0 in every save").
NO CODE SHIPPED, so no CHANGELOG line (docs-only iteration). gate/ledger audits:
see the commit. OQ-PANECTRL stays OPEN (the Pass/Auto EFFECT leg); NEXT is
tP20B-PASSPUMP (read fn 0x41260 whole, decide port-map vs named seam).

LANDED tP19h 2026-12-29 (THE DAY COUNTER'S WRITER AND ITS FULL TRIGGER CHAIN
ARE MEASURED — docs/re/_wip_tP19HTURNWRITER.md F1..F8, scripts
tP19h_writer_scan.py / tP19h_writer_census.py / tP19h_taint_walk.py /
tP19h_day_diff.py / tP19h_candidate_writers.py / tP19h_callers_up.py, all
exit 0 on save 51.sav):
THE INCREMENT IS `mov esi,[ebp]; inc esi; mov [ebp],esi` at 0x252cd/0x252d0/
0x252d7 inside fn 0x24f24, where ebp = eax = &day (DS+0x12e10) passed as the
Watcom first argument (mov ebp,eax at 0x24f30). Absolute sweeps find ZERO
writers because every write goes through the escaped pointer — tP19g's F7
conclusion was right, and the interprocedural walk that found it needed the
Watcom rule that eax/edx/ecx are CALLER-SAVED (a call KILLS the caller's
tainted arg regs; without the kill the walk reports 20 false positives, worst
0x78265 which reloads eax from the LCG state DS+0x9730 at 0x78249). Same fn
resets day:=0 at 0x24fd5 on the cmp [eax],0x1388 (day>=5000) path after calling
the per-turn subroutines 0x226e4/0x2351c/0x238e8/0x23388/0x232ec with eax=&day.
Second writer fn 0x25d30 0x25e5c mov [edi],eax = the SAVE-LOAD path (value from
serialised accessor 0x20b44), not the round advance. TRIGGER->PREDICATE->
RESOLVER MEASURED END TO END (D46 block on Pass/Auto CLEARED): queued msg id 7
(NEXTTURN, posted via 0x56ad4; queue count [rec+0x44ac], push inc 0x56b4e) ->
winmgr pump fn 0x54650 loop 0x54b3b -> dispatcher fn 0x55df4 msg-id switch on
WORD [ebp+0x436c] via table runtime 0x215220 (8 cases; case 7 arm 0x55ecb =
NEXTTURN, case 8 0x55f93 = NEXTTURNCONT) -> PREDICATE fn 0x24dd0 (race mask
DS+0x7458e over planet job array [game+0xdb5] stride 0x60, busy bit DS+0x48304
bit0; jobs pending -> re-queue via 0x55a60 edx=0x13, day HOLDS) -> 0x55f01 call
0x24f24 -> day += 1. CORRECTION TO tP19g: msg 7 is delivered TWICE — class
broadcast 0x56b5c->0x336b4 arm 0x30de2 only repaints (tP19g F4, correct as far
as it went) AND the winmgr queue path above, which IS the advance; "the button
is not the trigger" is superseded, the button posts msg 7 and case 7 advances
the day. Differential cross-check: 699 readable saves / 109 distinct day
values; adjacent pair day 1235->1236 (bank-t261-final-1236 58/59.sav) has 21
u32 words that ticked +1 and ALL 20 co-movers have ZERO code references — no
shadow counter, the day lives at DS+0x12e10 only. Named seams kept open: guard
DS+0x10ba4 writer (day>=5000 branch selector), fn 0x24dd0 return tail
0x24ea0..0x24f11, repost edx=0x13 semantics in 0x55a60, Auto's case-8 arm
0x55f93. NEXT: tP20-PASSAUTO-PORT.

LANDED tP19g 2026-12-28 (THE ROUND-ADVANCE BUTTON'S CLICK TRIGGER IS MEASURED,
AND IT TURNS OUT THE BUTTON DOES NOT ADVANCE THE ROUND — docs/re/
_wip_tP19GNEXTTURN.md F1..F7, scripts tP19g_winrec.py / tP19g_turnctr.py /
tP19g_turnctx.py / tP19g_turnctr_access.py, all exit 0 on save 51.sav):
TRIGGER measured — a click is framework msg 1 into dispatcher 0x2f27d (`dec eax;
cmp ax,9; jmp cs:[eax*4+0x1ee6a8]`), whose id-1 arm 0x2f31b..0x2f32c posts the
window record's +0x43 HIGH WORD through the queued sender 0x56ad4; NEXTTURN's
record carries 0x00070000 and NEXTTURNCONT's 0x00080000 (measured in the save,
matching windows.txt ln 545/566 verbatim), so tP19f's "SENDMESSAGE is data" law
generalises beyond RACECONTROLS. RECEIVER — the assignment's premise is REFUTED:
the pump 0x56b5c delivers to the RECORD'S OWN class slot +8, and each button has
its own class (NEXTTURN 0x247cb8 -> 0x336b4, NEXTTURNCONT 0x247ca0 -> 0x31760,
COSMOSWnd 0x247a4c -> 0x26b34; tP19f_vtbl.py slots). COSMOSWnd's own 7/8 arms
0x27c2c/0x2773e are MAP-GEOMETRY arms gated by `[esi+0xc0] & 0x15 == 0` and
`[0x2e10f8] == 0`, both ending in the distance test 0x28bd8 — neither touches the
day counter. NEXTTURN's id-7 arm 0x30de2 tests record words +0x39/+0x35/+0x3d
non-zero then repaints edx=3 and returns -1; NEXTTURNCONT forwards 8 to 0x336b4
whose id-8 arm 0x30f46 is `cmp dx,0xc; ret 0` = UNHANDLED. DAY COUNTER — DS+
0x12e10 has 67 refs in code span 0x14bb0..0x82bb0 and NO DIRECT WRITE to the
absolute operand (operand-access-bits census, tP19g_turnctr_access.py: 40
absolute operands incl. 12 `cmp [0x254e10], imm` scenario-threshold tests, plus
27 `mov eax,0x254e10` ADDRESS-OF loads; zero [base+0x12e10] forms), so the
increment is reached through an escaped pointer and the 27 sites are the named
candidate list (callees 0x22574/0x2351c/0x25d30/0x24f24/0x249b4, mirror globals
[0x2b6734]/[0x2b6738]/[0x2b673c]) — that is tP19h. Also corrected in-flight: an
earlier sweep of mine reported "no writer at all" and a capstone SLIDE-window
walk reports only 13 refs because it stops at the first undecodable byte — the
sweep must be instruction-aligned. And the per-turn body 0x20fc0's invoker is
UNKNOWN (zero E8 callers and zero data pointers to it in the span), so the
"callback pump 0x78029" story is a hypothesis, not a measurement. CLOSED as a
side result: tP15 F18(b) hover — NEXTTURNCONT has a press/face word (ids 4/5 arm
0x31781 `not dword [esi+0xab]` + repaint via paint virtual 0x1f0e7c) and NEXTTURN
has NONE, so the two round buttons are NOT a matched pair and the port's single
shared hover model is a named delta (unported, no pixel witness). OQ-PANECTRL
STAYS OPEN (honest negative): Pass/Auto remain D46-blocked, now named precisely
as "the button -> day-counter coupling" rather than "the trigger unknown".
Capture note: work/r1/playcap is live but frozen at turn 1086 in ONE distinct
state since 12:04 on 2026-12-28 (22 idle rollover days; max turn ever 1335 at
watch.log line 239201), so no new sitting was incorporated and no capture was
started.

LANDED tP19f 2026-12-28 (CLICKING A RACE-FILTER BUTTON NOW KEEPS THAT RACE'S
COLOUR AND DROPS ITS WHITE RING — THE TRIGGER CHAIN IS CLOSED END TO END AND THE
PORT'S GREY-ON-CLICK WAS A DEFECT, NOT A DIVERGENCE). docs/re/_wip_tP19FCLICK.md
F1..F7 + the first flow map for this surface, docs/re/flowmap-racecontrols.md
(rows R1..R6; R4/R5 UNKNOWN and named). THE TRIGGER, which four earlier sessions
called unknowable: windows.txt ln415-435 RACECONTROLS carries `SENDMESSAGE 62`
(= 0x3e) with `PARENT COSMOSWnd`, and the id is DATA — the window record's
+0x43 high word (scripts/tP19f_chain.py, saves 43/45/46/52/53/54/57/58/59/60
agree) — which is exactly why no `mov dx,0x3e` exists anywhere in the payload
(scripts/tP19f_imm.py: 0 sites) and why the earlier immediate hunt came up empty.
Chain, each link cited: strip click switch 0x3210a (jump table 0x1f1524) case
3/4 -> fn 0x32048 toggles control bit2 and returns -1 on BOTH its bit2 paths, so
the send fires on EVERY click of an ENABLED slot (this CORRECTS tP19e F19's
"returns -1 only on the set edge"); sole caller 0x32224 hands the record's id to
the deferred queue push 0x56ad4 (window slots +0x422c/+0x422e/+0x4232, count
+0x44ac) with param 1<<slot; the pump 0x56b5c dispatches `[class+8]`, and for
COSMOSWnd class descriptor 0x247a4c slot +8 IS handler 0x26b34 (tP19f_class.py,
tP19f_vtbl.py — pointer law: stored class value + 0x88 = member, P0 = 0x1bf450);
case body 0x26b75 `cmp dx,0x3e / jb / jbe 0x27824`; RESOLVER 0x27824 toggles
COSMOSWnd's mask +0xd8 per bit and repaints via `call [ebx+0xc]` at 0x27856.
MASK OWNERSHIP CORRECTED: the mask window is COSMOSWnd, NOT the strip —
base+0xd8 of the RACECONTROLS record is control 2's rect x1 (tP19f_winmask.py),
consistent with F21's correction. THREE DEAD ENDS WORTH RECORDING so nobody
repeats them: zero control transfers INTO 0x26b34 exist (tP19f_xfer.py — it is
reached only through the class vtable); zero `mov dx,0x3e` sites (the id is
data); and the strip's own child message is 9, not 62, so searching the strip's
switch for 62 finds nothing. THE PRESENTATION FINDING THAT CHANGED THE PORT:
tP19e F19's jumptable at code 0x1f1744 (J = {0:+4 GREY, 1:+0, 3:+1, 5:+2
VISIBLE, 7:+3 HOVER}, 2/4/6 -> reporter 0x2a438 #0x48a) left arms +0 and +1
unwitnessed, and the port filled that gap by greying a filtered button. Decoding
all 35 face members across the 7 race families with the PORT's own shape decoder
(rewrite/tests/probe_tp19f_faces.cpp over 1starmap) shows +0 and +1 are REAL
COLOURED ART of the same hue as +2/+3 and that +4 is the ONLY grey member — so a
filtered slot loses its WHITE RING and keeps its colour. PORT: mapchrome.h
raceSlotFace keys the face pair on the hover bit only and suppresses the ring for
filtered slots; ui.cpp's hover gate is the race-count bound (ownerCount), not
filter visibility, and the ring colour is kOwnerRgb[i] (black beyond the count).
Pins test_raceslotface_tp19d.cpp P1 and test_racehothover_tp18racectrl.cpp P0
re-cut to the measured law; suite 1203 tests / 0 skipped; MUTATION-KILLED 2/2
(revert to grey-on-filter -> 29 failures; re-gate hover on visibility -> 2).
PORT WITNESS scripts/tP19f_CLICKpwitness.py exit 0 (Xvfb, scratch saves,
warp-only, run /tmp/p19fclick2): clicking slot 1 changes the face's dominant
tone 0 px and drops the white-ring count 72 -> 0, a second click restores 72,
the filtered slot STILL brightens under the pointer (hover is not filter-gated),
and the grey +4 member never appears (0 grey px in every frame); slot 2 is the
control because its tone is not slot-index-coloured, which is why the witness
measures the dominant tone instead of a fixed palette index. HONEST LIMITS: the
vendor side is STATIC-ONLY — no capture in the corpus has ever clicked a race
button, and the COSMOSWnd mask is 0xff (all visible) in 140/140 saves, so a
FILTERED state has never been witnessed on the vendor at all and the vendor's
MAP-side effect of a filter click stays unobserved; flow-map rows R4 (the
strip's child message 9 — receiver and effect unread) and R5 (right-click) stay
UNKNOWN. Gate green, ledger audit OK.

LANDED tP19e 2026-12-28 (WHAT THE RACE-COUNT WORD COUNTS, AND WHAT ACTUALLY
GREYS A RACE-FILTER BUTTON — BOTH MEASURED, AND THE "FIFTH LIVE RACE" THAT
MOTIVATED THE LAST ITERATION TURNS OUT NOT TO EXIST). docs/re/_wip_tP18RACECTRL.md
F17..F21. NO CODE CHANGE SHIPPED (the port's raceSlotCount turns out to be the
RIGHT quantity; the divergence this iteration found is a NEW one, D46-blocked on
an unmeasured trigger, and is the next task). Docs + five new probe scripts.

(1) THE COUNT WORD IS THE SETUP RACE COUNT, NOT A MAJOR/MINOR PARTITION (F17/F20;
scripts/tP19e_d88_writers.py, tP19e_callers.py, tP19e_dump.py,
tP19e_racecount_census.py). tP19d left F15b open on the premise "word[state+0xd88]
= 4 while the race table carries FIVE live owner rows, so the bound is the MAJOR
race count and the port's ownerCount() is the wrong quantity". THE PREMISE IS
FALSE. The census that produced it read the race row's owner as a u16 at row+0;
row 4's owner byte is 4 but NOTHING else says that race exists: 153 planets
(owner byte name+0x33, the t248 law) are owned {0:80, 1:11, 2:13, 255:49} —
OWNERS 3 AND 4 OWN NOTHING; the same save's 30 ship slots are owned {0:11, 1:7,
2:8} + 4 free; row 4's self relation cell [+0x1c0] is 0 while rows 0..3 read
256/1/257/258; row 4's colour byte duplicates row 3's (already read as "never
assigned" by F14(2)). THE LOADER SETTLES IT: exactly THREE record writers of
[reg+0xd88] exist in the whole code span (tNOTATION1_writes.py, 140190
runtime-decoded insns, 0 undecoded gaps; tNOTATION1_field.py 0x255b98 finds ZERO
absolute-notation stores, so the census is complete) — 0x226c3 zeroes it inside
the state-reset block (which also zeroes [ebp+0x3335]/[+0x49c3]/[+0x3067b]),
0x22d05 stores a window-message ARGUMENT (callers 0x52d9b/0x52e8d both
`mov eax,0x254e10` + `edx=[ebp+0xb7]>>16`), and 0x26122 `mov word [edi+0xd88],ax`
is fed by `call 0x20b44` (the buffered SAVE-STREAM read, ebx=4) and is followed
at 0x26129..0x26150 by a loop that reads EXACTLY `count` 0x1ee race records off
the same stream — rows beyond the count are NEVER RESTORED, so row 4 is unreached
image residue. NOTHING decrements the word on elimination (owner 3 has zero
planets and zero ships and is still inside the count), so it is the count AS SET
UP — which is what t423-newgame-law.md already banked from the Begin wheel
("species word -> word[state+0xd88] = TOTAL races INCLUDING the player => port
owners = species, aiCount = species-1"), what the windows.txt loader loop
0x58ae6..0x58b3e uses to enable one control per slot, and what the relation
matrix n = u32[0x13b96]>>16 = 4 agrees with. CONSEQUENCE: the port's
raceSlotCount = camp.ownerCount() is CORRECT and NO major/minor concept is to be
invented (F15b's proposed game-state change is withdrawn). HONEST LIMIT: one
campaign (140 saves, one lineage, ONE distinct (count, rows, species) triple),
and a mid-game elimination is unobserved.

(2) THE +0xa FIELD IS A BITFIELD AND THE PAINTER SELECTS THE FACE WITH A JUMPTABLE
ON IT (F19; scripts/tP19e_dump.py, tP19e_ctrl_flags.py). F16 left "the value 5 is
unexplained and unclaimed". IT IS bit0|bit2, and the painter 0x322f4 computes
frame = control.shapeframe + J[control+0xa] via the jumptable at code 0x1f1744
(all eight entries read out of the save and decoded against P0; 0x32381
`cmp ax,7` / 0x32385 ja -> error reporter 0x2a438 #0x48a at DS+0x186b):
J = {0:+4 GREY, 1:+0, 3:+1, 5:+2 VISIBLE, 7:+3 HOVER}, 2/4/6 ASSERT. So flags 5
-> +2 (the coloured face tP18 measured live) and flags 0 -> +4 (the grey), which
also explains why slot 4's STALE frame word 25 is harmless (25+4 = 29 = family
1's +4, and all seven +4 members are byte-identical per F14(3)). BIT SEMANTICS
FROM THEIR WRITERS (tNOTATION1_writes.py 0xa; of 27 record writes of [reg+0xa]
only five are control-table functions): bit0 ENABLED is written whole-word by fn
0x31d58 (0x31dd0), which the windows.txt loader loop 0x58ae6..0x58b3e calls with
id=1<<k, value=1 for k < word[state+0xd88] (t333 S5b), and is read as a presence
test at 0x31fa1/0x320a2; bit1 CURRENT is set/cleared ONLY inside the
current-control setter fn 0x31f30 (0x31fab set-if-enabled, 0x31f7b clear on the
old index) whose trigger is the pointer message case 0x321ca + the rect hit-test
fn 0x31e74 — i.e. bit1 IS the hover face tP18 measured with the mouse; bit2 is
toggled only at 0x320bf/0x320c5 inside fn 0x32048, whose sole caller 0x32224
sends the child message 0x56ca4 exactly when the bit becomes SET. D46 roles
tagged in F19/F21; nothing ported on a resolver alone.

(3) THE FILTER MASK IS READ BY THE MAP, NOT THE STRIP — AND THE POINTER HUNT THAT
FAILED LAST ITERATION FAILED ON THE POINTER-VALUE LAW (F21; new tool
scripts/tP19e_winmask_read.py, 140/140 saves). F16 searched the Memory member for
the control array's MEMBER INDEX and got zero hits, then hypothesised
"segment:offset, or reached through a table". The stored form is the
GUEST-PHYSICAL value (member - 0x88); with that conversion [win+0xab] = 0xfd5db4
resolves to base+0xb8 of the RACECONTROLS window record (member 0xfd5d84, magic
0x12345678 + NAME at +0x20), i.e. THE CONTROL TABLE IS EMBEDDED IN THE WINDOW
RECORD — which also means base+0xd8 is NOT a mask byte but control record 2's
rect x1 (539 = 0x21b, windows.txt RACE3CONTROL x1). An intermediate draft of
this iteration's F21 reported 0x1b as "the mask" and built an argument on it;
corrected in place before landing, and the correction is banked as part of F21
because the trap is the reusable part: when a table is embedded in a record,
every offset above the table base belongs to the TABLE. THE MASK THE MAP PAINT
READS is COSMOSWnd's +0xd8 (the star/system/ship legs read `[eax+0xd8]` at
0x29976/0x29d42) and it measures 0xff — all seven races visible — in 140/140
saves, while three slots paint grey; and the strip painter 0x322f4 reads ONLY
[edi+0x18]/+0xaf/+0xab/+0xc..+0x14 plus the control's +0xa/+0xc, ZERO reads of
+0xd8. So "the grey cannot be the mask" is now MEASURED, not inferred from the
init value, and F14(4)/F16's mask-vs-flag question is CLOSED.

(4) THE NEW DIVERGENCE, AND WHY NOTHING SHIPPED (F21, next task). The vendor
keeps two quantities apart: the per-control ENABLED bit0 (greys the FACE, set by
the loader, cleared by nothing) and the player's FILTER MASK COSMOSWnd+0xd8
(toggled per bit by the message handler 0x27824..0x27846 — `dl=[esp+0x10]`, bit
set -> `and byte[esi+0xd8], ~dl`, else `or ah,dl` — then the repaint call
`call dword [ebx+0xc]` at 0x27856 — and read by the star/system/ship paint
legs). The port has ONE quantity: ui.cpp:5725 `visible = raceVisibleMask &
(1u << i)` feeds raceSlotFace (the grey) AND the map legs (5335/5360/5486). So a
filter click GREYS THE PORT'S BUTTON; in the vendor the button keeps its colour
and only that race's map content vanishes. NOT PORTED: the message id that
reaches 0x27824 from a RACE<i>CONTROL click is UNMEASURED (windows.txt has no msg
column for RACE1..7CONTROL), no capture in the corpus has ever clicked a race
button, and fn 0x31d58's other caller 0x32284 passes a hit INDEX where the callee
matches its argument against the record's BIT id at rec+0 — which cannot match
for slot > 0. Under D46 the click leg stays BLOCKED rather than being guessed in
either direction, so this iteration ships NO code change: the port's existing
grey arm (i >= raceSlotCount -> the +4 member) is unchanged and still matches the
vendor's cold-render behaviour, which is the only behaviour with a witness.
CHANGELOG: no line (no shipped change).

HARNESS NOTES. (a) The pointer-value law bit (member vs member-0x88) bit me twice
in one iteration: first a census addressed save DATA with p0+0x82bb0+X and printed
word=0/owner=[0,0,...] (p0 is valid for the CODE span only), then the back-pointer
hunt missed because it used the member index. Both fixed in
scripts/tP19e_d88_writers.py / tP19e_winmask_read.py, which derive B via
r1_sav_scan.find_base and print it. (b) A window record is found by magic
0x12345678 at record+0x00 with the NAME at +0x20 (t333 S5a's record) — searching
for the NAME string alone lands on the name at +0x20, so subtract 0x20 before
reading fields; scripts/tP19e_winmask_read.py does this and prints both windows.
(c) The jumptable at code 0x1f1744 sits between functions, so a linear capstone
walk decodes it as garbage instructions — read the eight dwords as data and
subtract P0 (the entries land inside the code span, which is the check that the
base is right).
