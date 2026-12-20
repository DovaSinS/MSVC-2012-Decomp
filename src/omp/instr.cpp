// OpenMP lowering: helpers that walk and rewrite the instruction list.
#include "fleet/omp_s060.h"

// @ 0x101d9660 exact
Tuple *__fastcall OmpFindNextInstr(Tuple *t)
{
    for (t = t->next; t; t = t->next) {
        if (t->opcode != 0x599)
            break;
    }
    return t;
}

// OmpDoBarrier (0x101d7cc0) is in doordered_ltcg.cpp.

// @ 0x101d7b20 open schedule: the original pre-pushes the outer call's stack arguments around the inner call
void __fastcall OmpAddIntConstArg(Tuple *t, TupleType type, __int64 value)
{
    Tuple *leaf = Tuple::MakeIntConst(type, value);
    Tuple *tmp = Tuple::MakeTmpUnary(0x50d, type, leaf, Tuple::InsertBefore, t);
    Tuple::InsertSrc2(t, Tuple::UseLeaf(tmp->dst));
}

// OmpDoOrdered (0x101d86d0) is in doordered_ltcg.cpp.
