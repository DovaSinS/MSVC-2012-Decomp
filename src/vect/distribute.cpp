// Vectoriser: loop distribution.
#include "vect.h"
#include "vnf.h"

extern "C" {
    void __fastcall sub_101a9de0(tagFUNC *func, Tuple *t, Tuple *s);
    bool __fastcall VECT_ControlDependenceDistributable(tagFUNC *func, Tuple *t);
    bool __fastcall VECT_ScalarDependenceDistributable(tagFUNC *func, Tuple *a, Tuple *b);
    Tuple *__fastcall FindNextInstr(Tuple *t);
    Tuple *__fastcall FindPrevInstr(Tuple *t);
    tagBLOCK *__fastcall FindBlock(tagFUNC *func, Tuple *t);
}

// @ 0x101ea8f0 open other: many nested loops over instruction chains, too large to reproduce byte-exactly here
void __fastcall VECT_DistributeInner(tagFUNC *func, Tuple *t, int)
{
    (void)func; (void)t;
}
