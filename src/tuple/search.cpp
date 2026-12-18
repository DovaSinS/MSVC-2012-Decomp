// build: /O2
// Linear searches that can cross block boundaries.
#include "tuple.h"

// @ 0x100b29e0 forced 0,3,1,2,4,5; speed off
Tuple *Tuple::FindNextInstr(Tuple *t)
{
    for (t = t->next; t; t = t->next)
        if (t->flags & TUPLE_IS_INSTR)
            return t;
    return 0;
}

// @ 0x100b5780 forced 0,3,1,5,2,4; speed off
Tuple *Tuple::FindPrevInstr(Tuple *t)
{
    for (t = t->prev; t; t = t->prev)
        if (t->flags & TUPLE_IS_INSTR)
            return t;
    return 0;
}

// @ 0x100de920 forced 0,4,1,6,2,3,5; speed off
Tuple *Tuple::FindNextLabelOrInstr(Tuple *t)
{
    for (t = t->next; t; t = t->next)
        if ((t->flags & TUPLE_IS_INSTR) || t->kind == KIND_LABEL)
            return t;
    return 0;
}

// @ 0x10104fd0 forced 0,3,1,2,4,5; speed off
Tuple *Tuple::FindNextOpcode(Tuple *t, unsigned long opcode)
{
    for (t = t->next; t; t = t->next)
        if (t->opcode == opcode)
            return t;
    return 0;
}

// @ 0x10166a30 forced 0,3,1,2,4,5; speed off
Tuple *Tuple::FindPrevOpcode(Tuple *t, unsigned long opcode)
{
    for (t = t->prev; t; t = t->prev)
        if (t->opcode == opcode)
            return t;
    return 0;
}

// Branch list entries carry a label pointer in the type slot.
// @ 0x101014a0 forced 0,3,1,2,4,6,7,5; speed off
int Tuple::IsInBranchList(Tuple *t, Tuple *label)
{
    for (Tuple *p = t->src; p; p = p->next)
        if ((Tuple *)p->type.bits == label)
            return 1;
    return 0;
}
