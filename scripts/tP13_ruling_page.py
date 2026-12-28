#!/usr/bin/env python3
"""tP13 ruling sheet (2026-12-26): PLAYTEST-13 acceptance pass for the ship
command leg (select / systems pane / lane order / two-click point order /
attack), with rewrite screenshots from scripts/tP13_playtest13_witness.sh.

THE BUILD IS NOT ON GITHUB YET — question 1 asks whether to push it (the
loop pushes only when told; publish_public.sh ends "Next (USER-gated)").
Questions 2-6 are the five acceptance items from the queued task; a "no"
answer becomes the next measure task with the user's witness attached.
Following the tP9/tP10/tP11 discipline: NOTHING pre-checked, nothing marked
recommended. POST lands as "USER:" lines via d1page/server.py's /ruling
handler. NEVER commit (d1page/ is gitignored).
Run: python3 scripts/tP13_ruling_page.py
Self-test discipline (tPUSH9/tPUSH10 F7): POST round-trip verified against a
SCRATCH DECISIONS file on a scratch port (D11_DECISIONS_FILE / D11_PAGE_ROOT /
D11_PAGE_PORT env — port from the ENV, not argv), scratch server killed BY PID
and port verified closed; the real docs/DECISIONS.md is never pointed at by
a test.
"""
import os
import shutil

ROOT0 = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
ROOT = os.environ.get("D11_PAGE_ROOT") or os.path.join(ROOT0, "work", "r1", "d1page")
os.makedirs(ROOT, exist_ok=True)

idx = os.path.join(ROOT, "index.html")
if os.path.exists(idx):
    shutil.copyfile(idx, os.path.join(ROOT, "index-d20r.html"))

