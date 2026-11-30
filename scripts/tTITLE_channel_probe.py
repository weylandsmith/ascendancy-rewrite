#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later

"""tTITLE channel probe — reproduce the r1_adcapture ENVIRONMENT (Xvfb
640x480x24, scratch work/r1/game, same conf shape) and test whether a title
row ACTIVATES there.

Why: the ladder run work/r1/tTITLE-both-20261130-050914 was DEAF on both
channels (RFB move + xsend warp changed ZERO px at the New Game row, while the
c3 run at 800x600 saw the highlight move 240..270 -> 280..310). The r1_adcapture
harness is the banked-working driver for the PRODUCTION binary (dozens of runs
into campaign), so its environment is the reference: 640x480x24 screen, window
at root origin, xsend window-relative coords.

Rungs:
  0 baseline grab
  1 xsend warp (250,295)          -> hover census (rows 280..310 = New Game)
  2 xsend click (250,295) x1      -> screen diff vs baseline
  3 xsend click x1 more           -> (c3 law: first hover, second fires)
Exit 0 = something changed (channel live); 1 = deaf (honest negative).
"""
import os
import os.path as op
import subprocess
import sys
import time

ROOT = op.abspath(op.join(op.dirname(__file__), ".."))
sys.path.insert(0, op.join(ROOT, "scripts"))
from PIL import Image, ImageChops                      # noqa: E402

SCRATCH = op.join(ROOT, "work/r1/game")
DISP = ":94"
XVFB_GEOM = "640x480x24"
XSEND = op.join(ROOT, "tools", "xsend")


def log(p, m):
    line = f"{time.strftime('%H:%M:%S')} {m}"
    print(line, flush=True)
    with open(p, "a") as fh:
        fh.write(line + "\n")


def grab(out, name, disp=DISP):
    raw = op.join(out, f"{name}.png")
    r = subprocess.run(["import", "-window", "root", raw],
                       capture_output=True, timeout=30,
                       env=dict(os.environ, DISPLAY=disp))
    if r.returncode != 0:
        log(op.join(out, "probe.log"), f"grab fail {name}: {r.stderr[:150]!r}")
        return None
    im = Image.open(raw).convert("RGB")
    bb = im.getbbox()
    if bb and (bb[2] - bb[0], bb[3] - bb[1]) != (640, 480):
        im = im.crop((bb[0], bb[1], bb[0] + 640, bb[1] + 480))
    return im


def teal(im):
    px = im.load()
    rows = []
    for y in range(150, 470):
        c = 0
        for x in range(95, 405, 3):
            r, g, b = px[x, y]
            if g > 55 and b > 60 and r < 40:
                c += 1
        if c > 50:
            rows.append(y)
    return rows


def diff(a, b):
    d = ImageChops.difference(a, b)
    h = d.histogram()
    npix = a.size[0] * a.size[1]
    return npix - min(h[0], h[256], h[512]), d.getbbox()


def main():
    out = op.join(ROOT, "work", "r1",
                  f"tTITLE-ch-{time.strftime('%Y%m%d-%H%M%S')}")
    os.makedirs(out, exist_ok=True)
    lp = op.join(out, "probe.log")
    assert op.abspath(SCRATCH).startswith(op.join(ROOT, "work")), SCRATCH
    if not op.exists(op.join(SCRATCH, "ascend.exe")):
        log(lp, f"scratch {SCRATCH} has no ascend.exe — not building it here")
        return 2
    conf = op.join(out, "probe.conf")
    open(conf, "w").write(f"""[dosbox]
machine=svga_s3
memsize=16
captures={out}/caps
autosave=10 41-60
saveremark=false
[sdl]
output=x11
fullscreen=false
autolock=false
[mixer]
nosound=true
[autoexec]
MOUNT C {SCRATCH}
C:
ASCEND.EXE
""")
    xv = subprocess.Popen(["Xvfb", DISP, "-screen", "0", XVFB_GEOM],
                          stdout=open(op.join(out, "xvfb.out"), "wb"),
                          stderr=subprocess.STDOUT)
    time.sleep(2)
    env = dict(os.environ, DISPLAY=DISP, TERM="xterm")
    for k in ("http_proxy", "https_proxy", "HTTP_PROXY", "HTTPS_PROXY"):
        env.pop(k, None)
    child = subprocess.Popen(
        ["/usr/bin/dosbox-x", "-conf", conf, "-nogui", "-savedir",
         op.join(out, "save"), "-time-limit", "420"],
        stdout=open(op.join(out, "dosbox.out"), "wb"),
        stderr=subprocess.STDOUT, cwd=out, env=env, close_fds=True)
    log(lp, f"dosbox pid={child.pid} disp={DISP} geom={XVFB_GEOM}")
    live = False
    try:
        base = None
        t0 = time.time()
        while time.time() - t0 < 240:
            if child.poll() is not None:
                log(lp, f"dosbox exited rc={child.returncode}")
                return 2
            time.sleep(5)
            im = grab(out, f"poll{int(time.time()-t0)}")
            if im is None:
                continue
            tr = teal(im)
            log(lp, f"poll {int(time.time()-t0)}s teal={tr[:2]}..{tr[-2:]} n={len(tr)} bbox={im.size}")
            if len(tr) > 0:
                base = im
                break
        if base is None:
            log(lp, "NEGATIVE: no title menu highlight observed")
            return 1
        base = grab(out, "base")
        log(lp, f"base teal {teal(base)}")

        def rung(nm, args, wait=6):
            r = subprocess.run([XSEND, "DOSBox"] + args, capture_output=True,
                               timeout=20, env=env)
            time.sleep(wait)
            im = grab(out, nm)
            px, bx = diff(base, im)
            log(lp, f"RUNG {nm} {args}: rc={r.returncode} out={r.stdout[:80]!r} "
                    f"err={r.stderr[:80]!r} changed_px={px} bbox={bx} "
                    f"teal={teal(im)}")
            return px, im

        px, im = rung("r1_warp", ["warp", "250", "295"], wait=4)
        if px:
            live = True
        px2, im2 = rung("r2_click", ["click", "250", "295"], wait=8)
        if px2:
            live = True
        px3, im3 = rung("r3_click", ["click", "250", "295"], wait=8)
        if px3:
            live = True
        log(lp, f"VERDICT: channel {'LIVE' if live else 'DEAF'} "
                f"(warp={px} click={px2} click2={px3})")
        return 0 if live else 1
    finally:
        for p in (child, xv):
            try:
                p.terminate()
                for _ in range(20):
                    if p.poll() is not None:
                        break
                    time.sleep(0.5)
                if p.poll() is None:
                    p.kill()
            except Exception:
                pass
        log(lp, "cleanup (own pids only)")


if __name__ == "__main__":
    raise SystemExit(main())
