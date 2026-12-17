# Plan

## Why

A program built with a compiler can be matched function by function until what is left depends on choices the compiler
makes inside: which register, which order, which expression is kept. Guessing at those from outside gets slow. The
answers are in `c2.dll`. Readable source for the parts that decide says which change in a program's source moves which
choice.

So the order of work is by what a part explains, not by what is easy.

## Order

**Register coloring and the other decision functions come before everything else.** `data/first.csv` names them, and
`tools/task.py` hands them out in this order:

1. the coloring in `color` and `regasg`. It is the allocator of the 2005 and 2008 compilers. It is still in this DLL,
   but 2012 does not use it: the new coloring (`NCol...`) assigns every register, for x64 and x86 code alike. None of
   its 42 functions ran while this DLL was profiled, so they were compiled without profile effects, which makes a
   byte-exact match likely. They come first because the result serves the 2005 and 2008 decompilations.
2. the new coloring (`NCol...`) and what feeds it (`globregs`).
3. the other decisions: copies and shared values, instruction order, addresses and loops, inlining.

After those, the rest of each part:

| | part | object files | what it answers |
|---|---|---|---|
| 1 | register allocation | color, regasg, ncolor, ncolormd, globregs, interf | why a value is in this register, why it is spilled |
| 2 | scheduling | sched, schedmd, dag | why these two instructions are in this order |
| 3 | global optimisation | globopt, lglobopt, opeq, globdf, hash | why an expression is computed once or twice, why a copy stays |
| 4 | lowering | lower, finlower, switch, mdmisc, lur | why this instruction, this addressing mode, this loop form |
| 5 | peepholes | ssapeeps, ssa_core, peeps, sizeopt | the late rewrites |
| 6 | inlining and layout | inline, fgopt, stack | what was inlined, where blocks and stack slots are |

`data/priority.csv` is the list `tools/task.py` goes by. Types and small helpers that all of these use (`tuple`, `sym`,
`list`, `bitvect`) come along the way: nearly every function needs `class Tuple` right.

Within a part, functions that the 2005 or 2008 compiler also has come first. 3,716 functions here have a namesake in
the 2005 one. The same source fits several compilers then, at least in part: in a comparison by instructions the code of
functions with the same name is about a quarter alike.

## How far it can go

[`acceptance.md`](acceptance.md) has the measurements. In short: without Microsoft's profile about 47% of the functions
(26% of the bytes) can be byte-exact at best. Counting functions that differ only in where their blocks stand is what
makes the large functions reachable at all, and nobody has yet matched a large one. **A function that is
understood and compiles to nearly the same code is already worth having here**: it explains what the compiler does.
That is why open functions with a good note stay in the tree.

## First milestones

1. 100 functions, and the fields of `Tuple`, `tagSYM`, `tagBLOCK`, `tagFUNC` that they use.
2. Done: the forcing tool for block placement, and the first nine functions proven with it (acceptance.md). Next: the
   comparison of functions whose rare blocks are in the cold area.
3. One large split function (over 500 bytes) proven that way. That tells whether the rule carries to large code.
4. `NColor`'s main path read from top to bottom: in what order values get registers, and by what priority.
5. The scheduler's rule for picking the next instruction.

## Open questions

* Can a profile be made up? The public `c2.dll` still has all the profile-guided code, and reads the profile only through
  about 100 functions of `pgodb110.dll` (delay-loaded, named in its import table: `PogoDbReadCallGraphNode`,
  `PogoDbReadFlowGraph`, `PogoDbReadSimpleProbeEx` ...). That DLL is not in the free package. A small stand-in of our own
  that answers with counts from a text file could make the compiler choose block order, inlining and size or speed the
  way the original did: exact builds from source plus a short file of counts. Untested,
  and there is an obstacle: the free edition's linker ignores `/LTCG:PGOPTIMIZE` ("not available in this edition", LNK4256).
  Getting past an edition check is a question for the maintainers, not something to just do. It would also settle what the
  profile changes in register allocation. Counts must be ones the compiler itself accepts, and such a function would be
  shown as a kind of its own, never as `exact`.
* Should "proven equivalent" count, once there are enough such functions? (acceptance.md)
* Functions that are never run in training: does every one come out exact from the right source? All that were right so
  far did, but none of those was longer than 284 bytes.
