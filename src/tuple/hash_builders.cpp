#include "builder_types.h"

extern TupleType g_103f3870; // comparison result type
void HshUpdateKillLists(tagSYM *);

// @ 0x100cecb0 forced frame align pad
Tuple *Tuple::MakeHshBinary(unsigned long op, TupleType type, Tuple *left, Tuple *right,
                            Insert insert, Tuple *where)
{
    Tuple *dst = MakeHshSym(op, type, left, right);
    HshUpdateKillLists(dst->sym);
    return MakeBinary(op, type, dst, left, right, insert, where);
}

// @ 0x1017cf20 exact
Tuple *Tuple::MakeHshUnary(unsigned long op, TupleType type, Tuple *src, Insert, Tuple *where)
{
    Tuple *dst = MakeHshSym(op, type, src, 0);
    HshUpdateKillLists(dst->sym);
    // The linked callers all use InsertBefore.
    return MakeUnary(op, type, dst, src, InsertBefore, where);
}

// @ 0x10163110 forced frame align pad
Tuple *Tuple::MakeTmpCompare(unsigned long op, TupleType type, Tuple *left, Tuple *right,
                             Insert insert, Tuple *where)
{
    Tuple *dst = MakeTmpReg(g_103f3870);
    Tuple *instr = MakeBinary(op, type, dst, left, right, insert, where);
    dst->sym->definition = instr;
    return instr;
}
