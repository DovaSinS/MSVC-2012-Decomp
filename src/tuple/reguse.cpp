// Finding register uses in a basic block.
#include "fleet/tuple_s045.h"

// @ 0x101e75d0 open other: same as the FindNextInstrSegment case in docs/codegen.md -- the original emits `xor eax,eax` at the loop exit even though the last call already left eax zero; this compiler (17.00) drops it. Otherwise the source matches byte for byte. All /O and ltcg settings tried keep the omission.
Tuple * __fastcall Tuple::FindRegUseBB(Tuple *t, tagSYM *sym, Tuple **out)
{
    *out = 0;
    t = Tuple::FindNextLabelOrInstrBB(t);
    while (t) {
        if (t->flags & TUPLE_IS_INSTR) {
            Tuple *r = Tuple::FindSrcRegInterf(t, sym);
            if (r) {
                *out = r;
                return t;
            }
        }
        t = Tuple::FindNextLabelOrInstrBB(t);
    }
    return 0;
}
