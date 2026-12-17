#!/usr/bin/env python3
"""t631-ADVSPD WITNESS — measures the PORT's continuous-advance rate live.

The vendor cadence is measured (docs/re/_wip_t631ADVSPD.md W4: 29.25 passes/s
azimuth-integration + 34.8 turns/s save-ring burst peak). The port's CONT leg
now paces at kContAdvanceTickMs=32 (ui.h). This witness MEASURES the shipped
rate end-to-end: boot the port, resume, click NEXTTURNCONT (594,67 =
kNextTurnCont centre, the same coordinate the tFLEETROW2 driver uses), sample
the app's own "ui cont advance t<N>" witness line at 10 Hz, and report turns
per second over the steady window.

Halts: the halt leg (a star-bearing notice) disarms the latch — the witness
re-clicks CONT and restarts the measurement window; only windows of >=15
turns are scored. Exit 0 = a window measured with rate >= 25 turns/s (the
measured vendor band floor), 1 = slower (the defect survived), 2 = harness
failure (no window, app died, no X11).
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
CONT = (594, 67)
ENV = dict(os.environ)

def main():
    out = "/tmp/t631advspd"
    os.makedirs(out, exist_ok=True)
    log = op.join(out, "app.log")
    if op.exists(log):
        os.remove(log)
    ENV.update(DISPLAY=os.environ.get("DISPLAY") or ":98",
               SDL_AUDIODRIVER="dummy")
    xvfb = None
    if subprocess.run(["xdpyinfo"], env=ENV, capture_output=True).returncode:
        subprocess.run(["rm", "-f", f"/tmp/.X{ENV['DISPLAY'][1:]}-lock",
                        f"/tmp/.X11-unix/X{ENV['DISPLAY'][1:]}"],
                       capture_output=True)
        xvfb = subprocess.Popen(["Xvfb", ENV["DISPLAY"], "-screen", "0",
                                 "640x480x24"], stdout=subprocess.DEVNULL,
                                stderr=subprocess.DEVNULL)
        time.sleep(1.5)
    app = subprocess.Popen(
        [op.join(ROOT, "rewrite/build/ascendancy"), "--ui", "--seed", "5",
         "--species", "19"],
        stdout=open(log, "w"), stderr=subprocess.STDOUT, env=ENV, cwd=ROOT)
    rate = None
    try:
        time.sleep(4.0)
        with open(log, errors="replace") as fh:
            boot = fh.read()
        if "video driver: x11" not in boot:
            print("FATAL: no X11 window"); return 2
        subprocess.run([XSEND, "Ascendancy", str(RESUME[0]), str(RESUME[1])],
                       env=ENV, capture_output=True, timeout=20)
        time.sleep(2.0)
        subprocess.run([XSEND, "Ascendancy", str(CONT[0]), str(CONT[1])],
                       env=ENV, capture_output=True, timeout=20)
        pat = re.compile(r"ui cont advance t(\d+)")
        samples = []          # (t_wall, turn)
        t_end = time.time() + 45
        window = None         # (t0, n0) start of a clean window
        halts_seen = 0
        while time.time() < t_end:
            time.sleep(0.1)
            with open(log, errors="replace") as fh:
                txt = fh.read()
            turns = [int(m) for m in pat.findall(txt)]
            if not turns:
                continue
            now = time.time()
            n = len(turns)
            if window and (n == window[2]):     # stalled: latch halted
                # The halt leg disarms on a notice (tHALT-1 L3, vendor-true)
                # and LOGS "ui cont advance halt". Escape is safe ONLY on the
                # modal leg (Escape at the bare map quits to title — F8 D1
                # trap), so gate the keypress on the halt line appearing.
                with open(log, errors="replace") as fh:
                    halt_now = fh.read().count("cont advance halt")
                if halt_now > halts_seen:
                    halts_seen = halt_now
                    subprocess.run([XSEND, "Ascendancy", "key", "escape"],
                                   env=ENV, capture_output=True, timeout=20)
                    time.sleep(0.3)
                subprocess.run([XSEND, "Ascendancy", str(CONT[0]),
                                str(CONT[1])], env=ENV, capture_output=True,
                               timeout=20)
                window = None
                continue
            if window is None:
                window = (now, turns[0], n)
                continue
            dt = now - window[0]
            dturn = n - window[2]
            if dturn >= 15:
                rate = dturn / dt
                print(f"window: {dturn} advances in {dt:.2f} s = "
                      f"{rate:.2f} turns/s (turns t{window[1]}..{turns[-1]})")
                break
        if rate is None:
            print("FAIL: no >=15-advance window observed in 45 s")
            return 1
    finally:
        app.terminate()
        try:
            app.wait(timeout=10)
        except Exception:
            app.kill()
        if xvfb:
            xvfb.terminate()
    verdict = 0 if rate >= 25.0 else 1
    print(f"VERDICT {'PASS' if verdict == 0 else 'SLOW'}: measured "
          f"{rate:.2f} turns/s vs the measured vendor band floor 25 "
          f"(target kContAdvanceTickMs=32 -> 31.25 nominal on the 16 ms "
          f"paint grid)")
    return verdict

sys.exit(main())
