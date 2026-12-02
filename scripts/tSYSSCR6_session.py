#!/usr/bin/env python3
"""tSYSSCR-6 — POINTER-DISPATCH WITNESS AT BLOB ENTRY 0x26b34 (msg->arm map).

Static law (docs/re/_wip_tSYSSCR6.md F0/F1, disasm-cited):
  Entry 0x26b34 saves msg dx at [esp+0x38]; dispatch 0x26b4b:
    dx<0x1a->0x27dca (sub-dispatch: <0x32 -> 0x26b8f tail) | ==0x1a->0x271da
    | 0x1b..0x3a->0x27d2a | ==0x3b->0x27a18 | 0x3c..3d->0x27cce | ==0x3e->
    0x27824 | ==0x3f->0x27ad2 | ==0x42->0x27b87 | else 0x26b8f.
  Painter 0x284bc (NO sprite blits inside; primitives + projector family) is
  called ONLY from arms: 0x273e6/0x2745b/0x27595/0x27723 (arm 0x1a), 0x27ab7
  (arm 0x3b), 0x27b0b (arm 0x3f), plus 0x26f79/0x28fa7. Emblem loop 0x28264
  has ONE caller: 0x27ef0 inside class-slot-3 fn 0x27e80 (pointer at live
  0x489a58, save-measured), gated [win+0xd4]==-1.
  t304 witness law: pump msg 0x3b hits entry 0x26b34 ~1/s (ret0 0x56cda);
  t5 ctrl 0x28ec2 fires on view entry -> arm 0x1a contains its caller 0x27332.

LEGS (arms + painter + slot3 + emblem loop + ctrl):
  cosmsg 0x26b34 entry (dx=msg)      arm_lo 0x27dca (dx<0x1a)
  arm1a  0x271da                     arm3b  0x27a18 (pump, HOT)
  arm3cd 0x27cce                     arm3e  0x27824
  arm3f  0x27ad2                     arm42  0x27b87
  armdef 0x26b8f (default tail)      painter 0x284bc
  slot3  0x27e80                     emblloop 0x28264
  ctrl43504 0x28ec2 (control, fires on view entry)

BANK PER STOP: regs (dx = msg at arms), ret0 ([esp] -> the dispatch-site or
arm call-site), window record head+fields from eax else esi (+0xd4 emblem
gate, +0xbb, +0xc8, +0x102/106/10a camera, +0x400 draw-list COUNT + tail).

PHASES: 'pumpmsg' (legs={cosmsg}, no click — msg sample of the pump);
'viewentry' (full leg set, star click enters system view); 'repaint' (same
legs, dial keys inside the view). Storm-capped 6 stops/window (t303 law);
whole-log pty census counts EVERY fire regardless.

Laws honoured: t302 resume protocol, t303 census, t304 caller witness, t305
FirePat, t286 BREAK lottery, scratch game-wp only, private Xvfb, -time-limit.
Exit 0 = painter leg banked OR arm map with >=2 distinct arms fired; 1 neg; 2
harness.
"""
import json
import os.path as op
import struct
import sys
import time
import types

HERE = op.dirname(op.abspath(__file__))
sys.path.insert(0, HERE)
ROOT = op.dirname(HERE)

import r1_slot as SL                                          # noqa: E402
import r299_leg_session as L                                  # noqa: E402
import r1_dbg_session as D                                    # noqa: E402

P0 = L.P0

L.LEGS.update({
    "cosmsg": 0x26B34,     # entry: dx = msg
    "arm_lo": 0x27DCA,     # dx < 0x1a sub-dispatch
    "arm1a": 0x271DA,      # dx == 0x1a (view-entry arm; 4 painter calls)
    "arm3b": 0x27A18,      # dx == 0x3b pump arm (painter at 0x27ab7) HOT
    "arm3cd": 0x27CCE,     # dx 0x3c..0x3d
    "arm3e": 0x27824,      # dx == 0x3e
    "arm3f": 0x27AD2,      # dx == 0x3f (painter at 0x27b0b)
    "arm42": 0x27B87,      # dx == 0x42
    "armdef": 0x26B8F,     # default/tail arm (t5 'paint16' address)
    "painter": 0x284BC,    # the state-16 painter fn entry (eax = paint ctx)
    "slot3": 0x27E80,      # class slot-3 handler (live 0x489a58)
    "emblloop": 0x28264,   # emblem loop (sole caller 0x27ef0 in slot3)
    "ctrl43504": 0x28EC2,  # control leg (t5: fires 2x on view entry)
    # t6 run3 F6 sub-block legs: msg 0x8 (the paint msg, arm_lo dx==8 case)
    # routes to 0x2773e, whose only calls are 0x5bf71 (line prim), 0x55208,
    # and in-blob 0x28bd8 (painter-region tail). These decide the painter.
    "sub8": 0x2773E,       # msg 0x8 sub-block entry
    "sub6": 0x27CA0,       # msg 0x6 sub-block (2 vtable+0xc calls)
    "subc": 0x271ED,       # msg 0xc sub-block
    "tail8bd8": 0x28BD8,   # in-blob tail fn called by the msg-8 sub-block
})

