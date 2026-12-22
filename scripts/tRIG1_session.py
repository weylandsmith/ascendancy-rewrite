#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later

"""tRIG-1 — the standing debug-capable rig, proven end-to-end in two phases.

Phase A (dbg rig, cold-leg witness):
  Launch work/r1/bin/dosbox-x-dbg (upstream 2026.10.01 --enable-debug=heavy)
  on the scratch game dir (work/r1/game-wp, RESUME.GAM re-seeded from the
  Oct-29 backup by the inherited launch), MCP out-dial, BREAK lottery,
  Return-to-Current-Game, arm cos_hdlr 0x26b34 (COSMOSWnd msg handler, fires
  ~1/s from the 0x3b pump with NO clicks — t304 witness law), and at the fire
  READ REGISTERS WHILE STOPPED (cold-leg protocol, docs/re/_wip_tP9MUSICCYCLE3
  F7: the r299 hot-leg chain races the CPU). Cross-check: MEMDUMPBIN 16 bytes
  at EIP == payload bytes at file offset 0x26b34 (the P0 law, OQ-011).

Phase B (save-ring restore on the RESTORE-capable binary):
  The dbg build CANNOT load dfsg-made savestate ZIPs (REFUTED-ROUTES t288:
  glibc 'corrupted size vs. prev_size' abort mid-restore). The restore route
  that WORKS is the GUI dfsg /usr/bin/dosbox-x (t260): GUI mode (no -nogui),
  -savedir = scratch copy of the bank, xsend click Capture(315,8) -> Load
  state(350,197), verify the log line 'Loaded. (Slot N)' AND a decoded ring
  slot with turn==1086 (the banked campaign) — structural, not vision.
  TL-BOUNCE law (t260): NO -time-limit on a loadstate target; the bound is
  external `timeout -s KILL`.

Exit 0 = both witnesses landed. 1 = honest negative (phase logs say which).
2 = harness error.

SAFETY: scratch dirs only (never game/); private Xvfb :96/:95 (never :9);
kill-by-recorded-PID only; production ring work/r1/playcap/save is NEVER the
savedir (t260 two-writer law) — the restore source is a COPY of
save-bank-20261221/60.sav.

usage: tRIG1_session.py [--phase A|B|both] [--disp 96] [--port 55991]
                        [--tl 900] [--stops 3] [--disp-b 95] [--budget-b 420]
"""
import argparse
import json
import os
import os.path as op
import shutil
import signal
import subprocess
import sys
import time

ROOT = op.abspath(op.join(op.dirname(__file__), ".."))
sys.path.insert(0, op.dirname(op.abspath(__file__)))
import r1_slot as SL            # noqa: E402
import r299_leg_session as R299  # noqa: E402

COS_HDLR = 0x26B34              # COSMOSWnd msg handler (r299 LEGS['cos_hdlr'])
R299.LEGS.update({"cos_hdlr": COS_HDLR})
P0 = R299.P0
BANK = op.join(ROOT, "work/r1/playcap/save-bank-20261221")
EXPECT_TURN = 1086              # the banked campaign turn (all 20 slots)
DFSG = "/usr/bin/dosbox-x"
XSEND = op.join(ROOT, "tools/xsend")
TS = time.strftime("%Y%m%d-%H%M%S")


def log_to(path):
    def log(msg):
        line = f"{time.strftime('%H:%M:%S')} {msg}"
        print(line, flush=True)
        with open(path, "a") as f:
            f.write(line + "\n")
    return log


