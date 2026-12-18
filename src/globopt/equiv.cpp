// Equivalent symbols for the global optimiser.
#include "tuple.h"

struct tagSYM;
tagSYM *SymMakeEquiv(tagSYM *sym, TupleType type, unsigned long offset, long size);

// @ 0x101b13b0 exact
tagSYM *GoptMakeEquivSym(tagSYM *sym, TupleType type, unsigned long offset, long size)
{
    return SymMakeEquiv(sym, type, offset, size);
}
