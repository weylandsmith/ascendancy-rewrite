#!/usr/bin/env python3
"""tPUSH11 ruling sheet (2026-12-25): playtest-12 READY note + feedback ask.

The user queued this push verbatim: "queue another github push after the
escape fix". The push landed (public main 3bfeb53 -> 5535b4c, fast-forward,
fresh-clone verified 1139 tests / 0 failed / 0 warnings Release, data-less).
This sheet is the handoff. HEADLINE ASK: planet-screen Escape both ways —
idle Escape now leaves the planet screen, Escape with a project list or info
popup open closes only that popup (the fix that landed between pushes).
Following the tP9/tP10 discipline: NOTHING pre-checked, nothing marked
recommended. POST lands as "USER:" lines via d1page/server.py's /ruling
handler. NEVER commit (d1page/ is gitignored).
Run: python3 scripts/tPUSH11_ruling_page.py
Self-test discipline (tPUSH9): POST round-trip is verified against a SCRATCH
DECISIONS file on a scratch port (D11_DECISIONS_FILE / D11_PAGE_ROOT /
D11_PAGE_PORT env — the port comes from the ENV, not argv, tPUSH10 F7), the
scratch server is killed BY PID (never pkill -f server.py, tPUSH10 F7) and the
port verified closed; the real docs/DECISIONS.md is never pointed at by a test.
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
<title>Ascendancy — playtest 12 build is pushed (2026-12-25)</title>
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
</style></head><body>
<h1>Playtest 12: the new build is on GitHub &mdash; what to look at</h1>
<p class="hint">Two player-visible fixes since the playtest-11 build. Submitting
any subset appends a dated block to docs/DECISIONS.md and the next loop session
acts on it.</p>

<h2>Getting the build</h2>
<pre>git clone https://github.com/weylandsmith/ascendancy-rewrite.git
cd ascendancy-rewrite
cmake -S rewrite -B build &amp;&amp; cmake --build build -j4
scripts/setup_data.sh /path/to/your/ascendancy   # one command: unpacks your .cobs into ./data/
./build/ascendancy                               # no switches; saves go to ./savegames/</pre>

<h2>Question 1 &mdash; Escape on the planet screen</h2>
<p class="hint">This is the bug you filed in playtest 10: "Escape from the popup
when a square is clicked should only close that popup, but here it dumps back to
the system screen." The original defers Escape by one step: it closes the
innermost thing first, and only leaves the planet screen when nothing is open.
Both directions had to be right, so both are asked.</p>
<fieldset><legend>Escape with something open (project list / info popup / a clicked square)</legend>
<label><input type=radio name=q0 value="escape-popup-ok"> yes &mdash; Escape closes just what was open and stays on the planet screen</label>
<label><input type=radio name=q0 value="escape-still-dumps"> no &mdash; it still dumps me back to the system screen</label>
<label><input type=radio name=q0 value="escape-closes-too-much"> it closes the wrong thing, or closes several things at once</label>
<label><input type=radio name=q0 value="not-yet"> not yet &mdash; I haven't run the new build</label>
</fieldset>
<textarea id=q0n placeholder="if not: which popup, and what Escape did instead"></textarea>
<fieldset><legend>Escape with nothing open</legend>
<label><input type=radio name=q1 value="escape-exits-ok"> yes &mdash; Escape leaves the planet screen for the system view, as it used to</label>
<label><input type=radio name=q1 value="escape-now-stuck"> no &mdash; Escape does nothing, I'm stuck on the planet screen</label>
<label><input type=radio name=q1 value="not-yet"> not yet &mdash; I haven't run the new build</label>
</fieldset>
<textarea id=q1n placeholder="if not: what happened instead"></textarea>

<h2>Question 2 &mdash; where an arriving ship appears</h2>
<p class="hint">A ship that finishes its last jump used to materialise on top of
the sun. It now arrives out at the mouth of the lane it travelled, beside the
destination's lane stub. This is a measured change (20/20 lane endpoints of a
captured bank), so the question is whether it looks like the original.</p>
<fieldset><legend>Arrival position</legend>
<label><input type=radio name=q2 value="arrival-looks-right"> yes &mdash; it arrives where the original puts it</label>
<label><input type=radio name=q2 value="arrival-wrong"> no &mdash; it arrives somewhere wrong (describe where)</label>
<label><input type=radio name=q2 value="did-not-see"> I didn't catch an arrival</label>
</fieldset>
<textarea id=q2n placeholder="if wrong: where it appeared instead (on the sun, on the planet, off to one side...)"></textarea>

<h2>Playtest 12 feedback</h2>
<fieldset><legend>Playtest 12</legend>
<label><input type=radio name=q3 value="will-playtest"> I'll play the new build and file notes</label>
<label><input type=radio name=q3 value="not-yet"> not yet &mdash; keep working on what you can verify yourselves</label>
<label><input type=radio name=q3 value="done-notes"> done &mdash; notes are below (or screenshots in scratchpad/)</label>
</fieldset>
<textarea id=q3n placeholder="what broke, in plain language &mdash; no jargon needed"></textarea>

<button onclick="post()">Submit</button>
<script>
function post(){
  const fields=[];
  const names=[["q0","ADJ escape-with-popup-open = "],["q1","ADJ escape-idle-exits = "],
               ["q2","ADJ arrival-position = "],["q3","ADJ playtest-12 = "]];
  for(const [n,label] of names){
    const r=document.querySelector('input[name='+n+']:checked');
    if(!r) continue;
    let v=r.value;
    const t=document.getElementById(n+'n');
    if(t&&t.value.trim()) v+=' | notes: '+t.value.trim();
    fields.push([label, v]);
  }
  if(!fields.length){alert('answer a row or write notes');return;}
  fetch('/ruling',{method:'POST',headers:{'Content-Type':'application/json'},
    body:JSON.stringify({title:"Adjudication tP11 sheet (playtest-12 build pushed 3bfeb53..5535b4c)", fields:fields})})
   .then(r=>{document.body.innerText=r.ok?'Posted. The next loop session will act on it.':'POST failed '+r.status;});
}
</script>
</body></html>
"""

with open(idx, "w") as f:
    f.write(HTML)
print("wrote", idx, len(HTML), "bytes (previous sheet preserved as index-d19r.html)")