# --------------------------------------------------------------------------
# Phase A — dbg rig cold-leg witness
# --------------------------------------------------------------------------
class Rig(R299.Sess):
    """Cold-leg variant of the proven tP9M3 MSess: read WHILE STOPPED."""

    def bank_cold(self, tag):
        rec = {"tag": tag, "wall": time.strftime("%H:%M:%S")}
        regs = {}
        for r in ("eip", "eax", "ebx", "ecx", "edx", "esi", "edi", "esp"):
            v = self.read_reg(r)
            regs[r] = v
            if v is None:
                self.log(f"STOP {tag}: EV {r} unanswered — partial bank")
                break
        rec["regs"] = {k: R299.hx(v) for k, v in regs.items()}
        eip = regs.get("eip")
        rec["leg"] = self.attribute(eip) if eip else None
        rec["eip_file_off"] = R299.hx(eip - P0) if eip and eip > P0 else None
        if rec["leg"] == "cos_hdlr" and eip:
            # cold cross-check: the bytes AT the fire address are the payload
            # bytes at file offset 0x26b34 (pointer law), read through the
            # debugger's own MEMDUMPBIN while the CPU is stopped.
            b = self.dump_mem(eip, 16, f"cold_{tag}")
            rec["bytes_at_eip"] = b.hex(" ") if b else None
            rec["bytes_match_payload"] = (
                b == self.pay[COS_HDLR:COS_HDLR + 16] if b else False)
        self.log(f"COLD-STOP {tag} leg={rec['leg']} eip={rec['eip_file_off']} "
                 f"regs={rec['regs']} bytes_match="
                 f"{rec.get('bytes_match_payload')}")
        self.events.append(rec)
        with open(op.join(self.out, "coldleg.json"), "w") as fh:
            json.dump({"stops": self.events}, fh, indent=1)
        # cold-leg protocol: DELETE legs, (reads done above), re-arm from the
        # stopped state, then RUN — no intermediate RUN (F7 law).
        self.req("EXEC BPDEL *", 10.0)
        okc = self.arm_all(self.legs)
        self.log(f"cold-leg re-arm ok={okc}")
        lines, ok, hdr = self.req("EXEC RUN", 20.0)
        self.log(f"cold-leg RUN hdr={hdr}")
        return rec


def phase_a(args):
    out = op.join(ROOT, "work/r1", f"tRIG1-A-{TS}")
    os.makedirs(op.join(out, "save"), exist_ok=True)
    log = log_to(op.join(out, "phaseA.log"))
    for p, why in [(R299.DBG_BIN, "debugger binary"), (R293_SCRATCH, "scratch"),
                   (R299.R293.PAYLOAD, "payload"), (R299.R293.OCT29, "Oct29")]:
        if not op.exists(p):
            log(f"HARNESS ERROR: missing {why} {p}")
            return 2
    if op.abspath(R293_SCRATCH).startswith(op.join(ROOT, "game") + op.sep):
        log("HARNESS ERROR: refusing to mount game/")
        return 2

    class A:            # arg shim for the inherited __init__
        disp = args.disp
        port = args.port
        tl = args.tl
        boot = 240      # connect/wait-title budget seconds (r293/r299 use
                        # self.a.boot in connect + wait_title)
    s = Rig(A())
    s.out = out
    s.savedir = op.join(out, "save")
    s.logp = op.join(out, "phaseA.log")
    s.dbl = op.join(out, "dosbox.out")
    s.ptylog = op.join(out, "mcp-pty.log")
    s.transcript = op.join(out, "mcp-transcript.txt")
    s.pty_off = 0
    s.events = []
    s.legs = ["cos_hdlr"]
    s.pay = open(R299.R293.PAYLOAD, "rb").read()
    s.log(f"tRIG1 phase A out={out} leg=cos_hdlr file=0x26b34 "
          f"linear={R299.hx(P0 + COS_HDLR)}")
    s.launch()
    rc = 1
    try:
        conn = s.connect()
        if conn is None:
            s.log("NEGATIVE: no MCP connection")
            return 1
        lines, ok, hdr = s.req("PING", 10.0)
        s.log(f"PING hdr={hdr} lines={lines}")
        if "PONG" not in " ".join(lines):
            return 1
        s.log("settling 45s before BREAK")
        time.sleep(45)
        if not s.do_break():
            s.log("NEGATIVE: BREAK lottery lost at title")
            return 1
        lines, ok, hdr = s.req("EXEC RUN", 20.0)
        s.log(f"post-lottery RUN hdr={hdr}")
        s.pty_new()
        if not s.wait_title():
            s.log("NEGATIVE: title never appeared")
            return 1
        if not s.enter_campaign():
            s.log("NEGATIVE: campaign entry failed")
            return 1
        time.sleep(45)
        closed = s.drain_popups()
        s.log(f"post-load drain closed {closed}")
        rows = s.ring_mem_rows()
        if not rows:
            s.log("NEGATIVE: ring empty")
            return 1
        mem = s.read_mem(rows[-1]["path"])
        B = SL.base_of(mem, s.anch)
        s.log(f"ring base B={R299.hx(B)} (expect {R299.hx(R299.EXPECT_BASE)})")
        if B != R299.EXPECT_BASE:
            s.log("NEGATIVE: base mismatch — leg addresses invalid")
            return 1
        if not s.arm_census(s.legs):
            s.log("NEGATIVE: arm_census failed (BREAK lottery)")
            return 1
        lines, ok, hdr = s.req("EXEC RUN", 20.0)
        s.log(f"armed RUN hdr={hdr} — watching {args.stops} cos_hdlr fires "
              f"(~1/s expected, no clicks)")
        t0 = time.time()
        while time.time() - t0 < 240 and len(s.events) < args.stops:
            txt = s.pty_new()
            if txt and s.leg_pats and any(p.search(txt) for p in s.leg_pats):
                time.sleep(1.5)
                s.pty_new()
                s.bank_cold(f"cl#{len(s.events)}")
                continue
            time.sleep(1.0)
        good = [e for e in s.events
                if e.get("leg") == "cos_hdlr" and e.get("bytes_match_payload")]
        s.log(f"RESULT stops={len(s.events)} cold-leg-verified={len(good)}")
        rc = 0 if good else 1
        s.log(f"PHASE A rc={rc}")
        return rc
    finally:
        try:
            s.req("EXEC BPDEL *", 5.0)
        except Exception:
            pass
        try:
            os.kill(s.child.pid, signal.SIGKILL)
            s.log(f"[teardown] SIGKILL dosbox pid={s.child.pid}")
        except Exception:
            pass
        time.sleep(1.0)
        if getattr(s, "xv", None):
            try:
                os.kill(s.xv.pid, signal.SIGKILL)
            except Exception:
                pass


