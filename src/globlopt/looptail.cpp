// Recognise a loop-tail compare and report its condition setter.
#include "globopt.h"

struct CondSetterNode {
    char pad_0[4];
    CondSetterNode *next;                       // +4
    char pad_8[8];
    Tuple *cond;                                // +0x10
};

// @ 0x101014c0 open regalloc: the original keeps the out pointer in ebx, the setter list in edi and the condition in eax; this build rotates them through edi/edx/eax and is seven bytes shorter
Tuple *LoptLoopTailCompare(tagBLOCK *block, Tuple **out)
{
    Tuple *tail = Tuple::FindPrevInstrBB(block->first);
    if (tail->kind != 0x11)
        return 0;
    CondSetterNode *setters = (CondSetterNode *)tail->condSetterList;
    unsigned count = 0;
    for (CondSetterNode *p = setters; p; p = p->next)
        count++;
    if (count != 1)
        return 0;
    Tuple *cond = setters->cond;
    if (cond->opcode != 0x53d)
        return 0;
    unsigned char base = (unsigned char)cond->type.BaseType();
    if (((1u << base) & 0x1e) == 0)
        return 0;
    *out = tail;
    return cond;
}