HTML = """<!doctype html><html><head><meta charset="utf-8">
<title>Ascendancy — playtest 13: the ship-command acceptance pass (2026-12-26)</title>
<style>
body{background:#14161a;color:#d8dce0;font:14px/1.55 system-ui,sans-serif;margin:24px auto;max-width:900px}
h1{font-size:20px} h2{font-size:16px;margin-top:30px;border-bottom:1px solid #333;padding-bottom:4px}
.hint{color:#9aa3ad;font-size:12px}
fieldset{border:1px solid #555;margin:12px 0;padding:10px 14px}
legend{font-weight:600}
label{display:block;margin:6px 0}
pre{white-space:pre-wrap;font:12px/1.45 ui-monospace,monospace;color:#b8bec6}
textarea{width:100%;height:70px;background:#1d2023;color:#d8dce0;border:1px solid #444;margin-top:6px}
button{background:#2d6cdf;color:#fff;border:0;padding:10px 22px;font-size:15px;margin-top:18px;cursor:pointer}
code{background:#222127;padding:1px 4px}
img{max-width:100%;border:1px solid #333;margin:6px 0}
</style></head><body>
<h1>Playtest 13: ship commands &mdash; the acceptance pass</h1>
<p class="hint">Six things landed since the playtest-12 build: ship selection,
the SYSTEMS pane, lane orders, two-click 3-D point orders, right-click cancel,
and the new weapon-target attack. All six are driven and checked here in the
rewrite against a loaded save (the day-391 save you filed from playtest 12);
the screenshots below are from that run. A seventh question was added
2026-12-27: the <i>Other&nbsp;Items</i> list in the system view. Submitting
any subset appends a dated block to docs/DECISIONS.md and the next loop
session acts on it.</p>

<h2>Question 1 &mdash; push this build to GitHub now?</h2>
<p class="hint">The loop only pushes when you say so. Until it does, questions
2&ndash;6 can only be answered "not yet" (the build is local).</p>
<fieldset><legend>Push</legend>
<label><input type=radio name=q0 value="push-now"> yes &mdash; push it, I'll pull and run the checklist</label>
<label><input type=radio name=q0 value="push-wait"> not yet &mdash; keep working, push later</label>
</fieldset>

<h2>Question 2 &mdash; selecting your ship (checklist item 1)</h2>
<p class="hint">In the system view: click your ship in the field (it gets the
white box, below left) or click its row in the right-hand list. The right pane
should switch to the ship's SYSTEMS list (below right).</p>
<img src="img/p13/l1-select.png" alt="ship selected with white marker box">
<img src="img/p13/l2-pane.png" alt="ship systems pane with Mass Barrage Gun row">
<fieldset><legend>Ship selection + systems pane</legend>
<label><input type=radio name=q1 value="select-ok"> yes &mdash; selecting works and the systems pane comes up like this</label>
<label><input type=radio name=q1 value="select-broken"> no &mdash; selection or the pane misbehaves (describe)</label>
<label><input type=radio name=q1 value="looks-wrong"> it works but the LOOK is wrong vs the original (describe)</label>
<label><input type=radio name=q1 value="not-yet"> not yet &mdash; I haven't run the new build</label>
</fieldset>
<textarea id=q1n placeholder="if not: what happened instead"></textarea>

<h2>Question 3 &mdash; the attack (checklist items 4 + 5)</h2>
<p class="hint">With your ship selected, click a WEAPON row in the systems
pane (the selected row gets a solid bar), then click an enemy ship. The attack
is ORDERED: your ship does not move, and if it was marching somewhere the
march stops (that is what the original does &mdash; an accepted shot cancels
the pending move). Clicking empty space instead keeps the weapon armed, so you
can click another target without re-picking the weapon. Note: the shot itself
resolves at the turn tick like everything else &mdash; no explosion on click.</p>
<img src="img/p13/l2-armed.png" alt="weapon row selected with solid bar">
<img src="img/p13/l6-after.png" alt="after the attack: rail back to object list, ship still selected">
<fieldset><legend>Weapon-row then enemy click</legend>
<label><input type=radio name=q2 value="attack-ok"> yes &mdash; picking a weapon then clicking the enemy works, and the ship stays put / stops marching</label>
<label><input type=radio name=q2 value="attack-broken"> no &mdash; the attack doesn't arm, doesn't fire, or moves the ship (describe)</label>
<label><input type=radio name=q2 value="refuse-broken"> the attack works but clicking empty space DISARMS it (the original keeps it armed)</label>
<label><input type=radio name=q2 value="not-yet"> not yet &mdash; I haven't run the new build</label>
</fieldset>
<textarea id=q2n placeholder="if not: what you clicked and what happened"></textarea>

<h2>Question 4 &mdash; lane orders and two-click point orders (items 2 + 3)</h2>
<p class="hint">With a ship selected: clicking a star-lane marker sends it
along that lane. Clicking empty space once starts a pending point order (a
line follows the cursor; moving the mouse up/down raises or lowers the target
height); a second click commits it and the ship marches there over the next
turns. Right-click cancels a pending order; right-click over your ship or a
planet deselects it.</p>
<img src="img/p13/l4-armed.png" alt="two-click point order armed">
<fieldset><legend>Lane + point orders + right-click</legend>
<label><input type=radio name=q3 value="orders-ok"> yes &mdash; lane clicks, the two-click point order, and right-click cancel all behave</label>
<label><input type=radio name=q3 value="lane-broken"> lane clicks don't send the ship (describe)</label>
<label><input type=radio name=q3 value="point-broken"> the two-click point order misbehaves (describe)</label>
<label><input type=radio name=q3 value="not-yet"> not yet &mdash; I haven't run the new build</label>
</fieldset>
<textarea id=q3n placeholder="if not: what happened instead"></textarea>

<h2>Question 5 &mdash; how faithful does it feel vs the original?</h2>
<p class="hint">The RE can't reach two legs of the original's attack flow (the
planet-target and lane-blocker-target validators are still unread vendor code),
so those two target types are deliberately NOT armed yet &mdash; clicking a
planet or a lane with a weapon selected keeps the crosshair armed and does
nothing. Your memory of the original matters most here.</p>
<fieldset><legend>Faithfulness of the five checked behaviors</legend>
<label><input type=radio name=q4 value="faithful"> these five match my memory of the original</label>
<label><input type=radio name=q4 value="partly"> some match, some don't (describe which)</label>
<label><input type=radio name=q4 value="not-yet"> not yet &mdash; I haven't run the new build</label>
</fieldset>
<textarea id=q4n placeholder="which parts feel off vs the original"></textarea>

<h2>Question 6 &mdash; the <i>Other&nbsp;Items</i> list in the system view (added 2026-12-27)</h2>
<p class="hint">This one landed after the screenshots above were taken, so it
isn't in the build you may have pulled: pressing <i>Other&nbsp;Items</i> in the
system view now fills the right-hand list with the things in that system you
do <b>not</b> own &mdash; foreign ships, and worlds nobody has colonised.
<i>My&nbsp;Items</i> goes back to your own ships and colonies. The first pair
below is the rewrite at your home system Crell (you own Crell&nbsp;II;
Crell&nbsp;I is uncolonised). The second pair is the <b>original</b> game at
your home system Icarus, where all three worlds are yours &mdash; there the
list goes <i>empty</i> when Other&nbsp;Items is pressed, because there is
nothing there you don't own. What I need from your memory of the original:</p>
<img src="img/p14/port-crell-myitems.png" alt="rewrite, Crell, My Items: ship Red Dwarf and colony Crell II">
<img src="img/p14/port-crell-otheritems.png" alt="rewrite, Crell, Other Items: the uncolonised world Crell I, white name, no flag">
<img src="img/p14/orig-icarus-myitems.png" alt="original, Icarus, My Items: three colony rows with flags and green names">
<img src="img/p14/orig-icarus-other-empty.png" alt="original, Icarus, Other Items: the list is empty">
<fieldset><legend>The Other Items list</legend>
<label><input type=radio name=q6 value="uncolonised-ok"> yes &mdash; the original's Other&nbsp;Items list does show uncolonised worlds like that</label>
<label><input type=radio name=q6 value="only-foreign"> no &mdash; it only ever showed other players' ships, not uncolonised worlds (describe)</label>
<label><input type=radio name=q6 value="look-wrong"> the contents are right but the row look is wrong &mdash; colour, flag, or the dots at the right (describe)</label>
<label><input type=radio name=q6 value="not-yet"> not yet &mdash; I haven't run the new build</label>
</fieldset>
<textarea id=q6n placeholder="what the original's Other Items list showed, and what these rows should look like"></textarea>

<h2>Playtest 13 feedback</h2>
<fieldset><legend>Anything else you hit on the new build</legend>
<label><input type=radio name=q5 value="none"> nothing else this pass</label>
<label><input type=radio name=q5 value="notes-below"> see notes</label>
</fieldset>
<textarea id=q5n placeholder="playtest 13 notes"></textarea>

<button onclick="send()">Submit answers</button>
<script>
function send(){
  const fields = [];
  const add = (label, val) => { if (val) fields.push([label, val]); };
  const radio = n => { const e = document.querySelector('input[name='+n+']:checked'); return e ? e.value : ''; };
  const note  = n => { const e = document.getElementById(n); return e ? e.value.trim() : ''; };
  add('P13 push build =', radio('q0'));
  add('P13 select+pane =', radio('q1') + (note('q1n') ? ' | notes: '+note('q1n') : ''));
  add('P13 attack =', radio('q2') + (note('q2n') ? ' | notes: '+note('q2n') : ''));
  add('P13 orders =', radio('q3') + (note('q3n') ? ' | notes: '+note('q3n') : ''));
  add('P13 faithfulness =', radio('q4') + (note('q4n') ? ' | notes: '+note('q4n') : ''));
  add('P13 other-items list =', radio('q6') + (note('q6n') ? ' | notes: '+note('q6n') : ''));
  add('P13 playtest-13 =', radio('q5') + (note('q5n') ? ' | notes: '+note('q5n') : ''));
  if (!fields.length) { alert('nothing selected'); return; }
  fetch('/ruling', {method:'POST', headers:{'Content-Type':'application/json'},
    body: JSON.stringify({title:'playtest 13 acceptance', fields})})
    .then(r => r.text()).then(t => document.body.insertAdjacentHTML('beforeend','<p>'+t+'</p>'));
}
</script>
</body></html>
"""
with open(idx, "w") as f:
    f.write(HTML)
print("wrote", idx, len(HTML), "bytes")
