// Strength-reduction candidate checks.
#include "tuple.h"

// A node of the list of uses recorded on a multiplication tuple.
struct MulUseNode {
    MulUseNode *next;   // +0
    Tuple *use;         // +4
};

struct MulUseList {
    char field_0[0x5c];
    MulUseNode *head;   // +0x5c
};

// @ 0x101a5530 open regalloc: the original keeps the masked size as a 16-bit value in dx and saves esi at the start of the second block; this build zero-extends size into edx (extra movzx) and saves esi after the null test
int LoptSrcIsBadSRCandidateMul(Tuple *t)
{
    if ((t->type.bits & 0x1f000) != 0x2000)
        return 0;
    MulUseNode *node = ((MulUseList *)t->field_24)->head;
    if (!node)
        return 0;
    unsigned short mask = 0xfff;
    unsigned short size = t->type.bits & mask;
    do {
        Tuple *use = node->use;
        unsigned short useSize = use->type.bits & mask;
        if (useSize > size)
            return 1;
        node = node->next;
    } while (node);
    return 0;
}
