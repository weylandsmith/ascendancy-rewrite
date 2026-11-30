#!/usr/bin/env python3
"""tADJ-RULING-PAGE: D2/D3 adjudication page for the loop's two USER-RULING rows.

OQ-016 and OQ-019 have exhausted every capture route (cited-dead evidence is
quoted VERBATIM below, collapsed under <details>), so closure is user-ruling
work only. The user is time-poor: text asks go unanswered, the same choices
close fast on a visual page (standing pattern: scripts/t424_grading_page.py,
and DECISIONS.md:184-196 shows a ruling that landed from one).

Shape: writes work/r1/d1page/index.html (the ALREADY-RUNNING server.py on
:8613 serves ROOT/index.html with no restart; POST /ruling appends a dated
"USER:" block to docs/DECISIONS.md via ruling_block()'s fields handler — the
exact mechanism the 2026-11-09 rulings used).

Discipline:
- Do NOT answer FOR the user: no option is pre-checked, no option is marked
  recommended in the page body.
- The t329 S4 draft (docs/re/_wip_t329.md) stays DO-NOT-APPLY until an
  accept-cited-dead ruling lands; the page only says that applying it is what
  "accept" would mean.
- Every cited-dead claim carries its doc citation so the ruling is informed.
- The debugger option names the budget consequence honestly: the scripted-
  mouse class is budget-spent (REFUTED-ROUTES.md:465-467) AND the debugger
  class itself carries two binding negatives (t288, t299) — funding it buys a
  NEW instrument class, not a rerun.

Run:  python3 scripts/tADJ_ruling_page.py   (stdlib only)
"""
import os
import shutil

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
PAGE = os.path.join(ROOT, "work", "r1", "d1page")
ADJ = os.path.join(PAGE, "d11")  # server.py only serves /img/ and /d11/ (do_GET whitelist) — no restart needed
os.makedirs(ADJ, exist_ok=True)

# One witness image: the live state-16 (battle control) screen recorded by the
# t338 session — the very screen whose chain legs are cited-dead for both rows.
# tADJ-BRANCH-2 (2026-11-30) additions: the asks queued AFTER this sheet was
# first written (2026-11-27 20:31) existed ONLY as markdown prose, and
# grep -c "D35|D39|D40|CARGO" over the served index.html returned 0 — which is
# the leading explanation for zero submits since the 2026-11-15 batch. The
# three original rows are kept VERBATIM; rows 4-8 below carry the ripe asks so
# the working channel (a visual page at a local URL) actually holds them.
SHOTS = [("work/r1/dbg-t338-20261107-224027/10_state16_screen.png",
          "tadj-state16.png"),
         # D40: the MEASURED state-2 save screen (tTITLE-WITNESS witness run).
         ("work/r1/tTITLE-w-20261130-061828/20_save.png", "tadj-save-screen.png")]
for src, name in SHOTS:
    s = os.path.join(ROOT, src)
    if os.path.exists(s):
        shutil.copyfile(s, os.path.join(ADJ, name))

# Preserve the previous sheet the way the page dir already does (index-d1.html,
# index-d11.html).
idx = os.path.join(PAGE, "index.html")
if os.path.exists(idx):
    shutil.copyfile(idx, os.path.join(PAGE, "index-d17r2.html"))

