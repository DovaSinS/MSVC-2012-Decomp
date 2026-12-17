#!/usr/bin/env python3
"""claims.txt: the functions open pull requests work on. `claims.py PULLS.json OUT` with the output of
`gh pr list --state open --json number,title,body`. An address in the title, or on a `claim:` line of the body, counts."""
import json, os, re, sys

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "lib"))
import target

known = {f.va for f in target.functions()}
out = {}
for pr in sorted(json.load(open(sys.argv[1])), key=lambda p: p["number"]):
    text = pr["title"] + "\n" + "\n".join(l for l in (pr["body"] or "").splitlines() if re.match(r"\s*claims?:", l, re.I))
    for m in re.finditer(r"\b0x([0-9a-fA-F]{8})\b", text):
        va = int(m.group(1), 16)
        if va in known:
            out.setdefault(va, pr["number"])                # the older pull request keeps it
with open(sys.argv[2], "w") as f:
    f.write("# function, pull request\n" + "".join("0x%08x %d\n" % x for x in sorted(out.items())))
print("%d functions claimed" % len(out))
