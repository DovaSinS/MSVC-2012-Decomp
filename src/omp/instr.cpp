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

// @ 0x101d7cc0 open other: the original leaves edx untouched into Remove and saves ecx; the build zeroes edx and drops the save
Tuple *__fastcall OmpDoBarrier(Tuple *t)
{
    Tuple *call = OmpMakeHelperCall(OMPH_MIN, Tuple::InsertBefore, t);
    Tuple::Remove(t, 0);
    return call->next;
}

// @ 0x101d7be0 open regalloc: the original keeps t in ebx and sym in edi; the build uses edi and esi
void __fastcall OmpAddSymArg(Tuple *t, tagSYM *sym)
{
    Tuple *leaf = Tuple::MakeSymSimple(sym);
    Tuple *tmp = Tuple::MakeTmpUnary(0x50d, sym->type, leaf, Tuple::InsertBefore, t);
    Tuple *used = Tuple::UseLeaf(tmp->dst);
    Tuple::InsertSrc2(t, used);
}

// @ 0x101d7b20 open schedule: the original pre-pushes the outer call's stack arguments around the inner call
void __fastcall OmpAddIntConstArg(Tuple *t, TupleType type, __int64 value)
{
    Tuple *leaf = Tuple::MakeIntConst(type, value);
    Tuple *tmp = Tuple::MakeTmpUnary(0x50d, type, leaf, Tuple::InsertBefore, t);
    Tuple::InsertSrc2(t, Tuple::UseLeaf(tmp->dst));
}

// @ 0x101d86d0 open other: the build adds a xor edx,edx before Remove that the original does not
Tuple *__fastcall OmpDoOrdered(Tuple *t)
{
    Tuple *next = OmpFindNextInstr(t);
    tagBLKNEST *nest = OtlGetBlkNestNode(next);
    Tuple *marker = (Tuple *)nest->field_14;
    Tuple::Remove(t, 0);
    Tuple *enter = OmpMakeHelperCall((OMPHELPER_ENUM)0x13, Tuple::InsertBefore, next);
    OmpMakeHelperCall((OMPHELPER_ENUM)0x14, Tuple::InsertAfter, marker);
    return next;
}
