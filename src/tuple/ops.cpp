// Small static helpers on the instruction list. None of these ran while the compiler was profiled.
#include "tuple.h"

// @ 0x101e7610 exact
Tuple *Tuple::InsertSrc1(Tuple *instr, Tuple *leaf)
{
    leaf->next = instr->src;
    instr->src = leaf;
    return leaf;
}

// The two operands are the low half of the field at +0x24, compared as unsigned.
// @ 0x101e7620 exact
int Tuple::IsBeforeTup(Tuple *a, Tuple *b)
{
    return (unsigned short)a->field_24 < (unsigned short)b->field_24;
}

// Skip block markers after an instruction; a label next to it is the one we want.
// @ 0x101e7490 exact
Tuple *Tuple::FindAnAdjacentLabel(Tuple *t)
{
    if (t->flags & TUPLE_IS_INSTR)
        t = t->next;
    while (t->kind == KIND_BLOCK)
        t = t->next;
    if (t->kind != KIND_LABEL)
        return 0;
    return t;
}

// Walk back to the previous block of the given kind; a block marker ends the search.
// @ 0x101e7500 exact
Tuple *Tuple::FindPrevBB(Tuple *t, unsigned char kind)
{
    unsigned char k = 0;
    for (t = t->prev; t; t = t->prev) {
        k = t->kind;
        if (k == KIND_BLOCK)
            return 0;
        if (k == kind)
            return t;
    }
    return 0;
}

// kind 0x16 is the start of an EBB pragma.
// @ 0x101e7520 exact
Tuple *Tuple::FindPrevPragmaEBB(Tuple *t)
{
    for (t = t->prev; t; t = t->prev) {
        unsigned char k = t->kind;
        if (k == KIND_LABEL)
            return 0;
        if (k == 0x16)
            return t;
    }
    return 0;
}

extern TupleType g_103f3878;   // the default TupleType for a probe

// @ 0x101e7730 exact
Tuple *Tuple::MakeProbeWithInfo(tagPROBEINFO *info)
{
    Tuple *probe = MakeExcept(0x58f, g_103f3878);
    probe->field_28 = (int)info;
    return probe;
}

// Skip the PAS tuples at the front of the list; report whether any were skipped.
// @ 0x101e79d0 exact
unsigned char Tuple::SkipPas(Tuple **p)
{
    unsigned char skipped = 0;
    while (*p && (*p)->kind == KIND_PAS) {
        *p = (*p)->next;
        skipped = true;
    }
    return skipped;
}

// The byte at +0x3a carries the flag; bit 7 says the value cannot be IEEE.
// @ 0x101e79f0 exact
class BottomUpInformation {
    char field_0[0x3a];
    unsigned char field_3a;
    bool CanReadRealValue();
public:
    bool get_hasNoIEEE();
};

bool BottomUpInformation::get_hasNoIEEE()
{
    if (CanReadRealValue())
        return field_3a >> 7;
    return false;
}
