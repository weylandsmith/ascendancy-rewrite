#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tP9-RSHOVERETA-Q12 — the MID-GAME VENDOR witness of the "(N days)" branch.

The law is CLOSED (docs/re/_wip_tP9RSHOVERETA.md F1-F12); the missing piece is
the visual witness on the ORIGINAL at a state with RESsum>0 (a fresh game can
only ever show "(No Progress)").

ROUTE (measured THIS session, run work/r1/tP9RSHOVERETA-Q12-20261222-025235):
the dfsg savestate ZIP route (tRIG-1 phase B) restores CAMPAIGN RAM (autosave
slot decoded turn=1086 in_game=True) but the GAME UI STAYS AT THE TITLE MENU —
the ZIP's CPU snapshot was taken while the production game sat idle at its
title, so resuming execution resumes the TITLE loop. The campaign UI therefore
rides the game's OWN Return-to-Current-Game (windows.txt RESUME rect
159,320..477,350; t250 window-rel (318,333)) on a mount that INCLUDES a COPY
of work/r1/game/RESUME.GAM. Attribution here is not the ZIP-attribution of
witness B (different question): it is (a) md5 of the copied RESUME.GAM, and
(b) a DOSBox savestate taken AFTER entering the campaign, decoded with
r1_slot -> turn/in_game + the research fields recomputed from that snapshot's
own bytes (the prediction is read from the state the screenshot shows).

