#!/usr/bin/env python3
"""tRIGASK ruling sheet (2026-12-13): the asks that are ACTUALLY open.

The assignment was "put the capture-rig decision (D41) and the two open
rulings on one page". Premise check this iteration (docs/re/_wip_tRIGASK.md):
  - D41 revive-vs-stay-down was ANSWERED 2026-12-04 (DECISIONS.md D42:
    revive-rig, standing) and EXECUTED 2026-12-13 (rig HEALTHY, TL expiry
    2026-12-15 08:55). The page REPORTS the rig instead of re-asking it.
  - Rig witness (a) (ability-modal absolute-scale grab) and (b) (non-map
    dialog X0=152 branch) are CLOSED OFFLINE from the user's own screenshots
    (scratchpad/Chamachies-special-ability-ready.png,
    scratchpad/original-planet-screen-popup-after-clicking-non-adjacent-
    square.png) — shown here as confirmation, not as asks.
  - Rig witness (c) (fleet-row y-clip bite, species 3/9/16/18/20 row >= 1)
    is loop-drivable on a scratch session — queued, not asked.
  - The readout race-name-prefix "roster-model decision" is UNBLOCKED port
    work (Campaign::speciesRoster exists since tSYSSCR-21) — queued, not asked.

Live asks (all previously asked, none ever answered): D40 save writer,
D39 growth cadence, D3 loop lifetime, OQ-019 + OQ-016 dispositions, and a
Playtest-8 nudge (last playtest D44 2026-12-07; fleet-row clip, orbit-cell,
hull-class, event-dialog buttons, ability collapse all shipped since).

Discipline (tADJ law): NOTHING pre-checked, nothing marked recommended;
every cited claim carries its doc. POST lands as "USER:" lines via
d1page/server.py's fields handler. NEVER commit (d1page/ is gitignored).
Run: python3 scripts/tRIGASK_ruling_page.py
"""
import os

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
PAGE = os.path.join(ROOT, "work", "r1", "d1page")
os.makedirs(PAGE, exist_ok=True)

