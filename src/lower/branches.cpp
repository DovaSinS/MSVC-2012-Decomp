// Lowering: conditional-branch inversion.
#include "globopt.h"

extern const unsigned char TupCCInverse[32];
void __fastcall LoCorrectCBranch(Tuple *t, unsigned char cc);

// @ 0x10048380 forced 0,3,1,2
void __fastcall LoInvertCBranch(Tuple *t)
{
    if ((unsigned)t->opcode >= 0x4f5)
        return;
    if ((unsigned)t->opcode <= 0)
        return;
    LoCorrectCBranch(t, TupCCInverse[t->condition & 0x1f]);
}