ARMS = {"arm_lo", "arm1a", "arm3b", "arm3cd", "arm3e", "arm3f", "arm42",
        "armdef"}


def hx(v):
    return hex(v) if isinstance(v, int) else None


def bank_stop6(self, tag):
    """Lean bank: msg dx + ret0 + window/paint-ctx fields, then resume."""
    rec = {"tag": tag, "wall": time.strftime("%H:%M:%S")}
    regs = {}
    for r in ("eip", "eax", "ebx", "ecx", "edx", "esi", "edi", "ebp", "esp"):
        regs[r] = self.read_reg(r)
    rec["regs"] = {k: hx(v) for k, v in regs.items()}
    eip = regs.get("eip")
    rec["leg"] = self.attribute(eip) if eip else None
    rec["eip_file_off"] = hx(eip - P0) if eip and eip > P0 else None
    rec["msg_dx"] = (regs.get("edx") or 0) & 0xFFFF
    try:
        esp = regs.get("esp")
        if esp and 0x1000 < esp < 0x10000000:
            eb = self.dump_mem(esp, 0x40, f"{tag}_esp")
            if eb and len(eb) >= 8:
                r0 = struct.unpack_from("<I", eb, 0)[0]
                rec["ret0"] = hx(r0)
                rec["ret0_file_off"] = (hx((r0 & 0xFFFFFF) - P0)
                                        if P0 <= (r0 & 0xFFFFFF)
                                        < L.CODE_END else None)
            if eb and len(eb) >= 0x3a:
                # msg WORD saved by the blob prologue: mov [esp+0x38],dx at
                # 0x26b3c — arm3b 0x27a18 CLOBBERS dh (mov dh,[esi+0xc0]), so
                # the stack slot is the only reliable msg at every arm.
                rec["msg_stack"] = struct.unpack_from("<H", eb, 0x38)[0]
        # window/paint-ctx: arms carry esi=window; painter carries eax=ctx
        for key in ("eax", "esi"):
            w = regs.get(key)
            if not (w and P0 < w < 0x10000000):
                continue
            hb = self.dump_mem(w, 0x30, f"{tag}_{key}head")
            if hb and len(hb) >= 0x30:
                magic = struct.unpack_from("<I", hb, 0)[0]
                nm = hb[0x20:0x2C].split(b"\x00")[0] \
                    .decode("latin1", "replace")
                rec[f"head_{key}"] = {"magic_ok": magic == 0x12345678,
                                      "name": nm}
                if magic == 0x12345678 or rec.get("leg") == "painter":
                    rec["win_ptr"] = hx(w)
                    fb = self.dump_mem(w + 0xb0, 0x68, f"{tag}_f_b0")
                    if fb and len(fb) >= 0x68:
                        g = lambda o: struct.unpack_from("<I", fb, o - 0xb0)[0]
                        rec["fields"] = {f"+{o:#x}": hx(g(o)) for o in
                                         (0xb0, 0xb4, 0xb8, 0xbb, 0xc8, 0xd4,
                                          0xdc, 0xe4, 0xec, 0xf4, 0x100,
                                          0x104, 0x10c)}
                        # camera words (+0x102/+0x106/+0x10a, u16 halves per
                        # painter law 0x285a0 sar 16)
                        g16 = lambda o: struct.unpack_from(
                            "<H", fb, o - 0xb0)[0]
                        rec["cam16"] = {"+0x102": g16(0x102),
                                        "+0x106": g16(0x106),
                                        "+0x10a": g16(0x10a)}
                    # draw list: 0x2974c stores edx at [ctx+cnt*4], count at
                    # ctx+0x400 (cap 0x100) — dump tail + count
                    tb = self.dump_mem(w + 0x3f0, 0x14, f"{tag}_dl")
                    if tb and len(tb) >= 0x14:
                        dw = struct.unpack_from("<5I", tb, 0)
                        rec["drawlist_tail"] = [hx(x) for x in dw[:4]]
                        rec["drawlist_count"] = dw[4]
                    break
    except Exception as e:  # NEVER block the resume
        rec["dump_error"] = repr(e)[:200]
    self.log(f"STOP6 {tag} leg={rec['leg']} eip={rec['eip_file_off']} "
             f"msg={rec['msg_dx']:#x} ret0={rec.get('ret0_file_off')} "
             f"win={rec.get('head_eax', rec.get('head_esi', {})).get('name')} "
             f"d4={rec.get('fields', {}).get('+0xd4')}")
    self.hits.append(rec)
    with open(op.join(self.out, "hits.json"), "w") as fh:
        json.dump(self.hits, fh, indent=1)
    self.resume_and_rearm(rec.get("leg"))
    return rec