HTML = """<!doctype html><html><head><meta charset="utf-8">
<title>Ascendancy ruling sheet — 8 open asks (tADJ, updated 2026-11-30)</title>
<style>
body{background:#14161a;color:#d8dce0;font:14px/1.55 system-ui,sans-serif;margin:24px auto;max-width:980px}
h1{font-size:20px} h2{font-size:16px;margin-top:30px;border-bottom:1px solid #333;padding-bottom:4px}
.hint{color:#9aa3ad;font-size:12px}
img{border:1px solid #444;background:#000;image-rendering:pixelated}
fieldset{border:1px solid #555;margin:12px 0;padding:10px 14px}
legend{font-weight:600}
label{display:block;margin:6px 0}
details{margin:8px 0;border:1px solid #333;padding:6px 10px;background:#19181d}
summary{cursor:pointer;color:#c8ccd0}
pre{white-space:pre-wrap;font:12px/1.45 ui-monospace,monospace;color:#b8bec6}
textarea{width:100%;height:52px;background:#1d2023;color:#d8dce0;border:1px solid #444;margin-top:6px}
button{background:#2d6cdf;color:#fff;border:0;padding:10px 22px;font-size:15px;margin-top:18px;cursor:pointer}
code{background:#222127;padding:1px 4px}
</style></head><body>
<h1>Ruling sheet: OQ-016, OQ-019, growth cadence, the save writer, the re-test, the fleet model, the capture rig</h1>
<p class="hint">Eight questions, one line each. The loop has run out of work it can close by
itself: strict-close means only cited measurement closes a row, and every
capture route on the two open rows is now a <em>cited-dead</em> route. Your
answer here appends a dated block to docs/DECISIONS.md and the very next loop
session acts on it. Nothing is pre-selected; there is no recommended option.</p>

<div><img src="d11/tadj-state16.png" width="640"><div class="hint">The live
battle-control screen (state 16), recorded by session t338 — the same screen
where both rows' chain legs were measured zero. The screen is real; the
selection/order message road behind it is what could not be witnessed.</div></div>

<h2>1. OQ-019 — per-ship design model: select / destination / magnetron residues</h2>
<p><strong>Question:</strong> every capture route for the remaining OQ-019
residues is cited-dead, so how should the loop dispose of the row?</p>
<details><summary>cited-dead evidence (verbatim, with paths)</summary>
<pre>OPEN-QUESTIONS.md (t324 note): "Every OQ-019 capture route is now
cited-dead: t319/t320 pump, t322 mouse, t323 activation, t324 class-table."

t319/t320 (pump):   the poster never posts msg 0xc.
t322 (mouse):       the four batcon click-road legs {0x1AEF8, 0x1B91C,
                    w43508_1b5e6, w43508_1baa7} armed live for the first
                    time over the t298 battery: ALL ZERO, instrument
                    verified (census-ctl MATCH=True). REFUTED-ROUTES.md
                    t322 amendment: "THE BATCON MOUSE ROAD IS DEAD
                    IN-CAPTURE".
t323 (activation):  BatModeWnd has NO in-session activator — the only
                    runtime switcher fn 0x31f30 is reached exclusively from
                    fn 0x32100, which is NOT in the BATMODE class table.
t324 (class table): re-open condition discharged NEGATIVE ABSOLUTE — live-
                    RAM census of the BatModeWnd class table (data payload
                    offset 0x58e8) reproduces the cited table byte-for-byte;
                    fn 0x32100 ABSENT, 10/10 saves identical
                    (scripts/r324_census.py).

Dispositions packet: docs/re/_wip_t329.md S4 — final row text DRAFTED there,
marked DO-NOT-APPLY until your ruling. Residues: (1) select + msg-0x50
destination widget = unreachable-by-capture (static law stands); (2) per-ship
build/redesign path = the D2 build decision (the flip itself landed t365; the
aggregate-oracle removal clause is unblocked but deferred on this ruling);
(3) magnetron witnessed use = witness-class limited, use-site law stands
static-cited (gizhelp.txt:1173-1181 + handler 0x21f58).</pre></details>
<fieldset><legend>OQ-019 disposition</legend>
<label><input type=radio name=q0 value="accept-cited-dead-and-close-with-residue"> accept cited-dead and close the row with the residue notes (the loop applies the t329 S4 draft verbatim)</label>
<label><input type=radio name=q0 value="fund-debugger-witness"> fund a debugger-class witness anyway — budget consequence: the scripted-mouse class is budget-spent (REFUTED-ROUTES.md:465-467) AND the debugger class carries two binding negatives itself: t288 (the dbg dosbox-x build aborts restoring bank savestates) and t299 (3 sessions, all eight static batmode legs zero). Funding this buys a brand-new instrument class (live in-session BPs, scratch tree, no guarantee), not a rerun of a dead one</label>
<label><input type=radio name=q0 value="defer"> defer</label>
</fieldset>
<textarea id=q0n placeholder="notes (e.g. which residue to keep open even if the rest closes)"></textarea>

<h2>2. OQ-016 — campaign per-turn constants: build-order / batctrl-chain residue</h2>
<p><strong>Question:</strong> the OQ-016 residue list is exhausted — accept
the cited-dead tail, or name a capture target the loop has not refuted?</p>
<details><summary>cited-dead evidence (verbatim, with paths)</summary>
<pre>OPEN-QUESTIONS.md:269: "The OQ-016 residue list is now EXHAUSTED ((1)
cited-dead x8 legs = user ruling, (2)(3)(4) CLOSED, (6) CLOSED as
misattribution) — row movement per D3 is USER ADJUDICATION; row stays open
strict-close."

The eight chain legs {0x156D4, 0x15EF1, 0x15FED, 0x1615D, 0x1616F, 0x161D1,
0x1B7DD, 0x1B180} measured ZERO twice, independently:
  t332 — full battery from the galaxy map, all 8 legs armed, all zero
         (docs/re/ships.md S52-S54).
  t338 — game driven INTO state 16 live (Icarus-pip click enters system
         view; SET-STATE witnessed with edx=0x10; 13 oracle reads
         state==16): all eight legs pty-whole-log ZERO again; mechanism
         banked — BatControlWnd is a TYPE-19 parent with rect 0,0-0,0 and
         can NEVER be a mouse hit target; entry at fn 0x156d4 requires a
         non-mouse 0x1c01 poster to registry slot 61, and no such poster
         exists in the image (docs/re/ships.md S55-S57).

Closed sub-laws already stand cited: income channel law, pop growth, build
queue + AI selector, pop-cap recalc, terrain generation, home placement
table. Residue (5) build-order minutiae is the diminishing tail.</pre></details>
<fieldset><legend>OQ-016 disposition</legend>
<label><input type=radio name=q1 value="accept-cited-dead"> accept cited-dead (close the row with the eight-leg unreachable note, like the magnetron static-citation class)</label>
<label><input type=radio name=q1 value="name-a-new-capture-target"> name a new capture target (write it in the notes box — the loop will audit it against REFUTED-ROUTES.md before spending anything)</label>
<label><input type=radio name=q1 value="defer"> defer</label>
</fieldset>
<textarea id=q1n placeholder="notes / the named capture target"></textarea>

<h2>3. D3 — how long the loop keeps running</h2>
<p><strong>Question:</strong> with the open ledger now entirely user-gated
(plus a hygiene-tail of audits), what should the harness do between now and
your rulings — and after them?</p>
<details><summary>context (verbatim)</summary>
<pre>GOAL.txt: "This loop has no completion milestone short of the empty open
ledger; under strict-close policy it may run indefinitely."

DECISIONS.md:182 (2026-11-09): "D3 = DEFERRED by user until D1/D2 work has
landed." — D1 landed (grading pages, 2026-11-09 rulings); D2 landed t365
(per-ship flip, suite green, seeds byte-identical). D3 is ripe again.

tPF5-A (2026-11-27) shipped the LAST non-user-gated, statically derivable
item in the defect queue. With no ruling, later sessions would keep the loop
green on control-plane hygiene (ledger/gate/doc audits) at <=1 audit per
session — real but thin work. Each hygiene session costs a launch and the
hardware is slow; idling loses nothing that a ruling can't restart.</pre></details>
<fieldset><legend>D3 — loop lifetime</legend>
<label><input type=radio name=q2 value="idle-until-ruling"> idle the harness now: relaunch only when a ruling lands on this page (or a new play sitting appears) — resumes immediately, no churn</label>
<label><input type=radio name=q2 value="hygiene-loop"> keep looping on control-plane hygiene at &lt;=1 audit per session until further notice</label>
<label><input type=radio name=q2 value="run-until-zero"> run literally until the open ledger is empty (risk: pressure to re-queue refuted-class routes — the loop has caught itself doing that once, tOQ19-AUDIT)</label>
<label><input type=radio name=q2 value="stop"> stop the closeout loop; ship as 18/20 closed + honest capture-limited notes</label>
<label><input type=radio name=q2 value="defer"> defer</label>
</fieldset>
<textarea id=q2n placeholder="notes"></textarea>

<h2>4. D39 / D35(1) — the early build-lock is the ORIGINAL's economy: KEEP or SOFTEN</h2>
<p><strong>Question:</strong> the vendor-side growth witness D35(1) asked for
has now RUN (tGROW-1, 2026-11-30). It confirmed the lock is faithful. Keep the
vendor cadence or soften it for playability? (This is one question, asked once
here — the D35(1) and D39 prose blocks are the same decision.)</p>
<details><summary>the witness (verbatim)</summary>
<pre>Fresh vendor campaigns, scratch sessions r1ad-20261130-020233 (turns 0..3
directly witnessed) + r1ad-20261130-022410 (driven 0-&gt;55):
- Player home Crell III at day 55: pop 3, growth word 1, counter 5. The pop
  counter takes ~50 turns PER POP POINT; pop stepped EXACTLY ONCE in 55 turns
  (2-&gt;3 at ~day 50).
- AI homes at day 55: pop 4, word 2, counter 42 (+2..3/turn) — the alien-boost
  leg (o!=player &amp;&amp; pros&lt;4) is live-confirmed.
- Consequence: home pop 2 + Colony Base (1 pop) + first Factory (1 pop) =&gt;
  ZERO free pop until ~day 50. The original shows you the same locked build
  list you saw; it is not a port bug.
Evidence: docs/re/income-law.md tGROW-1 section, docs/re/_wip_tGROW1.md,
screen witness artifacts/tGROW1_witness_t55.png.</pre></details>
<fieldset><legend>D39 — growth cadence</legend>
<label><input type=radio name=q3 value="KEEP"> KEEP the vendor cadence exactly (current behaviour, faithful — the lock dissolves on its own around day 50)</label>
<label><input type=radio name=q3 value="SOFTEN"> SOFTEN for playability (e.g. growth word floor 2-3, or wrap 25) — a named deviation from the original, documented as such in docs/re/</label>
<label><input type=radio name=q3 value="defer"> defer</label>
</fieldset>
<textarea id=q3n placeholder="notes (e.g. the exact floor/wrap you want if SOFTEN)"></textarea>

<h2>5. D40 — the title Save screen cannot WRITE yet: accept the refusal, or commission the writer</h2>
<p><strong>Question:</strong> the vendor's save-screen row click "will save the
current game in that slot, and take you to the Galactic Display" needs a
campaign STATE WRITER; the rewrite's Observer is read-only by contract (t382).
Until one exists, every pick is refused on-screen with the reason.</p>
<div><img src="d11/tadj-save-screen.png" width="640"><div class="hint">The
MEASURED vendor state-2 save screen (witness run tTITLE-w-20261130-061828):
flat navy, red "Save Game" band, per-slot rows (index, race emblem + name,
"Day N", file date+time, portrait, Fleet/Colonies/Discoveries grids). If you
pick (b), this is the layout to build.</div></div>
<fieldset><legend>D40 — save writer</legend>
<label><input type=radio name=q4 value="accept-refusal"> ACCEPT the refusal screen for now (current behaviour; the writer is a separate, large work item — the .SAV format is partly unreversed, OQ-003 class)</label>
<label><input type=radio name=q4 value="commission-save-writer"> COMMISSION the campaign save writer (scoped per the D40 UPDATE block: record map from savegame.md + the R1 banked saves, the witness row layout above, plus the write path and its pins)</label>
<label><input type=radio name=q4 value="defer"> defer</label>
</fieldset>
<textarea id=q4n placeholder="notes"></textarea>

<h2>6. D38 — eyes-on re-test of the pushed build e090de4 (six checks, one line each)</h2>
<p><strong>Question:</strong> everything from D36 items 1+3 and D37 items 1..6
is pushed (github.com/weylandsmith/ascendancy-rewrite main == e090de4f7616,
ls-remote verified). Pull, rebuild, and grade the six checks below.</p>
<details><summary>the six checks (verbatim from DECISIONS.md D38)</summary>
<pre>1. BUILD LIST ROWS: bare names, no misleading '(no free population)' label.
2. EVENT POPUPS: the two event popups appear (Go-to-Planet + OK).
3. POPUP TEXT: centred, wraps at word boundaries, never overflows.
4. NO AUTO-BUILD: nothing queues on your planets until you click a build row.
5. PLANET ART: the planet shows through the tile grid outside the pips —
   no grey squares.
6. HALT LOOP: queue a structure, click continuous advance, the counter STOPS
   on the completion day with the event popup; press CONT and it resumes.</pre></details>
<fieldset><legend>D38 — re-test verdict</legend>
<label><input type=radio name=q5 value="all-six-pass"> all six pass</label>
<label><input type=radio name=q5 value="some-fail"> some fail (write which numbers in the notes — each becomes its own defect row)</label>
<label><input type=radio name=q5 value="not-yet"> not yet (no time — the loop keeps the items open)</label>
</fieldset>
<textarea id=q5n placeholder="notes (which checks fail, what you saw)"></textarea>

<h2>7. D2 — the aggregate-fleet boundary: the removal clause is unblocked but deferred</h2>
<p><strong>Question:</strong> the per-ship flip decision (D2) landed t365, and
the aggregate-oracle removal clause is unblocked — but OQ-019's ruling (row 1
above) gates what "done" means here. Restating D2 so it lives on the page too:</p>
<fieldset><legend>D2 — fleet model</legend>
<label><input type=radio name=q6 value="aggregate-stays"> (a) aggregate stays — status quo, unless gameplay fidelity of fleets matters for its own sake</label>
<label><input type=radio name=q6 value="commission-per-ship-sim"> (b) commission the per-ship sim — large but well-specified (docs/re/ai-dossier.md is effectively the spec)</label>
<label><input type=radio name=q6 value="middle-slice"> (c) middle slice — per-ship transport/invasion layer only (carriers + landings), the smallest piece that changes observed behaviour</label>
<label><input type=radio name=q6 value="defer"> defer</label>
</fieldset>
<textarea id=q6n placeholder="notes"></textarea>

<h2>8. D41 — the capture rig on this machine is DEAD: revive it or not</h2>
<p><strong>Question:</strong> the production playcap session died 2026-11-26
00:30 at exactly 172,826 s of life — the documented 48 h dosbox-x runaway-guard
expiry (t277 signature: no farewell line). Nothing crashed; the game, its Xvfb
:9 and its vnc are simply gone, so <em>there is currently no Ascendancy to
play on this box and no feed banking one if you start it elsewhere</em>. The
recorded campaign (turn 1086) is banked and resumable.</p>
<fieldset><legend>D41 — capture rig</legend>
<label><input type=radio name=q7 value="revive-rig"> REVIVE it: the loop relaunches the production session per the BLOCKED.md runbook (bank ring, confirm no human VNC client, TERM the recorded pid, health-check the new expiry) — unattended dosbox-x on this machine for another 48 h</label>
<label><input type=radio name=q7 value="stay-down"> STAY DOWN: leave it off (no background dosbox on this box; capture sessions only when you ask for one)</label>
<label><input type=radio name=q7 value="defer"> defer</label>
</fieldset>
<textarea id=q7n placeholder="notes"></textarea>

<h2>9. D38-1 — "selected tile should turn grey": the vendor does something
else, so which behaviour do you want?</h2>
<p><strong>Question:</strong> tSEL-GREY derived the vendor's selected-tile
affordance from the paint body rather than from the description, and the
derivation came back a <em>negative</em>. The vendor's planet painter has
exactly one selection-gated colour channel, and it BRIGHTENS the selected
cell — it never greys it. Details in the collapsed box; the short form is
that the grey ramps you may be thinking of are gated by the tile's
<em>class</em> (red/green/blue structure), not by selection.</p>
<details><summary>the cited derivation (measured 2026-11-30)</summary>
<pre>GATE   cell == BYTE[DAT_0043508+0x52] (the cell the UI points at).
PEN    := 0xf2, and 0x96 when cell == widget WORD[+0xac]  (0x3bfa2/0x3bfa8)
         -> a FLAT 256-entry translation table is installed via 0x5cf77.
SELECT -> a SECOND install: table 21 = [ds:0x48c33]+0x1500  (0x3c03e..0x3c049),
         and the same install in the other arm at 0x3c0cf..0x3c110.
0x5cf77 is memcpy(ds:0x8308, arg, 256) -- the active colour-translation table
the blitters read (14 x "mov al,[eax+0x8308]" in 0x5d1c1..0x5e5b9).
TABLE 21, read from 40 banked saves (stable 40/40): 21[150]=150, 21[242]=193,
87 distinct outputs, 25.8% of its outputs near-neutral. Its neighbours ARE
grey (block 20: 4 outputs, all grey; block 22: a pure grey ramp) -- so the
vendor had grey tables available and chose a brightening one for selection.
NOT SELECTION-GATED: the grey-ramp fill selector 0x3bbd6 (gated only by
widget byte +0x18b bit0), which pairs ramp+edge by CLASS: 0->ramp7/edge black,
2->8/117 red, 3->9/146 green, 4->10/255 blue, default 13/12.</pre></details>
<fieldset><legend>D38-1 — selected tile</legend>
<label><input type=radio name=q8 value="vendor-brighten"> implement the VENDOR
law (the cited brighten above) and let the "grey" wording go — faithful to the
original, but the selected tile will read as lighter teal, not grey</label>
<label><input type=radio name=q8 value="grey-as-asked"> implement GREY as you
asked for it, documented as a named deviation — the loop can build it from the
vendor's own grey table family (block 20/22 style), so it stays in-vendor
vocabulary while deviating from the selection law</label>
<label><input type=radio name=q8 value="both"> BOTH: vendor brighten as the
default, grey behind a flag</label>
<label><input type=radio name=q8 value="defer"> defer</label>
</fieldset>
<textarea id=q8n placeholder="notes (e.g. what you saw on screen when a project was armed)"></textarea>

<button onclick="post()">Submit adjudication</button>
<script>
function post(){
  const labels=["ADJ OQ-019 disposition","ADJ OQ-016 disposition","ADJ D3 loop lifetime",
                "ADJ D39 growth cadence","ADJ D40 save writer","ADJ D38 re-test",
                "ADJ D2 fleet model","ADJ D41 capture rig","ADJ D38-1 selected tile"];
  const fields=[];
  for(let i=0;i<9;i++){
    const r=document.querySelector('input[name=q'+i+']:checked');
    if(!r) continue;
    let v=r.value;
    const t=document.getElementById('q'+i+'n');
    if(t&&t.value.trim()) v+=' | notes: '+t.value.trim();
    fields.push([labels[i]+" = ", v]);
  }
  if(!fields.length){alert('answer at least one row');return;}
  fetch('/ruling',{method:'POST',headers:{'Content-Type':'application/json'},
    body:JSON.stringify({title:"Adjudication (9 rows: OQ-016/019, D39, D40, D38, D38-1, D2, D3, rig)", fields:fields})})
   .then(r=>{document.body.innerText=r.ok?'Posted. The next loop session will act on it.':'POST failed '+r.status;});
}
</script>
</body></html>
"""

with open(idx, "w") as f:
    f.write(HTML)

print("wrote", idx, len(HTML), "bytes")
print("images copied:", [n for s, n in SHOTS
                         if os.path.exists(os.path.join(ADJ, n))])
