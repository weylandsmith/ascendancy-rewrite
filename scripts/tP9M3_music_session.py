#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later

"""tP9MUSICCYCLE-3 — witness the music RE-ARM edge + the mod-5 cadence.

Task: docs/STATE.md NEXT ACTION tP9-MUSICCYCLE-3; derivation
docs/re/_wip_tP9MUSICCYCLE3.md F1-F4. D46 question: who stores obj+0x227 = 0
during PLAY (static candidate set closed to 0x4f9d2 inside the stop helper,
reached from one of SIX callers), and does the pump's mod-5 law
(candidate=(tick+mouseX)%5, (last+1)%5 on repeat) hold at PLAY TIME.

LEGS (file offsets; linear = P0 0x1BF450 + off; armed AFTER campaign load per
the t299 arm-time law; ret0 names the caller):
  rearm_store 0x4f9d2  `mov dword [eax+0x227],0` inside stop helper 0x4f9bc.
      Fires ONLY when the guard 0x4f9c2 passes (obj+0x227 == -1). ret0 lives at
      esp+0x10 (the helper pushed ebx/ecx/edx/esi). Expected on the EOF leg:
      ret0 == P0+0x4fb02 (call 0x4f9bc at 0x4fafd, stream-service EOF).
      Other legal ret0s: 0x4f8ef (play-fn pre-stop), 0x54ce8 (pump all-equal),
      0x2ee66/0x2f347/0x2f3f3 (movie/subtitle teardowns).
  pump_play   0x54c7c  `call 0x4f86c` from the pump auto-pick leg. Stop is
      BEFORE the call: eax = obj 0x2ba638, edx = chosen tune (movsx esi,si at
      0x54c79), and [DS 0x6a54] still holds the PREVIOUS tune (the store is
      0x54c81, after the call). tick DS 0xa2044, mouseX DS 0x484ec read at the
      stop ARE the law's operands — THE cadence witness.

At EVERY stop the session dumps (via CS: MEMDUMPBIN, paging off => linear):
  obj head 0x2ba638+0x220 x0x60  (+0x227 state, +0x22f len, +0x233 pos,
                                  +0x6fc tune|handle<<16)
  pump words 0x248a50 x16        (0x6a52 req, 0x6a54 last-tune, 0x6a58 ramp)
  tick 0x2e4044, anchor 0x2e4020, mousex 0x28a4ec

Instrument = r299_leg_session.Sess (proven: MCP out-dial, BREAK lottery,
arm-after-load, BPDEL-fired->RUN->liveness->re-arm, pty fire patterns).
SAFETY: scratch work/r1/game-wp, OWN ring dir, private Xvfb :97, core=normal,
-time-limit, kill-by-PID; production rig (pid 832745, dfsg binary with NO
debugger) is never touched.

usage: tP9M3_music_session.py [--window 1800] [--events 12] [--disp 97]
                              [--port 55997] [--tl 3000]
Exit 0 = at least one rearm stop with a named ret0 AND one pump_play stop.
     1 = honest negative. 2 = harness error.
"""
import argparse
import json
import os
import os.path as op
import signal
import struct
import sys
import time

ROOT = op.abspath(op.join(op.dirname(__file__), ".."))
sys.path.insert(0, op.dirname(op.abspath(__file__)))
import r1_slot as SL                                    # noqa: E402
import r299_leg_session as R299                         # noqa: E402

R299.LEGS.update({"rearm_store": 0x4F9D2, "pump_play": 0x54C7C})
LEGS = ["rearm_store", "pump_play"]
EXPECT_BASE = 0x1BF4D8
P0 = EXPECT_BASE - 0x88
OBJ = 0x2BA638                     # audio object linear (DS 0x78638)
L_LAST = 0x248A50                  # DS 0x6a50 window: req/last/ramp
L_TICK = 0x2E4044                  # DS 0xa2044
L_ANCHOR = 0x2E4020                # DS 0xa2020 (pump 3-tick anchor)
L_MOUSEX = 0x28A4EC                # DS 0x484ec
REARM_RET_EOF = P0 + 0x4FB02       # EOF-leg return addr (call 0x4f9bc @0x4fafd)
PLAY_RET_PUMP = P0 + 0x54C81       # pump play-call return addr


