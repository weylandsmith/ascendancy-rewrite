#!/usr/bin/env python3
"""tPUSH9 ruling sheet (2026-12-19): three rows, plain language, nothing pre-checked.

Rows (per the STATE.md NEXT ACTION and the user's standing instruction from
the 2026-12-19 ruling — "Next time you ask for a ruling on these items,
please describe them in more detail", i.e. plain language, no task ids):

  q0  PLAYTEST-9 feedback ask against the NEW push (the save writer and the
      zero-switch launch are IN this time — the 2026-12-19 ruling page told
      the playtester they were missing; that note is now obsolete).
  q1  OQ-019 + OQ-016 disposition, in the user-approved plain wording
      (DECISIONS.md APPLIED 2026-12-19).
  q2  D47 confirmation: shipped launch layout (./data + ./savegames/) vs
      saves in the launch folder itself.

Discipline (tADJ law): NOTHING pre-checked, nothing marked recommended. POST
lands as "USER:" lines via d1page/server.py's fields handler (labels become
"USER: <label> = <value>"). NEVER commit (d1page/ is gitignored).
Run: python3 scripts/tP9_ruling_page.py
"""
import os
import shutil

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
PAGE = os.path.join(ROOT, "work", "r1", "d1page")
os.makedirs(PAGE, exist_ok=True)

idx = os.path.join(PAGE, "index.html")
if os.path.exists(idx):
    shutil.copyfile(idx, os.path.join(PAGE, "index-d18r.html"))

HTML = """<!doctype html><html><head><meta charset="utf-8">
<title>Ascendancy — playtest 9 + two questions (2026-12-19)</title>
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
<h1>Playtest 9, the per-ship design question, and where saves should land</h1>
<p class="hint">Three questions, nothing pre-selected. Submitting any subset appends a
dated block to docs/DECISIONS.md and the next loop session acts on it.</p>

<h2>1 &mdash; Playtest 9: what broke?</h2>
<p><span class="ok">A new build is on GitHub.</span> The two things the last sheet
said were missing are now in:</p>
<ul>
<li><b>Saving works.</b> While playing, press <code>Alt-S</code>, click a slot row,
    and your campaign is written. The title screen's Save button still refuses
    (it has no live campaign to save yet).</li>
<li><b>No command-line options.</b> Put your <code>.cob</code> archive files and the
    <code>extracted/</code> folder into a folder called <code>data</code> next to
    where you run from, then just run <code>./build/ascendancy</code>. Saves go to
    <code>./savegames/</code> there, created the first time you save.</li>
</ul>
<pre>git clone https://github.com/weylandsmith/ascendancy-rewrite.git
cd ascendancy-rewrite
cmake -S rewrite -B build &amp;&amp; cmake --build build -j4
mkdir -p data        # put your .cob files and extracted/ in here
./build/ascendancy</pre>
<fieldset><legend>Playtest 9</legend>
<label><input type=radio name=q0 value="will-playtest"> I'll play the new build and file notes</label>
<label><input type=radio name=q0 value="not-yet"> not yet — keep working on what you can verify yourselves</label>
<label><input type=radio name=q0 value="done-notes"> done — notes are in scratchpad/ (or written below)</label>
</fieldset>
<textarea id=q0n placeholder="what broke, in plain language — no jargon needed"></textarea>

<h2>2 &mdash; The two questions you asked us to describe in plain language</h2>
<p><b>Per-ship designs (what we call OQ-019):</b> in the original, each ship gets
its own hull and gizmo loadout — designs that persist per ship, and you give
orders to individual ships. The port currently runs one shared fleet model:
every ship of a type is the same design. Making it per-ship is a real
restructuring of the fleet code; the original's exact per-ship rules need a
live DOSBox capture to read, not more save-file archaeology.</p>
<p><b>The last few economy numbers (what we call OQ-016):</b> a handful of
per-turn numbers in the original's economy (income and growth cadence
details) still run on our best reading rather than the original's exact code
paths. The remaining code paths can only be read from a live DOSBox capture
of the original, not from the save files we already have.</p>
<fieldset><legend>Both items, one answer</legend>
<label><input type=radio name=q1 value="fund-capture"> keep both open and fund the live-capture work for them</label>
<label><input type=radio name=q1 value="per-ship-only"> per-ship designs matter more — work that side first</label>
<label><input type=radio name=q1 value="economy-only"> the economy numbers matter more — work that side first</label>
<label><input type=radio name=q1 value="drop-both"> drop both — ship the port as it plays today and move to the next missing feature</label>
</fieldset>
<textarea id=q1n placeholder="notes"></textarea>

<h2>3 &mdash; Where should saves land? (confirming what shipped)</h2>
<p>Your 2026-12-18 ruling said saves go to "either the folder that the game
was launched from, or to ./savegames/ off of" it. We shipped
<code>./savegames/</code> (launch folder, subdirectory, created on first save),
with <code>--saves DIR</code> still available as an override.</p>
<fieldset><legend>Save location</legend>
<label><input type=radio name=q2 value="keep-savegames"> ./savegames/ is what I want — keep it</label>
<label><input type=radio name=q2 value="launch-folder"> put the .sav files directly in the launch folder instead</label>
</fieldset>
<textarea id=q2n placeholder="notes"></textarea>

<button onclick="post()">Submit</button>
<script>
function post(){
  const labels=["ADJ playtest-9","ADJ OQ-019+OQ-016 disposition","ADJ D47 save location"];
  const fields=[];
  for(let i=0;i<3;i++){
    const r=document.querySelector('input[name=q'+i+']:checked');
    if(!r) continue;
    let v=r.value;
    const t=document.getElementById('q'+i+'n');
    if(t&&t.value.trim()) v+=' | notes: '+t.value.trim();
    fields.push([labels[i]+" = ", v]);
  }
  if(!fields.length){alert('answer at least one row');return;}
  fetch('/ruling',{method:'POST',headers:{'Content-Type':'application/json'},
    body:JSON.stringify({title:"Adjudication tP9 sheet (playtest-9, OQ-019/016 plain-worded, D47 save location)", fields:fields})})
   .then(r=>{document.body.innerText=r.ok?'Posted. The next loop session will act on it.':'POST failed '+r.status;});
}
</script>
</body></html>
"""

with open(idx, "w") as f:
    f.write(HTML)
print("wrote", idx, len(HTML), "bytes (previous sheet preserved as index-d18r.html)")
