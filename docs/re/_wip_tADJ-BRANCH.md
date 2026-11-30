# tADJ-BRANCH (2026-11-30) — ruling wake-check NEGATIVE; BLOCKED.md header-vs-
# REFUTED-ROUTES drift sweep. Zero capture. Sweep method: every BLOCKED.md
# "Current blocks" header + the STATE.md standing-law block read against the
# superseding cited findings (REFUTED-ROUTES.md amendments, docs/re/ships.md,
# docs/re/income-law.md, docs/DECISIONS.md rulings).

## WAKE-CHECK (branch A) — NEGATIVE
`grep -n "ADJ OQ-\|ADJ D3\|^USER:" docs/DECISIONS.md`: last USER: lines are the
2026-11-15 D11 block (docs/DECISIONS.md:297-301) and older; the tail (D36-D40)
contains only loop->user asks with NO USER answer after them. D35/D39
(KEEP/SOFTEN), D40 (refusal screen vs save writer), OQ-016/OQ-019
accept-cited-dead rulings: all still unanswered. Branch (A) has nothing to
apply -> branch (B) sweep.

## D1 — DRIFT FOUND + FIXED: BLOCKED.md "Nuke law" closing route is SUPERSEDED
Header premise (pre-fix): "Closing route (one R1 run): scripted campaign
forcing Phase Bomb ... identify the dispatch entry by which code first writes
FF into a mid-record slot byte at launch (3-save diff + static sweep of the
launch handler)". That route died twice AFTER the block was written:
- docs/re/ships.md S49-t326b (2026-11-07) => "OQ-016 RESIDUE 1 (Phase Bomb
  launch/arming road) = UNREACHABLE-BY-CAPTURE cited (4 independent legs, see
  _wip_t326b S8.4). 4-launch forced capture is VACUOUS (no citable arming
  trigger; research leg vacuous per S-T326) — DROP."
- docs/OPEN-QUESTIONS.md OQ-016 row (t339, 2026-11-07): "the last zero-capture
  decode LANDED and came up EMPTY — no poster of msg 0x1c01 to BatControlWnd's
  slot 61 exists anywhere in the image ... the residue is now fully in the
  cited-dead class (EIGHT named legs)" (DECISIONS.md D3 restates verbatim).
- docs/REFUTED-ROUTES.md t322/t323/t332 amendments: BatModeWnd activation has
  no in-session trigger; STATE 1 16 is exclusively the 19-window battle-map
  family; zero overlap with any witnessed state; t332 armed the whole chain at
  ZERO with control firing 8x.
- The t331 "alive-in-image" correction did NOT revive the capture: t332 executed
  the capture it justified and banked the negative.
This is EXACTLY the tOQ19-AUDIT failure shape (stale "LIVE route" header in
BLOCKED.md re-queued a retired route) one block over. Fix: header re-labelled
superseded/cited-dead, closure of the LEDGER decision named as the D3/OQ-016
user ruling (accept-cited-dead), default (NOT modelled) unchanged.
NOTE: OQ-016's row wording "OQ-016 names it" (BLOCKED nuke line) stays true —
the nuke law remains an OQ-016 residue; only the ROUTE claim was stale.

## D2 — HARNESS FACT CORRECTED: "bundled x11vnc is DEAD" is half-true
BLOCKED.md PITFALL tNGS3 (2026-11-22) says the bundled
work/r1/localdeb/root/usr/bin/x11vnc "fails at exec: libvncserver.so.1 not
found". MEASURED this iteration: bare exec fails verbatim (`ldd`: libvncserver.
so.1/libvncclient.so.1 "not found"; no system x11vnc, dpkg has neither
x11vnc nor libvncserver1), BUT the libs ARE shipped at
work/r1/localdeb/root/usr/lib/x86_64-linux-gnu/{libvncserver.so.1,
libvncclient.so.1} and `LD_LIBRARY_PATH=<that dir> .../x11vnc -version` prints
"x11vnc: 0.9.17 lastmod: 2025-04-11" RC=0. scripts/r1_playcap_vnc.sh:158
already exports exactly that LD_LIBRARY_PATH (which is why production playcap
works and the pitfall never bit there). Risk: a session that reads the pitfall
literally either (a) wrongly distrusts playcap evidence, or (b) hand-launches
x11vnc without the lib path and wastes a cycle debugging a self-inflicted
"dead binary". Fix: pitfall re-worded — DEAD WITHOUT THE LIB PATH; runbook line
added; xsend channel remains the recommended scratch-input path.

