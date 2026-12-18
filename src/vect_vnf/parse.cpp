// Deciding which statements the vectoriser's parser looks at.
#include "tuple.h"
#include "flowblocks.h"

// @ 0x1015f6d0 forced 0,1,3,4,5,2
unsigned char __fastcall VNF_ShouldParseStatement(tagBLOCK *block)
{
    Tuple *t = block->last->prev;
    if ((t->flags & 1) && t->opcode == 0x58d)
        return 0;
    unsigned char kind = t->kind;
    if (kind == 0x1a)
        return 0;
    return kind != 0x19;
}
