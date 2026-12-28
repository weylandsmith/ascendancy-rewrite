#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tP19d: decode the 35 race-face family records with the PORT'S OWN decoder
(rewrite/src/formats/shp.cpp, the shp.md canonical walk) instead of the python
t425b walk, and compare against the LIVE pixel census.

WHY: the python walk in scripts/t425b_face_census.py decodes record 20 as 16x16
{idx16:191, idx19:65} while ShapeLibrary::decode decodes it as 17x17
{idx16:191, idx19:98}. The live strip measurement (tP18 F2/F4/F5,
work/r1/tP18RACECTRL2/BASE_park0.png) counts 191 dark + 98 bright = 289 px in
the 17x17 slot rect PLUS a 72-px idx103 ring in the 19x19 band at +/-1 — which
is the ShapeLibrary reading of the +2 member (19x19 = 191+98+72), not the
python reading. This script settles which decode matches the pixels the vendor
blits, per family and per member.
"""
import os
import subprocess
import sys

ROOT = "/home/hrethric/projects/ascendancy"
CPP = r'''
#include "formats/shp.h"
#include <cstdio>
#include <vector>
int main(){
  ascend::formats::ShapeLibrary lib; std::string err;
  if(!lib.load("/home/hrethric/projects/ascendancy/extracted/ascend01/data/1starmap.shp",&err)){printf("load fail %s\n",err.c_str());return 1;}
  printf("count=%d\n", lib.count());
  for(int fam=0; fam<7; fam++){
    for(int off=0; off<5; off++){
      int rec = 20 + 5*fam + off;
      const auto&r = lib.record(rec);
      std::vector<uint8_t> px; bool sw=false;
      bool ok = lib.decode(rec, px, &sw);
      std::vector<int> h(256,0); for(uint8_t b:px) h[b]++;
      // inner 17x17 centred in a w x h record (the ring, if any, is the border)
      std::vector<int> hin(256,0);
      if (r.width >= 17 && r.height >= 17) {
        int x0=(int)r.width-17, y0=(int)r.height-17;
        for (int y=y0/2; y<y0/2+17; y++) for (int x=x0/2; x<x0/2+17; x++)
          hin[px[y*r.width+x]]++;
      }
      printf("F%d +%-2d rec%-3d %2ux%-2u L=%d T=%d ok=%d sw=%d "
             "h0=%-4d h6=%-4d h_dark=%-4d h_bright=%-4d h103=%-4d | inner17 "
             "h0=%-4d h_dark=%-4d h_bright=%-4d h103=%-4d\n",
             fam, off, rec, r.width, r.height, r.left, r.top, (int)ok, (int)sw,
             h[0], h[6], h[16+4*fam], h[19+4*fam], h[103],
             hin[0], hin[16+4*fam], hin[19+4*fam], hin[103]);
    }
  }
  return 0;
}
'''
path = "/tmp/probe_family.cpp"
open(path, "w").write(CPP)
b = subprocess.run(["g++", "-std=c++17", "-I", f"{ROOT}/rewrite/src", path,
                    f"{ROOT}/rewrite/src/formats/shp.cpp", "-o", "/tmp/probe_family"],
                   capture_output=True, text=True)
if b.returncode:
    print("BUILD FAIL", b.stderr[:2000]); sys.exit(1)
print(subprocess.run(["/tmp/probe_family"], capture_output=True, text=True).stdout)