class MSess(R299.Sess):
    def __init__(self, args):
        super().__init__(args)
        self.out = op.join(ROOT, "work/r1",
                           f"tP9M3-{time.strftime('%Y%m%d-%H%M%S')}")
        os.makedirs(op.join(self.out, "save"), exist_ok=True)
        self.savedir = op.join(self.out, "save")
        # MUST re-point logp/ptylog/transcript: the r299 __init__ wrote them
        # under ITS out dir; leaving them there scattered logs across dirs.
        self.logp = op.join(self.out, "session.log")
        self.dbl = op.join(self.out, "dosbox.out")
        self.ptylog = op.join(self.out, "mcp-pty.log")
        self.transcript = op.join(self.out, "mcp-transcript.txt")
        self.pty_off = 0
        self.hits = []
        self.probes = []
        self.csseg = 0x160
        self.leg_lines = {}
        self.legs = list(LEGS)
        self.witnessed = set()
        self.census = True
        self.pulse_clicks = 0
        self.pulse_xy = None
        self.events = []
        self.ring_notes = []

    def read_lin(self, addr, n, tag):
        b = self.dump_mem(addr, n, tag)
        return b

    def bank_stop(self, tag):
        """Route r299 poll_stop/resume_and_rearm chains through bank_music so
        chained fires (pump_play after a rearm) get the music-field dump too
        (attempt 3: the default bank_stop raced a RESUMED CPU — EV eip answered
        live code addresses 0x20eea9/0x2284f7, not a leg)."""
        return self.bank_music(tag)

    def bank_music(self, tag):
        """Bank registers + audio-object state for the CURRENT stop, then
        resume+rearm. Custom (not bank_stop) because the audio fields must be
        read WHILE STOPPED."""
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
        if rec["leg"] is None:
            # attempt-3 law: EXEC answers while the guest RUNS (the MCP poll
            # is a tick handler) — an EV eip that is not an armed leg means
            # the pty render matched but the CPU is live. FALSE STOP: log and
            # resume, do not bank fields (they are live-race garbage).
            self.log(f"FALSE-STOP {tag}: eip={R299.hx(eip)} not an armed leg "
                     f"(guest running, EXEC answered mid-run) — resuming")
            self.probes.append({"probe": "false-stop", "tag": tag,
                                "eip": R299.hx(eip)})
            if getattr(self, "cold_legs", False):
                self.req("EXEC BPDEL *", 10.0)
                self.arm_all(self.legs)
                self.req("EXEC RUN", 20.0)
                return rec
            self.resume_and_rearm(None)
            return rec
        rec["eip_file_off"] = R299.hx(eip - P0) if eip and eip > P0 else None
        esp = regs.get("esp")
        if esp and 0x1000 < esp < 0x10000000:
            eb = self.read_lin(esp, 0x18, f"{tag}_esp")
            if eb and len(eb) >= 0x14:
                r0 = struct.unpack_from("<I", eb, 0)[0]
                r10 = struct.unpack_from("<I", eb, 0x10)[0]
                rec["esp_ret0"] = R299.hx(r0)
                rec["esp_ret0_file"] = R299.hx((r0 & 0xFFFFFF) - P0) \
                    if P0 <= (r0 & 0xFFFFFF) < P0 + 0x8CC83 else None
                rec["esp_p10"] = R299.hx(r10)   # stop-helper return lives here
                rec["esp_p10_file"] = R299.hx((r10 & 0xFFFFFF) - P0) \
                    if P0 <= (r10 & 0xFFFFFF) < P0 + 0x8CC83 else None
        obj = self.read_lin(OBJ + 0x220, 0x60, f"{tag}_obj")
        if obj and len(obj) >= 0x60:
            g = lambda o: struct.unpack_from("<i", obj, o - 0x220)[0]
            rec["obj"] = {"f223": g(0x223), "f227": g(0x227), "f22b": g(0x22b),
                          "len22f": g(0x22f), "pos233": g(0x233)}
        # tune word is at obj+0x6fc — OUTSIDE the 0x60-byte head window above
        # (attempt-2 crash: unpack_from past a 96-byte buffer). Separate dump.
        tj = self.read_lin(OBJ + 0x6fa, 8, f"{tag}_tune")
        if tj and len(tj) >= 8:
            rec["tune_cnt"] = struct.unpack_from("<H", tj, 0)[0]
            rec["tune"] = struct.unpack_from("<h", tj, 2)[0]
            rec["handle2fe"] = struct.unpack_from("<I", tj, 4)[0]
        pw = self.read_lin(L_LAST, 0x10, f"{tag}_pumpw")
        if pw and len(pw) >= 0x10:
            rec["pumpw"] = {"req6a52": struct.unpack_from("<I", pw, 2)[0],
                            "last6a54": struct.unpack_from("<h", pw, 4)[0],
                            "ramp6a58": struct.unpack_from("<I", pw, 8)[0]}
        for nm, a in (("tick", L_TICK), ("anchor", L_ANCHOR),
                      ("mousex", L_MOUSEX)):
            b = self.read_lin(a, 4, f"{tag}_{nm}")
            if b and len(b) == 4:
                rec[nm] = struct.unpack("<I", b)[0]
        if "tick" in rec and "mousex" in rec and "pumpw" in rec:
            last = rec["pumpw"]["last6a54"]
            cand = (rec["tick"] + rec["mousex"]) % 5
            pred = (last + 1) % 5 if cand == last else cand
            rec["law"] = {"cand": cand, "pred_next": pred,
                          "pred_repeat": (last + 1) % 5}
        self.log(f"STOP {tag} leg={rec['leg']} eip={rec['eip_file_off']} "
                 f"eax={rec['regs'].get('eax')} edx={rec['regs'].get('edx')} "
                 f"ret@esp+10={rec.get('esp_p10_file')} obj={rec.get('obj')} "
                 f"pumpw={rec.get('pumpw')} tick={rec.get('tick')} "
                 f"mx={rec.get('mousex')} law={rec.get('law')}")
        self.events.append(rec)
        with open(op.join(self.out, "music_events.json"), "w") as fh:
            json.dump({"stops": self.events,
                       "ring_notes": self.ring_notes}, fh, indent=1)
        if getattr(self, "cold_legs", False):
            # COLD-LEG PROTOCOL (attempt-3 law): music legs fire ~once per tune
            # cycle (not hot), so the r299 hot-leg chain (RUN -> liveness ->
            # BREAK -> re-arm) only raced the CPU ahead of the register reads
            # (EV answered live eips 0x20eea9/0x2284f7, not the leg). Here the
            # CPU is STOPPED at the fire: delete legs, read (done above), then
            # re-arm from the stopped state and RUN. No intermediate RUN.
            self.req("EXEC BPDEL *", 10.0)
            okc = self.arm_all(self.legs)
            self.log(f"cold-leg re-arm ok={okc}")
            lines, ok, hdr = self.req("EXEC RUN", 20.0)
            self.log(f"cold-leg RUN hdr={hdr}")
            return rec
        self.resume_and_rearm(rec.get("leg"))
        return rec

    def launch(self):
        """r299 launch with the mixer line flipped: production parity is
        nosound=false (work/r1/vnc/session.conf). The audio OBJECT is
        initialized either way (old nosound=true scratch saves show
        obj+0x20b=-1/+0x223=-1 and pos==len==51200), but audio-off would
        change the stream-service IO, so we do not introduce that delta."""
        self.nosound_line = "false"
        R299.Sess.launch(self)

    def ring_note(self):
        """Cheap ring-side witness: newest save's audio fields + tick."""
        try:
            p = self.newest_sav()
            if not p:
                return None
            mem = self.read_mem(p)
            if not mem:
                return None
            H = None
            for h in range(0x2000):
                if (struct.unpack_from("<H", mem, h + 0x413)[0] == 0x280
                        and struct.unpack_from("<H", mem, h + 0x44A)[0] == 80):
                    H = h
                    break
            if H is None:
                return None
            ds = 0x242000
            obj = ds + 0x78638
            rec = {"save": op.basename(p),
                   "t227": struct.unpack_from("<i", mem, obj + 0x227 + H)[0],
                   "tune": struct.unpack_from("<I", mem, obj + 0x6fc + H)[0],
                   "pos": struct.unpack_from("<i", mem, obj + 0x233 + H)[0],
                   "len": struct.unpack_from("<i", mem, obj + 0x22f + H)[0],
                   "tick": struct.unpack_from("<I", mem, ds + 0xa2044 + H)[0],
                   "last": struct.unpack_from("<h", mem, ds + 0x6a54 + H)[0]}
            self.log(f"RING {rec['save']} t227={rec['t227']} "
                     f"tune={rec['tune'] & 0xFFFF}/{rec['tune'] >> 16} "
                     f"pos={rec['pos']}/{rec['len']} tick={rec['tick']} "
                     f"last={rec['last']}")
            self.ring_notes.append({"ring_note": rec,
                                    "wall": time.strftime("%H:%M:%S")})
            # ring notes do NOT count toward --events (stop budget); they are
            # ambient context, kept in a separate list + the same json.
            with open(op.join(self.out, "music_events.json"), "w") as fh:
                json.dump({"stops": self.events,
                           "ring_notes": self.ring_notes}, fh, indent=1)
            return rec
        except Exception as e:
            self.log(f"ring_note error {e!r}")
            return None


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--disp", default="97")
    ap.add_argument("--port", type=int, default=55997)
    ap.add_argument("--tl", type=int, default=3000)
    ap.add_argument("--settle", type=int, default=45)
    ap.add_argument("--boot", type=int, default=170)
    ap.add_argument("--window", type=int, default=1800)
    ap.add_argument("--events", type=int, default=12)
    args = ap.parse_args()

    for pth, why in [(R299.DBG_BIN, "debugger binary"),
                     (R293_SCRATCH := op.join(ROOT, "work/r1/game-wp"),
                      "scratch"),
                     (op.join(ROOT, "work/ascend_payload.bin"), "payload")]:
        if not op.exists(pth):
            print(f"HARNESS ERROR: missing {why} {pth}")
            return 2

    s = MSess(args)
    s.legs = list(LEGS)
    s.census = True          # (unused in cold-leg path; kept for arm_all)
    s.cold_legs = True       # cold-leg protocol: read-while-stopped, then
                             # re-arm from the stopped state (see bank_music)
    s.pay = open(op.join(ROOT, "work/ascend_payload.bin"), "rb").read()
    s.log(f"tP9MUSICCYCLE-3 session out={s.out} legs={s.legs}")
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
        s.log(f"settling {args.settle}s before BREAK")
        time.sleep(args.settle)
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
        time.sleep(args.settle)
        closed = s.drain_popups()
        s.log(f"post-load drain closed {closed}")
        rows = s.ring_mem_rows()
        if not rows:
            s.log("NEGATIVE: ring empty")
            return 1
        mem = s.read_mem(rows[-1]["path"])
        B = SL.base_of(mem, s.anch)
        s.log(f"ring base B={R299.hx(B)} (expect {R299.hx(EXPECT_BASE)})")
        if B != EXPECT_BASE:
            s.log("NEGATIVE: base mismatch — leg addresses invalid")
            return 1
        if not s.arm_census(s.legs):
            s.log("NEGATIVE: arm_census failed (BREAK lottery)")
            return 1
        lines, ok, hdr = s.req("EXEC RUN", 20.0)
        s.log(f"armed RUN hdr={hdr} — music window {args.window}s "
              f"(tune cycle ~90 s idle; expect a stop per play/rearm)")
        t0 = time.time()
        last_ring = 0.0
        while time.time() - t0 < args.window and len(s.events) < args.events:
            txt = s.pty_new()
            if txt and s.leg_pats and any(p.search(txt) for p in s.leg_pats):
                time.sleep(1.5)
                s.pty_new()
                s.bank_music(f"mw#{len(s.events)}")
                last_ring = time.time()
                continue
            # a stop can land while resume_and_rearm was mid-flight:
            if s.check_stopped_oracle("mw"):
                continue
            # ring witness every ~45 s: tune/last/tick sequence even in quiet
            if time.time() - last_ring > 45:
                last_ring = time.time()
                s.ring_note()
            time.sleep(1.0)
        rearm = [e for e in s.events if e.get("leg") == "rearm_store"]
        play = [e for e in s.events if e.get("leg") == "pump_play"]
        eof = [e for e in rearm
               if e.get("esp_p10_file") == R299.hx(0x4FB02)]
        pump_play = [e for e in play
                     if e.get("regs", {}).get("edx") is not None]
        s.probes.append({"probe": "music-cycle", "stops": len(s.events),
                         "rearm": len(rearm), "rearm_eof_ret": len(eof),
                         "pump_play": len(play)})
        with open(op.join(s.out, "probes.json"), "w") as fh:
            json.dump(s.probes, fh, indent=1)
        s.log(f"RESULT stops={len(s.events)} rearm={len(rearm)} "
              f"rearm_via_EOF={len(eof)} pump_play={len(play)}")
        rc = 0 if (rearm and play) else 1
        s.log(f"SESSION END rc={rc}")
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


if __name__ == "__main__":
    sys.exit(main())
