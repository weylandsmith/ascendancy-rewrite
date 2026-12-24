#!/usr/bin/env python3
"""tPUSH9 ruling sheet (2026-12-24): playtest-10 READY note + feedback ask.

The user's 2026-12-23 note (verbatim): "I think we're getting close to a good
checkpoint for another playtest. Can you guide the loop to queue another push
to github soon?" — the push landed (public main 262b399 -> c941259), and this
sheet is the handoff: what to look at in the new build, plus one open feedback
row. Following the tP9 discipline: NOTHING pre-checked, nothing marked
recommended. POST lands as "USER:" lines via d1page/server.py's /ruling
handler. NEVER commit (d1page/ is gitignored).
Run: python3 scripts/tP10_ruling_page.py
"""
import os
import shutil

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
PAGE = os.path.join(ROOT, "work", "r1", "d1page")
os.makedirs(PAGE, exist_ok=True)

idx = os.path.join(PAGE, "index.html")
if os.path.exists(idx):
    shutil.copyfile(idx, os.path.join(PAGE, "index-d19r.html"))

HTML = """<!doctype html><html><head><meta charset="utf-8">
<title>Ascendancy — playtest 10 build is pushed (2026-12-24)</title>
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
<h1>Playtest 10: the new build is on GitHub &mdash; what to look at</h1>
<p class="hint">Since playtest 9, seventeen player-visible changes landed. This sheet
lists the ones worth exercising. Submitting any subset appends a dated block
to docs/DECISIONS.md and the next loop session acts on it.</p>

<h2>Getting the build</h2>
<pre>git clone https://github.com/weylandsmith/ascendancy-rewrite.git
cd ascendancy-rewrite
cmake -S rewrite -B build &amp;&amp; cmake --build build -j4
scripts/setup_data.sh /path/to/your/ascendancy   # one command: unpacks your .cobs into ./data/
./build/ascendancy                               # no switches; saves go to ./savegames/</pre>
<p>The <code>.cob</code> archives are now optional after setup &mdash; the game boots
from the unpacked <code>data/extracted/</code> folder alone.</p>

<h2>What to look at</h2>
<ul>
<li><b>Ships in transit are visible and in the right place.</b> A fleet moving
    between stars now shows in the system view at its recorded position with a
    dropline &mdash; the Atropos case from your day-1253 witness (the ship that
    was invisible mid-transit). Ships no longer sit on a decorative spiral.</li>
<li><b>Planets are where the original put them.</b> Planet placement comes from
    the original's fixed layout table (measured from 332 saved games), not a
    spiral &mdash; compare a system side-by-side with the original if you like.</li>
<li><b>Ship-completion popup.</b> When a ship finishes building you now get the
    original's "Construction of ship ... is complete on ..." notice with the
    ship's art, and its Go to Planet button opens the build world.</li>
<li><b>Music cycles.</b> Each song plays once and the next campaign theme is
    picked without repeats, like the original (it used to restart the same tune).</li>
<li><b>Research hover ETA.</b> Hovering any un-researched tech now shows its
    days-to-research, and a stalled project reads "(No Progress)".</li>
<li><b>Zero-switch launch.</b> No command-line options needed for data or saves;
    Alt-S mid-game still writes your campaign to a slot.</li>
</ul>

<h2>Playtest 10 feedback</h2>
<fieldset><legend>Playtest 10</legend>
<label><input type=radio name=q0 value="will-playtest"> I'll play the new build and file notes</label>
<label><input type=radio name=q0 value="not-yet"> not yet &mdash; keep working on what you can verify yourselves</label>
<label><input type=radio name=q0 value="done-notes"> done &mdash; notes are in scratchpad/ (or written below)</label>
</fieldset>
<textarea id=q0n placeholder="what broke, in plain language &mdash; no jargon needed"></textarea>

<button onclick="post()">Submit</button>
<script>
function post(){
  const fields=[];
  const r=document.querySelector('input[name=q0]:checked');
  if(r){
    let v=r.value;
    const t=document.getElementById('q0n');
    if(t&&t.value.trim()) v+=' | notes: '+t.value.trim();
    fields.push(["ADJ playtest-10 = ", v]);
  }
  if(!fields.length){alert('answer the row or write notes');return;}
  fetch('/ruling',{method:'POST',headers:{'Content-Type':'application/json'},
    body:JSON.stringify({title:"Adjudication tP10 sheet (playtest-10 build pushed 262b399..c941259)", fields:fields})})
   .then(r=>{document.body.innerText=r.ok?'Posted. The next loop session will act on it.':'POST failed '+r.status;});
}
</script>
</body></html>
"""

with open(idx, "w") as f:
    f.write(HTML)
print("wrote", idx, len(HTML), "bytes (previous sheet preserved as index-d19r.html)")
