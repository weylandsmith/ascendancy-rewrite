# tAI-AGGRESSION — WIP (war-half first, zero capture) — 2026-11-28

Task (STATE.md NEXT ACTION): audit the post-tAI-LAUNCH war pattern.
Half W: is no-grievance early war (seed 23: FLUDENTRI t143, KAMBUCHA t185,
Orfa t250, Minions t299) FAITHFUL chooser behaviour, or a second unmodelled
channel? Half F: which launch gate goes permanently false on the 4000t
freeze tail (seeds 3/5/31). Budget <=2 sessions; war-half this iteration.

## S0 WITNESS SOURCE LOCATED (zero re-run)
The S5 census declare-lines live in /tmp/ailaunchB_23.log (existing binary
run, seed 23, 605 lines): "[t143] FLUDENTRI declared war on the player",
t185 KAMBUCHA, t250 Orfa, t299 Minions. Same log carries per-turn star
lines. No capture needed to re-derive the witness; grep -n "declared war".

## S1 LAW IN HAND (cited, pre-existing)
- Vendor chooser FUN_00044a44 (diplomacy.md §7 + §8 rekey): state==1 ->
  DA_DeclareWar iff att < [rec+0x1c9]=DECLARE_WAR AND tech-word
  DAT_00013b9c[race*6] hi > 2. Contact seeding sets att := START_ATTITUDE
  (+0x1d5) reciprocally (§20.3, t85b/t256b measured).
- Rewrite decideDipAction (diplomacy.cpp:205): att = st->attitude + mood,
  mood = BIO_SIN blend scaled to [bioMaxNegative..bioMaxPositive]
  ([inferred] mapping, §1); NEG excursion doubles (m<0 -> +2m, [inferred]);
  declare iff att < v.declareWar; NO tech gate (documented extension §8).
  Declaring itself subtracts negPlayerTurns/4 from att ([inferred]).
- §20 (t256b): in the VENDOR playcap lineages AI-AI attitudes never crossed
  any rung; player-party pairs DID go to war (t85b) — vendor wars vs the
  player from a peace start are therefore REAL corpus behaviour, the open
  question is only the DRIFT CHANNEL that got att below DECLARE_WAR.

## S2 OPEN QUESTION (the actual audit)
START_ATTITUDE values vs DECLARE_WAR values per race: if att starts above DW
and the ONLY rewrite drift is the [inferred] mood-sine + negPlayerTurns
doubling, then t143 war is the sine model doing what the vendor's BIO_
oscillation does — faithful SHAPE — but the exact timing is modelled, not
cited. If att starts BELOW DW (or the doubling drags it under with no vendor
analogue), the early war is a PORT ARTIFACT channel. Measure both sides.
## S3 MECHANISM FOUND (static, cited): the drift channel is CUMULATIVE MOOD
diplomacy.cpp:205-252 decideDipAction: att = st->attitude + int(mood(turn))
(double if m<0), thresholds checked on att, then `st->attitude = att`
(line 251) — the per-turn mood delta is folded INTO THE BASELINE every turn.
With START_ATTITUDE always above DECLARE_WAR (measured: 310..620 vs 130..450,
§1 envelope; per-race dump 2026-11-28 confirms e.g. FLUDENTRI 380 vs 300) a
ONE-SHOT mood overlay (range +-1..+-5) can never reach a threshold — so the
witnessed t143/185/250/299 wars (and the t201 SNOVEMDOMAS alliance, needing
+420 to clear PROPOSE_ALLIANCE=760) are ONLY reachable through this
cumulative write. No hidden second writer exists: the complete persistent
attitude-writer set is init-at-START (campaign.cpp:290), decideDipAction:251,
applyAttackDipCost (2460, needs a player ATTACK — log shows none pre-war),
guaranteeWarOnInvasion (2498, needs invasion). Headless seed-23 log
(/tmp/ailaunchB_23.log) shows zero attack/invasion events before t143.
VENDOR CONTRAST (both cited):
- §7 chooser has NO grievance input at all (state, attitude, tech-word
  hi>2, RNG cadence) — "war without grievance" is faithful CHOOSER shape.
