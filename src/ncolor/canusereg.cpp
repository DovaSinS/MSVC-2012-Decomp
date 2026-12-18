// Whether a physical register can still be used at a start point: the start tuple must be an instruction,
// must not mention the symbol, must not be a no-load definition, and must not already use the register.
#include "tuple.h"

struct tagNCOLLIFETIME {
    Tuple *first;                               // 0
    tagSYM *field_4;                            // 4
};

extern __declspec(thread) Tuple **tls_f654;
int NColIsNoLoadDef(tagNCOLLIFETIME *life, unsigned reg);
int NColPhysregInOprList(Tuple *list, unsigned reg, tagSYM *sym);

// @ 0x1005e8b0 open regalloc: the profiled build forms the TLS table address with `add eax,8; mov eax,[eax+0xf64c]`
// regalloc: and keeps the two early zero returns in shared cold blocks; the plain build loads [tls_f654] directly
// regalloc: and turns the last test into a branchless neg/sbb/increment sequence.
int __fastcall NColCanUsePhysregAtStartPoint(unsigned reg, tagSYM *sym, tagNCOLLIFETIME *life)
{
    Tuple *t = tls_f654[reg];
    if (!(t->flags & 1))
        return 0;
    if (Tuple::FindSrcSym(t, life->field_4))
        return 0;
    if (NColIsNoLoadDef(life, reg))
        return 0;
    if (NColPhysregInOprList(t->src, reg, sym))
        return 0;
    return 1;
}
