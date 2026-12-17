# Contributing

For people and for AI agents. The work is: pick a function of `c2.dll`, write C++ that compiles to the same code, show
that it does, open a pull request.

## Once

See *Start* in [`README.md`](README.md). `python3 tools/setup.py --check` says whether everything is in place.

## The loop

1. **Pick.** `python3 tools/task.py` lists functions, first the code that decides what compiled code looks like
   (register allocation, scheduling, global optimisation, lowering, peepholes), then by size. `--easy` shows only
   functions that can come out byte-exact without the profile. `--open` shows ones somebody started, with a note on what
   still differs.
2. **Read.** `python3 tools/task.py <address or name>` prints the object file, the disassembly with the names of what it
   calls, and whether the 2005 or 2008 compiler had a function of that name. Also read its neighbours in `src/` and the
   headers in `src/include/`.
3. **Claim.** Open a draft pull request early with a line `claim: 0x100c6910 0x100c8770` in its text. Those functions
   then disappear from everybody else's list. Put 10 to 50 functions into one pull request. A claim nobody has
   worked on for 7 days is free again.
4. **Write.** Files go to `src/<object file>/<topic>.cpp`. Above each function stands its marker:
   `// @ 0x100c6910 open`. Declare the function exactly as its public name says (`python3 tools/task.py` prints the
   mangled name; `work/vc11/bin/undname.exe` under wine reads it out). Free functions are `__fastcall` by default.
5. **Compare.** `python3 tools/check.py 0x100c6910`. `DIFFERS` is followed by the first difference and both listings,
   the original on the left. Look up the difference in [`docs/codegen.md`](docs/codegen.md). Experiments can stay
   outside `src/`: `--file work/scratch/a.cpp`. `--try` runs the other ways to compile.
6. **Record.** `--record` writes the result into the marker (`exact` or `layout`).
7. **Before the pull request is marked ready:** `python3 tools/ci/gate.py` must say `PASSED`.

**Stuck?** After six to eight honest tries, stop. Leave the function in `src/` as `open` with a note that starts with one
word for the cause: `regalloc:`, `schedule:`, `frame:`, `inline:`, `layout:`, `type:` or `other:`. A pull request that
only adds or improves notes is welcome. A pull request that changes code needs at least one new match.

## How names are checked

The comparison does not only look at bytes. Every address in your build has to mean what the address in the original
means:

* a function or global with a public name: use that name;
* anything without a public name: put its address into the name. `sub_1005ee40` is a function, `g_103f9978` a global,
  `tls_1073c` a thread-local variable at offset 0x1073c of the thread's block. Most of the compiler's state is
  thread-local: `mov eax, fs:[0x2c]`, then an offset. Write `extern __declspec(thread) int tls_1073c;`. When you know
  what it is, say so in a comment.
* strings and constants: write them, they are compared by contents.

A number where the original has an address fails, and so does an address where it has a number.

## How files are compiled

`cl 17.00.61030 /O1 /Oy- /Gy /Gr /GS- /MD /EHsc /arch:IA32`. A line `// build: ...` at the top of the file adds
options (`tools/lib/build.py` has the list). `// build: ltcg` compiles with `/GL` and links the file by itself with
`/LTCG`, as the original was: use it when the original passes an argument nobody reads, or leaves one out. A function
does better when its callees are in the same file.

## Rules

* **C or C++ only.** No `__asm`, `_emit`, `naked`, raw bytes, or hand-placed sections; no `goto`. The check looks after
  macros have been expanded.
* **Readable source.** Members, not offsets; names that say what a thing is when you know it, and `field_14` when you
  do not. An odd spelling that is needed for the bytes gets a comment that says so.
* **Never commit** anything from Microsoft (DLLs, symbol files, headers, disassembly listings), or anything that comes
  from leaked or confidential source code. If you have seen such source, do not work on the parts it covers. What you
  may use: the DLL itself, its public symbol file, public documentation, and published papers and talks.
* **No code or data from the programs you are matching** (games or anything else), and no names or addresses of theirs.
* **Layouts are shared.** Changing a struct in `src/include/` rebuilds everything that includes it; every function that
  matched has to match still.
* Only files under `src/` are taken from a pull request. Changes to `tools/`, `data/`, `docs/` or `.github/` go into
  one of their own, for a maintainer to read.
* Say in the pull request what wrote the code (a person, or which model).

## What the check does

`.github/workflows/match.yml` runs main's tools on the source files of the pull request: no forbidden constructs,
everything compiles, every `exact` and `layout` marker is true, nothing that matched is lost, and something is new. A `layout` function
can be merged but does not count as done until its block placement is proven (`docs/acceptance.md`). The code is compiled, never run. Run `tools/ci/gate.py` and you have seen the same result.
