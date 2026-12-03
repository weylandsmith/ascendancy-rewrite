#!/usr/bin/env python3
"""tSYSSCR-9E — NAME THE SHIP-ROW CHROME TRIGGER (D38 item 7, part 9E).

QUESTION (docs/re/_wip_tSYSSCR8.md F43/F44, STATE.md tSYSSCR-9E): does an
IN-VIEW ROW CLICK drive fn 0x16420 with [ebp+0xb9]==2 and FIRE ship_arm
0x14d07 LIVE? t9d proved view entry NEVER runs the ship-row arm (3/3 runs,
fn_entry sphere-only); F44 static: [ebp+0xb9] mode byte is written by EXACTLY
TWO sites, both inside ONE window-msg handler (same frame epilogue):
  w_b9_15b1e  0x15b1e  MESSAGE-ARG-3 PATH: 0x15b72 `mov al,[esp+0x84];
                       mov [ebp+0xab],al` -> al==3 branch -> mode 2, then
                       `call 0x16cf0` + vtable `[ebp+0xa7]+0xc` repaint.
  w_b9_15f35  0x15f35  MOUSE-HIT-TEST PATH (esi==4): hit-test `call 0x32f34`
                       (rect [ebp+0xb5], msg coord [esp+0x84]); SIGN CLEAR ->
                       (+0xab,+0xb9)=(3,2) = MODE 2, then 0x16cf0 + 0x32fa4 +
                       vtable [ebx+0xc].
Gate side (fn 0x16420, verified this iteration): 0x164ba cmp [ebp+0xb9],2;
mode2 arm 0x164c3 ebx=0 edx=[ebp+0xac] esi=0xb -> jmp 0x164ee `call 0x14bc0`;
mode3 arm ebx=-1 esi=0x13 (t9d's live ebx=0x80000000 sphere = mode-3 path).
fn 0x16420 entry does `mov ebp,eax` at 0x16428 -> LEG ARMED AT 0x1642a so ebp
IS the window record and edx is the paint arg (cmp edx,0x1c01).

LEGS (payload file offsets; code-linear = file + P0 0x1bf450, NO +H):
  w_b9_15b1e 0x15b1e   writer #1 (msg-arg-3 path); dump esp+0x84 arg byte.
  w_b9_15f35 0x15f35   writer #2 (hit-test path); dump esp+0x84 + ebp rect.
  fn16420    0x1642a   paint-fn entry (post-mov ebp,eax; pre cmp edx,0x1c01):
                       dump edx + ebp window +0xa4..0xd0 (incl +0xb5 rect src,
                       +0xb7/+0xb9 mode bytes, +0xac rowp DEREFERENCED).
  fn_entry   0x14bc0   mode split witness (ebx at 0x164ee call: 0=ship path,
                       -1=sphere; at ENTRY ebx is the caller's — edi=mode arg
                       sign is the t9d witness; kept from t9d rig).
  ship_arm   0x14d07   THE SHIP-ROW ARM (the target of the whole question);
                       esi = row object window dumped.
NOT armed: mode_gate 0x164ba (subsumed: fn16420 dumps the SAME [ebp+0xb9]
byte 144B earlier in the same fn; avoids a caller+callee pair with fn_entry —
F40 freeze law), pip_call/raw_blit (t9d settled pip; raw_blit is inside the
ship arm — if ship_arm fires we decode the branch statically).
Last-4 tokens 5B1E/5F35/642A/4BC0/4D07 pairwise unique (law 9).

DRIVERS (one armed session, in order):
  P1 view-entry click cands[0] (VEGA k=0)  — POSITIVE CONTROL: expect
     fn_entry sphere hits, ZERO writer hits (the t9d negative re-witnessed).
  P2 IN-VIEW ROW CLICK at Vega-II row rect centre (543,268) screen (F25 row-1
     rect {525,250,562,287}) + pulses — THE TEST: expect w_b9_15f35 (mouse
     hit-test, sign-clear) or w_b9_15b1e (msg arg 3), then fn16420 mode2, then
     ship_arm 0x14d07 FIRE.
  P3 Escape back to galaxy map + FLEET button (553,184) — CONTROL: expect no
     writers (the mode byte belongs to the system-view window class).

MACHINERY: t9d rig verbatim (r299 census mode, HL-marker stop detection +
stuck-guard, per-leg bank quotas, drain after resume BREAK). rc 0 = at least
one mode-2 WRITER banked (decisive datum either way).
"""

import json
import os.path as op
import struct
import sys
import time