R293_SCRATCH = op.join(ROOT, "work/r1/game-wp")


# --------------------------------------------------------------------------
# Phase B — dfsg GUI restore of save-bank-20261221
# --------------------------------------------------------------------------
def phase_b(args):
    import struct
    base = op.join(ROOT, "work/r1", f"tRIG1-B-{TS}")
    run = op.join(base, "run")
    savedir = op.join(base, "save")
    for d in (run, savedir, op.join(base, "caps")):
        os.makedirs(d, exist_ok=True)
    log = log_to(op.join(run, "phaseB.log"))
    src = op.join(BANK, "60.sav")
    if not op.exists(src):
        log(f"HARNESS ERROR: bank slot missing {src}")
        return 2
    shutil.copy2(src, op.join(savedir, "60.sav"))
    # ATTRIBUTION FIX (attempt 1 lesson, 2026-12-22): the game loads
    # work/r1/game/RESUME.GAM into guest RAM AT BOOT — the turn readout is
    # 1086 at the TITLE screen, so a post-load autosave decoding 1086 is
    # NOT attributable to the savestate load. Mount a scratch COPY of the
    # game dir with RESUME.GAM held out: pre-load autosaves decode
    # not-in-game, and turn==1086 after 'Loaded. (Slot 60)' can ONLY come
    # from the ZIP. (work/r1/game is itself scratch — gate 3n2 guards game/;
    # we still do not mutate it, we copy.)
    gsrc = op.join(ROOT, "work/r1/game")
    gdir = op.join(base, "game")
    if not op.exists(op.join(gdir, "ascend.exe")):
        shutil.copytree(gsrc, gdir, symlinks=True,
                        ignore=shutil.ignore_patterns("RESUME.GAM", "*.sav"))
    holdout = op.join(gsrc, "RESUME.GAM")
    if op.exists(op.join(gdir, "RESUME.GAM")):
        log("HARNESS ERROR: RESUME.GAM present in mount dir — attribution "
            "would be void")
        return 2
    if op.exists(op.join(gdir, "resume.gam")):
        os.remove(op.join(gdir, "resume.gam"))   # lowercase DOS twin
    log(f"mount dir {gdir} has NO RESUME.GAM (source RESUME.GAM md5 "
        f"{__import__('hashlib').md5(open(holdout,'rb').read()).hexdigest()[:8]} "
        f"held out)")
    conf = op.join(run, "session.conf")
    with open(conf, "w") as fh:
        fh.write(f"""[dosbox]
machine=svga_s3
memsize=16
captures={base}/caps
autosave=10 41-60
saveslot=60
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
    disp = f":{args.disp_b}"
    xv = subprocess.Popen(["Xvfb", disp, "-screen", "0", "800x600x16"],
                          stdout=open(op.join(run, "xvfb.out"), "wb"),
                          stderr=subprocess.STDOUT)
    time.sleep(1.5)
    env = dict(os.environ, DISPLAY=disp)
    for k in ("http_proxy", "https_proxy", "HTTP_PROXY", "HTTPS_PROXY"):
        env.pop(k, None)
    # TL-BOUNCE (t260): NO -time-limit on a loadstate target; external bound.
    logp = open(op.join(run, "dosbox.log"), "ab")
    child = subprocess.Popen(
        ["timeout", "-s", "KILL", "20m", DFSG, "-conf", conf,
         "-savedir", savedir],
        stdin=subprocess.DEVNULL, stdout=logp, stderr=subprocess.STDOUT,
        cwd=run, env=env, start_new_session=True)
    log(f"launched dfsg pid={child.pid} disp={disp} savedir={savedir}")
    rc = 1
    pids = [child.pid, xv.pid]
    try:
        # wait for the title menu (orange frac, r293 law)
        sys.path.insert(0, op.dirname(op.abspath(__file__)))
        from PIL import Image
        t0 = time.time()
        title = False
        hits = 0
        while time.time() - t0 < args.budget_b * 0.4 and not title:
            time.sleep(5)
            raw = op.join(run, "titlepoll.png")
            r = subprocess.run(["import", "-window", "root", raw],
                               capture_output=True, timeout=30, env=env)
            if r.returncode != 0:
                continue
            im = Image.open(raw).convert("RGB").crop((80, 100, 720, 580))
            px = im.load()
            tot = orange = 0
            for y in range(0, 330, 3):
                for x in range(0, 640, 4):
                    rr, gg, bb = px[x, y]
                    tot += 1
                    if rr > 140 and gg > 50 and bb < 110 and rr - bb > 70:
                        orange += 1
            frac = orange / max(1, tot)
            log(f"title poll orange={frac:.3f}")
            if frac > 0.20:
                hits += 1
                if hits >= 2:
                    title = True
            else:
                hits = 0
        if not title:
            log("NEGATIVE: title never appeared")
            return 1
        # Capture menu -> Load state (t260 measured coords, same binary)
        subprocess.run([XSEND, "DOSBox-X", "key", "Escape"], env=env,
                       capture_output=True)
        time.sleep(0.6)
        subprocess.run([XSEND, "DOSBox-X", "315", "8"], env=env,
                       capture_output=True)
        time.sleep(1.2)
        subprocess.run([XSEND, "DOSBox-X", "click", "350", "197"], env=env,
                       capture_output=True)
        load_ts = time.time()
        log("clicked Capture(315,8) -> Load state(350,197)")
        # verify the log line
        loaded = False
        deadline = time.time() + 120
        while time.time() < deadline and not loaded:
            time.sleep(3)
            with open(op.join(run, "dosbox.log"), errors="replace") as f:
                tail = f.read()
            if "Loaded. (Slot 60)" in tail or "Loaded. (Slot" in tail:
                loaded = True
                log("LOG: " + str([l for l in tail.splitlines()
                                   if "slot" in l.lower()][:6]))
        if not loaded:
            subprocess.run(["import", "-window", "root",
                            op.join(run, "load-fail.png")], env=env)
            log("NEGATIVE: no 'Loaded. (Slot N)' within 120s; screen saved")
            return 1
        # structural verify, two-sided (attribution): a PRE-load autosave must
        # decode NOT-in-game (no RESUME.GAM in the mount => the only path to
        # campaign RAM is the ZIP), and a POST-'Loaded.' autosave must decode
        # turn==1086. Vision is not evidence.
        pay = SL.load_payload(ROOT)
        anch = SL.anchors_cached(ROOT, pay)

        def decode_newest(after_ts):
            out = []
            for sp in sorted(os.listdir(savedir)):
                p2 = op.join(savedir, sp)
                if not sp.endswith(".sav") or os.path.getmtime(p2) < after_ts:
                    continue
                try:
                    mem = __import__("zipfile").ZipFile(p2).read("Memory")
                    B = SL.base_of(mem, anch)
                    if B is None:
                        continue
                    out.append(SL.read_slot(p2, mem, B))
                except Exception:
                    continue
            return out

        pre = decode_newest(t0)
        # the PRE window is mtime < load_ts (the click), NOT < launch: the
        # autosave cadence is 10 s, so a slot written between launch and the
        # click is still PRE-load evidence (attempt-2 measured exactly this:
        # slot 41 @ click-7s turn=0, slot 42 @ click+3s turn=1086).
        pre = [d for d in pre if os.path.getmtime(
            op.join(savedir, d["file"])) < load_ts]
        pre_ingame = [d for d in pre if d["in_game"]]
        log(f"PRE-LOAD autosaves decoded={len(pre)} in-game={len(pre_ingame)} "
            f"(attribution requires 0 in-game)")
        with open(op.join(run, "restore_witness.json"), "w") as fh:
            json.dump({"pre_load_slots": pre, "pre_load_ingame": len(pre_ingame),
                       "post_load_slots": []}, fh, indent=1)
        deadline = time.time() + 180
        while time.time() < deadline:
            time.sleep(6)
            rows = decode_newest(load_ts)
            hit = [d for d in rows if d["turn"] == EXPECT_TURN and d["in_game"]]
            if hit:
                d = hit[-1]
                log(f"RESTORED MID-GAME: slot={d['file']} turn={d['turn']} "
                    f"score={d['score_stars']} in_game={d['in_game']} "
                    f"(pre-load in-game slots: {len(pre_ingame)})")
                wit = {"pre_load_slots": pre, "pre_load_ingame": len(pre_ingame),
                       "post_load_slots": rows,
                       "witness_slot": d["file"], "turn": d["turn"],
                       "score_stars": d["score_stars"],
                       "attribution": (len(pre_ingame) == 0)}
                with open(op.join(run, "restore_witness.json"), "w") as fh:
                    json.dump(wit, fh, indent=1)
                rc = 0 if wit["attribution"] else 1
                if not wit["attribution"]:
                    log("NEGATIVE: pre-load slot already in-game — the ZIP "
                        "load is NOT the source of the campaign state")
                break
        if rc:
            log(f"NEGATIVE: no post-load slot with turn={EXPECT_TURN} in 180s")
        log(f"PHASE B rc={rc}")
        return rc
    finally:
        for p in pids:
            try:
                os.kill(p, signal.SIGKILL)
            except Exception:
                pass
        log("[teardown] killed recorded pids")


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--phase", default="both", choices=["A", "B", "both"])
    ap.add_argument("--disp", default="96")
    ap.add_argument("--port", type=int, default=55991)
    ap.add_argument("--tl", type=int, default=900)
    ap.add_argument("--stops", type=int, default=3)
    ap.add_argument("--disp-b", default="95")
    ap.add_argument("--budget-b", type=int, default=420)
    args = ap.parse_args()
    rc = 0
    if args.phase in ("A", "both"):
        rc |= phase_a(args)
    if args.phase in ("B", "both"):
        rc |= phase_b(args)
    return rc


if __name__ == "__main__":
    sys.exit(main())