LAWS RIDDEN: dfsg GUI (no -nogui) on a PRIVATE Xvfb (never :9); external
`timeout -s KILL` bound, never -time-limit on a state-holding session; scratch
COPY of work/r1/game, production ring NEVER the savedir; kill recorded PIDs
only; canvas origin MEASURED from the shot (window top + menubar), not
assumed; the days-line law F5-F7 (rate=TRUNC((RESsum+1)^0.85), days=
max(1,(cost-prog-1)//rate+1), rate<=0 -> '(No Progress)'); pane row = studied
row with the hover word 0xffff (selector 0x4862b..0x4866e) and the days line
draws for any UNOWNED row (gate 0x488ec) — so NO hover is required.

usage: ~/tools/revenv/bin/python scripts/tP9RSHOVERETA_Q12_session.py
       [--disp 93] [--budget 420]
Exit 0 = campaign entered + post-entry state decoded (the pixel verdict is
banked in q12_witness.json). 1 = honest negative.
"""
import argparse
import glob
import hashlib
import json
import math
import os
import os.path as op
import shutil
import signal
import struct
import subprocess
import sys
import time
import zipfile

ROOT = op.abspath(op.join(op.dirname(__file__), ".."))
sys.path.insert(0, op.dirname(op.abspath(__file__)))
import r1_slot as SL            # noqa: E402
from tP9RSHOVERETA_readline import read as read_lines  # noqa: E402

DFSG = "/usr/bin/dosbox-x"
XSEND = op.join(ROOT, "tools/xsend")
GAMESRC = op.join(ROOT, "work/r1/game")
RESUME_MD5_EXPECT = "5b382afb"   # docs/re/_wip_tRIG1.md A.1 (prefix)
RETURN_TO_GAME = (318, 333)      # t250 window-rel title-menu top option
RESEARCH_RAIL = (553, 223)       # windows.txt RESEARCH rect 474,208..632,238


def log_to(path):
    def log(msg):
        line = f"{time.strftime('%H:%M:%S')} {msg}"
        print(line, flush=True)
        with open(path, "a") as f:
            f.write(line + "\n")
    return log


def sh(cmd, env=None, timeout=60):
    return subprocess.run(cmd, capture_output=True, timeout=timeout, env=env)


def predict(mem, H, race=0):
    """The cited law chain (F5/F6/F7) on a save's own bytes."""
    u8 = lambda A: mem[A + H]                                # noqa: E731
    u16 = lambda A: struct.unpack_from("<H", mem, A + H)[0]  # noqa: E731
    u32 = lambda A: struct.unpack_from("<I", mem, A + H)[0]  # noqa: E731
    npl = u32(0x27C091) >> 16
    s = 0
    for p in range(npl):
        rec = 0x26D057 + p * 0x7B
        if u8(rec + 0x57) == race:
            s += u16(rec + 0x46)
    rate = 0 if s == 0 else int(math.trunc((s + 1) ** 0.85))
    prog = u16(0x2B84A0 + race * 2)
    studied = u16(0x2B8492 + race * 2)
    cost = u16(0x2B6782 + studied * 75) if studied != 0xFFFF else None
    owned = (bool((u32(0x2B678B + studied * 75) >> 24) & (1 << race))
             if studied != 0xFFFF else None)
    days = None
    if cost is not None:
        days = 0xFFFF if rate <= 0 else max(1, (cost - prog - 1) // rate + 1)
    line = None
    if days is not None:
        line = ("(No Progress)" if days == 0xFFFF
                else "(%d day%s)" % (days, "" if days == 1 else "s"))
    return {"race": race, "nplanets": npl, "ressum": s, "rate": rate,
            "prog": prog, "studied_row": studied, "cost": cost,
            "studied_owned": owned, "days_line": line}


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--disp", default="93")
    ap.add_argument("--budget", type=int, default=420)
    a = ap.parse_args()
    ts = time.strftime("%Y%m%d-%H%M%S")
    base = op.join(ROOT, "work/r1", f"tP9RSHOVERETA-Q12-{ts}")
    run = op.join(base, "run")
    savedir = op.join(base, "save")
    shots = op.join(base, "shots")
    for d in (run, savedir, shots):
        os.makedirs(d, exist_ok=True)
    log = log_to(op.join(run, "session.log"))

    # scratch game dir WITH a COPY of RESUME.GAM (the campaign-UI route)
    gdir = op.join(base, "game")
    if not op.exists(op.join(gdir, "ascend.exe")):
        shutil.copytree(GAMESRC, gdir, symlinks=True)
    rsrc = op.join(GAMESRC, "RESUME.GAM")
    rmd5 = hashlib.md5(open(rsrc, "rb").read()).hexdigest()
    log(f"mount {gdir}; RESUME.GAM md5={rmd5[:8]} (expect "
        f"{RESUME_MD5_EXPECT}) size={os.path.getsize(rsrc)}")

    conf = op.join(run, "session.conf")
    with open(conf, "w") as fh:
        fh.write(f"""[dosbox]
machine=svga_s3
memsize=16
captures={base}/caps
autosave=10 41-60
saveslot=41
saveremark=false
[sdl]
output=x11
fullscreen=false
autolock=false
[mixer]
nosound=true
[autoexec]
MOUNT C {gdir}
C:
ASCEND.EXE
""")
    disp = f":{a.disp}"
    xv = subprocess.Popen(["Xvfb", disp, "-screen", "0", "800x600x16"],
                          stdout=open(op.join(run, "xvfb.out"), "wb"),
                          stderr=subprocess.STDOUT)
    time.sleep(1.5)
    env = dict(os.environ, DISPLAY=disp)
    for k in ("http_proxy", "https_proxy", "HTTP_PROXY", "HTTPS_PROXY"):
        env.pop(k, None)
    logp = open(op.join(run, "dosbox.log"), "ab")
    child = subprocess.Popen(
        ["timeout", "-s", "KILL", "20m", DFSG, "-conf", conf,
         "-savedir", savedir],
        stdin=subprocess.DEVNULL, stdout=logp, stderr=subprocess.STDOUT,
        cwd=run, env=env, start_new_session=True)
    log(f"launched dfsg pid={child.pid} disp={disp}")
    rc = 1
    pids = [child.pid, xv.pid]
    wit = {"resume_gam_md5": rmd5, "shots": []}
    try:
        from PIL import Image
        import numpy as np

        def shot(name):
            p = op.join(shots, name)
            r = sh(["import", "-window", "root", p], env=env, timeout=30)
            if r.returncode == 0:
                wit["shots"].append(p)
            return p if r.returncode == 0 else None

        def screen_arr():
            p = shot("_poll.png")
            return np.asarray(Image.open(p).convert("RGB")).astype(int) \
                if p else None

        def orange_frac(arr):
            o = ((arr[..., 0] > 140) & (arr[..., 1] > 50) &
                 (arr[..., 2] < 110) & (arr[..., 0] - arr[..., 2] > 70))
            return float(o[100:580, 80:720].mean())

        def md5_shot():
            p = shot("_hash.png")
            return hashlib.md5(open(p, "rb").read()).hexdigest() if p else None

        # 1) title (orange frac law) + MEASURED canvas origin
        t0 = time.time()
        title = False
        hits = 0
        canvas = None
        while time.time() - t0 < a.budget * 0.35 and not title:
            time.sleep(5)
            arr = screen_arr()
            if arr is None:
                continue
            frac = orange_frac(arr)
            log(f"title poll orange={frac:.3f}")
            if frac > 0.20:
                hits += 1
                if hits >= 2:
                    title = True
                    o = ((arr[..., 0] > 140) & (arr[..., 1] > 50) &
                         (arr[..., 2] < 110) & (arr[..., 0] - arr[..., 2] > 70))
                    rows = np.nonzero(o.any(axis=1))[0]
                    cols = np.nonzero(o.any(axis=0))[0]
                    canvas = (int(cols.min()), int(rows.min()))
            else:
                hits = 0
        if not title:
            log("NEGATIVE: title never appeared")
            return 1
        wpos = sh([op.join(ROOT, "tools/winpos"), "DOSBox-X"], env=env)
        wx, wy = 0, 0
        if wpos.returncode == 0:
            parts = wpos.stdout.decode().split()
            wx, wy = int(parts[0]), int(parts[1])
        ox, oy = canvas[0] - wx, canvas[1] - wy
        log(f"canvas origin root=({canvas[0]},{canvas[1]}) window=({wx},{wy}) "
            f"-> game offset (+{ox},+{oy})")

        def click(gx, gy, tag=""):
            sh([XSEND, "DOSBox-X", "click", str(gx + ox), str(gy + oy)],
               env=env)
            log(f"click game({gx},{gy}) win({gx+ox},{gy+oy}) {tag}")
            time.sleep(1.2)

        def key(k):
            sh([XSEND, "DOSBox-X", "key", k], env=env)

        def wait_change(prev, timeout=12):
            t0 = time.time()
            while time.time() - t0 < timeout:
                time.sleep(1.5)
                h = md5_shot()
                if h and h != prev:
                    return True
            return False

        # 2) Return-to-Current-Game: the campaign-UI route. THE ZIP ROUTE IS
        #    NOT IT on this bank (measured 2026-12-22 run -025235: the ZIP
        #    load restored turn=1086 RAM but the UI stayed at the TITLE MENU —
        #    the production ring's autosave ZIPs snapshot a CPU parked AT THE
        #    TITLE, so resuming execution resumes the title loop; t260's
        #    mid-campaign resume worked because its ZIP was taken IN the
        #    campaign). Mount WITH RESUME.GAM and enter via the button.
        shot("01_title.png")
        key("Escape")
        time.sleep(0.6)
        entered = False
        for attempt in (1, 2, 3):
            h0 = md5_shot()
            click(*RETURN_TO_GAME, f"Return-to-Current-Game try {attempt}")
            wait_change(h0, 20)
            time.sleep(2.0)
            arr = screen_arr()
            post_orange = orange_frac(arr) if arr is not None else -1
            log(f"resume try {attempt}: orange_frac={post_orange:.3f} "
                f"(title ~0.47; campaign map is dark/teal)")
            if post_orange < 0.30:
                entered = True
                break
        shot("02_after_resume.png")
        if not entered:
            log("NEGATIVE: still on the title screen after 3 Resume clicks")
            return 1
        # NO Escape here: Escape with no popup up opens the GAME MENU (the
        # title-screen menu IS the in-game menu — measured 2026-12-22 run
        # -032440: 3 Escape presses after Resume put the title menu back and
        # the rail click hit nothing). Popups, if any, are dismissed by the
        # rail click landing on the rail itself (x>=474 is outside the centred
        # popup column; tEVQ EP-6 Escape edge stays unused on purpose).
        shot("03_map.png")

        # 3) rail RESEARCH (windows.txt NAME RESEARCH 474,208..632,238)
        h1 = md5_shot()
        click(*RESEARCH_RAIL, "rail RESEARCH")
        changed = wait_change(h1, 12)
        # park the cursor on the rail column (x=553 > RESWIN right edge 476):
        # the hover word stays 0xffff, so pane row = studied row (selector
        # 0x4862b..0x4866e) and the days line draws with NO hover (gate
        # 0x488ec = owned bit; studied row 59 is UNOWNED per the banked law)
        sh([XSEND, "DOSBox-X", "warp", str(553 + ox), str(300 + oy)], env=env)
        time.sleep(1.5)
        shot("04_research_nohover.png")
        # entry PROOF: the research header band (refcap y 55..66, x 160..320)
        # carries the green '<Race> Knowledge' title; the map screen has none
        hdr = {}
        for face in ("big", "sm"):
            try:
                hdr[face] = [(int(b[0]), int(b[1]), b[2], round(b[3], 2))
                             for b in read_lines(op.join(shots, "04_research_nohover.png"),
                                                 (40, 40, 470, 80), face, 1,
                                                 "green", 6)]
            except Exception as e:  # noqa: BLE001
                hdr[face] = f"ERROR {e}"
        wit["header_decode"] = hdr
        log(f"research changed={changed} header decode: {json.dumps(hdr)[:300]}")
        # secondary leg: hover a tree node (cursor inside RESWIN) — the hover
        # word path (msg 7/8 -> 0x47478); primary leg above needs NO hover
        sh([XSEND, "DOSBox-X", "warp", str(120 + ox), str(330 + oy)], env=env)
        time.sleep(1.5)
        shot("05_research_hover_node.png")

        # 4) PIN THE STATE: the dosbox autosave (autosave=10 41-60 fires every
        #    ~10 s regardless of the game's own turn cadence — measured run
        #    -025235: slots 41/42/43 at 10 s spacing) decodes the exact state
        #    the screenshots show: turn, in_game, research fields.
        pin_ts = time.time()
        snap = None
        deadline = time.time() + 45
        while time.time() < deadline and snap is None:
            time.sleep(3)
            cands = [sp for sp in sorted(glob.glob(op.join(savedir, "*.sav")))
                     if os.path.getmtime(sp) > pin_ts - 1]
            for sp in cands:
                try:
                    mem = zipfile.ZipFile(sp).read("Memory")
                    anch = SL.anchors_cached(ROOT, SL.load_payload(ROOT))
                    B = SL.base_of(mem, anch)
                    if B is None:
                        continue
                    d = SL.read_slot(sp, mem, B)
                    snap = (sp, d)
                    break
                except Exception:
                    continue
        shot("06_after_statepin.png")
        if snap:
            sp, d = snap
            wit["state_pin"] = {"slot": op.basename(sp), "turn": d["turn"],
                                "in_game": bool(d["in_game"]),
                                "mtime": os.path.getmtime(sp),
                                "shot_gap_s": os.path.getmtime(sp) -
                                os.path.getmtime(op.join(shots, "04_research_nohover.png"))}
            log(f"STATE PIN slot={op.basename(sp)} turn={d['turn']} "
                f"in_game={d['in_game']}")
            try:
                from tP9RSHOVERETA_Q12_predict import save_mem
                mem2, H = save_mem(sp)
                pred = predict(mem2, H, race=0)
                wit["prediction"] = pred
                log("PREDICTION " + json.dumps(pred))
            except Exception as e:  # noqa: BLE001
                log(f"prediction FAILED: {e}")
        else:
            log("WARN: no post-screenshot autosave decoded")

        # 5) decode the green text bands out of the research shots
        for sfile in ("04_research_nohover.png", "05_research_hover_node.png"):
            p = op.join(shots, sfile)
            if not op.exists(p):
                continue
            res = {}
            for face in ("big", "sm"):
                try:
                    res[face] = [(int(b[0]), int(b[1]), b[2], round(b[3], 2))
                                 for b in read_lines(p, (460, 40, 800, 620),
                                                    face, 1, "green", 6)]
                except Exception as e:  # noqa: BLE001
                    res[face] = f"ERROR {e}"
            wit.setdefault("decoded", {})[sfile] = res
            log(f"decoded {sfile}: {json.dumps(res)[:900]}")
        rc = 0 if (snap and wit.get("prediction")) else 1
        log(f"SESSION rc={rc}")
        return rc
    finally:
        with open(op.join(run, "q12_witness.json"), "w") as fh:
            json.dump(wit, fh, indent=1)
        for p in pids:
            try:
                os.kill(p, signal.SIGKILL)
            except Exception:
                pass
        log("[teardown] killed recorded pids")


if __name__ == "__main__":
    sys.exit(main())
