#!/usr/bin/env python3
"""t631-RSSCROLL RATE PROBE — the pump rate, measured with timestamps.

WHY THIS EXISTS: the first instrument (t631rsscroll_witness.py) counted
centre re-logs over a 3 s hold and got 15 in BOTH directions — the travel hit
resClampPosY's Y-extent bound (row-0 screen y 240->120 px = 15 world units at
seed 5 turn 0) and then sat clamped. Count-over-hold therefore measured the
CLAMP RANGE, not the rate. This probe samples the app's own change-only
"ui research center" line every 10 ms and records WHEN each new line landed,
so the inter-pump period is measured directly over the unclamped part of the
travel.

Directions probed:
  MOVE DOWN  (RESMOVEDOWN 578,465) — posY += 1.0/pump, clamp-bounded travel.
  ROT RIGHT  (RESROTRIGHT 547,457) — yaw += 3 deg/pump, UNBOUNDED: the helix
             keeps rotating, so this leg measures the pump rate with no clamp
             in the path. This is the leg that settles the rate question.

Exit 0 always if a rate was measured; prints per-leg: samples, first-change
latency, median inter-change period, and the implied passes/s.
"""
import os
import os.path as op
import re
import subprocess
import sys
import time

ROOT = op.abspath(op.join(op.dirname(__file__), ".."))
XSEND = op.join(ROOT, "tools", "xsend")
RESUME, RAIL = (318, 335), (553, 223)
MOVE_DOWN, ROT_RIGHT, ROT_LEFT = (578, 465), (547, 457), (531, 457)
CENTER_RE = re.compile(r"ui research center (-?\d+) (-?\d+) (-?\d+) (\w+)")


def x(env, *args):
    subprocess.run([XSEND, "Ascendancy", *map(str, args)],
                   env=env, capture_output=True, timeout=20)


def count_centres(log):
    with open(log, errors="replace") as fh:
        return sum(1 for line in fh if CENTER_RE.search(line))


def hold_timed(env, log, xy, seconds):
    """Hold a button; return the timestamps of NEW centre lines (ms)."""
    base = count_centres(log)
    stamps = []
    t0 = time.monotonic()
    x(env, "clickdn", *xy)
    tp = time.monotonic()
    last = base
    while time.monotonic() - t0 < seconds:
        time.sleep(0.010)
        c = count_centres(log)
        now = time.monotonic()
        while last < c:
            stamps.append((now - tp) * 1000.0)
            last += 1
    x(env, "clickup", *xy)
    return stamps


def report(name, stamps):
    if len(stamps) < 3:
        print(f"{name}: only {len(stamps)} changes — no rate")
        return None
    gaps = [b - a for a, b in zip(stamps, stamps[1:])]
    gaps_sorted = sorted(gaps)
    med = gaps_sorted[len(gaps_sorted) // 2]
    # the FIRST gap includes XSend round-trip + press latency; report it but
    # score the rate off the median gap.
    print(f"{name}: {len(stamps)} changes, first +{stamps[0]:.0f} ms, "
          f"median gap {med:.1f} ms => {1000.0/med:.1f} pumps/s "
          f"(pinned cadence 34 ms => 29.4/s)")
    return med


def main():
    out = "/tmp/t631rss_rate"
    os.makedirs(out, exist_ok=True)
    log = op.join(out, "app.log")
    if op.exists(log):
        os.remove(log)
    env = dict(os.environ)
    env.update(DISPLAY=os.environ.get("DISPLAY") or ":94",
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
        if "video driver: x11" not in open(log, errors="replace").read():
            print("FATAL: no X11 window"); return 2
        x(env, *RESUME); time.sleep(1.5)
        x(env, *RAIL); time.sleep(1.5)
        if "ui research center" not in open(log, errors="replace").read():
            print("FATAL: research screen never advertised a centre")
            return 2
        report("ROT RIGHT (unclamped)", hold_timed(env, log, ROT_RIGHT, 2.0))
        time.sleep(0.5)
        report("MOVE DOWN (clamp-bounded)",
               hold_timed(env, log, MOVE_DOWN, 1.0))
    finally:
        app.terminate()
        try:
            app.wait(timeout=5)
        except Exception:
            app.kill()
        if xvfb:
            xvfb.terminate()
    return 0


if __name__ == "__main__":
    sys.exit(main())