FULL_LEGS = ["arm1a", "arm3cd", "arm3e", "arm3f", "arm42",
             "armdef", "painter", "slot3", "emblloop", "ctrl43504",
             # t6-RUN3 F6: msg 0x8 routes arm_lo -> dx==8 -> sub-block 0x2773e
             # (calls 0x5bf71 line-prim, 0x55208, in-blob 0x28bd8). THESE FOUR
             # legs decide WHO paints on the view-entry repaint.
             "sub8", "sub6", "subc", "tail8bd8"]
# arm3b (msg 0x3b pump arm ~1/s) AND arm_lo (msg 0x8 hover/repaint arm —
# MEASURED t6 run a1: EVERY mouse move/repaint stops there, it ATE the view-
# entry click) are EXCLUDED from the click phases: they would consume the
# 6-stop bank cap before the click's stops land. Both are measured in their
# own dedicated phases (pumpmsg arms cosmsg+arm3b; hover_arm phase arms arm_lo
# with no click). painter stays armed in the click phases: if the 0x3b pump's
# painter call 0x27ab7 ever executes it is caught there.
PUMP_LEGS = ["arm3b"]   # entry leg cosmsg DROPPED from the pump phase: it
                        # steals every pump stop before arm3b (run a1: 15
                        # cosmsg msg=0x3b ret0=0x56cdd banks, arm3b renders in
                        # the pty but its stops got eaten). arm3b msg_stack ==
                        # 0x3b proves the entry->arm3b mapping directly.
HOVER_LEGS = ["arm_lo"]


class Dbg6(D.DbgSession):
    def __init__(self, *a, **k):
        super().__init__(*a, **k)
        self.s.bank_stop = types.MethodType(bank_stop6, self.s)

    def run_phases(self):
        s = self.s
        results = {}
        # PHASE 1 pumpmsg: arm3b ONLY (entry leg STEALS downstream stops:
        # t6 run a1 banked the pump at cosmsg and arm3b's own stops were
        # eaten by the resume cascade). arm3b fires once per pump msg and the
        # banked msg_stack WORD proves the entry->arm mapping.
        self.legs = PUMP_LEGS
        s.legs = PUMP_LEGS
        if "pumpmsg" in self.phases:
            results["pumpmsg"] = s.census_click(None, None, "pumpmsg", 40)
        # PHASE 2 viewentry: FULL legs + star click WITH PULSES (t320
        # mechanism). t6 run a1: a single click froze at the arm_lo msg-0x8
        # hover stop and its select msg 0x1a never reached the live game
        # (ctrl/arm1a zero). arm_lo/arm3b are now OUT of FULL_LEGS so msg
        # 0x8 passes unfrozen; pulse clicks re-deliver the select while armed.
        self.legs = FULL_LEGS
        s.legs = FULL_LEGS
        if "viewentry" in self.phases:
            if not s.assert_on_map("ve_prearm"):
                results["viewentry"] = {"skipped": "not_on_map"}
            elif not s.arm_census(FULL_LEGS):
                results["viewentry"] = {"skipped": "arm"}
            else:
                s.req("EXEC RUN", 20.0)
                time.sleep(0.5)
                im0 = s.grab("ve_map")
                cands = self.star_candidates(im0) if im0 is not None else []
                if cands:
                    _, xx, yy = cands[0]
                    s.pulse_xy = (xx, yy)
                    s.pulse_clicks = 4
                    s.send(["click", str(int(xx)), str(int(yy))])
                    s.log(f"VIEWENTRY star click ({xx},{yy}) + 4 pulses "
                          f"inside armed window")
                results["viewentry"] = s.census_window("ve", 150)
                s.pulse_xy = None
                s.pulse_clicks = 0
                im1 = s.grab("ve_after")
                dv = s.diff_px(im0, im1) if im1 is not None else -1
                results["viewentry_diff"] = dv
                s.log(f"VIEWENTRY screen diff={dv} (>15000 = view entered)")
                s.disarm_run("ve")
                s.persist()
        # PHASE 3 repaint: same legs, dial keys INSIDE the system view.
        if "repaint" in self.phases:
            if not s.arm_census(FULL_LEGS):
                results["repaint"] = {"skipped": "arm"}
            else:
                s.req("EXEC RUN", 20.0)
                time.sleep(0.5)
                for k in ("Down", "Down", "Up", "Up", "Left", "Right"):
                    s.send(["key", k])
                    time.sleep(0.7)
                results["repaint"] = s.census_window("rp", 120)
                s.disarm_run("rp")
                s.persist()
        return results


