"""The markers in src/: one comment line per function says where it lives in c2.dll and how far it is.

  // @ 0x101d6c70 exact                       byte for byte the original
  // @ 0x10160c40 layout                      the same up to where the blocks stand (docs/acceptance.md)
  // @ 0x1004cd00 forced 0,3,1,4,2            byte-exact once c2 is made to place the blocks in this order
  // @ 0x100421e0 open regalloc: two values swapped in the second loop

A file may start with `// build: ...` lines that choose how it is compiled (tools/lib/build.py).
"""
import os, re

from target import ROOT

LINE = re.compile(r"^\s*//\s*@\s*0x([0-9a-fA-F]{8})\s+(exact|forced|layout|open)\b[ \t]*(.*?)\s*$", re.M)
ANY = re.compile(r"^\s*//\s*@\s*(.*)$", re.M)
ORDER = re.compile(r"0(,\d+)*(/\d+(,\d+)*)?")          # a forced marker's block order; after a slash, the cold blocks
SOURCES = (".cpp", ".c")


def source_files(root=ROOT):
    out = []
    for d, _s, fs in os.walk(os.path.join(root, "src")):
        out += [os.path.relpath(os.path.join(d, f), root).replace(os.sep, "/") for f in fs if f.endswith(SOURCES)]
    return sorted(out)


def parse(text):
    """[(va, state, note)] of one file, and the marker lines that make no sense."""
    good = [(int(m.group(1), 16), m.group(2), m.group(3)) for m in LINE.finditer(text)]
    bad = [m.group(0).strip() for m in ANY.finditer(text) if not LINE.match(m.group(0))]
    bad += ["// @ 0x%08x forced: give the block order, as tools/prove_layout.py of c2scope writes it" % va
            for va, state, note in good if state == "forced" and not ORDER.fullmatch(note)]
    return good, bad


def read(root=ROOT):
    """{va: (state, note, file)} for the whole tree, and a list of problems."""
    out, problems = {}, []
    for p in source_files(root):
        good, bad = parse(open(os.path.join(root, p), encoding="utf-8", errors="replace").read())
        problems += ["%s: cannot read this marker: %s" % (p, b) for b in bad]
        for va, state, note in good:
            if va in out:
                problems.append("%s: 0x%08x is already in %s" % (p, va, out[va][2]))
            else:
                out[va] = (state, note, p)
    return out, problems


def set_state(path, va, state, note=""):
    s = open(path, encoding="utf-8").read()
    new = re.sub(r"(?mi)^(\s*//\s*@\s*)0x%08x\s+(?:exact|forced|layout|open)\b.*$" % va,
                 lambda m: "%s0x%08x %s%s" % (m.group(1), va, state, " " + note if note else ""), s)
    if new != s:
        open(path, "w", encoding="utf-8", newline="").write(new)