## D3 — NOT DRIFT: BLOCKED.md "Per-ship build/redesign path" survives D2=(b)
D2 ruling 2026-11-09 commissioned the per-ship engine (flip LANDED t365,
combatPhase via campaign_fleet_bridge). The block's claim is narrower and still
TRUE: the empire CAMPAIGN model keeps ShipInTransit (verified: campaign.h:125/
839, aggregate_oracle.{h,cpp} present), and ai-dossier.md S11's row-16
disposition text (transit-only struct cannot hold +0x58/+0x59/+0xab laws) is
still verbatim-accurate about that layer. "BOUNDARY PERMANENTLY" = boundary of
the AI dossier row, not a refutable route; no later refutation touched it.
No edit (adding a "D2 note" would churn a correct block).

## D4 — NOT DRIFT: "offline static EXHAUSTED" (STATE.md:230, t212/t213)
The t213 entry (REFUTED-ROUTES.md:229-243) is scoped to the [ship+0x62]
writer-population question, and t313 S8 re-scopes it to the 0x1c01-target
censuses (REFUTED-ROUTES.md:690-696: "Do NOT re-run offline caller censuses on
these targets ... offline is EXHAUSTED"). Massive static work happened after
t213 (t323, t326b, t331 whole-code objdump 139,026 insns, t333 372-save
census) — the STATE.md line is a trust-boundary note ("static trust boundary:
rel32 edges + rewritten-site immediates ONLY"), not a claim that static died on
2026-11-02. Reading it as a global stop would contradict the loop's own landed
record. No edit; the line is honest as scoped.

## D5 — STALE (status header, fixed): BLOCKED.md OQ-005 block
Header still describes the 80-record ask as live ("user ruling on the shipped
DECISION SHEET"). OQ-005 CLOSED 2026-11-09 t367 by the D1 ruling
(OPEN-QUESTIONS.md:25-27 status cell "CLOSED 2026-11-09 t367 — D1 USER RULING,
the row's own named closer"; STATE.md ledger closed list). The block's
substance (decode default, tooling skip-and-warn, R2 blind-sweep ban) is the
in-force disposition, so it is not a re-queue hazard the way the nuke route was
— no ruling is pending there. FIXED (header-only, this iteration): re-labelled
"CLOSED t367 — this block is the disposition's HOME, not a live ask" with a
pointer to the status authorities, so a fresh session cannot re-queue a D1 ask
from a stale BLOCKED-USER-LEVEL header.

## D6 — OQ-CARGO block verified live
"beyond a bounded recipe" (whole-image DATA scan for table-shaped dword runs)
has no superseding finding: grep across docs/re for the landing-coord chooser
shows it still OPEN (pership-spec.md:385 C5 "OPEN, do NOT invent the picker",
:485 N2 BLOCKED-static; income-law.md 13.5 unchanged). Default in force is
consistent. No edit.

## SWEEP VERDICT (updated post-edits)
Two dangerous-class/harness drifts fixed (D1 nuke-route stale LIVE-claim,
D2 x11vnc half-true), one stale-status header fixed (D5 OQ-005), three
verified-not-drift (D3, D4, D6). LEDGER: honest negative — no OQ row touched
by a control-plane sweep; open=[016,019] unchanged. GATE_EXIT=0, ledger_audit
OK (rows=20 open=['OQ-016','OQ-019']), ledger_index_check OK.
