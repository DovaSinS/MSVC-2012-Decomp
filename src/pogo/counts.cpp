#include "fleet/pogo_s021.h"

// The recorded count at an index; -1 means there is none.
// @ 0x102043e0 exact
int __fastcall PogoGetProfileCount(unsigned index, __int64 *out)
{
    __int64 count = tls_107c0->table->counts[index];
    if (count != -1) {
        *out = count;
        return 1;
    }
    return 0;
}

// Sum the non-return counts of the instrumented tuples in [first, last).
// @ 0x10205710 open regalloc: the original keeps the total in esi:edi and the probe in eax, the build swaps them
__int64 __fastcall PogoNonReturnCount(Tuple *first, Tuple *last)
{
    __int64 total = 0;
    for (Tuple *t = first; t != last; t = t->next) {
        if ((t->flags & TUPLE_IS_INSTR) && t->field_28) {
            PogoProbeData *p = (PogoProbeData *)t->field_28;
            if (p->field_4 == 0x12 && !(p->field_49 & 0x20))
                total += p->nonreturn;
        }
    }
    return total;
}

// Called when the profile no longer matches the tuples: stop generating code.
// @ 0x10206cf0 open frame: the original adds a push/pop ecx pair for stack alignment, the build does not
void __fastcall PogoProbedTupleMismatch(tagFUNC *func)
{
    struct SymbolFlagsHolder { int field_0[0x16]; FuncFlags *flags; }; // 0x58
    FuncFlags *flags = ((SymbolFlagsHolder *)func->field_0)->flags;
    if (NoCodeGenPass.value != 0) {
        flags->flags &= ~0x2000;
        tls_1073c = 0;
        PogoEarlyBailout(func);
    }
}