HERE = op.dirname(op.abspath(__file__))
sys.path.insert(0, HERE)
ROOT = op.dirname(HERE)

import r1_slot as SL                                          # noqa: E402
import r299_leg_session as L                                  # noqa: E402
import r1_dbg_session as D                                    # noqa: E402

P0 = L.P0
MYLEGS = {
    "w_b9_15b1e":  0x15b1e,
    "w_b9_15f35":  0x15f35,
    "fn16420":     0x1642a,
    "fn_entry":    0x14bc0,
    "ship_arm":    0x14d07,
}
L.LEGS.update(MYLEGS)
LEG_ORDER = ["w_b9_15b1e", "w_b9_15f35", "fn16420", "fn_entry", "ship_arm"]
QUOTA = {"w_b9_15b1e": 2, "w_b9_15f35": 2, "fn16420": 2, "fn_entry": 2,
         "ship_arm": 3}
CAP_TOTAL = 12
HL = L.HL_STOP

ROW_FIELDS = (0x14, 0x16, 0x52, 0x54, 0x56, 0x57, 0x88, 0x8c, 0x98, 0xa7)
ROW_CLICK = (543, 268)          # Vega-II row-1 rect centre (F25 geometry)
FLEET_BTN = (553, 184)


def row_fields(buf, base):
    out = {}
    for off in ROW_FIELDS:
        p = base + off
        if p + 4 <= len(buf):
            out[hex(off)] = struct.unpack_from("<I", buf, p)[0]
    if base + 0x24 + 24 <= len(buf):
        nm = buf[base + 0x24:base + 0x40].split(b"\x00")[0]
        out["name_at24"] = nm.decode("latin1", "replace")
    return out


def make_bank(s):
    def bank(tag):
        rec = {"tag": tag, "wall": time.strftime("%H:%M:%S")}
        regs = {r: s.read_reg(r) for r in
                ("eip", "eax", "ebx", "ecx", "edx", "esi", "edi", "ebp",
                 "esp")}
        rec["regs"] = {k: (hex(v) if v is not None else None)
                       for k, v in regs.items()}
        eip = regs.get("eip")
        rec["eip_file_off"] = (eip - P0) if (eip and eip > P0) else None
        rec["leg"] = s.attribute(eip) if eip else None
        esp = regs.get("esp")
        if esp and 0x1000 < esp < 0x10000000:
            eb = s.dump_mem(esp, 0x140, f"{tag}_esp")
            if eb and len(eb) >= 0x90:
                chain = []
                for o in range(0, 0x110, 4):
                    v = struct.unpack_from("<I", eb, o)[0]
                    if P0 <= v < L.CODE_END:
                        chain.append(hex(v - P0))
                rec["code_stack"] = chain
                # msg-arg frame slots read by the writer paths: [esp+0x84]
                # (arg byte / hit coord), [esp+0x88] (F44: 0x15e14 reads it
                # into [ebp+0xc3])
                rec["esp_84_byte"] = eb[0x84]
                rec["esp_84_word"] = struct.unpack_from("<H", eb, 0x84)[0]
                rec["esp_88_byte"] = eb[0x88]
        rowp = regs.get("edx") if rec["leg"] == "fn_entry" \
            else regs.get("esi")
        if rowp and P0 < rowp < 0x40000000:
            wb = s.dump_mem(rowp - 0x40, 0x1C0, f"{tag}_row")
            if wb and len(wb) >= 0x1C0:
                rec["rowp"] = hex(rowp)
                rec["rowp_fields"] = row_fields(wb, 0x40)
        ebp = regs.get("ebp")
        if ebp and P0 < ebp < 0x40000000:
            wb2 = s.dump_mem(ebp, 0xE0, f"{tag}_ebp")
            if wb2 and len(wb2) >= 0xC0:
                rec["ebp"] = hex(ebp)
                rec["ebp_b9_mode"] = wb2[0xb9]
                rec["ebp_ab_byte"] = wb2[0xab]
                rec["ebp_b5"] = struct.unpack_from("<I", wb2, 0xb5)[0]
                rec["ebp_b7_byte"] = wb2[0xb7]
                rp2 = struct.unpack_from("<I", wb2, 0xac)[0]
                rec["ebp_ac_rowp"] = hex(rp2)
                if P0 < rp2 < 0x40000000 and rp2 != rowp:
                    rb = s.dump_mem(rp2 - 0x40, 0x1C0, f"{tag}_ebprow")
                    if rb and len(rb) >= 0x1C0:
                        rec["ebp_ac_fields"] = row_fields(rb, 0x40)
        s.hits.append(rec)
        with open(op.join(s.out, "hits.json"), "w") as fh:
            json.dump(s.hits, fh, indent=1)
        s.log(f"STOP {tag} leg={rec['leg']} "
              f"eip={rec['eip_file_off'] and hex(rec['eip_file_off'])} "
              f"mode={rec.get('ebp_b9_mode')} ab={rec.get('ebp_ab_byte')} "
              f"esp84={rec.get('esp_84_byte')} rowp={rec.get('rowp')} "
              f"name={rec.get('rowp_fields', {}).get('name_at24')!r} "
              f"chain={rec.get('code_stack', [])[:4]}")
        leg = rec.get("leg")
        if leg is None:
            s.req("EXEC BPDEL *", 15.0)
            s.witnessed.discard(None)
            s.arm_all([l for l in s.legs if l not in s.witnessed])
            s.req("EXEC RUN", 20.0)
            return rec
        n = sum(1 for h in s.hits if h.get("leg") == leg)
        if n >= QUOTA.get(leg, 2):
            s.witnessed.add(leg)
            s.log(f"QUOTA {leg} banked {n} -> dropped from re-arm set")
        s.resume_and_rearm(leg)
        time.sleep(0.5)
        s.pty_new()
        return rec
    return bank


