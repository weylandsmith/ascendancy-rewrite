#!/usr/bin/env python3
"""Quick validation of scripts/tFLEETROW2_fleet_census.py WITHOUT the long
player-build run.

DIFFERENTIAL DESIGN: two runs of the SAME seed at turn 0, both parked on the
Ships rail, differing ONLY in whether the fleet holds a record —
run A without the hook (the empty list) and run B with --dbg-fleet-home (the
tSYSSCR-9h witness hook, main.cpp: setFleetForTest({{kPlayer, home, home}}), a
ShipInTransit whose hullClass is the struct DEFAULT 3, campaign.h:191). The
fleet screen's background is the plain SDL_RenderClear colour (the map chrome
texture is drawn ONLY on the map screen, ui.cpp:2679), so every pixel that
differs between the two shots is something the ROW drew: its art (x<159), its
name/location text (x>=159), and the header ship count (y~13).

The census restricts itself to the art column x<159 inside the row-0 band, so
the two text differences cannot forge a result: the empty-list line starts at
x=15 (interior.x0+8) and the header sits above the band, so neither can create
ink at x<8 nor ink AT x==8 — the two assertions that decide the clip.

This VALIDATES THE CENSUS + the clip on a real class-3 row. It is NOT the
player-driven witness (that is tFLEETROW2_fleet_witness.py): the dbg hook is
instrumentation, not a build the player ordered.
"""
import os, subprocess, sys, time

ROOT = "/home/hrethric/projects/ascendancy"
OUT = os.environ.get("OUT", "/tmp/fr_sm")
os.makedirs(OUT, exist_ok=True)
ENV = dict(os.environ, DISPLAY=os.environ.get("DISPLAY") or ":97",
           SDL_AUDIODRIVER="dummy")


def run(tag, extra):
    log = os.path.join(OUT, f"{tag}.log")
    if os.path.exists(log):
        os.remove(log)
    app = subprocess.Popen([ROOT + "/rewrite/build/ascendancy", "--ui",
                            "--seed", os.environ.get("SEED", "5"),
                            "--species", os.environ.get("SPECIES", "19"),
                            "--campaign", "40000"] + extra,
                           stdout=open(log, "w"), stderr=subprocess.STDOUT,
                           env=ENV, cwd=ROOT)

    def click(x, y, pause=0.5):
        subprocess.run([ROOT + "/tools/xsend", "Ascendancy", str(x), str(y)],
                       env=ENV, capture_output=True)
        time.sleep(pause)

    try:
        time.sleep(5)
        txt = open(log, errors="replace").read()
        if "video driver: x11" not in txt:
            print(f"FATAL {tag}: no X11 window:", txt[:200])
            return None
        click(318, 335)            # RESUME
        time.sleep(1.2)
        click(553, 184)            # Ships rail (kRail[1] 474,169-632,199)
        time.sleep(1.2)
        g = subprocess.run([ROOT + "/tools/winpos", "Ascendancy"], env=ENV,
                           capture_output=True, text=True).stdout.split()
        if len(g) < 4 or g[2] != "640" or g[3] != "480":
            print("winpos FAIL", g)
            return None
        p = os.path.join(OUT, f"fleet-{tag}.png")
        subprocess.run(["import", "-window", "root", "-crop",
                        f"{g[2]}x{g[3]}+{g[0]}+{g[1]}", "+repage", p],
                       capture_output=True, timeout=90)
        txt = open(log, errors="replace").read()
        print(f"{tag}: shot {p}; screens:",
              [l for l in txt.splitlines() if "ui screen" in l])
        return p
    finally:
        subprocess.run(["kill", str(app.pid)], capture_output=True)
        time.sleep(0.6)


a = run("norow", [])
b = run("row", ["--dbg-fleet-home"])
if not a or not b:
    sys.exit(2)
print("\n=== census (no-row baseline vs class-3 row) ===")
rc = subprocess.run([sys.executable,
                     ROOT + "/scripts/tFLEETROW2_fleet_census.py", a, b,
                     "--species", os.environ.get("SPECIES", "19")],
                    capture_output=True, text=True)
print(rc.stdout, rc.stderr)
sys.exit(rc.returncode)
