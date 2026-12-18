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

* **Two branches that end in one shared epilogue in the original** (`jmp` to a single `pop ebp / ret 8`) where ours
  copies the epilogue into the branch: c2's code motion copies tails of 20 bytes or less. Not a source difference:
  force `codemotion FUNC Ln off` for the copied block (SetAddrOf, CalcOffset in p2dpc).

## Thread-local state

* `mov eax, fs:[0x2c] / mov ecx, [__tls_index] / mov eax, [eax+ecx*4] / mov eax, [eax+0x1073c]` is one read of a
  `__declspec(thread)` variable, here `tls_1073c`.

## Open

* After a loop `while (t) ...; return 0;` the original sets `eax` to 0 again although the loop just found it to be 0.
  This compiler leaves that out (`FindNextInstrSegment`, `NColHasComponents`, `FindPrevLabelOrInstr`; `/O2` keeps it).
  The first release of the compiler does the same, so it is not the version. Which source keeps it?