def attempt(tag, phases, window, disp, port, tl, settle, star_max):
    ds = Dbg6(tag, FULL_LEGS, phases, window, disp, port, tl, settle,
              star_max)
    s = ds.s
    rc = 1
    try:
        s.log(f"tSYSSCR6 dbg-session start out={s.out} legs={FULL_LEGS} "
              f"phases={phases} window={window}")
        s.launch()
        conn = s.connect()
        if conn is None:
            s.log("NEGATIVE: no MCP connection")
            return 1
        lines, ok, hdr = s.req("PING", 10.0)
        if "PONG" not in " ".join(lines):
            s.log("NEGATIVE: no PONG")
            return 1
        s.log(f"settling {settle}s before BREAK")
        time.sleep(settle)
        if not s.do_break():
            s.log("NEGATIVE: BREAK lottery lost — relaunch")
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
        time.sleep(settle)
        closed = s.drain_popups()
        s.log(f"post-load drain closed {closed}")
        rows = s.ring_mem_rows()
        if not rows or not rows[-1].get("recs"):
            s.log("NEGATIVE: ring has no ship records")
            return 1
        mem = s.read_mem(rows[-1]["path"])
        if mem is None:
            s.log("NEGATIVE: ring save unreadable")
            return 1
        B = SL.base_of(mem, s.anch)
        s.log(f"ring base B={hex(B) if B else None} "
              f"(expect {hex(L.EXPECT_BASE)})")
        if B != L.EXPECT_BASE:
            s.log("NEGATIVE: base mismatch — armed addresses invalid")
            return 1
        s.legs = PUMP_LEGS
        s.census = True
        s.pay = open(L.R293.PAYLOAD, "rb").read()
        ph_res = ds.run_phases()
        if ph_res is None:
            return 2
        s.probes.append({"probe": "phases", "result": {
            k: (v if isinstance(v, (dict, int)) else
                (0 if v is None else len(v))) for k, v in ph_res.items()}})
        ds.whole_log_census()
        # verdict: painter banked, OR >=2 distinct arms fired with msg map
        legs_hit = sorted({str(h.get("leg")) for h in s.hits
                           if h.get("leg")})
        arms_hit = [l for l in legs_hit if l in ARMS]
        painter = [h for h in s.hits if h.get("leg") == "painter"]
        verdict = {"pass": bool(painter) or len(arms_hit) >= 2,
                   "n_stops": len(s.hits), "legs_hit": legs_hit,
                   "arms_hit": arms_hit,
                   "msg_map": sorted({f"{h.get('leg')}:"
                                      f"{h.get('msg_dx'):#x}"
                                      for h in s.hits if h.get("leg")}),
                   "painter_stops": len(painter)}
        with open(op.join(s.out, "verdict.json"), "w") as fh:
            json.dump(verdict, fh, indent=1)
        s.log(f"VERDICT {json.dumps(verdict)}")
        rc = 0 if verdict["pass"] else 1
        return rc
    finally:
        ds.teardown()


def main():
    import argparse
    ap = argparse.ArgumentParser()
    ap.add_argument("--tag", default="tSYSSCR6")
    ap.add_argument("--phases", default="pumpmsg,viewentry,repaint")
    ap.add_argument("--window", type=int, default=120)
    ap.add_argument("--disp", default="97")
    ap.add_argument("--port", type=int, default=55997)
    ap.add_argument("--tl", type=int, default=2400)
    ap.add_argument("--settle", type=int, default=45)
    ap.add_argument("--star-max", type=int, default=3)
    ap.add_argument("--attempts", type=int, default=2)
    a = ap.parse_args()
    rc = D.preflight(FULL_LEGS + PUMP_LEGS)
    if rc:
        return rc
    with __import__("socket").socket() as sk:
        sk.setsockopt(__import__("socket").SOL_SOCKET,
                      __import__("socket").SO_REUSEADDR, 1)
        try:
            sk.bind(("127.0.0.1", a.port))
        except OSError:
            print(f"HARNESS ERROR: MCP port {a.port} busy")
            return 2
    for att in range(1, a.attempts + 1):
        print(f"=== attempt {att}/{a.attempts} ===")
        rc = attempt(a.tag + f"-a{att}", a.phases.split(","),
                     a.window, a.disp, a.port, a.tl, a.settle, a.star_max)
        print(f"attempt {att} rc={rc}")
        if rc == 0:
            return 0
        if rc == 2:
            return 2
    return 1


if __name__ == "__main__":
    sys.exit(main())
