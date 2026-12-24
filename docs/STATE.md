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
updated: 2026-12-24T02:30
policy: strict-close  # FINAL-DEFAULT never closes an OQ; only cited measurement does (docs/GOAL.txt)
## LEDGER (statuses mirror docs/OPEN-QUESTIONS.md — that file is the record;
## this is the fast index. RE-DERIVE via scripts/ledger_index_check.py, never
## hand-edit; gate 3t runs both audits every gate.)
ledger:
  closed:
    - "OQ-021 end-ctrl threshold CLOSED 2026-11-03 t292 (live presenter
      witness): comparator V >= floor(2T/3)+1 MEASURED — scratch poke session
      work/r1/t290-poke-a40-20261103-165405 (scripts/r290_poke_session.py
      --mode poke 40, freeze-free): sentinel BPLM 0028A2FB mid-pass stop file
      0x24274, drain 0x243b3/0x243f4/0x24372 V 40->56, evaluator FUN_00024a34
      fired: ring t1087 20/20 sel 0->5 (DAT_00043510 @0x24d9f) + rank
      65535->42 (DAT_0004350c @0x24dab) + end-ctrl.txt text verbatim on screen
      ('Your score is 42%', 'Interstellar Subjugator'); law distilled
      docs/re/score.md S20; rewrite arm campaign.cpp:2157 upgraded t291 to the
      cited law (pins test_control_t291.cpp x4 mutation-verified)."
    - "OQ-027 intro TUNEID index base + per-button vendor SFX id CLOSED
      2026-11-20 t440 ((b) t437 + (a) t440). (a) MEASURED ZERO-BASE: DIGITALMUSIC
      dispatch 0x2ee3b calls FUN_0004f86c on static audio obj (save fixup
      runtime linear 0x2ba638); index law 0x4f929..0x4f945 obj+0x37a+tuneid*28
      NO bias, bound WORD[+0x6fa]==29; table 29/29 music.txt order in 20/20
      banked saves (scripts/t440_music_table.py PASS) -> TUNEID 6=intro00,
      7=intro01; 'heap-relative/not statically decidable' REFUTED (audio.md
      S6.1/S6.3a); port outcome already correct, comments cited, pin
      audio_tuneid_zero_based_t440 mutation-verified. (b) windows.txt
      SOUNDCHANNEL -> record +0x59 == 0 on 2400/2400 x 20 saves: vendor plays
      manifest[0] 'button' on file-declared presses, nothing on map
      (audio.md S6.9); sfxForPress upgraded + pin sfx_press_buttons_button_t437"
    - "OQ-026 visibility layer CLOSED 2026-10-29 t195 (implement+pin, the
      row's own closure bar set t194): rewrite campaign.{h,cpp} models
      laneVis_ (rec+0x20) + starLaneVis_/starSelVis_ (obj +0x16/+0x17 twins,
      kept separate per differing t193 censuses); viewerMaskFor == FUN_00021a84
      verbatim; filter == 0x2914e AND; stars unconditional (L9 honest negative);
      shareLaneVision == FUN_00046354 shape (N=rand%(3|6)+1, OR-only; BIDIR at
      alliance formation 0x45778 wired, RECEIVE-only first-contact one-shot
      per cited shape 0x55f6e); SA_KnowStarLanes/SA_KnowHomeWorlds wired at
      scenario init, LEFT the FILED NO-OP set (kNotes 4->2). Pin
      campaign_visibility_law_oq026_t195, 111 tests 0 fail; ships.md S23 L10;
      residues documented in the ledger row."
    - "OQ-001 .cob offsets = N not N+1"
    - "OQ-002 FLIC codec (both vendor videos, golden-pinned)"
    - "OQ-023 relation-state enum semantics CLOSED 2026-10-29 t189b — state-3
      ALLIANCE event OBSERVED (cell0i=celli0=3 @t1335 wall 23:47:43, att
      +10/+10, 68 sustained raw rows, scripts/r1_t188_state3_arbiter.py RC=0
      re-run); flip comparator atti0=631 > Orfa ACCEPT_ALLIANCE 570 = the t180
      static law (0x4562f/0x45641) corroborated end-to-end; identity
      2=WAR(t85b)/1=PEACE(t187)/3=ALLIANCE(this); docs/re/diplomacy.md §13+§16;
      rewrite unchanged diplomacy.cpp:227/:244; engine-build residual ->
      docs/PLAN.md A7"
    - "OQ-022 music span-vs-check contradiction CLOSED 2026-10-07 t8 — player
      FUN_00059c70's 0x1d4d0 span check never sees theme00 (guard @0x59984
      precedes the checked call; DS:0xa200c all-zeros 10/10 saves,
      DAT_00010ba0==0); engine INACTIVE in captured states, audio.md §3.4,
      no rewrite dependency; menu-music server explicitly unmapped (non-claim
      banked)"
    - "OQ-024 planet GOVERNOR assignment law CLOSED t45 — @0x38df0 branch of
      FUN_00038ba4 pinned verbatim (item 33 -> PROS+=IND>>2, item 34 ->
      RES+=IND>>2); [0x743b9]>>0x18 == item-table UPOP(35), 32/32 saves;
      writer census r1_0x54_writer_sweep.py, activator @0x38b26 sole trigger,
      0/2810 corpus records hold 33/34/35; rewrite PlanetState::governor +
      storedProsFor/storedResFor (campaign.cpp/.h), pin
      campaign_governor_law_t45"
    - "OQ-007 text encodings CP437"
    - "OQ-008 loader model usable for control flow (imagebase 0)"
    - "OQ-009 AI data side (21 raceNN.dip parameter sets)"
    - "OQ-011 POINTER LAW: runtime_u32 = P0 + payload_file_offset(target); P0 = B - H per-run; guest linear == physical; obj0 code [0x14bb0,0x82bb0)@0x1d4000, obj1 data [0x82bb0,0x8cc83)@0x242000 (battery scripts/r1_pointer_law.py 12/12 slots, gate 3q)"
    - "OQ-017 vendor .fnt codec + wired into UI"
    - "OQ-013 RESTREE LIVE TABLE LAW: in play = 66 main rows only (loader
      FUN_00046870 row loop bounded by count line 66; variants 0/40 in 27 slots
      x 13 captures); record = stride 75 (count u16@+0, name 60B@+2 ^->space,
      runtime cost u16@+62, prereq bytes@+64 (0FF term, <=5), child slots@+69..72
      (second pass, 66/66 exact), field0 u8@+76); MEASURED COST LAW runtime =
      file_cost x (2row-20) for row>10 clamp 65000 (instructions 0x4691d..0x46a15,
      reproduced 66/66; row65 300->33000); resume.gam block byte-identical to
      fresh RAM (static data); rewrite upgraded (Tech::runtimeCost,
      includeVariants default false) + 2 pinned tests; docs/re/research.md 6"
    - "OQ-014 PLANITEM LAWS: loader FUN_00037fc0 + checker FUN_0003830c +
      init FUN_00037d80 (restored image; strings verified payload
      0x8488d..0x848d6); record stride 0x28 IND@0 RES@+1 PROS@+2 MPOP@+3
      UPOP@+4 REQUIRES@+5 FLAGS u16@+6 COST u16@+8 name30@+10, 39/39
      byte-exact vs file (2 captures, table phys 0x2b5f50). REQUIRES law:
      avail iff req==0xFF || (req<66 && owned) -> 254 DEAD (rewrite
      requiresAvailable, gatedBy deleted). Count triple: 22=SURFACE
      (RAM 0x73e3c==22 4/4) XOR placement law idx<=30 specials-exempt;
      9=ORBITAL rows 22..30. Grid C row sums = size-class surface cells
      {7,11,23,45,73}: live +0x18 2650/2650 x 17 captures, cap==cells+10
      zero violations. MPOP=upkeep-demolition, UPOP=start-gate. FLAG bits
      consumer-mapped (bit4 set by no shipped row, bit7 no consumer); RAM
      census == file 39/39. Spec docs/re/economy.md §4; 3 pin tests (89
      tests 0 fail); gate green incl seed-2024 Control t145. Per-cell
      terrain/nuke laws documented, rewrite wiring PARKED (no cell model)"
    - "OQ-004 TABLE LOADING + .COB GRAMMAR: pool-relative immediate law (imm =
      str_off-0x82BB0 -> relocated P0+str_off; 337 RAM-verified sites; census
      docs/re/datafiles.md — every pool name has a referrer, refuting 06r .shp
      false-zero); ascend02 .bin/.tsv opened via RAM name table @0x250c1c
      (3/3 captures) from .cob TOC, zero exe literals; .cob = u32 N + N x 50B
      names + N x u32 blob offsets, ascend00 54/54 md5 round-trip; gate
      scripts/cob_probe.py (3i2); NO rewrite delta — rewrite reads the
      extracted dir directly, nothing TOC-side to upgrade (datafiles.md S5)"
    - "OQ-018 soundfx.txt header pairs, VOC u16@25, theme selection mapping
      — CLOSED 2026-10-07 (STATE index was stale, moved 2026-10-08 t28):
      header pairs = voices/size-band law (voiceBand() +
      test_audio_voice_band_law_oq018, 327/328 spans == disk sizes); VOC
      field map 15/15 (u16@25==0x0911 constant, audio.md §2.1, voc.cpp
      pins); race->theme map REFUTED (DAT_00010ba0 single writer 0x21309)"
    - "OQ-010 combat application law CLOSED t89 (static law S2d..S2h
      instruction-verified t85g..t88a + rewrite UPGRADE S2j): firing order =
      stored gizmo-slot order every cat-0 engages (0x4a5c1); damage =
      design[+0x52] guns / [+0x4a] specials, NO hit roll (measured-negative);
      two-layer clamped absorb shield-then-hull + death 0x49d2c; commit law
      mode==1 only 0x25560/0x25570. Code sites: rewrite/src/game/
      campaign.cpp attackScore (volley = SUM researched cat-0 Levels,
      replaces MAX), defenseScore (hull layer only), combatPhase (noise draws
      REMOVED per cited determinism; capture iff volley - MIN(volley,
      shieldChargesFor) > hull), shieldChargesFor/setAllTechs + campaign.h
      absorbSplit; pin TEST(campaign_combat_law_oq010) (file sums 49/16,
      volley delta 49 full-vs-none tech, split edges, determinism). 109 tests
      0 failed; timelines regenerated: 2024 Control t777 / 42 Extinct t581 /
      13 Extinct t503 / 1 Control t842 / 2 Control t677, all FINITE <1200;
      PLAYTHROUGH.md regenerated. AGGREGATE model caveats S2i (no per-ship
      slots/same-system/range gates; per-ship = OQ-019)"
    - "OQ-006 headerless sample rate CLOSED 2026-10-07: DEVICE rate = 22050
      MEASURED — open chain PUSH 0x5622 @0x4f690/@0x4f90b -> CALL 0x68816 ->
      unique edge 0x68882 -> rate setter 0x6e000 stores [obj+0x3c]; constructor
      default 11025 @0x6df3e always overwritten; audio.md 3.1; pin
      audio_open_rate_measured_oq006 (channels: no vendor field, mono by
      convention)"
    - "OQ-012 mapgen CLOSED t78: (a) size options measured 2026-10-12 (density
      cycle 50/75/100/15/25, wraps; rewrite --stars knob), (b) closed 06o (pps
      U{1..5}), (c) closed 06p/06q (shell position law; rewrite upgraded +
      tested), (d) closed 06k (sphere extent, refined by (c))"
    - "OQ-015 DA_ template selection order + full %token table CLOSED
      2026-10-08 (t12-t14): chooser FUN_00044a44 return == ACTIONS pool idx;
      DIPVALUES field map via FUN_00044290; trade gates/cadence rekeyed into
      OQ-023 as BUILD work (law in hand, engine unwired); %token census 22/22
      files == {%m,%y,%s,%t}; pins dip_action_chooser_law_oq015_t12 +
      dip_strict_threshold_oq015_t13 + dip_trade_predicate_bytes_oq015_t14"
    - "OQ-020 ability charge days CLOSED t100: cadence word
      WORD[0x6780+2*ability] (live 60.sav == FILE 0x89330, zero writers;
      5:60 6:100 7:62 8:77 9:90 10:150 11:70 12:63 13:66 14:72 16:92 17:100
      19:89 20:68, zeros == passive set) wired as kCad[21] in species.cpp
      abilityChargeTurns + abilityPhase COUNT-UP law; pins + verify tool
      r1_t100_cad_verify.py both legs"
    - "OQ-025 mapgen non-default-density POSITION law CLOSED t79: shell radii
      fixed at every size, populations = halving law (T//2+1 then halve);
      reproduces the T=50 battery table exactly; rewrite shellRadiiFor()
      replaces the wrong i%50 wrap; ladder test extended"
    - "OQ-003 .gam packed-entropy residue CLOSED t181 by MEASURED DISCLAIM
      (the row's own decision option): three-class diff
      scripts/r1_t181_banddiff.py at located RAM addresses — band boot-vs-
      played 432/2048 (21.1%) vs header/S-table/pool/block11200 87-100%;
      baseline member 0x2e7a0e = 0/16 nonzero; not compressed (0/2316 blocks
      >=6.8 b/B); game runs without it x3 (golden resume.gam band span 133
      nonzero bytes boots; RESUME-014 EOF 0x12753). Writer-side copied
      session memory, not a format field set; scratch identity stays
      UNNAMED non-claim. docs/re/savegame.md §t181; rewrite unchanged
      (fresh-start-only)"
    - "OQ-005 .shp pixel codec CLOSED 2026-11-09 t367 (D1 USER RULING, the
      row's own named closer; docs/DECISIONS.md USER block 2026-11-09 12:45
      verbatim: mouse k5/k6/k7 keep, batch-41 accepted, A6-A8 keep, no B-row
      misID). t367 code+pin: corner-anchor gate fallback in
      rewrite/src/formats/shp.cpp decode() decodes k5/k6/k7 at signed-bbox
      78x47 (planes byte-identical md5 b2d049bbf5b5..., census 543287,
      TEST shp_corner_anchor_fallback_t367 admits EXACTLY these 3 corpus-
      wide; cos_star/1starmap/sg50expl stay vendor-gate-rejected); Python
      validator unchanged by design (two-consumer law); docs/re/shp.md S28."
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
NEXT tP10-LOAD — FIX THE PLAYTEST-10 LOAD DEFECT: loading a save must ENTER
the game (galaxy/system view), not drop back to the title screen. USER RULING
2026-12-24 01:59 (playtest-10 = done-notes, docs/DECISIONS.md) reports,
verbatim: "When I load a save, it should go to the galaxy screen. In this
build, it drops back to the title screen, and I can't actually access the
saved game. When I click return to current game in the title screen, it
returns to a different game that's at day 0. Weirdly, this day-0 game that
the return to current game option presents has no species selected, and
apparently lets me play through the game with no species selected."
SPEC: (1) reproduce locally on the playtest-10 build (public main c941259
tree, rewrite/src); find the load path in ui.cpp/main.cpp — what state the
load button actually restores and why the title screen re-asserts; (2) the
"return to current game" day-0/no-species symptom says the title path is
booting a FRESH scenario instead of restoring the saved one — find where the
rewrite decides restore-vs-new and fix it to restore; (3) the vendor's own
semantics are the reference: title screen reachable mid-game and Return
resumes the live game (playtest-9 note 2 confirms the vendor behaviour the
user expects). Vendor-side load code is already mapped in the ledger family
(OQ-019/OQ-016 note areas, save/load docs under docs/re/) — start there, not
from scratch. (4) ship the fix with a pin; CHANGELOG.md line in player terms.
ORDERING RATIONALE: the user's newest ruling is the highest-priority signal
(the flat queue row "or a user ruling page" resolved to THIS); load is
day-1-blocking for every other playtest-10 item (the tester cannot reach any
screen to re-verify the rest); it is a rewrite-code bug, so no rig lottery is
spent on it. The remaining playtest-10 items are queued below in the user's
severity order.
## QUEUE (flat — one row per task; superseded rows DELETED, git history is
## the archive.)
- tP10-SYSVIEW items from the 2026-12-24 ruling (pick after LOAD): (a) sun
  drawn as "sun art superimposed over red link art"; (b) planet still
  occludes a connecting line that's in front of it; (c) a star lane drawn
  mid-system on the axes above the sun (vendor lanes are off to the side —
  check the port's lane endpoint frame, ties to tQ11-SHIPARM W4(a)); (d)
  double-click a planet row must open the planet screen; (e) ship after
  leaving orbit must sit NEAR the planet it left (port draws it at the sun —
  ties to the arrival-seed frame W4(a)) and be selectable; (f) ships in a
  star lane (in transit) draw nowhere.
- tP10-PLANET items: build-list + popup frames wrong; Escape from a square
  popup must close ONLY the popup (currently dumps to system screen);
  orbital ship build-slot art/text still mis-aligned; current-project art
  mis-aligned when a ship is the project; (keep the semi-transparent build
  list background — user likes it).
- tP10-SHIPBUILDER: component-selector list background colour off; on exit
  with components placed, present the ship-NAME popup (vendor behaviour).
- tP10-FONTS: "fonts are too small" — compare port font metrics vs vendor
  .fnt (OQ-017 codec already closed; this is a scale/selection bug).
- tQ11-YAWRATE (UNBLOCKED by tQ11-YAWTRIG, recipe in
  docs/re/_wip_tQ11YAWTRIG.md F8): enter galaxy view on the dbg rig so the
  bat group is ACTIVE (msg-0xe activation broadcast 0x5548c fires at group
  open), ONE press inside (479,403)-(493,433) arms win+0x4f2f bit0 (TOGGLE —
  second press disarms), then bank win+0x4e46 per pump pass at rotator
  0x1ca00 for the rate. scripts/tQ11NEB4_rig.py is the instrument.
- tQ11-SHIPARM-PORT residue W4(a): the lane-ENDPOINT triple's FRAME (the
  arrival seed's origin). Read the lane pool THROUGH each star's name+0x10
  sub-struct pointers (tSYS2LANES law: 58 records, stride 0x27, endpoints are
  EXACT negations in the +-1845 space) — the ds:0x16147 flat walk gave count
  641, the wrong structure. Offline, needs no rig. (playtest-10 items (c)/(e)
  above likely ride on this frame — consider pairing.)
- OPEN ledger rows OQ-SHIPLISTALIGN label-column arithmetic; OQ-ALTCHORD port
  deltas.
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
and the ledger row, git history holds the old prose): tP9-RSHOVERETA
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
every older task in docs/LANDED-ARCHIVE.md.


---
# Finished-work history lives in docs/LANDED-ARCHIVE.md; grep it there,
# not in STATE.md. This file keeps only the 10 most recent LANDED blocks (rotation law:
# docs/TASK_CONTRACT.txt step (c); guard: scripts/gate.sh size check).

---
# Finished-work history lives in docs/LANDED-ARCHIVE.md; grep it there,
# not in STATE.md. This file keeps only the 10 most recent LANDED blocks (rotation law:
# docs/TASK_CONTRACT.txt step (c); guard: scripts/gate.sh size check).

---
# Finished-work history lives in docs/LANDED-ARCHIVE.md; grep it there,
# not in STATE.md. This file keeps only the 10 most recent LANDED blocks (rotation law:
# docs/TASK_CONTRACT.txt step (c); guard: scripts/gate.sh size check).

---
# Finished-work history lives in docs/LANDED-ARCHIVE.md; grep it there,
# not in STATE.md. This file keeps only the 10 most recent LANDED blocks (rotation law:
# docs/TASK_CONTRACT.txt step (c); guard: scripts/gate.sh size check).

---
# Finished-work history lives in docs/LANDED-ARCHIVE.md; grep it there,
# not in STATE.md. This file keeps only the 10 most recent LANDED blocks (rotation law:
# docs/TASK_CONTRACT.txt step (c); guard: scripts/gate.sh size check).

---
# Finished-work history lives in docs/LANDED-ARCHIVE.md; grep it there,
# not in STATE.md. This file keeps only the 10 most recent LANDED blocks (rotation law:
# docs/TASK_CONTRACT.txt step (c); guard: scripts/gate.sh size check).

---
# Finished-work history lives in docs/LANDED-ARCHIVE.md; grep it there,
# not in STATE.md. This file keeps only the 10 most recent LANDED blocks (rotation law:
# docs/TASK_CONTRACT.txt step (c); guard: scripts/gate.sh size check).

---
# Finished-work history lives in docs/LANDED-ARCHIVE.md; grep it there,
# not in STATE.md. This file keeps only the 10 most recent LANDED blocks (rotation law:
# docs/TASK_CONTRACT.txt step (c); guard: scripts/gate.sh size check).

---
# Finished-work history lives in docs/LANDED-ARCHIVE.md; grep it there,
# not in STATE.md. This file keeps only the 10 most recent LANDED blocks (rotation law:
# docs/TASK_CONTRACT.txt step (c); guard: scripts/gate.sh size check).

---
# Finished-work history lives in docs/LANDED-ARCHIVE.md; grep it there,
# not in STATE.md. This file keeps only the 10 most recent LANDED blocks (rotation law:
# docs/TASK_CONTRACT.txt step (c); guard: scripts/gate.sh size check).

---
# Finished-work history lives in docs/LANDED-ARCHIVE.md; grep it there,
# not in STATE.md. This file keeps only the 10 most recent LANDED blocks (rotation law:
# docs/TASK_CONTRACT.txt step (c); guard: scripts/gate.sh size check).

---
# Finished-work history lives in docs/LANDED-ARCHIVE.md; grep it there,
# not in STATE.md. This file keeps only the 10 most recent LANDED blocks (rotation law:
# docs/TASK_CONTRACT.txt step (c); guard: scripts/gate.sh size check).

---
# Finished-work history lives in docs/LANDED-ARCHIVE.md; grep it there,
# not in STATE.md. This file keeps only the 10 most recent LANDED blocks (rotation law:
# docs/TASK_CONTRACT.txt step (c); guard: scripts/gate.sh size check).

---
# Finished-work history lives in docs/LANDED-ARCHIVE.md; grep it there,
# not in STATE.md. This file keeps only the 10 most recent LANDED blocks (rotation law:
# docs/TASK_CONTRACT.txt step (c); guard: scripts/gate.sh size check).

---
# Finished-work history lives in docs/LANDED-ARCHIVE.md; grep it there,
# not in STATE.md. This file keeps only the 10 most recent LANDED blocks (rotation law:
# docs/TASK_CONTRACT.txt step (c); guard: scripts/gate.sh size check).

---
# Finished-work history lives in docs/LANDED-ARCHIVE.md; grep it there,
# not in STATE.md. This file keeps only the 10 most recent LANDED blocks (rotation law:
# docs/TASK_CONTRACT.txt step (c); guard: scripts/gate.sh size check).

---
# Finished-work history lives in docs/LANDED-ARCHIVE.md; grep it there,
# not in STATE.md. This file keeps only the 10 most recent LANDED blocks (rotation law:
# docs/TASK_CONTRACT.txt step (c); guard: scripts/gate.sh size check).

---
# Finished-work history lives in docs/LANDED-ARCHIVE.md; grep it there,
# not in STATE.md. This file keeps only the 10 most recent LANDED blocks (rotation law:
# docs/TASK_CONTRACT.txt step (c); guard: scripts/gate.sh size check).

---
# Finished-work history lives in docs/LANDED-ARCHIVE.md; grep it there,
# not in STATE.md. This file keeps only the 10 most recent LANDED blocks (rotation law:
# docs/TASK_CONTRACT.txt step (c); guard: scripts/gate.sh size check).

---
# Finished-work history lives in docs/LANDED-ARCHIVE.md; grep it there,
# not in STATE.md. This file keeps only the 10 most recent LANDED blocks (rotation law:
# docs/TASK_CONTRACT.txt step (c); guard: scripts/gate.sh size check).

---
# Finished-work history lives in docs/LANDED-ARCHIVE.md; grep it there,
# not in STATE.md. This file keeps only the 10 most recent LANDED blocks (rotation law:
# docs/TASK_CONTRACT.txt step (c); guard: scripts/gate.sh size check).

---
# Finished-work history lives in docs/LANDED-ARCHIVE.md; grep it there,
# not in STATE.md. This file keeps only the 10 most recent LANDED blocks (rotation law:
# docs/TASK_CONTRACT.txt step (c); guard: scripts/gate.sh size check).

---
# Finished-work history lives in docs/LANDED-ARCHIVE.md; grep it there,
# not in STATE.md. This file keeps only the 10 most recent LANDED blocks (rotation law:
# docs/TASK_CONTRACT.txt step (c); guard: scripts/gate.sh size check).

---
# Finished-work history lives in docs/LANDED-ARCHIVE.md; grep it there,
# not in STATE.md. This file keeps only the 10 most recent LANDED blocks (rotation law:
# docs/TASK_CONTRACT.txt step (c); guard: scripts/gate.sh size check).

---
# Finished-work history lives in docs/LANDED-ARCHIVE.md; grep it there,
# not in STATE.md. This file keeps only the 10 most recent LANDED blocks (rotation law:
# docs/TASK_CONTRACT.txt step (c); guard: scripts/gate.sh size check).

---
# Finished-work history lives in docs/LANDED-ARCHIVE.md; grep it there,
# not in STATE.md. This file keeps only the 10 most recent LANDED blocks (rotation law:
# docs/TASK_CONTRACT.txt step (c); guard: scripts/gate.sh size check).

---
# Finished-work history lives in docs/LANDED-ARCHIVE.md; grep it there,
# not in STATE.md. This file keeps only the 10 most recent LANDED blocks (rotation law:
# docs/TASK_CONTRACT.txt step (c); guard: scripts/gate.sh size check).

---
# Finished-work history lives in docs/LANDED-ARCHIVE.md; grep it there,
# not in STATE.md. This file keeps only the 10 most recent LANDED blocks (rotation law:
# docs/TASK_CONTRACT.txt step (c); guard: scripts/gate.sh size check).

---
# Finished-work history lives in docs/LANDED-ARCHIVE.md; grep it there,
# not in STATE.md. This file keeps only the 10 most recent LANDED blocks (rotation law:
# docs/TASK_CONTRACT.txt step (c); guard: scripts/gate.sh size check).

---
# Finished-work history lives in docs/LANDED-ARCHIVE.md; grep it there,
# not in STATE.md. This file keeps only the 10 most recent LANDED blocks (rotation law:
# docs/TASK_CONTRACT.txt step (c); guard: scripts/gate.sh size check).

---
# Finished-work history lives in docs/LANDED-ARCHIVE.md; grep it there,
# not in STATE.md. This file keeps only the 10 most recent LANDED blocks (rotation law:
# docs/TASK_CONTRACT.txt step (c); guard: scripts/gate.sh size check).

---
# Finished-work history lives in docs/LANDED-ARCHIVE.md; grep it there,
# not in STATE.md. This file keeps only the 10 most recent LANDED blocks (rotation law:
# docs/TASK_CONTRACT.txt step (c); guard: scripts/gate.sh size check).

---
# Finished-work history lives in docs/LANDED-ARCHIVE.md; grep it there,
# not in STATE.md. This file keeps only the 10 most recent LANDED blocks (rotation law:
# docs/TASK_CONTRACT.txt step (c); guard: scripts/gate.sh size check).

---
# Finished-work history lives in docs/LANDED-ARCHIVE.md; grep it there,
# not in STATE.md. This file keeps only the 10 most recent LANDED blocks (rotation law:
# docs/TASK_CONTRACT.txt step (c); guard: scripts/gate.sh size check).

---
# Finished-work history lives in docs/LANDED-ARCHIVE.md; grep it there,
# not in STATE.md. This file keeps only the 10 most recent LANDED blocks (rotation law:
# docs/TASK_CONTRACT.txt step (c); guard: scripts/gate.sh size check).

---
# Finished-work history lives in docs/LANDED-ARCHIVE.md; grep it there,
# not in STATE.md. This file keeps only the 10 most recent LANDED blocks (rotation law:
# docs/TASK_CONTRACT.txt step (c); guard: scripts/gate.sh size check).

---
# Finished-work history lives in docs/LANDED-ARCHIVE.md; grep it there,
# not in STATE.md. This file keeps only the 10 most recent LANDED blocks (rotation law:
# docs/TASK_CONTRACT.txt step (c); guard: scripts/gate.sh size check).

---
# Finished-work history lives in docs/LANDED-ARCHIVE.md; grep it there,
# not in STATE.md. This file keeps only the 10 most recent LANDED blocks (rotation law:
# docs/TASK_CONTRACT.txt step (c); guard: scripts/gate.sh size check).

---
# Finished-work history lives in docs/LANDED-ARCHIVE.md; grep it there,
# not in STATE.md. This file keeps only the 10 most recent LANDED blocks (rotation law:
# docs/TASK_CONTRACT.txt step (c); guard: scripts/gate.sh size check).

---
# Finished-work history lives in docs/LANDED-ARCHIVE.md; grep it there,
# not in STATE.md. This file keeps only the 10 most recent LANDED blocks (rotation law:
# docs/TASK_CONTRACT.txt step (c); guard: scripts/gate.sh size check).

---
# Finished-work history lives in docs/LANDED-ARCHIVE.md; grep it there,
# not in STATE.md. This file keeps only the 10 most recent LANDED blocks (rotation law:
# docs/TASK_CONTRACT.txt step (c); guard: scripts/gate.sh size check).

LANDED tQ11-YAWTRIG-STATIC 2026-12-24 (THE MOUSE->MSG-50 YAW TRIGGER CHAIN
IS CLOSED STATICALLY + THE GATE STATE IS MEASURED IN A SAVE; THE YAW RATE
STAYS OPEN; THE NEBULA-4 RIG FAILURE IS EXPLAINED). Static pass over
work/r331_disasm.txt + one save-side runtime read (scripts/tQ11YAWTRIG_dump.py,
scripts/tQ11YAWTRIG_vtbl.py; law docs/re/_wip_tQ11YAWTRIG.md F1-F8, law
summary ships.md S78). PROVED: (1) TRIGGER CHAIN with roles (D46): INT33
fn_0x2a744 left-EDGE sets [ds:0x484dc]=-1 (press AND release edges; a HELD
button posts ONE msg 4 per edge, fn_0x2a7c4 clears the flag when the state is
unchanged) -> pump fn_0x54650 gate 0x54981 -> fn_0x56b5c msg-4 broadcast ->
PREDICATE gate 0x56c1a [w+0x35]!=0 -> generic widget msg-4 arm fn_0x30e0e
rect-test on the CHILD's OWN rect [w+8..0x14] -> 0x30ecb fn_0x56ca4 TARGETED
post of [w+0x45] (=50 BATROTLEFT, windows.txt) to parent slot [w+0x63] ->
BatModeWnd handler 0x1aef8 arm 0x1b3ab -> 0x1b3cc TOGGLES win+0x4f2f bit0 PER
PRESS (msg 51 bit1 at 0x1b417) — the vendor rotate is a TOGGLE per click, not
hold-to-spin ("hold byte" is a misnomer). Whole-image msg-50/51 literal
census: 4 sites, NONE is the mouse. (2) ships.md S58(3a) CORRECTED at the
byte level: the 0x56c34 child rule is msg<=2 SKIP / msg>2 DELIVER (0x56c3a
`cmp edx,2; jle 0x56c49`) — the OPPOSITE of the recorded "msg>2 child
skipped"; the universal gate is [w+0x35] at 0x56c1a (msg 1/0xe exempt). S58's
live zero-witness observations stand; its static justification (3a)/(3b) does
not (the rect test runs on the child's rect, not the parent's). (3)
ACTIVATION LAW closes the F2 residue: msg 0xe is the CHILD-REACHING activator
(gate exemption 0x56c2f + handler arm 0x30dbb sets [w+0x35]=-1,[w+0x39]=-1),
posted to the WHOLE new group at group-open 0x5548c (after the fn_0x57284
slot-table copy); msg 2 (arm 0x30d63) deactivates at close. A widget is live
IFF its group is the active group ([core+0x4226]>>16). (4) MEASURED save
49.sav (H=0x88, P0=0x1bf450): live BATROTLEFT record at linear 0xfe5b80
(rect 479,403-493,433, unique hit): [rec+0x45]=50, [rec+0x63]=0x3f parent
slot, [rec+0xa7]=0x247cb8 with slot2 == fn_0x336b4 (generic-widget handler
CONFIRMED live), [rec+0x35]=0 INACTIVE — 49.sav is a SYSTEMS sitting, so the
bat group is not active. THIS IS THE RUNTIME EXPLANATION of the NEBULA-4 rig
failure F7: synthetic clicks landed while the bat group was inactive, so msg
4 hit the 0x56c1a skip and never reached the rect test. NOTATION TRAP
(ships.md S78(5)): the ctor store [w+0xa7]=0x5c40 (0x33724) is a CLASS INDEX
into the DS class table (live vptr 0x247cb8 = DS+0x5cb8 region), NOT a
file-offset vtable — reading "vtable at file offset 0x5c40" from the restored
image yields code-byte garbage; read vtables from SAVE runtime bytes.
HONEST NEGATIVE: the yaw RATE is still UNMEASURED (no rig run this iteration;
D46 bars porting a rate without the rig witness) — tQ11-YAWRATE row STAYS
OPEN, but the route is now stated (queue): active bat group + ONE press in
the rect + bank win+0x4e46 per pump pass at 0x1ca00. The queued
tQ11-YAWTRIG-STATIC task is DONE; rig recipe handed to tQ11-YAWRATE.
COLLATERAL: playtest-10 ruling (2026-12-24 01:59, docs/DECISIONS.md) landed
mid-iteration — its items are now the flat queue head (tP10-LOAD first:
load-a-save drops to title / Return-to-game resumes a day-0 no-species game).

LANDED tPUSH9 2026-12-24 (PLAYTEST-10 BUILD PUSHED TO PUBLIC main 262b399 ->
c941259 FAST-FORWARD; RELEASE BUILD WARNING-FREE AFTER ONE DEAD-FLAG FIX; THE
RULING PAGE CARRIES THE PLAYTEST-10 READY NOTE). USER STEERING 2026-12-23:
"getting close to a good checkpoint for another playtest... queue another push"
— this iteration IS the push (procedure = tPUSH6/tPUSH8 legs; full detail
docs/re/_wip_tPUSH9.md F1-F7). F1 token probe HTTP 200. F2 the Release export
build caught test_planetlayout_tq11planetpos.cpp:182 sawAllCounts
set-but-unused (the checked assertion sawMulti unchanged; fix aba04624, suite
1111/0 before+after) — tPUSH8 F2's Release-oracle class, 2nd occurrence, and
the CMake root is rewrite/ not the repo root (root cmake .. fails, hit once).
F3 CHANGELOG audit: all 18 rewrite/src commits since 2681c9e1 already carry
player-facing lines; the test-only fix ships no behaviour so gets none. F4
export vendor-free (ls-files vendor-pattern 0; trap: unanchored game/ grep
matches rewrite/src/game/ — anchor at ^), identity one Weyland Smith line,
fast-forward proven via merge-base --is-ancestor BEFORE push, lease read LIVE
at push time, --force-with-lease push -> "262b399..c941259", askpass helper
mode-700 deleted after, token never on disk in any log. F5 FRESH-CLONE
verification at the pushed tip: vendor 0, Release build 0 warnings, run_tests
1111 tests 554 skipped 0 FAILED. F6 ruling page rebuilt
(scripts/tP10_ruling_page.py -> work/r1/d1page/index.html, old sheet kept as
index-d19r.html, live on :8613 GET-verified): playtest-10 feedback ask,
nothing pre-checked, POST round-trip verified against a SCRATCH DECISIONS on
port 8619 (scratch server killed, port verified closed, real DECISIONS.md
git-clean). BANKED TRAP: this host's curl routes through proxy
172.29.254.13:3128 — LAN URLs (http://192.168.8.11:8613/) time out HTTP 000
through it while the server is healthy; verify LAN pages with curl --noproxy
<host>. WHAT THE PLAYTESTER SHOULD LOOK AT (the READY note content): ships in
transit visible at recorded positions (the day-1253 Atropos case), planet
layout table, ship-completion popup, music cycling, research hover ETA,
zero-switch launch + scripts/setup_data.sh. F7 LEDGER: no OQ row closed
(publish+handoff iteration — honest negative). NEXT: tQ11-YAWTRIG-STATIC
(the queue head the steering note deferred to).

LANDED tQ11-NEBULA-4 2026-12-23 (THE BG2-C NEBULA DISPLAY GATE IS MEASURED:
GATE OFF HIDES THE NEBULA PICTURE — THE PORT'S UNCONDITIONAL DRAW MATCHES THE
SHIPPED DEFAULT; THE YAW-HOLD INPUT EDGE IS REFUTED FOR SYNTHETIC CLICKS AT
THE RECORDED RECT). W2 CLOSED AT MEASUREMENT (rig run tQ11NEB4-20261223-233211,
scripts/tQ11NEB4_rig.py, docs/re/_wip_tQ11NEBULA4.md F6): live pair on the dbg
rig with PROOF OF REPAINT — gate win+0x504a written 0 (SM D:0, read-back 0x0)
vs ON (SMV b:ff ff ff ff, read-back 0xffffffff; the SM/SMV D:/d: EXPRESSION
FORMS for -1/0xffffffff WRITE ZERO while reporting hdr OK — read-back-verify
EVERY dbg write, F2), identical repaint-pulse input both windows; diff
OFF-vs-ON = 1010 px ALL inside ONE 59x72 bbox x205..264 y162..234 = one
nebula item's 72x63 record footprint, ALL 1010 brighter ON (nebula pixels
present ON, absent OFF at repaint; vision-confirmed spiral-galaxy picture in
the ON crop, black in the OFF crop). Caveat measured too: a click repaints
only the clicked item's dirty rect, so stale ON pixels survive OUTSIDE it —
the cull acts at repaint of the item's rect, matching static PREDICATE 0x1a87f
(cmp BYTE[esi],4 / cmp DWORD[eax+0x504a],0 / je skip) inside visibility
predicate 0x1a4f8 (callers 0x1d893/0x1d8a7/0x1d92f, the frame painter —
PRESENTATION role). Gate default 0xffffffff in 786/786 saves = the vendor
draws nebulae; NO port change. W1 HONEST NEGATIVE (F7): xsend clickdn
(press-only, run 222734) AND click (press+release, run 233211) at the
windows.txt BATROTLEFT rect (479,403)-(493,433) both leave hold byte
win+0x4f2f = 0x00 and the rot leg (BP 0x1ca00, single caller 0x1b531,
reachable ONLY with hold bit0|bit1) fires ZERO — while canvas clicks repaint
fine, so input reaches the window but the button's SENDMESSAGE 50 does not
follow from a raw click at its recorded rect; the WM hit-test/dispatch that
posts 50/51 is UNREAD (candidate: handler prologue 0x1b3ab [ebp+0x39]!=-1
help-mode swallow into 0x2a428 ebx=0x2e5 HELPINDEX batspin). YAW RATE stays
UNMEASURED; entry yaw 32.0000 deg re-confirmed a THIRD time (run 7 enter stop,
mat0 0.848048). HARNESS (F8): dbg-build BREAK crash ("corrupted double-linked
list", runs 5/6 of 7 — relaunch is the mitigation, do not re-arch settle
timing); diff_px indexes a FIXED 640x480 grid (crop+diff => IndexError; diff
full frames or re-diff crops in numpy); entry walker hover re-fire is
stochastic (run 4 3/3 misses vs 2/3/7 first-try). Ledger: OQ-SYSSCR BG2-C
CLOSED (the named seam now carries the measured gate pair + the yaw-trigger
negative); row stays OPEN on its other named seams. NEXT: tQ11-YAWTRIG-STATIC
(the msg-50/51 poster, static first).

LANDED tQ11-SHIPARM-PORT 2026-12-23 (THE SYSTEM VIEW'S SHIPS NOW STAND ON
THEIR MEASURED RECORD TRIPLE; THE GOLDEN-ANGLE SCATTER IS DEAD). Ported the
closed law (tQ11-SHIPARM-1 W1b): ShipInTransit carries posX/posY/posZ (the
vendor +0x9e/+0xa2/+0xa6 analog; save format v2->v3, the reader refuses v2),
systemShipObjects projects the triple through the pinned field affine with the
record y consumed as Yw DIRECTLY (z-arg = (0.125*zoom - y)/160) — the W0 fit
(_wip_tQ11SHIPARMPORT.md) reproduces the 3 banked paint witnesses to <=1 px
and item+0x2f depth EXACT (0.00 delta on 3/3) at the capture camera zs =
kSysZoomDistanceRecord/7453.4917; a reproduction that substitutes the RECORD
zoom constant for the capture's D = [win+0x4f1a] 7453.4917 shows a CONSTANT
-401.86 depth delta — a units trap, not a refutation (the port zs is the
magnification INVERSE). THE SCATTER IS REFUTED, NOT RETUNED: the witness
lift/r ratio is NOT constant (1.262..1.777 over the 13, W1) so no lift/r law
could match; sysShipLayout + kSysShipRadiusMin/Max/LiftRatio DELETED. THE
ARRIVAL SEED is ported from the runtime decode (scripts/tQ11SHIPARMPORT_
jittersign.py, save-60 runtime bytes): x,z = snap(LCG%200) NON-NEGATIVE (the
idiv dividend (state>>16)&0x7fff is non-negative — sar edx,0x1f fills 0; the
jitter is ONE-QUADRANT [0,200), NOT +-(200,200)), y = q(-200.0) = -192 EXACT
([0x242aee] read back exact), snapped by the S68 quantizer (ties away from
zero); fires ONLY on the march arrival leg (the 0x21f77 state 5->4 guard), on
an isolated shipPosLcg_ stream (salt 0x9e51, named non-port per colonLcg_).
RESIDUES NAMED NOT FILLED (W4): (a) the lane-ENDPOINT triple's frame is
UNMEASURED — the seed uses the STAR ORIGIN (W3: the affine applies no
target-subtract to the kind-2 arm and the star projects at the pinhole
centre); this session's lane-pool probe at ds:0x16147 read count 641 != 58 =
WRONG STRUCTURE (resolve via each star's name+0x10 sub-struct, queue row);
(b) the aggregate model has NO in-system walk, so a seeded ship HOLDS at its
seed while the 13 witnesses sit 3.6..12.3 cells out because the VENDOR'S WALK
commits move +0x9e every turn — per-ship walk = OQ-019 territory. PINS:
shipfield_triple_witness_pin_tq11shiparmport (the 13 triples -> the 3 banked
witness rows + depth-exact + mutation guards on the y-consumption form) and
shipfield_arrival_seed_band_tq11shiparmport (band {0..192}/32 + y == -192);
P3 re-pinned from the retired scatter to the witness triples (12 lifted + the
1 plane-level ship y=960 -> pal114 side, matches the measured f1f=0 census).
Suite 1111/0; gate green. D46: TRIGGER = the march arrival (0x21f58 tail),
PREDICATE = the state 5->4 guard, RESOLVER = the quantizing store 0x49aa8 —
the chain terminates in the seeded store; the built-ship default (0,0,0) =
star origin is a DOCUMENTED DEFAULT (kind-3 birth never runs the placement
tail), not a measured law. OQ-SYSSCR ship-position sub-seam CLOSED at
measurement+port; W4(a)/(b) stay open in the queue/OQ-019.

LANDED tQ11-SHIPARM-1 2026-12-23 (SHIP FIELD POSITION IS THE RECORD TRIPLE
rec+0x9e/+0xa2/+0xa6 — AUTHORITATIVE, NOT A PAINTER CACHE — AND THE VENDOR'S
ARRIVAL PLACEMENT LAW IS READ OFF RUNTIME BYTES). tQ11-BODYLIFT W2 revived the
kind-2 (ship) arm of the field-position law (its earlier "misses all 13" was
the +0x88 linear->blob addressing error) and left ONE question: is the triple
the authoritative world position or a projection cache the painter writes?
THREE INDEPENDENT MEASUREMENTS CLOSE IT AS AUTHORITATIVE (docs/re/
_wip_tQ11SHIPARM.md W1/W1b; instruments scripts/tQ11SHIPARM_cache.py,
tQ11SHIPARM_savelegs.py, tQ11SHIPARM_place.py, all runtime-bytes-from-save per
tNOTATION-1, H=0x88 P0=0x1bf450 from 54.sav): (i) WRITER CENSUS — 36 writers of
+0x9e/+0xa2/+0xa6 across obj0, ZERO inside the paint region [0x1a000,0x1f000),
while the paint region READS the triple 7x: 0x1a00f/0x1a017/0x1a020 copy
[[esi+1]]+0x9e.. to window scratch [edi+0x4f8c] then 0x1a039 add ebx,0x9e ->
call 0x17694 walks the stride-0x35 item array matching [eax+1]==rec ptr;
0x1c6a9/0x1c6b6/0x1c6c3 stage the triple into projection scratch [esp+0xb8/c0]
(the [esi+1] record-pointer shape confirms the item-array form tQ11-BODYLIFT
measured); (ii) LATTICE STAMP — all 13 banked kind-2 triples (paint dump
tP9SHIPGONE-20261222-145312 W3) are exact multiples of 32 on x, y AND z, the
ships.md S68 quantizer stamp — a view-space cache cannot be world-32-aligned;
(iii) PAINT DID NOT WRITE — the yaw-32 scratch capture 20261223-013650 painted
the system view then saved, and its save is BYTE-IDENTICAL to the never-painted
live save at the same turn 1086 across all 26 ship slots (state+triple). BONUS
LAW (W1b): the arrival placement is FUN_00021f58 tail 0x21f77..0x2202f — on
state 5->4 the triple := lane endpoint ([lane+0x08] if edi==[lane] else
[lane+0x14]) + (LCG%200 X, const [0x242aee]=-200.0 Y, LCG%200 Z) through
quantizer 0x49aa8; the 13 witnesses sit outside that band because they have
been walking since arrival (0x4a89c/0x4a8af). PORT HALF NOT DONE: sysview.cpp
systemShipObjects still scatters by sysShipLayout (sysview.h:1010) because
ShipInTransit (campaign.h:221) carries no position while shipsim.h:186
Ship::pos[3] already is the +0x9e analog — queued as tQ11-SHIPARM-PORT with
the bridge pattern (campaign_fleet_bridge.cpp:190/:220). Ledger: OQ-SYSSCR
kind-2 ship-arm residue updated (cache question CLOSED AT MEASUREMENT, port
half OPEN). No rewrite/src change this iteration; gate green; rig note: guest
dosbox pid 1037496 still live, turn frozen 1086 (idle polling, not a sitting).


LANDED tQ11-BODYLIFT 2026-12-23 (THE PLANET BODY LIFT IS THE CAMERA HEIGHT;
THE 2.5-CELL CONSTANT IS MEASURED DEAD AND DELETED, AND THE SAME ADDRESSING FIX
THAT SETTLED IT REVIVES THE "MISSING" SHIP FIELD-POSITION LAW). ONE MEASUREMENT
SETTLED THE CONTRADICTION tQ11-PLANETPOS-PORT left standing. The three kind-1
(planet) items of the banked tP9SHIPGONE-20261222-145312 W3 paint dump (items
3/4/5 = Atropos I/II/III; WORD y @item+0x29, depth FLOAT @+0x2f, record ptr
@+1 -> save-blob offset linear+0x88; stride-123 record x@+0x00 z@+0x08 y=0
name@+0x24) DRAW at rows 216/258/234. Projecting each record's own triple at
CAMERA HEIGHT gives 215/258/234 — <=1 px, subpixel floor — and the DEPTH WORD
is exact on all three (8012.57/6726.38/7398.75), which is what makes the row a
discriminator and not a mis-read record. The fixed 2.5-cell lift gives
257/307/279, i.e. 41..49 px WRONG on every body. So W5 was right, tSYSZOOM F7
law (c) is REFUTED for planets, and its premise was a category error twice
over: (i) row 239 is the camera-height row ONLY AT THE WORLD ORIGIN (F5's own
sun result), so "row 284 sits 45 px below 239" measured DEPTH, not height —
Atropos I actually draws 23 px ABOVE 239; and (ii) the (287,284) "witness" is
the PORT'S OWN retired fit-gauge click coordinate (test_sysfield_tsysscr2.cpp
:99-103, _wip_tSYSSCR2.md:225), never a vendor row — a law was inferred from
the port's own output under a gauge t631-SYSZOOM itself retired. LANDED:
kBodyLiftCells DELETED from ui/sysview.h (no src/ consumer remained);
F7 amended in place with the refutation and both failure modes (arms (a)/(c)
and the sun's law-(b) assignment are untouched — lane stubs really are
zoom-free, 0x1c607); new pin test_planetlayout_tq11planetpos.cpp P6 pins the
camera-height rows AND a >25 px MINIMUM miss for the 2.5-cell lift so the
constant cannot be quietly restored; test_sysfield_tsysscr2 re-pinned
(284,285)->(285,239); test_sysdepth_tp9sysdepth1 re-pointed at
sysSunHeightCells; test_syszoomlaw_t631syszoom's spread probe moved to a plane
point (its old Y=0 probe was itself latent-wrong — a Y=0 point is
zoom-INVARIANT per F2, so its b.y<a.y check could never have held; now Y=3).
Suite 1109/0, gate green. INSTRUMENT TRAP (cost the first three runs): the
stride-123 planet table stores names as "Name I\0" then BARE "II\0"/"III\0"
continuations, so anchoring the table on the longest regex name-chain starts 6
RECORDS EARLY (0x26d103 = Vega I's NAME field, not its record base) and
mis-keys every row silently; anchor on name@rec+0x24 AND a finite rec+0x00
triple (145/145 records, 20/20 capture saves). THE SAME 0x88 FIX REVIVED A DEAD
ROUTE: the kind-2 (SHIP) arm, recorded by tQ11-NEBULA-3 as "+0x9e read MISSES
all 13 banked ships, best ~29 px", in fact fits 13/13 EXACTLY (max |dx|=|dy|=
1 px, depth exact) from FLOAT[rec+0x9e]/+0xa2/+0xa6 through the same affine,
identity permutation, Yw NOT negated — the old read used the item's guest
LINEAR pointer as a save-file offset. Queued as tQ11-SHIPARM (cache vs
authoritative first; do NOT port on the fit alone). Law doc docs/re/
_wip_tQ11BODYLIFT.md W0/W1/W2; instrument scripts/tQ11BODYLIFT_rows.py.

LANDED tQ11-PLANETPOS-PORT 2026-12-23 (PLANETS NO LONGER DRAW ON THE PORT'S
INVENTED GOLDEN-ANGLE SPIRAL — THEY DRAW ON THE VENDOR'S MEASURED LAYOUT
TABLE, AND THE W4 "UNIFORM STEP" POPULATION MODEL IS REFUTED). THE PORT TASK
INHERITED FROM tQ11-PLANETPOS-VERIFY said to synthesise positions from a
per-system uniform radius step (W4). MEASURING THAT MODEL INSTEAD OF CODING IT
REFUTED IT. Census scripts/tQ11PLANETPOS_poolcensus.py (locate the stride-123
planet record array BY STRUCTURE — name regex '^([A-Za-z].*) (I|V?X?X?|IX|IV)$'
at rec+0x24, then verify the neighbours are the next numerals; DO NOT hardcode
a record base, the 0x26d0df that worked on save 46 is wrong for most saves;
x at rec+0x00, z at rec+0x08 EACH FOLLOWED BY A ZERO DWORD, so
struct.unpack_from('<ff',rec,0) silently reads +0x04 and reports garbage — that
bug cost this iteration two false "pool" readings): 332 saves / 2039 clean
systems / 5953 planets in 11 game lineages. FINDINGS: (a) radius monotonically
increases with the orbit numeral in 2037/2039 systems; (b) the radii for a
given (FAMILY, COUNT) are ONE FIXED VECTOR — 15 ladders, max spread across all
332 saves 0.058 units = 0.0004 field cells; (c) THE AZIMUTHS ARE TABLED TOO —
exactly 3 distinct azimuth sequences per (family,count), so 45 layouts total,
and a whole game uses ONE set; (d) SET A is equiangular (0, 360/n*k), SETS B/C
irregular and consistent with NO formula over 30 candidate families; (e) the
family is per-system (544/672/896 = 22.5/42.6/34.8 pct) and the set is per-game
(72 all-A saves, 23 all-C, 2 all-B out of 100) and is NOT a function of the
galaxy seed — two dirs sharing one galaxy differ in set. W5's 3-witness
reproduction is unaffected (it read the record directly). PORT: mapgen.h now
carries the measured table kPlanetFieldRadiiUnits/kPlanetFieldAzimuthDeg
(generated from work/r1/tQ11_layout_table.json, not hand-transcribed) and
generate() fills Planet::fx/fz from it, leaving only two random choices
(set per game, family per system, both splitmix64(seed,slot) so rng_ and gate
3l byte-identity are untouched); sysview.cpp systemOrbits() projects
(fx/160, fz/160) through the field camera; orbitAngle/orbitRadius are DEAD for
planets (still pinned by test_sysview_t410 as the historical law; kGoldenAngle
stays live for ship placement, which has no position datum). TRIGGER: UNKNOWN
and stays UNKNOWN — the census is a cross-section, not a generator; this port
reproduces the vendor's OBSERVABLE position law, it does not claim the vendor's
draw. Pins rewrite/tests/test_planetlayout_tq11planetpos.cpp x5 (P1 table
fidelity incl. the equiangular SET A and the 2 irregularities; P2 every
generated planet lands on a table entry for its own count, 4 seeds; P3 the
golden-angle spiral is gone AND no planet is at the centre; P4 one set per game;
P5 all planets project inside BatModeWnd at rest zoom and at 0.3162x). Suite
1108/1108, gate ALL CHECKS PASS. OPEN SEAM CARRIED (docs/re/_wip_tQ11PLANETPOS.md
W8): the BODY LIFT — W5 (camera height, 3/3 witness reproduction, depth exact)
and tSYSZOOM F7 (planets NOT camera-height, kBodyLiftCells=2.5, cites the same
0x1c404) contradict; the port follows W5, so kBodyLiftCells is now referenced
by no code path while its claim is still live in docs. Resolve before trusting
planet sprite rows.


LANDED tQ11-PLANETPOS-VERIFY 2026-12-23 (THE PLANET FIELD-POSITION LAW IS
RE-VERIFIED 3/3 WITH CORRECTED RECORD TRIPLES; THE PORT FORM IS NOW PINNED —
THE PORT ITSELF IS THE NEXT TASK). The STATE premise that the NEBULA-3
witnesses rec 0x258195/0x2589f6 were PLANETS was a KIND MISLABEL: those
stride-39 mirrored-triple records are STAR-LANE stubs (tSYS2LANES law, rec+0
= current-star pointer, already ported as systemLaneDrops). The PLANET items
in the SAME W3 dump (kind-1, items 159/212/265 of
MEM_W3_PAINT#0_ITEMS_000000_00FE18F0.BIN, rec ptr at item+1, file offset =
linear + 0x88) point into the stride-123 planet table (name at rec+0x24 — the
r1_planet_layout.py +0x20 offset is off by 4 for this table): Atropos
I/II/III at rec file offsets 2544577/2544700/2544823 of capture-dir save
46.sav. MEASURED LAW (3/3, depth exact): planet record float x@+0x00, z@+0x08,
y=0 (all 145 planets y=0.0); at the captured yaw-0 tilt camera
czm = D + cos(th)*z, sx = 229 + floor(f*x/czm+.5), sy = 232 +
floor(f*(t - sin(th)*z)/czm+.5) reproduces the W3 item words x WORD +0x27 /
y WORD +0x29 / depth FLOAT +0x2f to <=1 px with depth EXACT (8012.57/6726.38/
7398.75). PORT FORM VERIFIED: fieldProject(fc, x/160, z/160 rotated by fc.yaw,
sysSunHeightCells(fc.zs)) == obs+(7,7) (the rect-origin add, tSYS2FOCAL-3
F2/F3) on all three — the vendor forces bit-0x10 items to CAMERA height
(0x1c404, [win+0x1d22]=0), so the port's kBodyLiftCells=2.5 is refuted and
the stalk hangs from the body point to the plane point. POPULATION CENSUS
(50 systems/145 planets, capture-dir save 46.sav; scripts/tQ11PLANETPOS_census.py):
radius strictly monotone in orbit index 50/50, first radius 3.40..5.60 cells,
per-system CONSTANT gap 1.957..2.200 cells, azimuth full circle, y=0 always;
the generator that WRITES x/z is still TRIGGER: UNKNOWN (D46) — the port
synthesises from its own seed via the t399 splitmix pattern, a named seam,
not claimed vendor. The port's golden-angle spiral (sysview.cpp:301-318) is
REFUTED as vendor law; the port task (Planet x/z fields + mapgen synthesis +
camsave + systemOrbits rewrite + numeric pins) is the NEXT ACTION. Full law:
docs/re/_wip_tQ11PLANETPOS.md W0-W5. OQ-SYSSCR's per-planet-field-position
seam: render law CLOSED, population law stays open — row STAYS OPEN.

LANDED tQ11-NEBULA-3 2026-12-23 (THE PLANET FIELD-POSITION LAW IS CLOSED —
RIG-FREE, FROM THE BANKED CAPTURE; NEBULA-2'S NEGATIVE WAS AN OFFSET ERROR).
The D44 "per-planet field position" seam is CLOSED AT MEASUREMENT at the render
level, no rig session needed: the tP9SHIPGONE W3 item dump + W4 window dump are
ALREADY a same-instant witness; tQ11-NEBULA-2's F2 fit failed because F1 read
the item projected words one word late. CORRECT ITEM FIELDS (painter stores):
x WORD item+0x27 (store 0x1c571), y WORD item+0x29 (0x1c57c), depth FLOAT
item+0x2f (0x1c587), kind BYTE item+0, record ptr DWORD item+1, flags BYTE
item+0x33. LAW (disasm 0x1c607 arm select + 0x53324 view matrix + 0x1c43d
target subtract + 0x53374 pinhole; docs/re/_wip_tQ11NEBULA3.md F2): the planet's
painted position is the PLANET RECORD'S OWN world triple — rec+0x08 when item
flags33 bit0 is SET, rec+0x14 when CLEAR (the pair members are exact negations;
the bit picks the sign; NOT bit 0x10 as NEBULA-2 F1 claimed) — fed RAW (no
star-subtract; the 0x1c43d target is the viewed star at the system origin,
witnessed: the star item projects at EXACTLY the pinhole centre 229,232 with
depth EXACTLY win+0x4f1a) through M=win+0x4e46, f=win+0x4e6e, centres
win+0x4f20>>16 / win+0x4f22>>16, depth out = z + win+0x4f1a. WITNESS (banked
W3+W4 same instant + playcap autosave 46.sav B=0x1bf4d8): rec 0x258195 via
+0x08 -> pred (96.85,376.84) d 7731.968 vs painted (98,377) d 7731.97; rec
0x2589f6 via +0x14 -> pred (335.03,64.38) d 8219.714 vs painted (335,65) d
8219.71 — sub-pixel both, depth exact; residual = the two-stop dump skew.
NEGATIVES BANKED: the kind-2 ship +0x9e arm read MISSES all 13 banked ships
(best ~29 px — ships interpolate elsewhere, do NOT port ship placement from
this law); the 0x7414 kind jump table is NOT flat-decodable from
ascend_payload.bin (no 8-dword code-range table anywhere in the file — arms
identified by disasm reachability + the fit instead; do not re-try); payload
file offset == disasm address (verified, base 0). OPEN RESIDUES: what WRITES
the planet triple pair and sets flags33 bit0 (population law, no TRIGGER known
— D46 blocks inventing it); the port change itself is the NEXT ACTION
(tQ11-PLANETPOS-PORT). Rig legs W1/W2 from NEBULA-3 survive in the QUEUE
unchanged. Ledger: OQ-SYSSCR updated (the NEBULA-2 D44 negative marked
SUPERSEDED with the offset-error cause named).
LANDED tQ11-NEBULA-2 2026-12-23 (SYSTEM-VIEW ENTRY ON THE DBG RIG WORKS; THE
ENTRY CAMERA IS YAWED EXACTLY 32.00 DEG; THE D44 +0x14 TRIPLE IS REFUTED AS
THE PAINTER'S SOURCE; BG2-C PAIR INVALID-BUT-SCOPED). Rig run work/r1/
tQ11NEB2-20261223-013650 (scripts/tQ11NEB2_session.py, scratch copy, dbg rig
disp 97 port 55997): ENTRY MEASURED — the fleet-list scroll word WORD
win+0x8cd read DIRECTLY at a break (the hover-warp re-fire route is DEAD: 3
attempts 0 walker fires, run 1) + gutter clicks (615,300) down/(615,150) up
step it 0->10 (one transient garbage read 29295, retry-on-sane); fleet row 13
(ship rec 0x27ee37 state WORD +0x58==4 in-transit) at scroll 10 sits at
visible slot 3, click (200,415) -> dispatch 0x51ff6 SET-STATE 16 ENTERS the
system view (screenshot 10_system_view_entered.png). The q11_item leg 0x1db6e0
fired on entry: kind-0 star stop, and its win+0x4e46 matrix =
(0.848048,0,0.529919 / 0.167575,0.948683,-0.268176 / -0.502726,0.316228,
0.804529), det 1.0, rows unit — decomposes to YAW atan2(m02,m00) = 32.0000
DEG EXACT + pitch asin(m21) = atan(1/3) = 18.4349 deg EXACT, m01 exactly 0.0.
FIRST non-identity camera matrix ever witnessed (BG2-B: identity in 786/786
banked saves) — a banked save's BatModeWnd is a never-entered shell, and the
entry yaw is degree-quantised like the 0x1ca00 pump's edx*ds:0x9f108 space.
D44 OFFLINE HALF (scripts/tQ11NEB2_records.py, offline over the tP9SHIPGONE
W3 paint dump + same-scenario autosave): the two kind-3 planet records
0x258195/0x2589f6 carry a triple AND ITS EXACT NEGATION at +0x08/+0x14
(magnitudes 2098.4/2099.6 — lane-space, not intra-system); NEITHER kind-3
item has flag bit 0x10 so BOTH take the bit-clear arm 0x1c63c whose source is
[rec+0x14..]; but NO sign/scale/star-subtract convention reproduces the
painter's own projected outputs (best residual 157 px / 485 px, the two items'
implied rotated vectors DISAGREE IN SIGN under every single convention) — the
+0x14 pair is NOT the field position the painter consumes; and the run-2
kind-0 star record's +0x14 slot reads garbage (0.0,0.0,1.1e27), so +0x14 is a
per-kind UNION member. D44 stays open; the kind-3 FIELD-CLICK same-instant
stop is the remaining route (tQ11-NEBULA-3 W3). YAW HOLD INCONCLUSIVE:
BATROTLEFT click (486,418) produced zero spin samples — clickdn-vs-pump-bypass
discriminator written (F6), hold byte win+0x4f2f read at break decides. BG2-C:
gate write win+0x504a D:0 landed (read-back 0x0) but the OFF/ON shot pair was
CONFOUNDED by the view rotating between shots (79770 px diff, NOT gate
evidence either way) and the restore D:0xffffffff read back 0x0 — the dbg SM
D: form rejects the 32-bit -1 literal (write D:-1; scratch copy
20261223-013650 left gate=0, scratch only). YAW TRIGGER STATIC HALF CLOSED:
the yaw trigger is the BATROTLEFT/BATROTRIGHT button pair (windows.txt msg 50/
51 -> hold byte win+0x4f2f bits 0/1, pump msg 0x3a..0x4b arm 0x1b513 ->
0x1ca00 rotates win+0x4e46 in place; BATZOOMIN/OUT msg 54/55 = bits 2/3 ->
0x1ce68 +-10) — NOT a key; the F7 wording in older prose was a FINDING label.
Law docs/re/_wip_tQ11NEBULA2.md F1-F8; instrument scripts/tQ11NEB2_session.py
(run-1 scroll fix: direct memory read + disarm-before-gutter-clicks) +
scripts/tQ11NEB2_records.py. OQ-SYSSCR stays OPEN (entry/yaw/BG2-C/D44 all
named-seam progress, nothing closes at this standard).