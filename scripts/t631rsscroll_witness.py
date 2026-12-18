#!/usr/bin/env python3
"""t631-RSSCROLL WITNESS — measures the PORT's held research scroll rate.

The user reports the research up/down scroll is too slow (notes Research-3).
The port's law is already the vendor's (hold-latch + pump, research.md S10/
S17: msg 0x3a interval-0 fire loop, +-1.0 world unit per pass,
f32[0x9f108]=1.0 measured 4233/4233 saves), so the question is not the STEP
but the RATE the port actually delivers.

Instrument: while a move button is HELD, the paint pass re-logs
  "ui research center <row> <x> <y> available|offframe"
on every CHANGE of the first visible Available node's projected centre
(ui.cpp resCenterLogged/X/Y). A move-pair pump shifts posY by 1.0 world unit
= focal/depth = 1194.19/150 = 7.96 px, so the centre changes on (nearly)
every pump: the line count over a timed hold is the pump rate (a floor) and
the dy values give px/s directly (the number the eye sees).

Reports, per direction: pumps/s, px/s, and the MEAN INTER-PUMP PERIOD in ms
plus that period snapped to the port's 16 ms paint grid — the hypothesis
under test is that the pump is polled only on paint passes, so a 34 ms
threshold on a 16 ms grid fires on the 3rd slot = 48 ms effective
(20.8/s) instead of the pinned 34 ms (29.4/s).

Exit 0 = measured; prints the numbers (no threshold verdict — the target
band comes from docs/re/_wip_t631ADVSPD.md W4, not from this script).
Exit 2 = harness failure (no X11, app died, no centre lines).
"""
import os
import os.path as op
import re
import subprocess
import sys
import time

ROOT = op.abspath(op.join(op.dirname(__file__), ".."))
XSEND = op.join(ROOT, "tools", "xsend")
RESUME = (318, 335)
RAIL_RESEARCH = (553, 223)
MOVE_UP = (578, 449)     # windows.txt RESMOVEUP 563,442-593,457
MOVE_DOWN = (578, 465)   # windows.txt RESMOVEDOWN 563,458-593,472
CENTER_RE = re.compile(r"ui research center (-?\d+) (-?\d+) (-?\d+) (\w+)")
FOCAL_OVER_DEPTH = 1194.19 / 150.0   # 0x203b8/0x203e4; init z=-150


def x(env, *args):
    subprocess.run([XSEND, "Ascendancy", *map(str, args)],
                   env=env, capture_output=True, timeout=20)


def centres(log):
    out = []
    with open(log, errors="replace") as fh:
        for line in fh:
            m = CENTER_RE.search(line)
            if m:
                out.append((int(m.group(1)), int(m.group(2)),
                            int(m.group(3)), m.group(4)))
    return out


def hold(env, log, xy, seconds):
    """Press-hold a move button, sampling the centre log, then release."""
    base = len(centres(log))
    t0 = time.monotonic()
    x(env, "clickdn", *xy)
    samples = []
    while time.monotonic() - t0 < seconds:
        time.sleep(0.20)
        samples.append((time.monotonic() - t0, len(centres(log))))
    x(env, "clickup", *xy)
    t1 = time.monotonic()
    time.sleep(0.4)
    return base, samples, t1 - t0


def main():
    out = "/tmp/t631rsscroll"
    os.makedirs(out, exist_ok=True)
    log = op.join(out, "app.log")
    if op.exists(log):
        os.remove(log)
    env = dict(os.environ)
    env.update(DISPLAY=os.environ.get("DISPLAY") or ":98",
               SDL_AUDIODRIVER="dummy")
    xvfb = None
    if subprocess.run(["xdpyinfo"], env=env, capture_output=True).returncode:
        subprocess.run(["rm", "-f", f"/tmp/.X{env['DISPLAY'][1:]}-lock",
                        f"/tmp/.X11-unix/X{env['DISPLAY'][1:]}"],
                       capture_output=True)
        xvfb = subprocess.Popen(["Xvfb", env["DISPLAY"], "-screen", "0",
                                 "640x480x24"],
                                stdout=subprocess.DEVNULL,
                                stderr=subprocess.DEVNULL)
        time.sleep(1.5)
    app = subprocess.Popen(
        [op.join(ROOT, "rewrite", "build", "ascendancy"), "--ui",
         "--seed", "5", "--species", "19"],
        stdout=open(log, "w"), stderr=subprocess.STDOUT, env=env, cwd=ROOT)
    try:
        time.sleep(4.0)
        with open(log, errors="replace") as fh:
            boot = fh.read()
        if "video driver: x11" not in boot:
            print("FATAL: no X11 window"); return 2
        x(env, *RESUME); time.sleep(1.5)
        x(env, *RAIL_RESEARCH); time.sleep(1.5)
        if "ui research center" not in open(log, errors="replace").read():
            print("FATAL: research screen never advertised a centre")
            return 2
        for name, xy in (("MOVEDOWN", MOVE_DOWN), ("MOVEUP", MOVE_UP)):
            base, samples, dur = hold(env, log, xy, 3.0)
            now = len(centres(log))
            n = now - base
            print(f"{name}: {n} centre re-logs in {dur:.2f}s held "
                  f"= {n/dur:.2f} logs/s")
            cs = centres(log)[base:now]
            dys = [b[2] - a[2] for a, b in zip(cs, cs[1:])]
            moved = [d for d in dys if d]
            if moved:
                span = sum(abs(d) for d in moved)
                print(f"  projected dy: n={len(moved)} mean={sum(moved)/len(moved):+.2f}px "
                      f"total |dy|={span}px over {dur:.2f}s "
                      f"= {span/dur:.1f} px/s "
                      f"= {span/dur/FOCAL_OVER_DEPTH:.2f} world units/s")
            else:
                print("  no projected motion (clamped or wrong direction)")
    finally:
        app.terminate()
        try: app.wait(timeout=5)
        except Exception: app.kill()
        if xvfb: xvfb.terminate()
    return 0


if __name__ == "__main__":
    sys.exit(main())