def window(s, tag, seconds, cap):
    t_end = time.time() + seconds
    n = 0
    px = getattr(s, "pulse_xy", None)
    n_left = getattr(s, "pulse_clicks", 0) if px is not None else 0
    t_pulse = time.time() + 1.5
    while time.time() < t_end and n < cap:
        txt = s.pty_new()
        if txt and HL in txt:
            time.sleep(1.0)
            s.pty_new()
            s.bank_stop(f"{tag}#{n}")
            n += 1
            continue
        if time.time() - t_pulse > 20 and n < cap:
            if s.do_break():
                e = s.read_reg("eip")
                if e is not None and s.attribute(e):
                    s.log(f"STUCK-GUARD {tag}: BREAK landed on leg "
                          f"{s.attribute(e)} eip={hex(e)} -> banking")
                    s.bank_stop(f"{tag}#{n}_stuck")
                    n += 1
                    continue
                s.req("EXEC RUN", 20.0)
                time.sleep(0.5)
                s.pty_new()
            t_pulse = time.time() + 1.5
            continue
        if px is not None and n_left and time.time() >= t_pulse:
            s.log(f"PULSE {tag}#{n} at {px}")
            s.send(["click", str(int(px[0])), str(int(px[1]))])
            n_left -= 1
            t_pulse = time.time() + 1.5
            continue
        time.sleep(1.0)
    s.log(f"WINDOW {tag}: {n} stops banked ({seconds}s cap {cap})")
    return n


class S9(D.DbgSession):
    def run_phases(self):
        s = self.s
        s.census = True
        s.legs = list(LEG_ORDER)
        s.bank_stop = make_bank(s)
        res = {}
        if not s.assert_on_map("prearm"):
            return {"fail": "not_on_map"}
        s.close_eventwin()
        im0 = s.grab("ve_map")
        cands = self.star_candidates(im0) if im0 is not None else []
        if not cands:
            return {"fail": "no_star_candidates_after_gate"}
        if not s.arm_census(LEG_ORDER):
            return {"fail": "arm_failed"}
        lines, ok, hdr = s.req("EXEC RUN", 20.0)
        s.log(f"armed RUN hdr={hdr} legs={LEG_ORDER}")
        time.sleep(1.5)
        s.pty_new()
        # P0: map-idle control (system view closed -> expect ~0 stops)
        res["mapidle_stops"] = window(s, "idle", 20, 2)
        # P1: VIEW ENTRY (positive control: fn_entry sphere hits, ZERO
        # writers — the t9d negative re-witnessed)
        _, xx, yy = cands[0]
        s.pulse_xy = None
        s.pulse_clicks = 0
        s.send(["click", str(int(xx)), str(int(yy))])
        s.log(f"P1 VIEWENTRY star click ({xx},{yy}) armed")
        res["ve_stops"] = window(s, "ve", 120, 4)
        im1 = s.grab("ve_after")
        res["viewentry_diff"] = s.diff_px(im0, im1) if im1 else -1
        s.log(f"VIEWENTRY screen diff={res['viewentry_diff']}")
        # P2: THE TEST — in-view row click at the Vega-II row rect centre.
        # close_eventwin first (modal law); DO NOT assert_on_map (we are in
        # the system view).
        s.close_eventwin()
        s.pulse_xy = ROW_CLICK
        s.pulse_clicks = 3
        s.send(["click", str(ROW_CLICK[0]), str(ROW_CLICK[1])])
        s.log(f"P2 ROWCLICK ({ROW_CLICK}) + 3 pulses armed")
        res["row_stops"] = window(s, "row", 200,
                                  max(1, CAP_TOTAL - res["mapidle_stops"]
                                      - res["ve_stops"]))
        s.pulse_xy = None
        s.pulse_clicks = 0
        im2 = s.grab("row_after")
        res["rowclick_diff_vs_view"] = (s.diff_px(im1, im2)
                                        if (im1 and im2) else -1)
        s.log(f"ROWCLICK screen diff vs view={res['rowclick_diff_vs_view']}")
        s.disarm_run("row")
        return res


