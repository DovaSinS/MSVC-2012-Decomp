#!/usr/bin/env python3
"""Build the progress page from the markers in src/ and the history in git.

  python3 tools/site/build.py --out _site [--pulls PULLS.json]

PULLS.json is `gh pr list --state merged --json number,author,mergeCommit`; each merged pull request's author is
credited with the functions it added, from main before it to its merge commit (base_of: also "Rebase and merge"). The page holds counts and Microsoft's public function names, no code.
"""
import argparse, collections, csv, html, io, json, os, re, subprocess, sys, tarfile

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "lib"))
import markers, target
from target import ROOT

CSS = """
:root{color-scheme:light;--page:#f7f7f6;--card:#fff;--ink:#191919;--soft:#666;--line:#e3e3e1;--rest:#ececea;--exact:#257de0;--forced:#0e9c8a;--layout:#f47230}
@media(prefers-color-scheme:dark){:root{color-scheme:dark;--page:#111;--card:#191919;--ink:#efefef;--soft:#9c9c9c;--line:#333;--rest:#2c2c2c;--exact:#338ced;--forced:#14a391;--layout:#e76624}}
*{box-sizing:border-box}body{margin:0;background:var(--page);color:var(--ink);font:15px/1.5 system-ui,sans-serif}
main{max-width:980px;margin:0 auto;padding:32px 16px 64px}h1{font-size:26px;margin:0 0 4px}h2{font-size:18px;margin:32px 0 8px}
p{max-width:70ch;margin:8px 0}.soft{color:var(--soft)}.card{background:var(--card);border:1px solid var(--line);border-radius:8px;padding:16px;overflow-x:auto}
.tiles{display:grid;grid-template-columns:repeat(auto-fit,minmax(200px,1fr));gap:12px;margin:20px 0}.tiles b{display:block;font-size:28px;font-weight:600}
table{border-collapse:collapse;width:100%}th,td{padding:5px 10px 5px 0;text-align:left;border-bottom:1px solid var(--line)}th{color:var(--soft);font-weight:500;font-size:13px}
td.n,th.n{text-align:right;font-variant-numeric:tabular-nums}td.bar{width:34%;min-width:140px}
.track{display:flex;gap:2px;height:10px;background:var(--rest);border-radius:4px;overflow:hidden}.track i{display:block;height:100%;min-width:2px}
.e{background:var(--exact)}.f{background:var(--forced)}.l{background:var(--layout)}.key{display:flex;gap:16px;flex-wrap:wrap;font-size:13px;color:var(--soft);margin:4px 0 10px}.key span[style]::before{content:"";display:inline-block;width:10px;height:10px;border-radius:2px;margin-right:6px;background:var(--c)}
svg text{fill:var(--soft);font-size:12px}a{color:inherit}.links{margin:12px 0 0;font-size:14px}.links a{color:var(--exact)}details summary{cursor:pointer;margin:8px 0}
"""
DONE = ("exact", "forced")     # what counts (docs/acceptance.md)
KEY = ('<div class="key"><span style="--c:var(--exact)">byte-exact</span><span style="--c:var(--forced)">byte-exact with the '
       'profile\'s choices forced</span><span style="--c:var(--layout)">exact but for block placement: not proven, not counted</span><span style="--c:var(--rest)">not yet</span><span>bars are by bytes</span></div>')


def git(*a, raw=False):
    r = subprocess.run(["git", "-C", ROOT, *a], capture_output=True)
    return r.stdout if raw else r.stdout.decode("utf-8", "replace")


def states(commit, cache={}):
    """{va: state} of src/ at a commit."""
    tree = git("rev-parse", "-q", "--verify", commit + ":src").strip()
    if not tree:
        return {}
    if tree not in cache:
        out = {}
        with tarfile.open(fileobj=io.BytesIO(git("archive", commit, "src", raw=True))) as t:
            for m in t:
                if m.isfile() and m.name.endswith(markers.SOURCES):
                    for va, s, _n in markers.parse(t.extractfile(m).read().decode("utf-8", "replace"))[0]:
                        out[va] = s
        cache[tree] = out
    return cache[tree]


