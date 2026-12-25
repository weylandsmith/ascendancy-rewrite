#!/usr/bin/env python3
"""tPUSH10 ruling sheet (2026-12-25): playtest-11 READY note + feedback ask.

The user queued this push verbatim: "queue up a push to github after
tP10-FONTS". The push landed (public main c941259 -> 3bfeb53, fast-forward,
fresh-clone verified 1137 tests / 0 failed / 0 warnings). This sheet is the
handoff: what to exercise in the new build, with the FONTS question as the
headline ask (tP10-FONTS closed the popup/dialog/project-box/research-pane
faces at measurement; the remaining small-font sites need a per-surface human
witness — ask the user specifically whether popup text size now matches the
original). Following the tP9 discipline: NOTHING pre-checked, nothing marked
recommended. POST lands as "USER:" lines via d1page/server.py's /ruling
handler. NEVER commit (d1page/ is gitignored).
Run: python3 scripts/tPUSH10_ruling_page.py
Self-test discipline (tPUSH9): POST round-trip is verified against a SCRATCH
DECISIONS file on a scratch port (D11_DECISIONS_FILE / D11_PAGE_ROOT env),
the scratch server is killed and the port verified closed; the real
docs/DECISIONS.md is never pointed at by a test.
"""
import os
import shutil

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
PAGE = os.environ.get("D11_PAGE_ROOT") or os.path.join(ROOT, "work", "r1", "d1page")
os.makedirs(PAGE, exist_ok=True)

idx = os.path.join(PAGE, "index.html")
if os.path.exists(idx):
    shutil.copyfile(idx, os.path.join(PAGE, "index-d19r.html"))

HTML = """<!doctype html><html><head><meta charset="utf-8">
<title>Ascendancy — playtest 11 build is pushed (2026-12-25)</title>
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
.ok{color:#7fbf7f;font-weight:600}
</style></head><body>
<h1>Playtest 11: the new build is on GitHub &mdash; what to look at</h1>
<p class="hint">Nine commits since the playtest-10 build, six of them
player-visible. Submitting any subset appends a dated block to
docs/DECISIONS.md and the next loop session acts on it.</p>

<h2>Getting the build</h2>
<pre>git clone https://github.com/weylandsmith/ascendancy-rewrite.git
cd ascendancy-rewrite
cmake -S rewrite -B build &amp;&amp; cmake --build build -j4
scripts/setup_data.sh /path/to/your/ascendancy   # one command: unpacks your .cobs into ./data/
./build/ascendancy                               # no switches; saves go to ./savegames/</pre>

<h2>The one question this round</h2>
<fieldset><legend>Popup text size</legend>
<label><input type=radio name=q0 value="fonts-match"> yes &mdash; popup/dialog text now matches the original's size</label>
<label><input type=radio name=q0 value="fonts-still-small"> no &mdash; still too small (say which screen)</label>
<label><input type=radio name=q0 value="fonts-too-big"> it overshoots &mdash; now too big somewhere</label>
<label><input type=radio name=q0 value="not-yet"> not yet &mdash; I haven't run the new build</label>
</fieldset>
<textarea id=q0n placeholder="if not: WHICH screens still look wrong (planet popup, event notice, ability dialog, project box, research pane, system header, status detail...)"></textarea>

<h2>What else to look at</h2>
<ul>
<li><b>Big-font text.</b> Popups, dialog boxes, the current-project box and the
research detail pane now draw in the original's 11-pixel face (was 8), with
the original's 13-pixel line pitch and measured button-label baselines.
The screens we could NOT pixel-measure against the original are the system-view
header, the status-screen detail pane and the ability buttons &mdash; tell us if
those look wrong either way.</li>
<li><b>Planets (status) screen rows.</b> Press the LEFT half of a row (the sun
side) and you get that star's system view; press the RIGHT half and you get
the planet screen. A press with no row under the cursor does nothing.</li>
<li><b>Ship naming.</b> Order a ship, leave the designer, and a "Name Your
Ship" box appears; the name rides the build and shows in the system view and
the completion notice.</li>
<li><b>Component rail.</b> The ship design screen's right-hand rail is now the
original's framed navy panel.</li>
<li><b>Escape on the planet screen</b> closes just what's open (project list,
then info popup) and never dumps you to the system view.</li>
<li><b>Ship select + move orders</b> in the system view (white hollow-rect
marker; click a destination star to order).</li>
</ul>

<h2>Playtest 11 feedback</h2>
<fieldset><legend>Playtest 11</legend>
<label><input type=radio name=q1 value="will-playtest"> I'll play the new build and file notes</label>
<label><input type=radio name=q1 value="not-yet"> not yet &mdash; keep working on what you can verify yourselves</label>
<label><input type=radio name=q1 value="done-notes"> done &mdash; notes are below (or in scratchpad/)</label>
</fieldset>
<textarea id=q1n placeholder="what broke, in plain language &mdash; no jargon needed"></textarea>

<button onclick="post()">Submit</button>
<script>
function post(){
  const fields=[];
  const r=document.querySelector('input[name=q0]:checked');
  if(r){
    let v=r.value;
    const t=document.getElementById('q0n');
    if(t&&t.value.trim()) v+=' | notes: '+t.value.trim();
    fields.push(["ADJ fonts-question = ", v]);
  }
  const r1=document.querySelector('input[name=q1]:checked');
  if(r1){
    let v=r1.value;
    const t=document.getElementById('q1n');
    if(t&&t.value.trim()) v+=' | notes: '+t.value.trim();
    fields.push(["ADJ playtest-11 = ", v]);
  }
  if(!fields.length){alert('answer a row or write notes');return;}
  fetch('/ruling',{method:'POST',headers:{'Content-Type':'application/json'},
    body:JSON.stringify({title:"Adjudication tP10 sheet (playtest-11 build pushed c941259..3bfeb53)", fields:fields})})
   .then(r=>{document.body.innerText=r.ok?'Posted. The next loop session will act on it.':'POST failed '+r.status;});
}
</script>
</body></html>
"""

with open(idx, "w") as f:
    f.write(HTML)
print("wrote", idx, len(HTML), "bytes (previous sheet preserved as index-d19r.html)")
