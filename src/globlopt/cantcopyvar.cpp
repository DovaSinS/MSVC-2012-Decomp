// Whether a variable operand may not be copied into.
#include "tuple.h"

unsigned char __fastcall LoptCantCopyPropSym(tagSYM *sym);

// @ 0x10199ec0 forced 0,1,3,4,2
unsigned char __fastcall LoptCantCopyPropVariable(Tuple *t)
{
    if (((1 << t->kind) & 6) && LoptCantCopyPropSym(t->sym))
        return 1;
    return 0;
}
