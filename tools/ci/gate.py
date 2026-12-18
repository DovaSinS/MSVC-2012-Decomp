#!/usr/bin/env python3
"""Build every file in src/ and check every marker that claims a match.

  python3 tools/ci/gate.py                       everything in the tree
  python3 tools/ci/gate.py --base FILE           also against main's markers (written with --list on main):
                                                 nothing matched may be lost, and something has to be gained
  python3 tools/ci/gate.py --list FILE           only write the markers of this tree

Passes when every `exact` and `layout` marker is true, no function that had a match on main has fallen back, and at least
one function is new or has moved up (layout, forced, exact). A `forced` marker says that the function is byte-exact with
the block order it gives forced inside c2 (and any other lines it names). This program has no patched c2: it checks that
the function is `layout` (with other lines: that it builds), and
fails on every new or changed claim unless --forced-proven says they were proven: the pull-request workflow runs c2scope's
tools/prove_layout.py on them first (docs/acceptance.md). A change that only touches comments (notes on open
functions) needs no new match. --notes-only says that the caller has seen that; --cleanup that a maintainer allowed it.
"""
import argparse, json, os, sys
from concurrent.futures import ThreadPoolExecutor

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path[:0] = [os.path.join(HERE, "..", "lib"), os.path.join(HERE, "..")]
import build, check, markers, target

ORDER = {"open": 0, "layout": 1, "forced": 2, "exact": 3}


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--base")
    ap.add_argument("--list")
    ap.add_argument("--jobs", type=int, default=4)
    ap.add_argument("--notes-only", action="store_true")
    ap.add_argument("--cleanup", action="store_true")
    ap.add_argument("--forced-proven", action="store_true",
                    help="a maintainer ran prove_layout.py on the new forced claims (label forced-proven)")
    ap.add_argument("--summary", help="append a table in Markdown to this file")
    a = ap.parse_args()
    marks, bad = markers.read()
    import manifests                     # the bookkeeping files of src/ follow the markers (tools/manifests.py)
    if not a.list:
        want = manifests.wanted()
        # a better match beside an older attempt leaves that directory's lists for tools/supersede.py to write after
        # the merge (the pull request cannot know them when the attempt merged after it was opened)
        moved = {os.path.dirname(p) for va, (_s, p) in markers.SUPERSEDED.items()} | {
            os.path.dirname(marks[va][2]) for va in markers.SUPERSEDED}
        bad += ["%s: out of date with the markers: run python3 tools/manifests.py" % p for p in sorted(
            [p for p in manifests.existing() if p not in want] +
            [p for p, t in want.items() if not os.path.exists(os.path.join(target.ROOT, p))
             or open(os.path.join(target.ROOT, p), encoding="utf-8").read() != t]) if os.path.dirname(p) not in moved]
    if a.list:
        with open(a.list, "w") as f:
            json.dump({"%08x" % va: m[0] + (" " + m[1] if m[0] == "forced" else "") for va, m in marks.items()}, f)
        return 0
    image = target.Image()
    files = sorted({m[2] for m in marks.values()})

    def compile_one(p):
        try:
            return p, build.build(p), None
        except build.BuildError as e:
            return p, None, str(e)
    with ThreadPoolExecutor(a.jobs) as ex:
        built = {p: (o, e) for p, o, e in ex.map(compile_one, files)}
    true = {}
    for p, (o, e) in built.items():
        if e:
            bad.append("%s does not build:\n%s" % (p, e))
    for va, (state, _note, p) in sorted(marks.items()):
        f = image.by_va.get(va)
        if not f or ":" in f.object:
            bad.append("%s: 0x%08x is not a function of this project" % (p, va))
            continue
        o = built[p][0]
        if not o:
            continue
        code = check.pick(image, o, f)
        if not code:
            bad.append("%s: nothing in the build is 0x%08x %s" % (p, va, f.name))
            continue
        verdict, why = check.judge(image, f, code)
        extra = state == "forced" and (markers.forced_parts(_note) or ("", []))[1]
        # a forced marker with lines besides the block order: no layout check can see it, a maintainer proves it
        true[va] = ("forced" if (verdict, state) == ("layout", "forced") or (extra and verdict == "differs") else
                    "open" if verdict == "differs" else verdict)
        if ORDER[true[va]] < ORDER[state]:
            bad.append("%s: 0x%08x %s is marked %s but is not:\n    %s" % (p, va, check.short(f.name), state, "\n    ".join(why[:3])))
        elif ORDER[true[va]] > ORDER[state]:
            print("%s: 0x%08x %s is %s, its marker says %s: run tools/check.py --record" % (p, va, check.short(f.name), true[va], state))
    new = better = claims = []
    if a.base:
        full = {int(k, 16): v for k, v in json.load(open(a.base)).items()}
        base = {va: v.split()[0] for va, v in full.items()}
        for va, (worse, path) in sorted(markers.SUPERSEDED.items()):     # a second marker must be a step up from main
            if ORDER[marks[va][0]] <= ORDER[base.get(va, "open")]:
                bad.append("%s: 0x%08x is already %s on main in %s; a second marker has to be better (delete one)"
                           % (path, va, base.get(va, "open"), marks[va][2]))
            else:
                print("0x%08x: %s in %s replaces %s in %s; tools/supersede.py removes the old one after the merge"
                      % (va, marks[va][0], marks[va][2], worse, path))
        claims = [va for va, m in sorted(marks.items()) if m[0] == "forced" and full.get(va) != "forced " + m[1]]
        for va, was in sorted(base.items()):
            now = marks.get(va, ("open",))[0]
            if ORDER[now] < ORDER[was]:
                bad.append("0x%08x was %s on main and is %s here" % (va, was, now if va in marks else "gone"))
        new = [va for va, m in marks.items() if ORDER[m[0]] and not ORDER[base.get(va, "open")] and ORDER[true.get(va, "open")] >= ORDER[m[0]]]
        better = [va for va, m in marks.items() if m[0] == true.get(va) and ORDER[base.get(va, "open")] and ORDER[m[0]] > ORDER[base[va]]]
        if claims and not a.forced_proven:
            bad.append("new or changed forced markers, not proven: %s. The pull-request check proves them with c2scope's "
                       "tools/prove_layout.py (or a maintainer does, with the label forced-proven)" % " ".join("0x%08x" % va for va in claims))
        if not (new or better or a.notes_only or a.cleanup):
            bad.append("no function is new here: a pull request needs at least one new match, or has to change only comments")
    n = lambda s: sum(1 for m in marks.values() if m[0] == s)
    print("%d exact, %d forced, %d layout, %d open; new here: %d, moved up: %d" % (
        n("exact"), n("forced"), n("layout"), n("open"), len(new), len(better)))
    if claims:
        print(("proven by a maintainer (forced-proven): " if a.forced_proven else "not checked here, for a maintainer: prove_layout.py ")
              + " ".join("0x%08x" % va for va in claims))
    if a.summary:
        with open(a.summary, "a") as s:
            s.write("## %s\n\n" % ("Not yet" if bad else "Passed"))
            for va in sorted(new + better):
                f = image.by_va[va]
                s.write("- `0x%08x` `%s`: %s, %d bytes\n" % (va, check.short(f.name), marks[va][0], f.total))
            if claims:
                s.write("\n**Forced block orders, not checked here.** A maintainer runs c2scope's `tools/prove_layout.py %s`\n"
                        % " ".join("0x%08x" % va for va in claims))
            for b in bad:
                s.write("\n```\n%s\n```\n" % b.replace("```", "'''")[:2000])
    for b in bad:
        print("FAIL " + b)
    print("FAILED" if bad else "PASSED")
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main())
