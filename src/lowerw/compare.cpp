// Comparison lowering in lowerw.obj.
#include "fleet/lowerw_s007.h"

void __fastcall WvmLoOperand(tagFUNC *func, Tuple *t);

// @ 0x101b1e60 exact
void __fastcall WvmLoCompare(tagFUNC *func, Tuple *t)
{
    WvmLoOperand(func, t->src);
    WvmLoOperand(func, t->src->next);
}
