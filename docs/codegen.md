# From a difference to the source that removes it

Only what somebody saw happen with this compiler. Add to it: the construct, what it compiled to, the function that
shows it.

## Which options

* Code that is compiled for size has `push 8 / pop eax` for a small constant, `and [mem], 0` for zero, `or eax, -1`,
  `leave`. That is `/O1`, the default here, and it is the larger part of the DLL, the profiled functions included.
* Functions with stack arguments start with `push ebp / mov ebp, esp` although they hardly need it: `/Oy-`.
* No SSE: floating point is x87 (`/arch:IA32`).

## Calls and the whole-program link

* `push ecx` where an argument belongs (nothing was computed for it): the whole-program link knows that the callee does
  not read it. Needs `// build: ltcg` and the callee in the same file.
* `call dword ptr [...]` straight to an imported function such as `free`: the whole-program link does that; a plain
  compile calls a thunk.

## Loops and conditions

* A recursive call at the end becomes a jump to just after the prologue. When a loop in the original reads its state
  again through the pointer at the top, try recursion before a `while`. But a short `jmp` back to the very first instruction of a
  function with no prologue (`eb xx` to the entry) is a `while`: there the call at the end compiles to a 5-byte `jmp`
  to the function's own name, with a relocation, which no block order shortens (`LurDeriveBlock`, 0x101d20f0).
* Load a member into a local when the original reads it once and compares it twice (`NColUsesInWindow`).
* `for (t = t->next; t; t = t->next)` for lists: the test goes to the bottom in functions that never ran, to the top
  in profiled ones. The second is block placement: `LAYOUT`, not a mistake.

* Two lists scanned one after the other with a pass counter: `for (;;) { while (leaf) { ... break; } if (pass++)
  break; leaf = t->src; }` gives the original's `xor ecx,ecx / mov eax,ecx / inc ecx / test eax,eax`; `for (pass = 0;
  pass < 2; ...)` gives `push 2` or a `cmp` (`ItfChangeToRealIndex`).
* A `for` loop whose entry jumps to the load of the next pointer is `for (; p; p = p->next)` with no step before it;
  advancing first moves the jump target (`LurUnrollNests`).
* A two-stage test inside a table scan written as nested ifs (`if (kind == K) { if (p == x) return i; }`), not `&&`,
  puts the second compare in a block of its own and keeps the loads in the original's order (`ItfCSEGetDataAddrVal`,
  `GetCopy`).
* Two copies of a search loop with the null test at the top and no outer `if (p)` keep the original's redundant
  `test esi, esi` (`GrgSetLineNum`).
* A sentinel set before the call that precedes a loop (`last = -1;`) schedules `or reg, -1` before the call
  (`GrgFindNearestDominator`).
* `return x < y ? A : B` into an out-parameter, with the table pointer read into a local after both bounds checks,
  turned a register difference into block order only (`ItfPasInterferenceOffset`).

* **Two branches that end in one shared epilogue in the original** (`jmp` to a single `pop ebp / ret 8`) where ours
  copies the epilogue into the branch: c2's code motion copies tails of 20 bytes or less. Not a source difference:
  force `codemotion FUNC Ln off` for the copied block (SetAddrOf, CalcOffset in p2dpc).

## Names and types

The check compares mangled names, so a callee declared with other types is a different function.

* Declare every callee with the types of its public name (`check.py` prints the expected one): `tagSYM *`, not
  `void *`; `tagSYMLIST *`, `tagSYMBOL *`; `unsigned` against `int`. A function that takes nothing (`?...@@YIXXZ`)
  needs `()`, or the caller loads `ecx` and `edx` for it (`LurUnrollNests`).
* In a mangled name the back-references count the function's own name as 0, so `PAU1@` can be the second named
  type; `undname.exe` reads it out.
* `Tuple`'s static members (`FindNext`, `CmpLeafs`, `ReplaceSrc`, `RemoveSrc`, `MakeDataAddr`) only get the public name
  when declared inside `class Tuple`. The headers in `src/include/fleet/` each declare some of them; a file can also
  declare its own `class Tuple` with what it needs (`sched/atoms.cpp`). `Tuple::src` is at +0x30, `dst` at +0x34.
* A `TupleType` passed by value that the original builds with `push ecx / mov eax, esp / mov [eax], esi` needs the
  copy-constructing `TupleType` of `src/include/tuple.h` (`CreateRestrictUserVarDef`).
* `Tuple::CmpLeafs` returns 0 when the leaves are equal: `if (!Tuple::CmpLeafs(a, b))`.

## Reading fields

* `(unsigned short)t->type & 0xfff` gives `movzx eax, word ptr [..+0x10]` then `and`; compared with a constant it gives
  `mov ax, [..] / mov ecx, 0xfff / and ax, cx` (`ItfInterferenceOffset`, `LoptRewriteAddAsLEA`).
* A table of 16-byte entries indexed as 8-byte words with the index doubled separately (`slot += slot`) gives
  `add ecx, ecx` and `[base + ecx*8 + N]`; a 16-byte struct gives `shl 4` (`ItfPasInterferenceOffset`).
* A thread-local table: name the `__declspec(thread)` variable in every address (`(char *)tls_ec28 + i * 0x18 + 8`).
  A local copy of the table pointer swaps base and index in the SIB byte (`GetCopy`).
* An unaligned dword member (+0x4d) is read through a `#pragma pack(1)` struct.
* A 64-bit member passed by value: read it as one `__int64` (`push [x+0x2c] / push [x+0x28]`); built from two halves
  it gives `cdq / xor / or`.

## The frame

* Two `push ecx` where one local is used: `int slots[2]; int &count = slots[1];` and pass `&count` (`GetUserVars`).
* `sub esp, 0xc`: an out-parameter that is the second field of an 8-byte local struct
  (`ItfAddRestrictUserVarDerefSideEffectBarrier`).

## Inlining and tail calls

* A `static inline` helper called twice is not inlined at `/O1`; `__forceinline` gives the original's reuse of one
  constant register (`SchmdAgiStall`).
* `jmp Callee` at the end: `if (...) return Callee(a, b);` as the first statement (`SchmdAgiStall`).

## Thread-local state

* `mov eax, fs:[0x2c] / mov ecx, [__tls_index] / mov eax, [eax+ecx*4] / mov eax, [eax+0x1073c]` is one read of a
  `__declspec(thread)` variable, here `tls_1073c`.

## Open

* After a loop `while (t) ...; return 0;` the original sets `eax` to 0 again although the loop just found it to be 0.
  This compiler leaves that out (`FindNextInstrSegment`, `NColHasComponents`, `FindPrevLabelOrInstr`; `/O2` keeps it).
  The first release of the compiler does the same, so it is not the version. Which source keeps it?
* Not reproduced: the original does not reload `ecx` between two fastcall calls on one pointer (`SbvFreeList`, then
  `BvFreePbv`, in `ColRemoveGlobregFromHashTable`), relying on whole-program knowledge that the first callee keeps
  `ecx`. An extern declaration under `// build: ltcg` did not do it.
* Not reproduced: a `kind == 3 || kind == 2` test whose second compare sits in a cold block (`cmp al, 2`) in
  `ItfManagedParseObjectField`; `||` gives it inline, `case 3: case 2:` gives `sub al, 2 / cmp al, 1 / ja`.
