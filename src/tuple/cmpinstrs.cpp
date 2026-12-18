// Comparing instructions, including the rename case.
#include "fleet/tuple_s045.h"

struct InstrSym {
    int f0, f1, f2;
    void *ptr_c;
    int f10, f11;
    int field_18;
};

// @ 0x101e73a0 open schedule: the original starts with push ebp / mov ebp,esp / push ecx (a frame with a saved argument), uses `and eax,6` (not `test al,6`), checks the field_24 pointer for null before reading field_18, and makes a full call to CmpInstrs rather than tail-jumping. This compiler strips the frame, uses test al,6, drops the null check, and tail-jumps. None of the /O or ltcg settings changed it.
int __fastcall Tuple::CmpInstrsRename(Tuple *a, Tuple *b)
{
    Tuple *d = a->dst;
    if (d && ((1 << d->kind) & 6)) {
        InstrSym *s = (InstrSym *)d->field_24;
        if (s && s->field_18)
            return 0;
    }
    return Tuple::CmpInstrs(a, b);
}