def track(e, p, l, total):
    """One bar, each part as wide as the bytes of the functions in it (e, p, l and total are byte counts)."""
    if not total:
        return ""
    part = lambda n, c: '<i class="%s" style="width:%.3f%%"></i>' % (c, 100 * n / total) if n else ""
    return '<div class="track" title="bytes: %s byte-exact, %s with the profile&#39;s choices forced, %s unproven, of %s">%s%s%s</div>' % (
        f"{e:,}", f"{p:,}", f"{l:,}", f"{total:,}", part(e, "e"), part(p, "f"), part(l, "l"))


def table(rows, first):
    out = '<table><tr><th>%s</th><th class="n">functions</th><th class="n">exact</th><th class="n">forced</th><th class="n">layout, unproven</th><th></th><th class="n">bytes done</th></tr>' % first
    for name, fs, done in rows:
        e, p, l = (sum(1 for f in fs if done.get(f.va) == s) for s in ("exact", "forced", "layout"))
        b, t = sum(f.total for f in fs if done.get(f.va) in DONE), sum(f.total for f in fs)
        eb, pb, lb = (sum(f.total for f in fs if done.get(f.va) == s) for s in ("exact", "forced", "layout"))
        out += '<tr><td>%s</td><td class="n">%d</td><td class="n">%d</td><td class="n">%d</td><td class="n">%d</td><td class="bar">%s</td><td class="n">%.2f%%</td></tr>' % (
            html.escape(name), len(fs), e, p, l, track(eb, pb, lb, t), 100 * b / t if t else 0)
    return out + "</table>"


