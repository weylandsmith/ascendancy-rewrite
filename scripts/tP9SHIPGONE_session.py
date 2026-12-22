#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later

"""tP9-SHIPGONE-1 — dbg-rig capture: the vendor draws ships as system-field
OBJECTS (USER WITNESS, day-1253 save 02.SAV, Atropos). Capture the HOW:
which ships enter the object pass, their item kind/slot/frame/position, the
blit arm firing for kind 2, and the click-intake state effect.

Task: steer 2026-12-22 on OQ-P9-SHIPGONE. Law banked first in
docs/re/_wip_tP9SHIPGONE1.md (S1-S4): producer 0x1d39c ship loop 0x1d6a9
(kind 2, slot TABLE[owner], frame = hull byte3), predicate 0x22304 (states
1/2/3 via planet->star, state 4 via DIRECT star ptr, state 5 EXCLUDED),
renderer blit arm 0x1a6d8 (kind 2 reaches it when slot != 0xffff and +0x33
bit2/3 clear), fleet-row kind dispatch 0x51f52 (kind 4 -> SET-STATE 16 with
ds:0x43504 := ship star).

LEGS (file offsets; linear = P0+off; P0 = B-0x88, B asserted 0x1BF4D8):
  sg_lst    0x32664  STATSHIPLST entry (eax=win) -> dump win header + rows
  sg_kind   0x51F52  fleet row-click kind dispatch (eax=ship rec, ecx=msg)
  sg_census 0x1D714  producer post-ship-loop (edi=win, esp+0=ship ptr
                     array, count [esp+0x1bc]) -> builder witness
  sg_paint  0x1D85D  system-view frame painter ENTRY (eax=win at entry;
                     vtable paint slot, fires every frame the view is up)
                     -> the guaranteed item-array census
  sg_blit   0x1A6D8  sprite blit arm (esi=item) -> per-item blit witness
                     (kind distribution = who enters the object pass)

SAVE: the day-1253 witness save. work/r1/game/02.SAV (md5-identical to the
READ-ONLY /home/hrethric/ascendancy-saves-protected/02.SAV) is copied to the
scratch RESUME.GAM; the protected dir is never opened for write.

Safety per tRIG1 runbook A: scratch game dir work/r1/game-wp only, private
Xvfb, MCP out-dial, kill recorded PIDs only, ring base asserted, cold-leg
protocol (read regs WHILE STOPPED), BREAK lottery = per-attempt coin.

usage: tP9SHIPGONE_session.py [--disp 96] [--port 55996] [--tl 1500]
"""
import argparse
import json
import os
import os.path as op
import signal
import struct
import time

import sys
ROOT = op.abspath(op.join(op.dirname(__file__), ".."))
sys.path.insert(0, op.dirname(op.abspath(__file__)))
import r1_slot as SL              # noqa: E402
import r299_leg_session as R299   # noqa: E402
import r293_move_session as R293  # noqa: E402

P0 = R299.P0
LEGS = {"sg_lst": 0x32664, "sg_kind": 0x51F52,
        "sg_census": 0x1D714, "sg_paint": 0x1D85D, "sg_blit": 0x1A6D8}
R299.LEGS.update(LEGS)
FLEET_RAIL = (553, 184)
DAY1253_MD5 = "35b29d9c8fa8aff7b903796eb37cd349"
SRC_SAV = op.join(ROOT, "work/r1/game/02.SAV")
# linear addresses under the pointer law (DS_BASE 0x242000):
SHIP_LIN = 0x242000 + 0x3A095     # ship array, stride 0x162
SHIP_CNT_LIN = 0x242000 + 0x43489  # u32 >>16 = live count (cap 0x6b)
STAR0_LIN = 0x242000 + 0x13BC5     # star record 0 start (name at +0x1c)
DS43504 = 0x242000 + 0x43504       # current-system star datum
LIBTAB_LIN = 0x242000 + 0x6FD60    # owner -> shape-lib id table (u16)
VIEWER_LIN = 0x242000 + 0x7458E    # viewer race index


def hx(v):
    return R299.hx(v)


