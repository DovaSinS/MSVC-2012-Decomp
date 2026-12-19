#!/usr/bin/env python3
"""The bookkeeping files in each directory of src/, as spore-decomp keeps them, written from the `// @` markers.

  python3 tools/manifests.py            write them
  python3 tools/manifests.py --check    exit 1 when one is missing or out of date (tools/ci/gate.py runs this)

Every function with a marker is in exactly one file of its directory:

  manifest.txt       byte-exact                       <source> <symbol> <va> [cl options of the file]
  forced.txt         byte-exact with the profile's    <source> <symbol> <va> <forced lines>
                     choices forced (docs/acceptance.md)
  nonmatching.txt    a whole body, not byte-exact     <va> <state> <note>   (state: layout, or open)
  partial.txt        a body that is not the whole     <va> - <note>         (open, with a note that says so)
                     function yet

The markers stay what counts: these files are made from them and never edited by hand, so the two cannot disagree.
"""
import os, re, sys

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "lib"))
import build, markers, target
from target import ROOT

PARTIAL = re.compile(r"^\s*(partial|stub|incomplete|placeholder|unfinished)\b", re.I)   # AGENTS.md: `partial:`
HEAD = {
    "manifest.txt": "# byte-exact: source  symbol  va  [cl options]   (written by tools/manifests.py from the // @ markers)",
    "forced.txt": "# byte-exact with these lines forced (docs/acceptance.md): source  symbol  va  lines   (tools/manifests.py)",
    "nonmatching.txt": "# whole bodies, not byte-exact: va  state  note   (tools/manifests.py)",
    "partial.txt": "# bodies that are not the whole function yet: va  -  note   (tools/manifests.py)",
}


def wanted():
    """{path of a bookkeeping file: its text}, for every directory of src/ with a marker."""
    marks, _bad = markers.read()
    names = {f.va: f.name for f in target.functions()}
    rows = {}
    opts = {}
    for va, (state, note, path) in sorted(marks.items()):
        if path not in opts:
            ltcg, o = build.settings(open(os.path.join(ROOT, path), encoding="utf-8", errors="replace").read())
            opts[path] = " ".join((["ltcg"] if ltcg else []) + o)
        d = os.path.dirname(path)
        rel = path[len("src/"):] if path.startswith("src/") else path
        sym = names.get(va, "?")
        note = " ".join(note.split())
        if state == "exact":
            kind, row = "manifest.txt", "%s  %s  %08x%s" % (rel, sym, va, "  " + opts[path] if opts[path] else "")
        elif state == "forced":
            kind, row = "forced.txt", "%s  %s  %08x  %s" % (rel, sym, va, note)
        elif state == "open" and PARTIAL.match(markers.without_percent(note)):
            kind, row = "partial.txt", "%08x  -  %s" % (va, note)
        else:
            kind, row = "nonmatching.txt", "%08x  %s  %s" % (va, state, note or "-")
        rows.setdefault(d + "/" + kind, []).append(row)          # project paths: `/` on Windows too
    return {p: HEAD[os.path.basename(p)] + "\n" + "\n".join(r) + "\n" for p, r in rows.items()}


def existing():
    out = []
    for d, _s, fs in os.walk(os.path.join(ROOT, "src")):
        out += [os.path.relpath(os.path.join(d, f), ROOT).replace(os.sep, "/") for f in fs if f in HEAD]
    return out


def main():
    want = wanted()
    stale = [p for p in existing() if p not in want]
    wrong = [p for p, t in want.items() if not os.path.exists(os.path.join(ROOT, p))
             or open(os.path.join(ROOT, p), encoding="utf-8").read() != t]
    if "--check" in sys.argv:
        for p in sorted(stale + wrong):
            print("%s: out of date with the markers: run python3 tools/manifests.py" % p)
        return 1 if stale or wrong else 0
    for p in stale:
        os.remove(os.path.join(ROOT, p))
    for p in wrong:
        with open(os.path.join(ROOT, p), "w", encoding="utf-8", newline="\n") as f:
            f.write(want[p])
    print("%d files written, %d removed, %d unchanged" % (len(wrong), len(stale), len(want) - len(wrong)))
    return 0


if __name__ == "__main__":
    sys.exit(main())
