// Vectoriser: dependence tests.
#include "vect.h"
#include "vnf.h"

extern "C" {
    bool __fastcall VECT_IsMemoryOperation(Tuple *t);
    int __fastcall ItfPartialInterf(Tuple *a, Tuple *b);
    tagBLOCK *__fastcall FindBlock(tagFUNC *func, Tuple *t);
    extern unsigned char RegAttrib[];
}

// @ 0x101eabe0 open other: long dependence chain with many register masks and block comparisons
bool __fastcall VECT_ScalarDependenceDistributable(Tuple *t, tagBLOCK *a, tagBLOCK *b)
{
    (void)t; (void)a; (void)b;
    return false;
}