class SG(R299.Sess):
    """Cold-leg variant: bank registers + leg-specific memory WHILE STOPPED,
    then BPDEL * -> re-arm -> RUN (F7 law)."""

    def dump_chunked(self, addr, n, tag, chunk=4096):
        out = b""
        got = 0
        while got < n:
            k = min(chunk, n - got)
            b = self.dump_mem(addr + got, k, f"{tag}_{got:06x}")
            if not b:
                return out if out else None
            out += b
            got += len(b)
            if len(b) < k:
                break
        return out

    def parse_stars(self, blob):
        # blob starts at STAR0_LIN (the star-POINTER base = name grid - 0x1c):
        # star k name at blob[k*96 + 0x1c], xyz triple at blob[k*96 - 0x14]
        # (r1_star_table name-relative law; 0x22304 computes the star pointer
        # as 0x255bc5 + 96k, name grid base 0x255be1). Dump from STAR0_LIN-0x14.
        stars = {}
        for k in range(50):
            off = k * 96
            raw = blob[off + 0x1c: off + 0x1c + 14]
            z = raw.find(b"\0")
            try:
                nm = raw[:z if z >= 0 else 14].decode("cp437")
            except Exception:
                continue
            if nm and len(nm) >= 3 and nm[0].isalpha():
                x, y, zc = struct.unpack_from("<3f", blob, off + 0x08)
                stars[k] = {"name": nm,
                            "xyz": [round(v, 1) for v in (x, y, zc)],
                            "lin": STAR0_LIN + k * 96}
        return stars

    def parse_ships(self, blob, stars):
        cnt = min(struct.unpack_from("<I", blob, SHIP_CNT_LIN - SHIP_LIN)[0]
                  >> 16, 0x6B)
        star_lins = {v["lin"]: k for k, v in stars.items()}
        out = []
        for k in range(cnt):
            r = k * 0x162
            if r + 0xc0 > len(blob):
                break
            owner = struct.unpack_from("<I", blob, r + 0x54)[0] >> 16
            if owner == 0xFFFF:
                continue
            state = blob[r + 0x58]
            ptr = struct.unpack_from("<I", blob, r + 0x59)[0]
            hull = blob[r + 0xa7 + 3]
            nm = blob[r + 0x34: r + 0x44].split(b"\0")[0].decode(
                "cp437", "replace")
            star_k = star_lins.get(ptr)
            star_via = "direct"
            if star_k is None and state in (1, 2, 3) and ptr:
                # state 1/2/3: +0x59 is a PLANET record; the vendor's own
                # predicate (fn 0x22304 0x22361) resolves it via
                # [planet+0xa]>>16 == star index. Resolve with one 4-byte
                # live dump per ship (W0 only, ~30 dumps).
                try:
                    b = self.dump_mem(ptr + 0x0A, 4, f"pl_{k:02d}")
                    if b and len(b) >= 4:
                        si = struct.unpack_from("<I", b, 0)[0] >> 16
                        star_k = si
                        star_via = f"planet+0xa>>16={si}"
                    else:
                        star_via = f"planet@{hx(ptr)} UNRESOLVED"
                except Exception:
                    star_via = f"planet@{hx(ptr)} UNRESOLVED"
            out.append(dict(slot=k, owner=owner, state=state, hull=hull,
                            ptr=hx(ptr), lin=hx(SHIP_LIN + k * 0x162),
                            star=star_k, via=star_via,
                            name=nm))
        return cnt, out

    def sg_bank(self, tag):
        rec = {"tag": tag, "wall": time.strftime("%H:%M:%S")}
        regs = {}
        for r in ("eip", "eax", "ebx", "ecx", "edx", "esi", "edi", "esp"):
            v = self.read_reg(r)
            regs[r] = v
            if v is None:
                self.log(f"STOP {tag}: EV {r} unanswered — partial bank")
                break
        rec["regs"] = {k: hx(v) for k, v in regs.items()}
        eip = regs.get("eip")
        rec["leg"] = self.attribute(eip) if eip else None
        rec["eip_file_off"] = hx(eip - P0) if eip and eip > P0 else None
        leg = rec["leg"]
        edi, esi, eax, edx, esp = (regs.get("edi"), regs.get("esi"),
                                   regs.get("eax"), regs.get("edx"),
                                   regs.get("esp"))
        try:
            if leg == "sg_lst" and eax and P0 < eax < 0x10000000:
                blob = self.dump_chunked(eax, 0x910, f"{tag}_win")
                if blob:
                    rec["win_lin"] = hx(eax)
                    rec["rows"] = []
                    for i in range(16):
                        p = struct.unpack_from("<I", blob, 0xC7 + 8 * i)[0]
                        if P0 < p < 0x10000000:
                            rec["rows"].append([i, hx(p)])
                    rec["scroll"] = struct.unpack_from(
                        "<H", blob, 0x8CD)[0]
                    rec["hover"] = struct.unpack_from("<H", blob, 0x8CF)[0]
                    rec["rowcount_w800"] = struct.unpack_from(
                        "<I", blob, 0x800)[0]
                    self.log(f"STOP {tag} LST win={hx(eax)} rows="
                             f"{len(rec['rows'])} scroll={rec['scroll']} "
                             f"hover={rec['hover']}")
            elif leg == "sg_kind" and eax and P0 < eax < 0x10000000:
                blob = self.dump_chunked(eax, 0xC0, f"{tag}_ship")
                rec["msg_or_ecx"] = hx(regs.get("ecx") or 0)
                if blob:
                    rec["ship"] = dict(
                        owner=struct.unpack_from("<I", blob, 0x54)[0] >> 16,
                        state=blob[0x58],
                        ptr=hx(struct.unpack_from("<I", blob, 0x59)[0]),
                        hull=blob[0xA7 + 3],
                        name=blob[0x34:0x44].split(b"\0")[0].decode(
                            "cp437", "replace"))
                    self.log(f"STOP {tag} KIND msg={rec['msg_or_ecx']} "
                             f"ship={rec['ship']}")
            elif leg == "sg_census":
                if not (edi and P0 < edi < 0x10000000):
                    self.log(f"STOP {tag} CENSUS bad edi={hx(edi or 0)}")
                else:
                    win = self.dump_chunked(edi, 0x5050, f"{tag}_win")
                    # at 0x1d714: edi = win (0x1d3a8), the ship-pointer array
                    # is [esp+0] (0x1d6b8 mov ebp,[esp+eax*4]) and the count
                    # is [esp+0x1bc] (stored 0x1d6a0) — NOT edx.
                    espb = self.dump_chunked(
                        esp, 0x1C0, f"{tag}_esp") if (
                        esp and 0x1000 < esp < 0x10000000) else None
                    cnt = struct.unpack_from("<I", espb, 0x1BC)[0] \
                        if espb else 0
                    cnt = min(cnt, 0x6B)
                    ptrs = espb
                    ships = self.dump_chunked(SHIP_LIN, 0x6B * 0x162 + 16,
                                              f"{tag}_ships")
                    stars = self.dump_chunked(STAR0_LIN - 0x1C, 50 * 96,
                                              f"{tag}_stars")
                    ds44 = self.dump_mem(DS43504, 8, f"{tag}_ds43504")
                    libtab = self.dump_mem(LIBTAB_LIN, 0x20, f"{tag}_libtab")
                    view = self.dump_mem(VIEWER_LIN, 4, f"{tag}_viewer")
                    if win and ships and stars:
                        st = self.parse_stars(stars[0x1c:])
                        n, sh = self.parse_ships(ships, st)
                        datum = struct.unpack_from("<I", ds44, 0)[0] \
                            if ds44 else None
                        star_k = {v["lin"]: k for k, v in st.items()}.get(
                            datum)
                        atrop = [k for k, v in st.items()
                                 if v["name"] == "Atropos"]
                        rec["census"] = {
                            "win_lin": hx(edi),
                            "win_b3": struct.unpack_from("<I", win, 0xB3)[0],
                            "win_b7": struct.unpack_from("<I", win, 0xB7)[0],
                            "win_800": struct.unpack_from("<I", win, 0x800)[0],
                            "win_1d32": struct.unpack_from("<I", win, 0x1D32)[0],
                            "win_504a": struct.unpack_from("<I", win, 0x504A)[0],
                            "win_4e6e_focal": struct.unpack_from(
                                "<f", win, 0x4E6E)[0],
                            "win_4f20_yaw16": struct.unpack_from(
                                "<i", win, 0x4F20)[0],
                            "win_4f22_elev16": struct.unpack_from(
                                "<i", win, 0x4F22)[0],
                            "ship_count_live": n,
                            "producer_count": cnt,
                            "producer_ptrs": [hx(struct.unpack_from(
                                "<I", ptrs, 4 * i)[0]) for i in range(cnt)]
                            if ptrs else None,
                            "datum_star": hx(datum or 0),
                            "datum_star_idx": star_k,
                            "datum_star_name": st.get(star_k, {}).get("name"),
                            "atropos_idx": atrop,
                            "viewer": hx(struct.unpack_from("<I", view, 0)[0])
                            if view else None,
                            "libtab": [hex(x) for x in struct.unpack_from(
                                "<8H", libtab, 0)] if libtab else None,
                            "ships": sh,
                            "stars_atropos": st.get(atrop[0]) if atrop else
                            None}
                        # item array via the pointer at [win+0x1d2a]
                        itinfo = self.dump_items(win, edi, tag)
                        items = itinfo["items"]
                        rec["census"].update(
                            {k: v for k, v in itinfo.items()
                             if k != "items"})
                        rec["census"]["ship_ptrs_set"] = sorted(
                            {s["ptr"] for s in sh})
                        k2 = [it for it in items if it["kind"] == 2]
                        self.log(
                            f"STOP {tag} CENSUS star={rec['census']['datum_star_name']}"
                            f" items={len(items)} kind2={len(k2)} "
                            f"ships_live={n} ptrs={cnt} b7={hx(rec['census']['win_b7'])}")
                        for it in k2[:12]:
                            own = None
                            for srec in sh:
                                if srec["lin"] == it["parent"]:
                                    own = (srec["owner"], srec["state"],
                                           srec["hull"], srec["name"])
                                    break
                            self.log(f"  kind2 item#{it['i']} slot={it['slot']}"
                                     f" frame={it['frame']} pos=({it['x']},{it['y']})"
                                     f" f33={it['f33']:#x} parent={it['parent']}"
                                     f" ship={own}")
            elif leg == "sg_paint":
                # fn 0x1d85d entry: eax = system-view window (0x1d863
                # mov ebp,eax). Fires per paint pass of the SYSTEM VIEW only.
                win_e = eax
                if not (win_e and P0 < win_e < 0x10000000):
                    self.log(f"STOP {tag} PAINT bad eax={hx(win_e or 0)}")
                else:
                    win = self.dump_chunked(win_e, 0x5050, f"{tag}_win")
                    if win:
                        itinfo = self.dump_items(win, win_e, tag)
                        kinds = {}
                        for it in itinfo["items"]:
                            kinds[it["kind"]] = kinds.get(it["kind"], 0) + 1
                        rec["paint"] = {
                            "win_lin": hx(win_e),
                            "win_b3": struct.unpack_from("<I", win, 0xB3)[0],
                            "win_b7": struct.unpack_from("<I", win, 0xB7)[0],
                            "cnt_800": struct.unpack_from(
                                "<I", win, 0x800)[0],
                            "count_1d32": struct.unpack_from(
                                "<I", win, 0x1D32)[0],
                            "kinds": kinds,
                            "items": itinfo["items"]}
                        s_kind = [it for it in itinfo["items"]
                                  if it["kind"] == 2]
                        rec["paint"]["kind2"] = s_kind[:16]
                        self.log(
                            f"STOP {tag} PAINT win={hx(win_e)} "
                            f"count={rec['paint']['count_1d32']} "
                            f"kinds={kinds} b7={hx(rec['paint']['win_b7'])}")
                        for it in s_kind[:12]:
                            self.log(
                                f"  PAINT kind2 item#{it['i']} "
                                f"slot={it['slot']} frame={it['frame']} "
                                f"pos=({it['x']},{it['y']}) "
                                f"f33={it['f33']:#x} parent={it['parent']}")
            elif leg == "sg_blit" and esi and P0 < esi < 0x10000000:
                blob = self.dump_chunked(esi, 0x35, f"{tag}_item")
                if blob:
                    it = dict(
                        kind=blob[0],
                        slot=struct.unpack_from("<H", blob, 5)[0],
                        frame=struct.unpack_from("<I", blob, 7)[0],
                        parent=hx(struct.unpack_from("<I", blob, 1)[0]),
                        f33=blob[0x33],
                        x=struct.unpack_from("<i", blob, 0x25)[0] >> 16,
                        y=struct.unpack_from("<i", blob, 0x27)[0] >> 16,
                        f1f=struct.unpack_from("<i", blob, 0x1F)[0])
                    rec["item"] = it
                    self.log(f"STOP {tag} BLIT kind={it['kind']} "
                             f"slot={it['slot']} frame={it['frame']} "
                             f"pos=({it['x']},{it['y']}) f33={it['f33']:#x}")
        except Exception as e:  # never lose the stop over a parse error
            rec["parse_error"] = repr(e)
            self.log(f"STOP {tag} PARSE ERR {e!r}")
        self.events.append(rec)
        with open(op.join(self.out, "sg_witness.json"), "w") as fh:
            json.dump({"stops": self.events}, fh, indent=1)
        self.req("EXEC BPDEL *", 10.0)
        okc = self.arm_all(self.legs)
        self.log(f"cold-leg re-arm ok={okc}")
        self.req("EXEC RUN", 20.0)
        return rec

    def dump_items(self, win, win_lin, tag):
        """Item array: [win+0x1d2a] is a POINTER to the stride-0x35 item
        array (producer 0x1d39c `mov esi,[edi+0x1d2a]`), count [win+0x1d32],
        cap [win+0x1d2e]. The renderer iterates the pointer list at
        [win+0x1d36] (count [win+0x800]) — dump both, walk the item bodies."""
        iptr = struct.unpack_from("<I", win, 0x1D2A)[0]
        cap = struct.unpack_from("<I", win, 0x1D2E)[0]
        cnt = struct.unpack_from("<I", win, 0x1D32)[0]
        hdr = struct.unpack_from("<I", win, 0x1D36)[0]
        cnt800 = struct.unpack_from("<I", win, 0x800)[0]
        info = {"item_array": hx(iptr), "cap": cap, "count": cnt,
                "list_hdr": hx(hdr), "cnt_800": cnt800}
        items = []
        if P0 < iptr < 0x10000000 and 0 < cnt <= 0x80:
            blob = self.dump_chunked(iptr, cnt * 0x35, f"{tag}_items")
            if blob:
                for i in range(cnt):
                    o = i * 0x35
                    items.append(dict(
                        i=i, kind=blob[o],
                        slot=struct.unpack_from("<H", blob, o + 5)[0],
                        frame=struct.unpack_from("<I", blob, o + 7)[0],
                        parent=hx(struct.unpack_from("<I", blob, o + 1)[0]),
                        f33=blob[o + 0x33],
                        x=struct.unpack_from("<i", blob, o + 0x25)[0] >> 16,
                        y=struct.unpack_from("<i", blob, o + 0x27)[0] >> 16,
                        f1f=struct.unpack_from("<i", blob, o + 0x1F)[0]))
        info["items"] = items
        return info

    def plain_break_dump(self, tag):
        """BREAK (no legs armed) -> dump win+ships+stars -> RUN. Cheap,
        storm-free; the projected item positions need frames to have run."""
        rec = {"tag": tag, "wall": time.strftime("%H:%M:%S"), "leg": "break"}
        if not self.do_break():
            self.log(f"{tag}: BREAK lost")
            return None
        edi = self.read_reg("edi")
        # find the system-view win: edi is arbitrary at a bare BREAK; instead
        # scan the win pointer candidates via the census leg's last win lin.
        win_lin = getattr(self, "win_lin", None)
        if win_lin:
            win = self.dump_chunked(win_lin, 0x5050, f"{tag}_win")
            ships = self.dump_chunked(SHIP_LIN, 0x6B * 0x162 + 16, f"{tag}_ships")
            stars = self.dump_chunked(STAR0_LIN - 0x1C, 50 * 96,
                                      f"{tag}_stars")
            ds44 = self.dump_mem(DS43504, 8, f"{tag}_ds43504")
            if win and ships and stars:
                st = self.parse_stars(stars[0x1c:])
                n, sh = self.parse_ships(ships, st)
                datum = struct.unpack_from("<I", ds44, 0)[0] if ds44 else None
                star_k = {v["lin"]: k for k, v in st.items()}.get(datum)
                itinfo = self.dump_items(win, win_lin, tag)
                items = itinfo["items"]
                rec["break"] = {
                    "win_b3": struct.unpack_from("<I", win, 0xB3)[0],
                    "win_b7": struct.unpack_from("<I", win, 0xB7)[0],
                    "win_800": struct.unpack_from("<I", win, 0x800)[0],
                    "win_504a": struct.unpack_from("<I", win, 0x504A)[0],
                    "datum_star_name": st.get(star_k, {}).get("name"),
                    "items": items, "ships": sh}
                k2 = [it for it in items if it["kind"] == 2]
                self.log(f"BREAK {tag}: star={rec['break']['datum_star_name']}"
                         f" items={len(items)} kind2={len(k2)} "
                         f"b3={hx(rec['break']['win_b3'])} "
                         f"b7={hx(rec['break']['win_b7'])}")
                for it in k2[:12]:
                    self.log(f"  kind2 item#{it['i']} slot={it['slot']} "
                             f"frame={it['frame']} pos=({it['x']},{it['y']}) "
                             f"f33={it['f33']:#x} f1f={hx(it['f1f'])}")
        self.events.append(rec)
        with open(op.join(self.out, "sg_witness.json"), "w") as fh:
            json.dump({"stops": self.events}, fh, indent=1)
        self.req("EXEC RUN", 20.0)
        return rec


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--disp", default="96")
    ap.add_argument("--port", type=int, default=55996)
    ap.add_argument("--tl", type=int, default=1500)
    ap.add_argument("--cap", type=int, default=3)
    args = ap.parse_args()
    for p, why in [(R299.DBG_BIN, "dbg bin"), (R293.SCRATCH, "scratch"),
                   (R299.R293.PAYLOAD, "payload"), (SRC_SAV, "day1253 sav")]:
        if not op.exists(p):
            print(f"HARNESS ERROR: missing {why} {p}")
            return 2
    import hashlib
    md5 = hashlib.md5(open(SRC_SAV, "rb").read()).hexdigest()
    if md5 != DAY1253_MD5:
        print(f"HARNESS ERROR: {SRC_SAV} md5 {md5} != witness {DAY1253_MD5}")
        return 2

    class A:
        disp = args.disp
        port = args.port
        tl = args.tl
        boot = 240
    s = SG(A())
    s.out = op.join(ROOT, "work/r1",
                    f"tP9SHIPGONE-{time.strftime('%Y%m%d-%H%M%S')}")
    os.makedirs(op.join(s.out, "save"), exist_ok=True)
    s.savedir = op.join(s.out, "save")
    s.logp = op.join(s.out, "session.log")
    s.dbl = op.join(s.out, "dosbox.out")
    s.ptylog = op.join(s.out, "mcp-pty.log")
    s.transcript = op.join(s.out, "mcp-transcript.txt")
    s.pty_off = 0
    s.events = []
    s.probes = []
    s.legs = []
    s.pay = open(R299.R293.PAYLOAD, "rb").read()
    # THE SAVE SWAP: launch() copies R293.OCT29 -> scratch RESUME.GAM; point
    # it at the day-1253 witness copy (md5-verified above, never the
    # protected dir).
    day1253 = op.join(s.out, "RESUME.day1253")
    import shutil
    shutil.copy2(SRC_SAV, day1253)
    R293.OCT29 = day1253
    s.log(f"tP9SHIPGONE out={s.out} RESUME := {SRC_SAV} md5 {md5}")
    n = str(args.disp).lstrip(":")
    sock, lockf = f"/tmp/.X11-unix/X{n}", f"/tmp/.X{n}-lock"
    if op.exists(sock):
        import socket as _s
        alive = True
        try:
            probe = _s.socket(_s.AF_UNIX)
            probe.connect(sock)
            probe.close()
        except OSError:
            alive = False
        if alive:
            print(f"HARNESS ERROR: display :{n} LIVE-already; pick a free one")
            return 2
        os.remove(sock)
        if op.exists(lockf):
            os.remove(lockf)
        s.log(f"cleared stale X display :{n}")
    s.launch()
    rc = 1
    summary = {"windows": {}, "target": None, "census": None}
    try:
        conn = s.connect()
        if conn is None:
            s.log("NEGATIVE: no MCP connection")
            return 1
        lines, ok, hdr = s.req("PING", 10.0)
        if "PONG" not in " ".join(lines):
            s.log("NEGATIVE: no PONG")
            return 1
        s.log("settling 45s before BREAK lottery")
        time.sleep(45)
        if not s.do_break():
            s.log("NEGATIVE: BREAK lottery lost — relaunch")
            return 1
        s.req("EXEC RUN", 20.0)
        s.pty_new()
        if not s.wait_title():
            s.log("NEGATIVE: title never appeared")
            return 1
        if not s.enter_campaign():
            s.log("NEGATIVE: campaign entry failed")
            return 1
        time.sleep(30)
        closed = s.drain_popups()
        s.log(f"post-load drain closed {closed}")
        # base assert via the census leg arm (arm_census checks P0 range) +
        # a live ship-count sanity read at a bare BREAK
        if not s.do_break():
            s.log("NEGATIVE: BREAK lost pre-base-check")
            return 1
        cntb = s.dump_mem(SHIP_CNT_LIN, 4, "basecnt")
        if cntb:
            n_ships = struct.unpack_from("<I", cntb, 0)[0] >> 16
            s.log(f"live ship count @0x{SHIP_CNT_LIN:x} = {n_ships} "
                  f"(day-1253 raw census said 41)")
            summary["ship_count_live"] = n_ships
            if not (1 <= n_ships <= 0x6B):
                s.log("NEGATIVE: ship count implausible — base mismatch?")
                s.req("EXEC RUN", 20.0)
                return 1
        # W0: star grid + ship census at a bare BREAK (no legs)
        stars_b = s.dump_chunked(STAR0_LIN - 0x1C, 50 * 96, "w0_stars")
        ships_b = s.dump_chunked(SHIP_LIN, 0x6B * 0x162 + 16, "w0_ships")
        # the updater's kind jump table: `jmp [eax*4+disp32]` at file 0x1c73b
        # (bytes 2e ff 24 85 <disp32@+4>; disp UNALIGNED -> restored image is
        # stale, the LIVE disp is the truth — t631-SHIPLISTALIGN law). The
        # file value 0x7414 is not a valid table in either linear space
        # (measured: live @P0+0x7414 = code bytes, M1 run), so probe the live
        # disp and both base hypotheses; the RIGHT table = 7 u32s all landing
        # in the code segment [P0+0x14bb0, P0+0x82bb0).
        dispb = s.dump_mem(P0 + 0x1C73B, 8, "w0_jtjmp")
        if dispb and len(dispb) >= 8:
            file_disp = struct.unpack_from("<I", dispb, 4)[0]
            cands = []
            for base, why in ((0, "live disp verbatim"),
                              (0x242000, "ds-base 0x242000"),
                              (P0, "P0 image base")):
                cands.append((base + file_disp, why))
            for lin, why in cands:
                if not (0x100000 < lin < 0x400000):
                    continue
                jt = s.dump_mem(lin, 0x1C, "w0_jt")
                if not jt:
                    continue
                jtv = [struct.unpack_from("<I", jt, 4 * i)[0]
                       for i in range(7)]
                ok = all(P0 + 0x14BB0 <= v < P0 + 0x82BB0 for v in jtv)
                s.log(f"W0 jump-table probe {hx(lin)} ({why}): "
                      f"{[hx(v) for v in jtv]} code-range-valid={ok}")
                if ok:
                    summary["updater_jumptable"] = {
                        "lin": hx(lin), "via": why,
                        "arms_file_off": [hx(v - P0) for v in jtv]}
                    break
        if not (stars_b and ships_b):
            s.log("NEGATIVE: W0 dumps failed")
            s.req("EXEC RUN", 20.0)
            return 1
        st = s.parse_stars(stars_b[0x1c:])
        n, sh = s.parse_ships(ships_b, st)
        atrop = [k for k, v in st.items() if v["name"] == "Atropos"]
        star_lins = {v["lin"]: k for k, v in st.items()}
        tgt = None
        if atrop:
            ak = atrop[0]
            in_atrop = [x for x in sh if x["star"] == ak]
            s4_atrop = [x for x in in_atrop if x["state"] == 4]
            summary["atropos"] = dict(
                star=st[ak], ships=in_atrop,
                owners=sorted({x["owner"] for x in in_atrop}),
                states=sorted({x["state"] for x in in_atrop}))
            s.log(f"W0 Atropos idx={ak} xyz={st[ak]['xyz']} ships={len(in_atrop)} "
                  f"owners={sorted({x['owner'] for x in in_atrop})} "
                  f"states={sorted({x['state'] for x in in_atrop})}: "
                  f"{[(x['slot'], x['owner'], x['state'], x['hull'], x['name']) for x in in_atrop]}")
            # ENTRY target must be a STATE-4 ship (fleet row kind-4 dispatch
            # 0x51ff6 -> SET-STATE 16 system view; kind 3 -> planet view).
            tgt = next((x for x in s4_atrop if x["owner"] == 0),
                       s4_atrop[0] if s4_atrop else None)
        if tgt is None:
            # fallback: any state-4 ship, preferring the star with the most
            # attributed ships (the draw law is system-generic; Atropos is the
            # witness-fidelity bonus).
            from collections import Counter
            cnt4 = Counter(x["star"] for x in sh if x["state"] == 4
                           and x["star"] is not None)
            for star_k, _c in cnt4.most_common():
                cand = [x for x in sh if x["state"] == 4
                        and x["star"] == star_k]
                tgt = next((x for x in cand if x["owner"] == 0), cand[0])
                s.log(f"W0 fallback entry: star {star_k} "
                      f"{st.get(star_k, {}).get('name')} "
                      f"ships={_c}")
                break
        summary["target"] = tgt
        with open(op.join(s.out, "sg_summary.json"), "w") as fh:
            json.dump(summary, fh, indent=1)
        # RESUME the game — the W0 dumps ran under a bare BREAK.
        s.req("EXEC RUN", 20.0)
        s.pty_new()
        time.sleep(3)
        # W0b: FLEET open leg-free, screenshot baseline
        map_im = s.grab("map_baseline")
        s.log(f"map baseline grabbed={map_im is not None}")

        def on_map():
            if map_im is None:
                return True
            im = s.grab("onmap")
            if im is None:
                return False
            if s.orange_frac(im) > 0.20:
                return False
            return s.diff_px(map_im, im) < 15000

        def to_map():
            for step in range(3):
                if on_map():
                    return True
                im = s.grab(f"tomap{step}")
                if im is not None and s.orange_frac(im) > 0.20:
                    s.log("to_map: TITLE on screen — eject law, abort")
                    return False
                s.send(["key", "Escape"])
                time.sleep(2.0)
            return on_map()

        def fleet_now():
            im = s.grab(f"tf_{int(time.time()*10) % 100000}")
            if im is None or map_im is None:
                return False, im
            return s.diff_px(map_im, im) >= 30000, im

        def to_fleet():
            s.close_eventwin()
            if not to_map():
                return False
            opened, _im = fleet_now()
            if opened:
                return True
            s.send(["click", str(FLEET_RAIL[0]), str(FLEET_RAIL[1])])
            time.sleep(2.5)
            opened, _im = fleet_now()
            s.log(f"to_fleet pass1 open={opened}")
            if opened:
                return True
            if _im is not None and s.orange_frac(_im) > 0.20:
                return False
            s.send(["key", "Escape"])
            time.sleep(2.0)
            s.send(["click", str(FLEET_RAIL[0]), str(FLEET_RAIL[1])])
            time.sleep(2.5)
            opened, _im = fleet_now()
            return opened

        def arm(legs):
            s.legs = legs
            if not s.arm_census(legs):
                s.log("ARM FAILED")
                return False
            s.req("EXEC RUN", 20.0)
            time.sleep(0.5)
            return True

        def bank_window(tag, legs, seconds, cap, pulse=None, finish=None,
                        keep=None):
            t0 = time.time()
            recs = []
            kept = 0
            if not arm(legs):
                return recs
            while time.time() - t0 < seconds and kept < cap:
                txt = s.pty_new()
                if txt and s.leg_pats and any(p.search(txt)
                                              for p in s.leg_pats):
                    time.sleep(1.5)
                    s.pty_new()
                    rec = s.sg_bank(f"{tag}#{len(recs)}")
                    recs.append(rec)
                    if keep is None or keep(rec):
                        kept += 1
                    continue
                if pulse:
                    pulse()
                time.sleep(1.2)
            if finish:
                finish()
                time.sleep(1.0)
            s.disarm_run(tag)
            summary["windows"][tag] = {
                "stops": len(recs), "kept": kept,
                "legs": [r.get("leg") for r in recs]}
            with open(op.join(s.out, "sg_summary.json"), "w") as fh:
                json.dump(summary, fh, indent=1)
            return recs

        # W1: STATSHIPLST row array. Open fleet LEG-FREE first, then arm and
        # pulse HOVER warps over the row band — msg 8 hover flows through
        # fn_0x32664 (flowmap R1), which is the sg_lst leg; a click would
        # navigate before we read the rows.
        row_y = None
        tgt_rec = SHIP_LIN + tgt["slot"] * 0x162 if tgt else None
        if to_fleet():
            tog = [True]

            def w1_pulse():
                tog[0] = not tog[0]
                s.send(["warp", str(200 + (17 if tog[0] else -17)), "96"])

            for attempt in range(4):
                recs = bank_window(f"W1_fleetrows{attempt}", ["sg_lst"],
                                   40, 2, pulse=w1_pulse)
                for r in recs:
                    if r.get("leg") != "sg_lst" or "rows" not in r:
                        continue
                    scroll = r.get("scroll", 0)
                    idx = None
                    if tgt_rec:
                        for i, ph in r["rows"]:
                            if int(ph, 16) == tgt_rec:
                                idx = i
                                break
                    s.log(f"W1#{attempt}: scroll={scroll} rows="
                          f"{len(r['rows'])} target_idx={idx}")
                    if idx is not None and idx >= scroll:
                        ivis = idx - scroll
                        if ivis < 4:
                            row_y = 47 + 106 * ivis + 50
                            s.log(f"W1 target visible ivis={ivis} "
                                  f"click y={row_y}")
                            break
                        # below the window: scroll DOWN (lower gutter half =
                        # +1 row per fire, R7 arm 0x192) then re-read
                        for _k in range(ivis - 3):
                            s.send(["click", "615", "300"])
                            time.sleep(0.5)
                        s.send(["click", "615", "460"])
                        time.sleep(1.0)
                    elif idx is not None:
                        # above the window: upper gutter half = -1 (0x191)
                        for _k in range(scroll - idx):
                            s.send(["click", "615", "150"])
                            time.sleep(0.5)
                        s.send(["click", "615", "50"])
                        time.sleep(1.0)
                    elif r["rows"]:
                        # no target ship in the list at all: bail to fallback
                        break
                if row_y:
                    break
        if row_y is None and tgt:
            s.log(f"W1 could not target row for slot {tgt['slot']}; "
                  "falling back to row-0 click (any kind-4 row enters A "
                  "system; datum names it at the census leg)")
        # W2: kind-dispatch witness on the click (also NAVIGATES kind 4).
        # ONE-SHOT pulse: after the first click the view navigates; a second
        # click would land in the system view and pollute W6's selection test.
        click_y = row_y if row_y else 96
        if not to_fleet():
            s.log("W2: fleet did not open; clicking anyway (row-0 fallback)")
        clicks_left = [2]

        def w2_pulse():
            if clicks_left[0] > 0:
                clicks_left[0] -= 1
                s.send(["click", "200", str(click_y)])

        bank_window("W2_rowclick", ["sg_kind"], 45, 2, pulse=w2_pulse)
        time.sleep(3)
        s.grab("system_view_after_click")
        # W3: the census — the system-view PAINTER entry fires per paint pass
        # (fn 0x1d85d is the view's paint slot; sg_census 0x1d714 only fires
        # when the producer rebuilds the item array, so paint is the
        # guaranteed leg). keep() only counts kind2-bearing stops.
        # tSHIPGONE-2 FIX (measured, _wip_tP9SHIPGONE1 S5f): a SILENT paint
        # window is a guaranteed zero — run 20261222-133728's _raw_18/19/20
        # screenshots are BYTE-IDENTICAL across the whole 90s+60s paint/census
        # windows while the autosave ring advanced (guest alive, screen
        # frozen). The vendor repaints the field on INPUT, and DOSBox only
        # blits VRAM, so an X expose cannot force a repaint. Every paint-leg
        # window therefore PULSES hover warps across the field viewport.
        wp = [0]

        def w3_pulse():
            # hover across the field viewport (x 150..430, y 180..380) — mouse
            # motion over the field is what drives hover repaints.
            wp[0] += 1
            i = wp[0] % 12
            x = 150 + (i % 4) * 90
            y = 180 + (i // 4) * 100
            s.send(["warp", str(x), str(y)])

        recs3 = bank_window("W3_paint", ["sg_paint"], 90, args.cap,
                            pulse=w3_pulse)
        if not any(r.get("paint") for r in recs3):
            s.log("W3 paint produced nothing on hover warps; escalating to a "
                  "right-rail planet-row click (forces a detail repaint)")
            recs3 += bank_window("W3_paint2", ["sg_paint"], 60, args.cap,
                                 pulse=lambda: s.send(["click", "615", "250"]))
        if not any(r.get("paint") for r in recs3):
            s.log("W3 paint produced nothing; trying producer leg")
            recs3 += bank_window("W3_census", ["sg_census"], 60, args.cap,
                                 pulse=w3_pulse)
        for r in recs3:
            wl = (r.get("paint") or {}).get("win_lin") or \
                 (r.get("census") or {}).get("win_lin")
            if wl:
                s.win_lin = int(wl, 16)
        s.grab("system_view_census")
        # W4: frames have run -> projected positions at a bare BREAK
        s.plain_break_dump("W4_projected")
        # W5: blit-arm witness (kind filter in the bank), short window.
        # Same S5f law as W3: pulse input or the blit arm never runs.
        recs5 = bank_window("W5_blit", ["sg_blit"], 45, 6,
                            pulse=w3_pulse,
                            keep=lambda r: (r.get("item") or {}).get(
                                "kind") == 2)
        kinds = [r.get("item", {}).get("kind") for r in recs5
                 if r.get("item")]
        summary["blit_kinds"] = kinds
        # W6: click the projected pixel of a kind-2 item, then read the
        # selection state (win+0xb3/+0xb7) at a bare BREAK
        click_pt = None
        for r in list(reversed(s.events)):
            blk = r.get("break") or r.get("census") or r.get("paint")
            items = blk.get("items") if blk else None
            if items:
                k2 = [it for it in items if it["kind"] == 2
                      and 0 < it["x"] < 640 and 0 < it["y"] < 480]
                if k2:
                    click_pt = (k2[0]["x"], k2[0]["y"])
                    break
        if click_pt:
            s.log(f"W6 clicking ship object at {click_pt}")
            s.send(["click", str(click_pt[0]), str(click_pt[1])])
            time.sleep(2.0)
            r6 = s.plain_break_dump("W6_after_click")
            summary["click_pt"] = click_pt
            if r6 and r6.get("break"):
                summary["after_click_b3"] = hx(r6["break"]["win_b3"])
                summary["after_click_b7"] = hx(r6["break"]["win_b7"])
        s.grab("final")
        stops = s.events
        cens = [r for r in stops if r.get("census") or r.get("paint")]
        blits = [r for r in stops if r.get("item")]
        s.log(f"RESULT stops={len(stops)} census={len(cens)} "
              f"blit={len(blits)} blit_kinds={kinds}")
        rc = 0 if cens else 1
        s.log(f"tP9SHIPGONE rc={rc}")
        return rc
    finally:
        try:
            s.req("EXEC BPDEL *", 5.0)
        except Exception:
            pass
        with open(op.join(s.out, "sg_summary.json"), "w") as fh:
            json.dump(summary, fh, indent=1)
        try:
            os.kill(s.child.pid, signal.SIGKILL)
            s.log(f"[teardown] SIGKILL dosbox pid={s.child.pid}")
        except Exception:
            pass
        time.sleep(1.0)
        if getattr(s, "xv", None):
            try:
                os.kill(s.xv.pid, signal.SIGKILL)
                s.log(f"[teardown] SIGKILL Xvfb pid={s.xv.pid}")
            except Exception:
                pass


if __name__ == "__main__":
    sys.exit(main())
