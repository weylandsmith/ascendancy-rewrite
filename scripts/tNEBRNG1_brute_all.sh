#!/bin/bash
# tNEBRNG-1: brute-force a witness LCG seed for each of the 40 banked vendor
# nebula ring tables. Input: work/tNEBRNG1_jh.txt (one line per table:
# "j0 h0 j1 h1 ... j8 h8" = the azimuth jitter and height per record).
# Output: work/tNEBRNG1_seeds.txt, one "0xSEED | <input line>" per table.
cd /home/hrethric/projects/ascendancy || exit 1
out=work/tNEBRNG1_seeds.txt
: > "$out"
xargs -a work/tNEBRNG1_jh.txt -P 3 -I{} bash -c '
  line="{}"
  res=$(/tmp/seedbrute $line 2>/dev/null | head -1 | awk "{print \$2}")
  echo "$res | $line"
' >> "$out"
echo "DONE $(grep -c "^0x" "$out")/40 seeded" >> "$out"