def attempt(tag, disp, port, tl, settle):
    ds = S9(tag, LEG_ORDER, [], 240, disp, port, tl, settle, 3)
    s = ds.s
    rc = 1
    try:
        s.log(f"tSYSSCR9e session start out={s.out}")
        s.launch()
        conn = s.connect()
        if conn is None:
            s.log("NEGATIVE: no MCP connection")
            return 1
        lines, ok, hdr = s.req("PING", 10.0)
        if "PONG" not in " ".join(lines):
            s.log("NEGATIVE: no PONG")
            return 1
        s.log(f"settling {settle}s")
        time.sleep(settle)
        if not s.wait_title():
            s.log("NEGATIVE: title never appeared")
            return 1
        if not s.enter_campaign():
            s.log("NEGATIVE: campaign entry failed")
            return 1
        on_map = False
        for k in range(3):
            time.sleep(settle if k == 0 else 4)
            im = s.grab(f"entry_gate{k}")
            cands = ds.star_candidates(im) if im is not None else []
            if cands:
                s.log(f"ENTRY-GATE ok: {len(cands)} star candidates")
                on_map = True
                break
            s.log(f"ENTRY-GATE miss {k}: Escape + reclick 318,333")
            s.send(["key", "Escape"])
            time.sleep(2)
            s.send(["click", "318", "333"])
        if not on_map:
            s.log("NEGATIVE: entry gate never reached the map — fail fast")
            return 1
        time.sleep(2)
        closed = s.drain_popups()
        s.log(f"post-load drain closed {closed}")
        res = ds.run_phases()
        whole = open(s.ptylog, "rb").read().decode("utf-8", "replace")
        counts = {n: sum(len(p.findall(whole))
                         for p in L.fire_pats(P0 + MYLEGS[n]))
                  for n in LEG_ORDER}
        res["pty_census"] = counts
        res["banked_by_leg"] = {
            n: sum(1 for h in s.hits if h.get("leg") == n)
            for n in LEG_ORDER}
        res["banked_total"] = len(s.hits)
        s.probes.append({"probe": "t9e-census", "counts": counts})
        with open(op.join(s.out, "verdict.json"), "w") as fh:
            json.dump(res, fh, indent=1)
        s.log(f"VERDICT {json.dumps(res)}")
        writers = (res["banked_by_leg"].get("w_b9_15b1e", 0)
                   + res["banked_by_leg"].get("w_b9_15f35", 0))
        rc = 0 if writers >= 1 else 1
        return rc
    finally:
        ds.teardown()


def main():
    import argparse
    ap = argparse.ArgumentParser()
    ap.add_argument("--tag", default="tSYSSCR9eA")
    ap.add_argument("--disp", default="99")
    ap.add_argument("--port", type=int, default=55999)
    ap.add_argument("--tl", type=int, default=2400)
    ap.add_argument("--settle", type=int, default=45)
    ap.add_argument("--attempts", type=int, default=3)
    a = ap.parse_args()
    rc = D.preflight(LEG_ORDER)
    if rc:
        return rc
    import socket
    with socket.socket() as sk:
        sk.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)
        try:
            sk.bind(("127.0.0.1", a.port))
        except OSError:
            print(f"HARNESS ERROR: MCP port {a.port} busy")
            return 2
    for att in range(1, a.attempts + 1):
        print(f"=== attempt {att}/{a.attempts} ===", flush=True)
        rc = attempt(a.tag + f"-a{att}", a.disp, a.port, a.tl, a.settle)
        print(f"attempt {att} rc={rc}", flush=True)
        if rc in (0, 2):
            return rc
    return 1


if __name__ == "__main__":
    sys.exit(main())
