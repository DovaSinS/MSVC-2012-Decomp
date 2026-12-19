# What the back end decides, pass by pass: notes from outside

Notes on what the passes of `c2.dll` 17.00.61030 (x86_amd64) decide, which inputs they read and which fields they use.
They come from another project that matches x64 code built with this compiler and had to find out why its builds came
out different. They are meant as a map for whoever writes one of these functions here: what the function is for, and
what a correct body has to do. They are not source, and they hold no listing of the DLL.

Every function named here is in `data/functions.csv`, with its address. Function names are the public ones.

## Evidence

Each claim carries one of three tags:

* **[read]**: the condition was read in the DLL (a decompiler's view of the public DLL with its public names), by an AI
  model. Nobody has matched these bodies yet, so a reading can be wrong in a detail; where a later reading corrected an
  earlier one, the note says so.
* **[measured]**: small test sources compiled with `cl 17.00.61030` for x64, which runs this very DLL, and the result
  compared with what the reading predicts; or a trace of the compiler while it ran (hooks at the named functions,
  logging their inputs and results: c2scope's `c2ncol`, `c2sched17` and `symkeys` tracers and a tracer of our own that
  dumps the IL between passes); or a choice forced with c2scope's `c2force` and the rest of the output checked.
* **[inferred]**: from the name, the callers or the neighbouring code only.

All measurements were made on x64 output (`--c2 17.00` in c2scope's terms), not on the `17.00-x86` compiler this
project forces its own functions with. The passes below are shared code, but a rule that depends on the target (register
order, the gap rule, macro fusion, the xmm cases) is an x64 rule.

c2scope's documents [`ncolor.md`](https://github.com/NoahBPeterson/c2scope/blob/main/docs/c2/ncolor.md),
`sched17.md`, `slots.md`, `immcand.md`, `symkeys.md` and `port-1700.md` have static maps of several of these passes. What
follows adds to them and says where a probe confirmed them.

Offsets are in bytes. `tls_XXXX` is the thread-local block at offset `XXXX`, as this project names it.

## 1. Pass order for one function [read]

`ReadFunction` (`0x10094830`) reads the function, `ProcessFunction` (`0x10095cf0`) runs the passes, `EmitFunction`
(`0x10093810`) writes it out. The drivers, in order:

| driver | what it runs that changes the program |
|---|---|
| `dop2_InitialOptsAndSetup` `0x100961b0` | `GSOpt` (`0x1005f3f0`); the inliner `Inline` (`0x100969c0`; `InlCallGraphDecision` `0x1010af70`, `InlBenefit` `0x10109c00`, `InlineeIsTooBig` `0x101980b0`, `InlineInlinee` `0x100ba7b0`); `FgSimpleFoldCmps` (`0x100b31b0`), `FgEliminateTailRecursions` (`0x10189220`), `FgDFOReorderLoopRecogEx` (`0x10107f20`); then `SymGarbageCollection` (`0x10090610`). Everything but GS only with global optimisation on (`tls_dcf4`). |
| `dop2_PreLowerGlobalOpts` `0x1004ef00` | `RefOptimizeLifetimes` (`0x1004e810`), `GlobalOptimize` (`0x1009c270`, section 2), `OpeqBitAssigns` (`0x1009a970`), `OptFuncExpr` (`0x100a74b0`, section 3), `Opeq` (`0x1004dde0`), `SizeOpt` (`0x10143160`), `Mul2Shift` (`0x1004dc70`), `AddrModes` (`0x10062620`), `FgDoEarlyLateFlowOptsOnce` (`0x100b2f40`) until it reports no change, `MscBuildQuestion` (`0x1004e330`) |
| `dop2_Codegen` `0x100971a0` | `MscPreLowerPeeps` (`0x10097a90`), `FgReturnValueMerge` (`0x1019d8f0`), `Lower` (`0x10144c70`, section 4) |
| `dop2_PostLowerPreRegAllocGlobalOpts` `0x10081d70` | `Peeps` (`0x100805c0`), among them `PpExtraCompare` and `PpCommutativePeep` (section 5) |
| `dop2_GlobalRegAlloc` `0x1016a620` | `FgEarlyTailDup` (`0x1016b3f0`, section 9), `Globregs` (`0x1016a6e0`), `NColor` (`0x10066390`, section 6), `FgThreadDFOAndFreeDeadCode` (`0x10108620`) |
| `dop2_CodegenUpdate` `0x10092120` | frame layout (section 8); the allocators of an unoptimised build |
| `dop2_PostCodegenFlowOpts` `0x10091c10` | `FgSimpleBranchPredict` (`0x1018e9a0`), `FgDoLateFlowOpts` (`0x100b3550`) |
| `dop2_CodegenFinish` `0x10091c90` | `LoFinalLower` (`0x100b00b0`), `LateGlobalOptimize` (`0x1007bac0`, section 7) |
| `dop2_FinalFlowOpts` `0x100486d0` | `FgDoLateFlowOpts` again (tail merge, section 9), `FgCodeMotion` (`0x10048d90`) |
| `dop2_PreEncode` `0x10092050` | `Schedule` (`0x100bf7e0`, section 10) |

**Which allocator runs** [read]. With optimisation on, `dop2_GlobalRegAlloc` runs `Globregs` and then `NColor`; the flag
that selects the new allocator is set by its dynamic initialiser and nothing clears it. `Color` (`0x101b7c60`) and the
functions around it are present but not reached in an optimised build. `dop2_CodegenUpdate` runs `NColor` or
`LinScanRegAlloc` (`0x10091160`) only when optimisation is off. So every register of an optimised build is an `NColor`
decision. (`data/functions.csv` agrees: `Color` is marked as never run in training.)

## 2. GlobalOptimize and the sweeps

### 2.1 Steps of `GlobalOptimize` (`0x1009c270`) [read]

In code order:

1. `GoptInitFunc` (`0x10187d50`), `GoptSimpleConstantFoldFunc` (`0x10061080`), `GoptCanonicalize` (`0x10110030`).
2. `GoptSingleUseCopyPropRebuildCandidateList` (`0x1009b790`).
3. Functions with C++ EH only (function flag `0x4000000` at `tagFUNC` +0xe4): an SSA round that keeps variables the
   handler can see alive.
4. `GoptReverseCopyProp` (`0x1015dd70`): `t = e; x = t` becomes `x = e`.
5. Dead stores (`GoptDeadStores` `0x1009cb80`) and `GoptSingleUseCopyProp` (`0x1010c770`).
6. `GoptFuncIsHuge` (`0x1009c250`): a function with 10,000 or more basic blocks (the count is in `tls_dc50`) stops here:
   no sweeps, no CSE, no loop work.
7. Decisions for unrolling (`LurWorthIt` `0x1009b6f0`), cmov search (`SsaSearchCmovs` `0x1009bd50`) and vectorising;
   then the SSA round (`SsaOptimize` `0x10065b40` with `GoptCanonicalizeMinMaxOpquestion` `0x1018af30` around it);
   then `LurUnroll` (`0x100866b0`). Unrolling happens before the sweeps.
8. `MscAvoidStoreForwardStalls` (`0x10179940`).
9. Value numbering (`HshBuildTable` `0x100a4b80`), then a range-fact SSA round.
10. **Sweep 1**: `GoptOptimizeBlock` (`0x1005a0d0`) on every block, CSE for compares only.
11. **Loop phase**: available expressions (`GdfAvailableExpressions` `0x10057fc0`), `GoptOptimizeLoop` (`0x1015c3a0`) on
    each loop, inner loops first.
12. **Sweep 2**: `GoptOptimizeBlock` again with full CSE; `GoptLimitCsesFromLoop` (`0x1015c2f0`) at loop ends.
13. Dead stores (again when something changed), the bit-test group optimiser (`btopt.obj`), then
    `GoptLocalCopyPropagation` (`0x100623b0`) and `GoptCleanUp` (`0x100a3260`), which turns a hash temporary with one
    definition and one use back into an expression tree.

The phase number is kept in `tls_de48` (0 set-up, 1 sweep 1, 2 loops, 3 sweep 2), "CSE on" in `tls_de58` and "compares
only" in `tls_de59` [read].

Consequence: only compares are shared in sweep 1; any other repeated expression survives until sweep 2, and what the
loop phase hoisted or strength-reduced is what sweep 2's CSE sees.

### 2.2 One tuple in a sweep: `GoptOptimizeInstr` (`0x1005a7a0`) [read]

For each tuple of a block, in order:

1. CSE (`GoptCommonSubExpression` `0x101565b0`) when the sweep has CSE on, or the tuple is a compare in sweep 1. A tuple
   found redundant is deleted here. Then `GoptRehashValue` (`0x101568c0`).
2. A compare: constant folding, and in sweep 1 only `GoptRangeCmpFold` (`0x10155b40`).
3. `GoptCopyPropagation` (`0x1005aca0`); when that changed something, fold, rehash and try CSE again.
4. A switch on a known value becomes a goto.
5. For a source symbol that is not available in the block, an equivalent alias with a live range at most 31 longer is
   substituted.
6. `GoptUpdateAvail` (`0x10059380`): record the expression as available, kill what the tuple writes.

### 2.3 Value numbering: `HshBuildTable`, `HshFindEntry` (`0x100a1f20`), `HshGetKey` (`0x100a57e0`) [read]

* Expression tuples other than plain assignments and compares get an entry unless they have a side effect (volatile, a
  call inside). Calls never get one. An intrinsic call gets one only when its attributes say it may be shared.
* A signed integer subtraction of a constant is entered as an addition of the negated constant; unsigned subtraction
  is left alone.
* Key: (low 12 bits of the type word + opcode + the sum of the operands' leaf values) modulo 101. A leaf's value is the
  symbol's key for a symbol, the low byte for an integer constant, the offset for an address.
* Two entries match with the same opcode and either the same type word, or both integer-like of one size, or both the
  same float type; then equal operands, in either order for commutative opcodes. Conversions, divisions, right shifts
  and compares take a stricter type test.

### 2.4 What is too cheap to share: `GoptCheckTooCheapCse` (`0x10111310`) [read]

It marks a tuple "do not CSE" (byte +0x25 of the tuple set to 3) for: copies; a float conversion that does not widen;
an integer conversion that widens a small value to 4 or 8 bytes; a pointer addition that an addressing mode will absorb;
an interior GC pointer. So `(int)c` written twice stays two `movzx`, an address sum stays two `lea`, and `a*b` written
twice becomes one.

### 2.5 What ends an available expression: `GoptUpdateAvail`, `GoptKillExpr` (`0x10055e90`), `GoptKillAliasesSym` (`0x1018ffa0`) [read; measured where marked]

* An intrinsic call (kind 0x12) is skipped by this walk and kills nothing. Loads through pointers are killed through the
  kill lists built with the hash table, not here.
* Writing a symbol kills every expression that reads it, and every sibling field of the same object whose byte range
  overlaps, recursively. **Fields of one object that do not overlap do not kill each other.** [measured: a load kept
  once across a store to another field of the same base]
* Writing a global, a static or a symbol whose address was taken also kills its whole alias class.
* A load is repeated after a call, after a store through an unrelated pointer, after a store with a variable index or
  to a global. [measured]

### 2.6 Loop-invariant code motion: `GoptCodeMotionBlock` (`0x1015c650`), `GoptInvariantCodeMotion` (`0x1015c7c0`), `GoptInvariantCodeMotionOk` (`0x1015b830`) [read and measured]

A tuple moves to the loop's landing pad when nothing in the loop killed its value, it has no side effect, every symbol
it reads is invariant, and either its block dominates every loop exit or its result is already a region constant (so
a load on a conditional path is never speculated). A memory operand whose base pointer is defined anywhere in the loop
blocks the move. Hoisted values chain one link per tuple (`p->p->i` hoists both loads).

The landing pad lies after the loop's zero-trip test, so a compiler-hoisted value is computed after `test; je`, a value
hoisted by hand in the source before it. [measured: plain and hand-hoisted loads and products; chained loads; loads
in loops with a store or a call (reloaded each iteration); a conditional load (stays); a volatile load (stays)]

### 2.7 Dead stores: `GdfRemoveDeadStores` (`0x1009ea20`), `GdfInstrLiveDead` (`0x100a0490`) [measured]

A store followed in the same block by another store to the same place is removed, also when a store through another
pointer lies in between; two stores through different pointers both stay.

## 3. Expression trees: the order of commutative operands

### 3.1 `OptLeftWeightTree` (`0x100abf60`), `OptHashNode` (`0x100ac8c0`), `OptCmpHashVal` (`0x100aabb0`) [read; measured]

The operands of a commutative operation (add, mul, and, or, xor, equality compares, and commutative intrinsics) are
sorted by a weight, largest first, through `MscMergeSort<Tuple>` (`0x1016ede0`). The weight sits at +0x18 of each operand
during the sort [measured: c2scope's `symkeys` tracer reads it there and its model reproduces the order]:

* bits 24 and up: the Sethi-Ullman number of the subtree;
* bits 16..23: the node count;
* bits 0..15: a 16-bit hash.

The hash of a named leaf is built from the symbol's key k as `((k & 0x7ff) << 5) ^ (k >> 11)`. A temporary with a single
definition hashes as its definition. Other temporaries hash as `k << 6`. A memory leaf sums the displacement, the opcode's
offset and the base's hash shifted left by 8. An inner node sums the hashes of its sources, each shifted left by its position (0..7),
plus the opcode's offset in the opcode range. These are the formulas of the 14.00 compiler, unchanged [read; c2scope
`symkeys.md` section 10 has them with the 17.00 hook addresses].

An intrinsic is sorted by the same call when its attribute word has bit `0x800000` (the intrinsic number is at +0x48 of
the tuple) [read; measured for `_mm_add_ps`, `_mm_mul_ps`, `_mm_and_ps`, `_mm_or_ps`, `_mm_and_si128` (sorted) and
`_mm_sub_ps`, `_mm_andnot_ps` (not sorted)].

What follows for source order [measured]:

* Writing the two operands the other way round (`a*b` against `b*a`) gives the same code: the order is canonical, the
  written order is not an input.
* Two subtrees of one variable (for example two shuffles of the same vector) differ only by a constant in the hash; their
  order flips only when one of them wraps past 16 bits.
* The order depends on symbol keys, so a change anywhere that takes or frees keys (an extra local, an extra inlined
  helper) can reorder operands far away. A dead `int t = 0; (void)t;` has moved operand order and load folding in other
  statements of a function.

### 3.2 When symbols get their keys: `SymAlloc` (`0x100a8c60`), `SymFree` (`0x10060ef0`), `SymNewEquiv` (`0x1018a390`), `RdrReadProc` (`0x10126e20`), `InlineInlinee` (`0x100ba7b0`) [measured with the symkeys tracer]

* The key is at +0x20 of the symbol. `SymAllocPool` (`0x10093a80`) hands out blocks of keys.
* The reader allocates every local of a function body when it reads that body, before any inlining. An inlined
  function's parameters and then its locals get their keys when its body is read for the expansion, nested expansions in
  call order. So a local's key does not depend on where in the body it is declared.
* A local that is declared and never used (`int x;`) takes no key. `int x = 0; (void)x;` takes one.
* Freed keys go back to per-class free lists (temporaries; frame symbols) and are handed out again last-in first-out.
* Field views (a symbol for a field of a local struct) are made by `SymNewEquiv` when the optimiser starts, in the order
  the IL first uses them, each taking a key from the frame free list. Their keys are therefore not the keys of the
  variables they belong to, and not in declaration order. The view's offset in its root is at +0x28, its root at +0xc,
  its size at +0x24 [read, and logged by the tracer].
* The optimiser's own temporaries come in blocks. Because their hash is `k << 6` in 16 bits, adding 1024 keys before
  them gives the same hashes again: N unused locals shift every later temporary's hash by N * 64, periodic in 1024.

### 3.3 Forcing proves it [measured with c2force]

Forcing one of these sorts the other way (`swap:N`, N counted as c2scope's `symkeys sites` lists them) changed exactly the
operand order the reading predicted: which operand of an SSE `and` / `or` is copied into the destination (section 4.2)
and which shuffle comes first. In the functions we checked, every remaining difference in a block of SSE selects was one
of these sorts.

## 4. Lowering

### 4.1 `Lower` (`0x10144c70`) [read]

Three walks over the function: `LoLowerTuple` (`0x10146070`) on every tuple; `LoLegalize` (`0x10145ae0`) on every tuple;
then condition-code uses. `LoLowerTuple` lowers only generic opcodes (above the machine range); machine opcodes pass
through. It first moves immediates that do not fit 8 bits into a register for some operators
(`SmdWidenImmediate` `0x10146a90`), then one switch on the generic opcode, which either writes the machine opcode itself
or calls a helper (`LoConvert` `0x101547d0`, `LoDivBody` `0x1014db90`, `LoBranch` `0x10044ee0`, `QuestionLower`
`0x10046840`, ...). Pseudo-opcodes (EH records, labels, probes) stay as they are; any other opcode without a case is an
assertion.

### 4.2 `LoLegalize`: which operand is copied [read; measured]

For a two-address operation `d = a op b` with `d` not equal to `a`: when the operation is commutative and `d` equals `b`,
the sources are swapped; otherwise `d = a` is inserted. **The first source is the one copied**, and the first source is the
first operand of the sort in 3.1. Opeq pairs come from `LoMdGetOpeqPairs` (`0x10196860`).

### 4.3 Multiply and divide by a constant: `Mul2Shift` (`0x1004dc70`) [read]

Runs before lowering. `MsOpmul` (`0x1004da60`) / `MsIntConsiderMul` (`0x1004d9e0`) / `MsGenMulShift` (`0x10195730`):
only sequences of cost 1 are used in this build (the cost estimate is a constant 2), so `x*2^k` becomes a shift,
`x*3`, `x*5`, `x*9` an `lea`, `x*-1` a `neg`; anything else stays a multiply. Division and remainder by a constant that is
not a power of two (`MsIntConsiderDiv` `0x101a63b0`, `MsIntDivide` `0x10158390`) become a multiply-high by a magic number
with shift and sign fix-up. Powers of two are left to `LoDivOrRemByPow2` (`0x1014d5f0`) in lowering.

### 4.4 `?:` and compare-branch [read]

`LoBranch` makes the compare adjacent to its branch (`LoMakeCmpAdjacent` `0x10044f60`). `QuestionLower` costs three
forms and emits the cheapest: `sbb` (`QuesTrySBBPattern` `0x10045180`), `setcc` (`QuesTrySetCCPattern` `0x10045940`) and
`cmov` (`QuesTryCMovPattern` `0x100468b0`).

## 5. Peepholes before register allocation

### 5.1 `PpCommutativePeep` (`0x10199810`) [read]

For float add and multiply (scalar and packed, and their VEX forms) only: `r = A; d = r op B`, with the copy directly
before the operation, becomes `r = B; d = r op A` when A is not a register (so the swap folds a load into the operation),
or when the result is stored back where B came from (`PpIsStoreDstSameAsSrc2` `0x101998f0`); and only when r has fewer
than two definitions or d is r. `and` / `or` / `xor` of xmm values do not go through here, so for them the copy of 4.2
stands. At SSA level `PpSsaMovIndir` (`0x10078170`) and `PpSsaCanSwapSrcs` (`0x10079530`) fold loads into commutative
operations the same way.

### 5.2 `PpExtraCompare` (`0x100b17c0`) [read; measured]

A `test r, r` / `cmp r, 0` is removed when, walking back over instructions that leave the flags alone, the last writer of
r is an `and`, `or`, `xor`, `add` or `sub`; the branch is changed to the matching flag (`< 0` becomes `js` / `jns`). Not
after `lea`, `imul`, shifts, or for a compare with a nonzero constant. [measured: `and`/`sub` then `je` / `jle` / `jns`
with no test; test kept after `lea`, `imul`, `shr`; `cmp 5` kept]

### 5.3 Immediates as register candidates: `CmdIdentifyImmedCandidates` (`0x10067bc0`) [read]

Decides which constants become values for the allocator to hold in a register. With `tls_dd08` set (we read it as
"favour speed"; [inferred]) a constant is not made a candidate when the tuple is narrower than 4 bytes or, for anything
but a move, when it fits in 8 bits. Blocks of more than 4,000 instructions are skipped. c2scope's `immcand.md` has the
counting side.

## 6. NColor

### 6.1 The order in which values get registers [read; measured]

* `NColInitializeSyms` (`0x1017a350`): a value's candidate number is the order of its first appearance in the tuple
  stream, sources before destinations within a tuple.
* `NColPrioritizeCandidates` (`0x10184d70`): a value whose first and last tuple are in one block is **local**, with
  priority (number of tuples in the function) minus (last minus first): **the shortest lifetime comes first**. The first
  and last tuple index are at +0x40 and +0x44 of `tagNCOLLIFETIME`. A **global** value sums over the blocks of its
  ranges: for a block where it appears k times, ((most values live anywhere + 4) minus live in the block) times k times 8,
  for a block it only passes through, minus the number live there; each block's term scaled by 4 to the power of its
  loop depth.
* Values are taken in six lists, in this order: xmm local, xmm global, integer local, integer global, then integer
  values defined only from constants. `NColMdAdjustPriority` (`0x10185150`) may move the top integer global to the front
  of the integer locals.
* `NColColPriorityCompare` (`0x1018e350`): priority descending, ties to the lower candidate number.
* [measured] A call does not end a block for this purpose: two values live across calls in straight code are both local,
  and the shorter one is processed first. A value copied from a parameter starts at the entry copy, so it is the
  longest. "A later definition gets an earlier register" follows from the shortest-first rule.

### 6.2 Which register a value gets [read; measured]

* Order, integer (`NColMdGetPrefRegOrder` `0x1009e500`): rax, rcx, rdx, r8, r9, r10, r11, then rbx, rdi, rsi, rbp, r14, r15,
  r12, r13; a callee-saved register that the function already uses moves into the first group. xmm: xmm0 to xmm15
  in order (`NColMdGetRegOrder` `0x1009e410`).
* Preferences first (`NColDeterminePhysregAvail` `0x10069570`, list from `NColDeterminePhysregUseable` `0x10068d50`):
  registers the value is copied from or to (argument set-up, return value, call result, incoming parameter) are tried
  before the order, with no gap test. A preference wins when it is free over the whole lifetime.
* The order walk: a register must be free over every range of the value (ranges may touch). A callee-saved register
  that covers is taken at once. A scratch register is taken only if it has been free for at least one tuple before the
  value's first tuple (three for xmm); otherwise the scratch register free for the longest is the fallback. **So a value
  does not take the register its own defining instruction just freed when another scratch register has been free longer.**
* Preference windows (`NColAddRegPrefRange` `0x101850c0`): a value copied from or to a physical register reserves that
  register over its range next to the copy, at most 15 tuples. Another value whose first range overlaps the window
  strictly gets that register only after every free register. A window that only shares an end does not block.
* No register covers the whole lifetime: `NColBestCoverage` (`0x1006a030`) splits the value (best benefit minus cost,
  ties to the earlier register of the order). A part without a register is folded, rematerialised or used from memory.
  `NColPostspill` (`0x1006cfa0`) gives back callee-saved registers that do not pay for their save [read only in c2scope].

[measured] Probes confirmed: rax goes to the value whose last use comes first; preferences (`imul ecx, edx` straight
into argument registers); the gap (a value after a call does not take the rax the call freed); and the windows (a
parameter's register skipped by a value that overlaps its window, taken by one that starts at its end).

## 7. Held constants after register allocation: `LateGlobalOptimize` (`0x1007bac0`) [read; measured]

The chain `LateGlobalOptimize` -> `SsaPeeps` (`0x1007ce80`) -> `CleanSsa` (`0x1007c5b0`) -> `CleanSsaOpt` (`0x1013ebb0`) ->
`CleanSsaMdSubstConst` (`0x1013f7e0`) replaces an immediate by a register known to hold the same value, for example
`cmp byte [rax], 0` becoming `cmp byte [rax], sil` when rsi was zeroed earlier. [measured: hooking `PpSsaTupReplaceSrc`
(`0x10062270`) shows this function as the caller of exactly these rewrites; it runs only with global optimisation on]

* Per block, the state of 33 tracked registers at entry is the meet of the predecessors' exit states
  (`CleanSsaComputeGlobalInfo` `0x1016a200`): unknown, one known definition, or "different".
* Within a block (`CleanSsaCollectLocalInfo` `0x100671c0`), each register definition is recorded by its SSA definition. A
  call clears only the registers its clobber set names, so a callee-saved register keeps its value across calls. An EH
  pseudo-tuple (kind 0x14: side effect, new state, assume, probe; not the entry/exit marker 0x577) or a catch-return
  (0x548) clears all 33.
* For a constant source, a register is used when its definition provably holds the same constant of a size at least as
  wide (`CleanSsaProveDef1EqLeaf` `0x1013f8b0`), the opcode allows a register there (`MdmCanReplaceImmedWithReg`
  `0x101416a0`, which also refuses a leaf with bit `0x80` at +0x1c), and `PpSsaMdSubstWorthIt` (`0x10081ba0`) agrees. That
  last test refuses only when the result's single use is a phi of tail-merge candidates. **There is no test for a
  shorter encoding here.**
* [measured] `__assume` does not stop it: its tuple is gone before this pass runs.

A second, local mechanism is in `MscClean` (`0x1013fa90`): its list of register contents is cleared at every label (kind
0x1a), so it only rewrites within a run without labels [read].

## 8. Stack slots: `StackPack` [read; measured]

* `StackPack::AddStackElement` (`0x10091770`) keeps the elements sorted by size, ascending; each counted reference moves
  an element back past elements of the same size with strictly fewer references. Visiting order: size ascending, then
  references descending, then the one that reached its count first.
* `StackPack::ColorStackElements` (`0x100e1b40`) and `StackPack::colorElemental` (`0x10052ec0`): the parameter homes are
  colours first (on x64 the four home slots, with dummies for missing parameters), and a local tries them in visiting
  order; then the locals' colours, newest first; a new colour when none fits (size at most twice the colour's, no
  conflict).
* `StackPack::QSortColors` (`0x101884a0`): colours keep creation order unless the frame is over 128 bytes or has a GS
  cookie; then by 1000 times uses divided by size, descending [read only in c2scope].
* [measured] The smallest local gets the lowest slot; of two of one size, the one with more references; with equal
  counts, the one whose counted references came first. Declaration order and initialisation order make no difference.
  Two locals in disjoint `{ }` scopes share one slot; the same two at function scope get two.

## 9. Tail merge and exit copies

### 9.1 `FgTryTailMerge` (`0x100b6d60`) [read; measured]

Runs in the late flow passes (`FgDoLateFlowOptsOnce` `0x100b3600`), after register allocation, not in a PGO-instrumented
build. It takes an unconditional `jmp L` and the code before L:

* `FgDagFindStartTuple` (`0x100b8c60`) walks back at most 30 tuples from each, stopping at a pragma tuple (kind 0x16)
  other than opcodes 0x597, 0x59e and 0x5a0; at kinds 0x17, 0x19 and 0xf; at a branch with flag 8; at the other end;
  with `tls_dd08` set, also at any conditional branch.
* Both runs become dependence DAGs (`DagBuildGraph` `0x100e29e0`); their bottom nodes are paired by `FgMdInstrsMatch`
  (`0x100b53a0`): same opcode, same size bits, equivalent operand lists (`Tuple::LeafListsAreEquivalent` `0x100b5570`,
  `Tuple::AreSameFinalLeaf` `0x100b55e0`). Labels never match; pragma tuples are compared by `FgPragmasMatch`
  (`0x101c2050`). For calls the callee and arguments must agree, and so must the field at +0x48 of the tuple, a region
  pointer that `RgnMdCloseFunclet` (`0x10106070`) writes. (A first reading had the +0x48 test for every tuple; a second
  reading found it on calls only.)
* `AreSameFinalLeaf`: register leaves compare by physical register only (+0x28; the symbol only while unallocated); memory
  leaves by +0x2c, the displacement at +0x38, the shape bits at +0x1c (masks 0xf and 0x1c00), base and index; each also
  with `TupleType::IsCompatibleWith`.
* Matched tails are moved to the end, the jump is retargeted, the copy removed.

[measured] Statement order inside the two tails does not matter (DAG order); register choice does. Stores to one base
are chained, so only the last store of each arm is a bottom node. `/Zi`, `/EHsc` and `/fp:fast` do not stop a merge; user
labels or a `goto` at the end of an arm are gone before this pass and do not stop it either.

`FgTryCommonTailMerge` (`0x100b4d10`) does the same for every `jmp` into one label, `FgTryEpilogMerge` (`0x101c27c0`) for
blocks that fall into the exit when the function has fewer than 101 blocks [read].

### 9.2 `FgEarlyTailDup` (`0x1016b3f0`) [read; measured]

Before register allocation, only with `tls_dd08` set: the block that falls into the function's exit is copied into each
predecessor when it has no call, its instruction count n is 1 or 2 (a constant store counts 2: the constant is loaded
into a register first) and predecessors times n is at most 8. Each copy then gets its own epilogue. [measured: one- and
two-instruction tails with 2, 3 and 4 paths copied; three-instruction tails and two constant stores shared with a jump]

## 10. Schedule (`0x100bf7e0`) [read; measured]

* Runs once, after register allocation (`dop2_PreEncode`). Regions are at most 81 tuples and end at a branch or label
  (`SchBlockTail` `0x10188910`); calls are walls. Not run for a function with the EH flag at `tagFUNC` +0xe4
  (`0x4000000`) [read; meaning of the flag inferred].
* `SchComputeStaticPriority` (`0x100e65c0`): the priority packs, from the top: sets the flags of the region's final
  conditional jump (bit 23), reads memory (bit 15), number of successors (from bit 10), height to the exit (from bit 5),
  on the critical path (bit 1), and a small bonus for a float store. One more successor outweighs 31 levels of height; a
  load outweighs 31 successors.
* `SchAddToReadyList` (`0x100e5ea0`): ready list by priority, descending; **equal priority: the lower IL index first**.
  `SchmdComputeDynamicPriority` (`0x100e5be0`) adds a dynamic bonus for a decoder pair.
* `SchmdShouldDelayForMacroFusion` (`0x100e5a30`): a `cmp` / `test` with a register operand, or an `add` / `sub` / `and` /
  `inc` / `dec`, whose only successor is the region's conditional jump, is held back until it is that jump's last
  predecessor: it comes out directly before the jump. A compare of memory with an immediate cannot fuse and, with the
  flag bonus, goes first.

[measured] A load goes before an ALU instruction of equal standing; the instruction with more successors goes first; the
fusible compare lands before the jump wherever it was written; `cmp [mem], imm` goes first; a compare does not move
above an earlier instruction that writes the flags; a register reused in place by the allocator adds anti and output
edges that count as successors; a load and a store through different pointers keep their order (no type-based alias
analysis), stores to one base at disjoint offsets may swap. The IL order seen by the tie rule is not the declaration
order: a local used once is substituted into its use before scheduling.

## 11. Fields

What these passes read, with the evidence. Where this project's headers already name a field, the name there wins; this
table only says what the passes above use it for.

| struct | offset | meaning | evidence |
|---|---|---|---|
| `Tuple` | +0x08 | opcode | read (matches `src/include`) |
| `Tuple` | +0x0c | kind: 0x0f, 0x11 conditional branch, 0x12 intrinsic, 0x14 EH pseudo, 0x16 pragma, 0x17, 0x19 block, 0x1a label | read |
| `Tuple` | +0x18 | the weight of an operand while `OptLeftWeightTree` sorts it (SU, count, hash) | measured (tracer); the shared header has `prev` here, so this is a use of the field by operand tuples only |
| `Tuple` | +0x20 | source line offset (from `tls_dcbc`, copied when an instruction is completed) | read (c2scope `symkeys.md`) |
| `Tuple` | +0x25 | 3 = do not CSE (`GoptCheckTooCheapCse`) | read |
| `Tuple` | +0x48 | intrinsic number (kind 0x12); region pointer on calls (`RgnMdCloseFunclet`, compared by `FgMdInstrsMatch`) | read |
| leaf | +0x1c | bit 0x80 refuses a register for an immediate (`MdmCanReplaceImmedWithReg`); memory shape bits 0xf, 0x1c00 | read |
| leaf | +0x24 | symbol of a named leaf | measured (tracer) |
| leaf | +0x28 | physical register of a register leaf | read |
| leaf | +0x30, +0x38 | base, displacement of a memory leaf | measured (tracer) |
| `tagSYM` | +0x0c, +0x28, +0x24 | a view's root symbol, offset in the root, size | read, logged by the tracer |
| `tagSYM` | +0x18 | single definition of a temporary (used by the hash) | read |
| `tagSYM` | +0x1c | alias class (0: none) | read |
| `tagSYM` | +0x20 | key | measured (tracer) |
| `tagSYM` | +0x48, +0x4c | expressions that read the symbol; recorded copies | read |
| `tagNCOLLIFETIME` | +0x40, +0x44 | first and last tuple index of a local lifetime | read |
| `tagFUNC` | +0xe4 | bit 0x4000000: the function has C++ EH | read |
| TLS | `tls_dcf4` | global optimisation on | read |
| TLS | `tls_dd08` | read as "favour speed": immediates, early tail copies, tail-merge stop at a conditional branch, power-of-two division | inferred from its uses |
| TLS | `tls_1073c` | PGO mode: 1 instrumenting, 2 optimising with a profile | read |
| TLS | `tls_dc50` | number of basic blocks in the function, set when the blocks are numbered (`FgNumberBlocksDFO`); `GoptFuncIsHuge` compares it with 10,000 | read |
| TLS | `tls_de48`, `tls_de58`, `tls_de59` | `GlobalOptimize` phase, CSE on, compares only | read |

## 12. Not settled

* Where `DagBuildGraph` adds the edges that keep a compare below an earlier flag-writing instruction (measured, not
  found in the body).
* Which copies and two-address pairs `NColCombineLifetimes` (`0x101475b0`) and `NColSubsumption` (`0x1009ab40`) combine.
* The bodies of `NColTryToImproveAllocation` (`0x100c6940`) and `NColSearchForRegionWithGap` (`0x10071950`); the xmm gap
  of three tuples was read, never isolated by a probe.
* What, apart from the EH pseudo-tuples, makes a register's state "different" for `CleanSsaMdSubstConst` in real code.
* The meaning of the memory leaf's +0x2c in `AreSameFinalLeaf`.

*Written by Claude Opus 5.5 (an AI model) for the f4decomp project, from its notes on this compiler.*
