"""Summarize an MSBuild log: error counts by code and one sample line per (file, code)."""
import re, sys
from collections import Counter

pat = re.compile(r"([^\\>]+\.(?:cpp|h|rc))\((\d+)(?:,\d+)?\): (?:fatal )?error (\w+): (.*?)(?: \[.*)?$")
seen, codes = {}, Counter()
for line in open(sys.argv[1], encoding="utf-8", errors="replace"):
    m = pat.search(line.strip())
    if m:
        f, ln, code, msg = m.groups()
        codes[code] += 1
        seen.setdefault((f, code), (ln, msg[:180], 0))
        l0, m0, n = seen[(f, code)]
        seen[(f, code)] = (l0, m0, n + 1)
    elif " error " in line and "LNK" in line:
        codes["LNK"] += 1
        print("  ", line.strip()[:220])
print(dict(codes.most_common()))
for (f, code), (ln, msg, n) in sorted(seen.items()):
    print(f"{f}({ln}) {code} x{n}: {msg}")