- §10 (t77b objdump): vendor chooser runs ONLY when [rec+0x1c0] != 0, i.e.
  only AFTER contact; §20.3 (measured t541/t567): att := START_ATTITUDE is
  SEEDED AT THE 0->1 CONTACT TRANSITION. The port runs the chooser from t1
  against a START_ATTITUDE baseline — DRIFT START T=1 IS A PORT DIVERGENCE.
- §8: vendor declare-war ALSO gates tech-word DAT_00013b9c[idx*6] hi > 2 —
  not ported (documented extension).
VENDOR DRIFT EXISTS UNATTENDED (§15/§16 measured: Orfa cell 526->631,
~+3/interval, unattended) so cumulative-style drift is a REAL vendor shape;
its accumulation law/cadence is NOT cited anywhere in diplomacy.md.
REPLAY PROBE (next): offline re-implementation of decideDipAction arithmetic
over race00..race05 .dip values (headless ai=6 loads race order; log names
Minions/Snovemdomas/Orfa/Kambucha/(race04 Hanshak silent)/Fludentri),
predict war/alliance turns, compare to witness 143/185/250/299 + 201.

## S4 WITNESS REPRODUCED OFFLINE (zero capture, decisive)
decideDipAction arithmetic replayed in python over race00..race05 .dip
values reproduces /tmp/ailaunchB_*.log EXACTLY: FLUDENTRI DW t143,
KAMBUCHA t185, SNOVEMDOMAS PA t201, Orfa t250, Minions t299 — and the
events are IDENTICAL across seeds 2/13/23/42 (chooser draws no RNG). The
mechanism is the CUMULATIVE mood write diplomacy.cpp:251 (st->attitude =
att, every turn); walk is SECULAR (FLUDENTRI att -4844 @t4000), peace never
returns. Full write-writer set enumerated: campaign.cpp:290 (init),
diplomacy.cpp:251, applyAttackDipCost (2460), guaranteeWarOnInvasion (2498)
— the last two need player hostility the log does not show pre-war.

## S5 VENDOR LAW DECODED: FUN_0003ef2c (banked code0.txt, zero capture)
Cadence turn%10==0 (0x3ef35 idiv 0xa); theta=2pi*(turn mod BIO_PERIOD)/
BIO_PERIOD via the §9 u32>>0x16 alias (+0x1d5 sar 0x10 -> word +0x1d7);
raw blend SX*sin(th)+SH*sin(th/2)+ST*sin(2th) (NO normalisation), +-0.5
round bias, clamp [maxneg,maxpos]; GOV BIAS ds:0x13bc4: 0->+2.0, 2->-2.0,
else +1.0 (constants 2.0/0.5/2.0/-0.5/-2.0 + 2pi VERIFIED from banked
41-45.sav at ds:0x1ffc..0x2010); CUMULATIVE write-back per contacted cell
(frndint 0x76e08, fistp). AT gov==1 (measured byte) the vendor drift is
POSITIVE for all 6 seed-23 races -> under cited law AI MOOD NEVER REACHES
DECLARE_WAR; only gov==2 permits war (t~253/400/452/504, not the port's
turns). VERDICT: no-grievance early war is a PORT DIVERGENCE (10x rate,
normalised blend, m*2 rule, no gov term, t1-seeded baseline vs vendor
contact-seed). Corpus cross-check 16/16 vendor wars are PLAYER-PARTY
(earliest t887), ZERO AI-initiated. Full law + fix plan + residues:
docs/re/diplomacy.md §23.

## S6 LEDGER + NEXT
No OQ row touched (drift writer is new law, lands as §23; strict-close:
nothing closed this iteration, honest negative). War half CLOSED with
cited measurement; FREEZE half NOT started (needs temporary-print
instrumentation run) -> re-queued, but AFTER tAI-DIPFIX: the fix changes
the very dynamics the freeze tail lives in, so measuring freeze first
would audit a bug artifact. Probe scripts: scripts/tAIag_war_corpus.py
(committed); outputs work/taiag_corpus.out.
