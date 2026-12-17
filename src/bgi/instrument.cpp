// Instrumentation and check insertion.
// build: ltcg
#include "bgi.h"

// @ 0x101c70e0 open other: needs the alloca symbol walk
void __fastcall InitializeAllocaSymbols(tagFUNC *fn, Tuple **a, Tuple **b) { (void)fn; (void)a; (void)b; }

// @ 0x101c81e0 open other: needs the write-check library walk
void __fastcall InsertWriteCheckLib(tagFUNC *fn, Tuple *t, Tuple *t2, Tuple *t3)
{ (void)fn; (void)t; (void)t2; (void)t3; }

// @ 0x101c7e80 open other: needs the BLK intrinsic walk
void __fastcall InsertWriteCheckBeforeBLKIntrinsic(tagFUNC *fn, Tuple *t) { (void)fn; (void)t; }

// @ 0x101c8c10 open other: needs the intrinsic replacement walk
void __fastcall ReplaceIntrinsicWithCall(tagFUNC *fn, Tuple *t) { (void)fn; (void)t; }

// @ 0x101c7d80 open other: needs the write-check walk
void __fastcall InsertWriteCheck(tagFUNC *fn, Tuple *t, Tuple *t2) { (void)fn; (void)t; (void)t2; }

// @ 0x101c7900 open other: needs the full write-check walk
void __fastcall InsertWriteCheck(tagFUNC *fn, Tuple *t, Tuple *t2, Tuple *t3)
{ (void)fn; (void)t; (void)t2; (void)t3; }

// @ 0x101c7f70 open other: needs the intrinsic write-check walk
void __fastcall InsertWriteCheckBeforeIntrinsic(tagFUNC *fn, Tuple *t) { (void)fn; (void)t; }

// @ 0x101c7460 open other: needs the indirect-call check walk
void __fastcall InsertIndirectCallCheck(tagFUNC *fn, Tuple *t) { (void)fn; (void)t; }

// @ 0x101c82d0 open other: needs the alloca instrumentation walk
void __fastcall InstrumentAlloca(tagFUNC *fn, Tuple *t, Tuple **a, Tuple **b)
{ (void)fn; (void)t; (void)a; (void)b; }

enum MemoryType { MT_UNKNOWN };

// @ 0x101c6010 open other: needs the memory colouring walk
void __fastcall ColorMemory(tagFUNC *fn, Tuple *t, Tuple *t2, int a, unsigned long long b, Tuple *t3, MemoryType type)
{ (void)fn; (void)t; (void)t2; (void)a; (void)b; (void)t3; (void)type; }
// Which functions are left uninstrumented by the buffer-overflow checker.
#include "bgi.h"

// @ 0x101c8e30 open regalloc: the original keeps the flags word in edx across the call to HasEmptyBody and joins the common return; the build spills it to a callee-saved register and duplicates the return
int __fastcall ShouldNotInstrument(tagFUNC *fn)
{
    unsigned flags = *(unsigned *)((char *)fn + 0xe4);
    if (flags & 0x10000)
        return 1;
    if (HasEmptyBody(fn))
        return 1;
    tagSYMBOL *sym = *(tagSYMBOL **)fn;
    if (sym->flags_20 & 0x40000000)
        return 1;
    if (*(unsigned *)((char *)sym + 0x5c) & 0x2000000)
        return 1;
    if (sym->flags_20 & 0x400)
        return 1;
    return (flags >> 6) & 1;
}
