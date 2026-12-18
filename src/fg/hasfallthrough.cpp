// Whether the label at the head of a block has a fall-through predecessor.
#include "tuple.h"

int __fastcall HasBranchLabel(Tuple *);

// @ 0x1017d6d0 open layout: 60 bytes of the original are in a cold piece; the branch-opcode tests are rearranged there
unsigned char __fastcall FgLabelHasFallThrough(Tuple *label)
{
    Tuple *p = Tuple::FindPrevLabelOrInstr(label);
    if (!p)
        return 0;
    unsigned char kind = p->kind;
    if (kind == 0xf)
        return 1;
    if (kind != 0x11 || p->field_3c != 0)
        return 0;
    unsigned op = p->opcode;
    if (op == 0x54d)
        return 0;
    if (op > 0x5bb && op < 0x71d && op != 0x627 && op != 0x63f
        && op != 0x6ae && op != 0x6af)
        return 0;
    if (p->flags & 8)
        return 1;
    if (!HasBranchLabel(p))
        return 1;
#pragma pack(push, 1)
    struct BranchInfo { char pad[0x37]; Tuple *target; };
#pragma pack(pop)
    return ((BranchInfo *)p->src->sym)->target != label;
}