def chart(points):
    """Functions done over time: two lines that end in their own labels, a tooltip on every day."""
    if len(points) < 2:
        return '<p class="soft">The chart starts with the second day of work.</p>'
    W, H, L, R, T, B = 900, 220, 44, 130, 12, 24
    top = max(e + l for _d, e, l in points) or 1
    x = lambda i: L + (W - L - R) * i / (len(points) - 1)
    y = lambda v: T + (H - T - B) * (1 - v / top)
    s = '<svg viewBox="0 0 %d %d" width="100%%" role="img" aria-label="Functions done over time">' % (W, H)
    for v in sorted({0, top // 2, top}):
        s += '<line x1="%d" x2="%d" y1="%.1f" y2="%.1f" stroke="var(--line)"/><text x="%d" y="%.1f" text-anchor="end">%d</text>' % (L, W - R, y(v), y(v), L - 6, y(v) + 4, v)
    lines = (("with unproven", "var(--layout)", lambda p: p[1] + p[2]), ("done", "var(--exact)", lambda p: p[1]))
    # end labels: "with unproven" is never below "done", so keep it at least a text line above (both 748 drew on top)
    hi, lo = (y(f(points[-1])) + 4 for _n, _c, f in lines)
    gap = 15
    if lo - hi < gap:
        mid = (hi + lo) / 2
        hi, lo = mid - gap / 2, mid + gap / 2
        if hi < T + 4:
            hi, lo = T + 4, T + 4 + gap
        if lo > H - B + 4:
            hi, lo = H - B + 4 - gap, H - B + 4
    for (name, color, f), ly in zip(lines, (hi, lo)):
        s += '<polyline fill="none" stroke="%s" stroke-width="2" points="%s"/>' % (color, " ".join("%.1f,%.1f" % (x(i), y(f(p))) for i, p in enumerate(points)))
        s += '<text x="%.1f" y="%.1f">%s %d</text>' % (W - R + 8, ly, name, f(points[-1]))
    w = (W - L - R) / (len(points) - 1)
    for i, (d, e, l) in enumerate(points):
        s += '<rect x="%.1f" y="%d" width="%.1f" height="%d" fill="transparent"><title>%s: %d done, %d layout (unproven)</title></rect>' % (x(i) - w / 2, T, w, H - T - B, d, e, l)
    for i, a in ((0, "start"), (len(points) - 1, "end")):
        s += '<text x="%.1f" y="%d" text-anchor="%s">%s</text>' % (x(i), H - 6, a, points[i][0])
    return s + "</svg>"


def repo_url():
    """The repository's web address: GITHUB_REPOSITORY in Actions, else the origin remote."""
    if os.environ.get("GITHUB_REPOSITORY"):
        return "https://github.com/" + os.environ["GITHUB_REPOSITORY"]
    u = git("remote", "get-url", "origin").strip()
    m = re.match(r"(?:git@github\.com:|https://github\.com/)(.+?)(?:\.git)?$", u)
    return "https://github.com/" + m.group(1) if m else "https://github.com/NoahBPeterson/MSVC-2012-Decomp"


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--out", default="_site")
    ap.add_argument("--pulls")
    a = ap.parse_args()
    global REPO
    REPO = repo_url()
    marks, problems = markers.read()
    if problems:
        sys.exit("\n".join(problems))
    done = {va: m[0] for va, m in marks.items() if m[0] != "open"}
    every = [f for f in target.functions() if f.names and ":" not in f.object]
    own, lib = [f for f in every if not f.library], [f for f in every if f.library]
    by_obj = collections.defaultdict(list)
    for f in own:
        by_obj[f.object].append(f)
    with open(os.path.join(ROOT, "data", "priority.csv"), newline="") as f:
        groups = [(r["group"], [g for o in r["objects"].split() for g in by_obj.get(o + ".obj", [])], done) for r in csv.DictReader(f)]
    va_of = {f.va: f for f in own}
    with open(os.path.join(ROOT, "data", "first.csv"), newline="") as f:
        lead = collections.OrderedDict()
        for r in csv.DictReader(f):
            lead.setdefault(r["group"], []).append(va_of[int(r["va"], 16)])
    lead = [(g, fs, done) for g, fs in lead.items()]
    days = {}
    for l in git("log", "--first-parent", "--format=%H %cs", "HEAD").splitlines():
        c, d = l.split()
        days.setdefault(d, c)                                # newest first: the day's last commit
    points = []
    for d in sorted(days):
        s = collections.Counter(states(days[d]).values())
        points.append((d, s["exact"] + s["forced"], s["layout"]))
    def base_of(c, merges):
        """main before the pull request merged as c. A merge commit: its first parent. "Rebase and merge" leaves no
        merge commit (c is the last rebased commit): walk back over the commits with c's author, stopping at another
        pull request's merge commit or a merge, so the whole pull request is counted, not only its last commit.
        A squash merge is one commit, so the walk stops at once."""
        if len(git("rev-list", "--parents", "-n", "1", c).split()) > 2:
            return c + "^1"
        who = git("log", "-1", "--format=%ae", c).strip()
        k = 1
        for line in git("log", "--first-parent", "--format=%H %P|%ae", c + "~1").splitlines():
            ids, email = line.rsplit("|", 1)
            ids = ids.split()
            if email != who or ids[0] in merges or len(ids) > 2:
                break
            k += 1
        return "%s~%d" % (c, k)

    pulls = json.load(open(a.pulls)) if a.pulls else []
    merges = {(p.get("mergeCommit") or {}).get("oid", "") for p in pulls}
    credit, credit_bytes = collections.Counter(), collections.Counter()
    size = {f.va: f.total for f in every}
    for p in pulls:
        c = (p.get("mergeCommit") or {}).get("oid", "")
        if re.fullmatch(r"[0-9a-f]{40}", c) and git("cat-file", "-t", c).strip() == "commit":
            now, was = states(c), states(base_of(c, merges))
            who = (p.get("author") or {}).get("login") or "unknown"
            new = [va for va, s in now.items() if s in DONE and was.get(va) not in DONE]
            credit[who] += len(new)
            credit_bytes[who] += sum(size.get(va, 0) for va in new)
    e, p, l = (sum(1 for f in own if done.get(f.va) == s) for s in ("exact", "forced", "layout"))
    total, bytes_all = len(own), sum(f.total for f in own)
    bytes_done = sum(f.total for f in own if done.get(f.va) in DONE)
    le = sum(1 for f in lib if done.get(f.va) in DONE)
    kinds = [("never run while profiled", [f for f in own if not f.trained], done),
             ("run, in one piece", [f for f in own if f.trained and not f.cold], done),
             ("run, rare blocks moved away", [f for f in own if f.cold], done)]
    page = ['<!doctype html><html lang="en"><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1">'
            "<title>Visual C++ 2012 back end: decompilation progress</title><style>%s</style><main>" % CSS,
            "<h1>Visual C++ 2012 back end</h1><p class=\"soft\">c2.dll 17.00.61030, the part of the compiler that turns a "
            "program into x64 code, rebuilt function by function from source that compiles to the same machine code.</p>"
            '<p class="links"><a href="{r}">Source on GitHub</a> · <a href="{r}#start">How to help</a> · '
            '<a href="{r}/blob/main/AGENTS.md">Guide for contributors</a> · <a href="{r}/pulls">Work in progress</a> · '
            '<a href="https://github.com/NoahBPeterson/c2scope">c2force (forcing the compiler)</a></p>'.format(r=html.escape(REPO)),
            '<div class="tiles"><div class="card"><b>%d</b>of %s functions done: %d byte-exact, %d with the profile\'s choices forced</div><div class="card"><b>%d</b>more wait for proof of their block placement</div>'
            '<div class="card"><b>%.2f%%</b>of %s bytes</div><div class="card"><b>%d</b>of %s library templates, counted apart</div></div>'
            % (e + p, f"{total:,}", e, p, l, 100 * bytes_done / bytes_all, f"{bytes_all:,}", le, f"{len(lib):,}"),
            "<h2>Over time</h2><div class=\"card\">%s<p class=\"soft\">Library templates are included here.</p></div>" % chart(points),
            "<h2>First: register coloring and the other decisions</h2><div class=\"card\">%s%s</div>" % (KEY, table(lead, "group")),
            "<h2>The code that decides what compiled code looks like</h2><div class=\"card\">%s%s</div>" % (KEY, table(groups, "group")),
            "<h2>By what the profile did</h2><p class=\"soft\">The original was built with a recorded profile that we do not have. "
            "Functions it never ran can match byte for byte; for the others the profile placed the blocks, and such a function counts once it is byte-exact with the profile's choices (block order, registers and the like) forced inside the compiler.</p>"
            "<div class=\"card\">%s%s</div>" % (KEY, table(kinds, "kind"))]
    if credit:
        page.append("<h2>Contributors</h2><div class=\"card\"><table><tr><th>name</th><th class=\"n\">functions</th>"
                    "<th class=\"n\">bytes</th></tr>%s</table></div>" % "".join(
            "<tr><td>%s</td><td class=\"n\">%d</td><td class=\"n\">{:,}</td></tr>".format(credit_bytes[n]) % (html.escape(n), k)
            for n, k in sorted(credit.items(), key=lambda kv: (-credit_bytes[kv[0]], -kv[1])) if k))
    rows = sorted(((o, fs, done) for o, fs in by_obj.items()), key=lambda r: (-sum(1 for f in r[1] if done.get(f.va) in DONE), -len(r[1])))
    page.append("<h2>Object files</h2><details><summary>All %d</summary><div class=\"card\">%s</div></details></main></html>" % (len(rows), table(rows, "object file")))
    os.makedirs(a.out, exist_ok=True)
    with open(os.path.join(a.out, "index.html"), "w", encoding="utf-8") as f:
        f.write("\n".join(page))
    with open(os.path.join(a.out, "progress.json"), "w") as f:
        json.dump({"functions": total, "exact": e, "forced": p, "layout": l, "bytes": bytes_all, "bytes_done": bytes_done,
                   "library_functions": len(lib), "library_done": le}, f, indent=1)
    print("%s/index.html: %d of %d functions, %d of %d library templates" % (a.out, e + p, total, le, len(lib)))


if __name__ == "__main__":
    main()
