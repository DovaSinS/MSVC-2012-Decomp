#!/usr/bin/env python3
"""The forced markers a pull request adds or changes: forced_claims.py BASE.json (main's markers, gate.py --list).
One address per line; with --all every forced marker of the tree. The check proves them with c2scope's
tools/prove_layout.py (docs/acceptance.md)."""
import json, os, sys

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "lib"))
import markers


def claims(base=None):
    marks = markers.read()[0]
    full = {int(k, 16): v for k, v in json.load(open(base)).items()} if base else {}
    return [va for va, m in sorted(marks.items()) if m[0] == "forced" and (base is None or full.get(va) != "forced " + m[1])]


if __name__ == "__main__":
    for va in claims(None if sys.argv[1] == "--all" else sys.argv[1]):
        print("0x%08x" % va)