HTML = """<!doctype html><html><head><meta charset="utf-8">
<title>Ascendancy ruling sheet — 5 open asks + rig status (tRIGASK, 2026-12-13)</title>
<style>
body{background:#14161a;color:#d8dce0;font:14px/1.55 system-ui,sans-serif;margin:24px auto;max-width:980px}
h1{font-size:20px} h2{font-size:16px;margin-top:30px;border-bottom:1px solid #333;padding-bottom:4px}
.hint{color:#9aa3ad;font-size:12px}
img{border:1px solid #444;background:#000;image-rendering:pixelated;max-width:100%}
fieldset{border:1px solid #555;margin:12px 0;padding:10px 14px}
legend{font-weight:600}
label{display:block;margin:6px 0}
details{margin:8px 0;border:1px solid #333;padding:6px 10px;background:#19181d}
summary{cursor:pointer;color:#c8ccd0}
pre{white-space:pre-wrap;font:12px/1.45 ui-monospace,monospace;color:#b8bec6}
textarea{width:100%;height:52px;background:#1d2023;color:#d8dce0;border:1px solid #444;margin-top:6px}
button{background:#2d6cdf;color:#fff;border:0;padding:10px 22px;font-size:15px;margin-top:18px;cursor:pointer}
code{background:#222127;padding:1px 4px}
.ok{color:#7fbf7f;font-weight:600}
</style></head><body>
<h1>Ruling sheet: the save writer, growth cadence, loop lifetime, the two dead-route ledger rows, and a re-test</h1>
<p class="hint">Five questions, one line each. Nothing is pre-selected; there is no
recommended option. Submitting any subset appends a dated block to
docs/DECISIONS.md and the next loop session acts on it. Last sheet (2026-11-30)
went unanswered except D41, which you answered in chat on 2026-12-04 — its
rows are carried here so nothing is lost.</p>

<h2>RIG STATUS — revived today, no action needed (informational)</h2>
<p>The capture rig was dead again of the documented 48-hour dosbox-x guard
expiry (died 2026-12-09 12:10). Under your standing 2026-12-04 order
(<code>D42: revive-rig, standing</code>) the loop banked the ring
(<code>save-bank-20261213</code>, 20 slots), confirmed no human VNC client,
and restarted: <span class="ok">HEALTHY — game pid 3906220, new expiry
2026-12-15 08:55, ring banking live</span>. Your campaign (turn 1086) resumes
via "Return to Current Game" at the title.</p>
<p class="hint">Two of the three witnesses the last NEXT ACTION said needed a
new sitting turned out to be YOUR OWN SCREENSHOTS, already on disk — the loop
had only ever searched its own capture dirs:</p>
<div style="display:flex;gap:12px;flex-wrap:wrap">
<figure style="margin:0"><img src="d11/tRIGASK-ability-ready.png" width="420">
<figcaption class="hint">Your Chamachies ability dialog: the frame measures at
guest 80,120&ndash;415,375 — exactly the rect the code writes, pixel-proving the
button-band law on the ability modal (the old windows.txt table row 60,100&ndash;395,355
is refuted by pixels now, not just by code).</figcaption></figure>
<figure style="margin:0"><img src="d11/tRIGASK-planet-popup.png" width="420">
<figcaption class="hint">Your "Blue Square" popup on the planet screen: frame
at guest x 151&ndash;486 — the second dialog position (x0=152) that only appears
off the galaxy map. Proves the mode-switch branch. Checked against the port:
it already passes <code>Rect{152,120,487,375}</code> for planet-screen popups
(ui.cpp:2274), so both dialog positions are ported correctly — nothing to
fix.</figcaption></figure>
</div>
<p class="hint">The third witness (fleet-row art clipped at a row top, needs
species 3/9/16/18/20 in fleet row 2+) is loop-drivable on a scratch session —
queued, not asked.</p>

<h2>1. D40 — the title Save screen cannot WRITE yet: accept the refusal, or commission the writer</h2>
<p><strong>Question:</strong> the vendor's save-screen row click "will save the
current game in that slot, and take you to the Galactic Display" needs a
campaign STATE WRITER; the rewrite's Observer is read-only by contract. Until
one exists, every pick is refused on-screen with the reason. (Asked
2026-11-30, never answered.)</p>
<div><img src="d11/tadj-save-screen.png" width="560"><div class="hint">The
MEASURED vendor state-2 save screen (witness run tTITLE-w-20261130-061828):
flat navy, red "Save Game" band, per-slot rows (index, race emblem + name,
"Day N", file date+time, portrait, Fleet/Colonies/Discoveries grids). If you
pick commission, this is the layout to build.</div></div>
<fieldset><legend>D40 — save writer</legend>
<label><input type=radio name=q0 value="accept-refusal"> ACCEPT the refusal
screen for now — the writer is a separate, large work item (the .SAV format is
partly unreversed, OQ-003 class)</label>
<label><input type=radio name=q0 value="commission-save-writer"> COMMISSION
the campaign save writer (scoped per the D40 UPDATE block: record map from
savegame.md + the R1 banked saves, the witness row layout above, plus the
write path and its pins)</label>
<label><input type=radio name=q0 value="defer"> defer</label>
</fieldset>
<textarea id=q0n placeholder="notes"></textarea>

<h2>2. D39 — the early build-lock is the ORIGINAL's economy: KEEP or SOFTEN</h2>
<p><strong>Question:</strong> the vendor growth witness ran (tGROW-1,
2026-11-30) and confirmed the lock is faithful: your home world's population
grows ~1 point per 50 turns early, so free population (and therefore a second
build slot) unlocks around day 50 — the original behaves the same way. Keep it
or soften it? (Asked 2026-11-30, never answered.)</p>
<details><summary>the witness (verbatim)</summary>
<pre>Fresh vendor campaigns, scratch sessions r1ad-20261130-020233 (turns 0..3
witnessed directly) + r1ad-20261130-022410 (driven 0-&gt;55):
- Player home Crell III at day 55: pop 3, growth word 1, counter 5. The pop
  counter takes ~50 turns PER POP POINT; pop stepped EXACTLY ONCE in 55 turns.
- AI homes at day 55: pop 4, word 2, counter 42 — the alien-boost leg
  (o!=player &amp;&amp; pros&lt;4) is live-confirmed.
- Consequence: home pop 2 + Colony Base (1 pop) + first Factory (1 pop) =&gt;
  ZERO free pop until ~day 50. Evidence: docs/re/income-law.md tGROW-1.</pre>
</details>
<fieldset><legend>D39 — growth cadence</legend>
<label><input type=radio name=q1 value="KEEP"> KEEP the vendor cadence exactly
(current behaviour, faithful — the lock dissolves on its own around day 50)</label>
<label><input type=radio name=q1 value="SOFTEN"> SOFTEN for playability (e.g.
growth word floor 2-3, or wrap 25) — a named deviation from the original,
documented as such</label>
<label><input type=radio name=q1 value="defer"> defer</label>
</fieldset>
<textarea id=q1n placeholder="notes (e.g. the exact floor/wrap you want if SOFTEN)"></textarea>

<h2>3. D3 — how long the loop keeps running</h2>
<p><strong>Question:</strong> deferred by you 2026-11-09 "until D1/D2 work has
landed" — D1 and D2 have landed. The loop still finds real, measurable work
(most recent: the dialog-position law above), but the ledger's remaining rows
increasingly need either your ruling or a capture sitting. What should the
harness do?</p>
<fieldset><legend>D3 — loop lifetime</legend>
<label><input type=radio name=q2 value="keep-looping"> keep looping: one task
per session, ask on this page when only a ruling can close a row</label>
<label><input type=radio name=q2 value="idle-until-ruling"> idle the harness
now: relaunch only when a ruling lands on this page (or you start a play
sitting)</label>
<label><input type=radio name=q2 value="idle-until-playtest"> idle until the
next playtest (row 5 below) — the loop resumes on your report</label>
<label><input type=radio name=q2 value="stop"> stop the closeout loop; ship as
is with honest capture-limited notes</label>
<label><input type=radio name=q2 value="defer"> defer</label>
</fieldset>
<textarea id=q2n placeholder="notes"></textarea>

<h2>4. OQ-019 / OQ-016 — the two ledger rows whose every capture route is cited-dead</h2>
<p><strong>Question:</strong> under strict-close, a row only closes on cited
measurement. Every capture route for the residues of these two rows was
measured dead (pump, mouse, activation, class-table for OQ-019; the batcon
chain for OQ-016). How should the loop dispose of them?</p>
<details><summary>cited-dead evidence (verbatim, with paths)</summary>
<pre>OQ-019 (per-ship design model residues: select + msg-0x50 destination
widget; per-ship build/redesign path; magnetron witnessed use):
"Every OQ-019 capture route is now cited-dead: t319/t320 pump, t322 mouse,
t323 activation, t324 class-table." t322: the four batcon click-road legs
armed live for the first time over the t298 battery: ALL ZERO, instrument
verified. t324: live-RAM census of the BatModeWnd class table reproduces the
cited table byte-for-byte; fn 0x32100 ABSENT, 10/10 saves identical.
Dispositions packet: docs/re/_wip_t329.md S4 (DRAFT, do-not-apply until you rule).

OQ-016 (per-turn constants residue: per-cell terrain/nuke wiring,
home-placement verification, +2 residual minutiae at 0.4% of samples;
Phase-Bomb launch-msg hunt narrowed to fn(0x17c54)/fn(0x16147)).</pre>
</details>
<fieldset><legend>OQ-019 + OQ-016 disposition (one answer for both)</legend>
<label><input type=radio name=q3 value="accept-cited-dead"> ACCEPT-CITED-DEAD:
close both rows with the cited-dead evidence recorded, residues kept as named
non-claims (the drafted row text in _wip_t329.md applies)</label>
<label><input type=radio name=q3 value="fund-capture"> FUND a dedicated capture
sitting for them (a scripted scratch session like the fleet witness of
2026-12-12, not your play time)</label>
<label><input type=radio name=q3 value="keep-open"> keep them open as-is
(the loop stops spending sessions on them either way)</label>
<label><input type=radio name=q3 value="defer"> defer</label>
</fieldset>
<textarea id=q3n placeholder="notes"></textarea>

<h2>5. Playtest 8 — the build has moved a lot since 2026-12-07 (D44)</h2>
<p><strong>Question:</strong> since your last playtest report, these shipped
(each pinned by tests): fleet rows clip oversized hull art at the row edge
like the original; a queued ship occupies the cell you picked from order time
and Abandon cancels mid-build; AI ships draw the right hull size; event
popups and the ability dialog now sit where the original puts them (see the
screens above); research completions always notify; the Chamachi ability
completes tomorrow, with the Science Report popup.</p>
<fieldset><legend>Playtest 8</legend>
<label><input type=radio name=q4 value="will-playtest"> I'll play the current
build and file notes (the loop keeps the D44 items open meanwhile)</label>
<label><input type=radio name=q4 value="not-yet"> not yet — keep fixing what
the loop can verify by itself</label>
<label><input type=radio name=q4 value="done-notes"> done — notes in
scratchpad/ (the loop reads scratchpad/*.txt next session)</label>
</fieldset>
<textarea id=q4n placeholder="notes / defects"></textarea>

<button onclick="post()">Submit adjudication</button>
<script>
function post(){
  const labels=["ADJ D40 save writer","ADJ D39 growth cadence","ADJ D3 loop lifetime",
                "ADJ OQ-019+OQ-016 disposition","ADJ playtest-8"];
  const fields=[];
  for(let i=0;i<5;i++){
    const r=document.querySelector('input[name=q'+i+']:checked');
    if(!r) continue;
    let v=r.value;
    const t=document.getElementById('q'+i+'n');
    if(t&&t.value.trim()) v+=' | notes: '+t.value.trim();
    fields.push([labels[i]+" = ", v]);
  }
  if(!fields.length){alert('answer at least one row');return;}
  fetch('/ruling',{method:'POST',headers:{'Content-Type':'application/json'},
    body:JSON.stringify({title:"Adjudication tRIGASK sheet (D40, D39, D3, OQ-019/016, playtest-8)", fields:fields})})
   .then(r=>{document.body.innerText=r.ok?'Posted. The next loop session will act on it.':'POST failed '+r.status;});
}
</script>
</body></html>
"""

with open(os.path.join(PAGE, "index.html"), "w") as f:
    f.write(HTML)
print("wrote", os.path.join(PAGE, "index.html"), len(HTML), "bytes")
