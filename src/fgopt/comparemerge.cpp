// Merging two equal comparisons in the flow graph.
#include "fgopt_local.h"

#pragma pack(1)
struct UnalignedTuplePtr { char pad[0x37]; Tuple *ptr; };
#pragma pack()

static int IsMergeCompareOp(unsigned op)
{
    return op == 0x54d || op == 0x5bb ||
           (op > 0x5bb && op < 0x71d && op != 0x627 && op != 0x63f &&
            op != 0x6ae && op != 0x6af);
}

// @ 0x100b4bb0 open layout: profiled function with a cold area; whole body present, choices unproven
Tuple *__fastcall FgCompareMergeHelper(Tuple *a, Tuple *b, Tuple *c, int d, int e)
{
    if (!c || !c->opcode || (unsigned)c->opcode >= 0x4f5 ||
        !((unsigned)Opcode_dope[(unsigned)c->opcode] & 0x80000000u))
        return nullptr;
    if (a == c)
        return nullptr;
    if (!FgAreSameCompare(a, b, c, d, e))
        return nullptr;
    if (((a->flags >> 2) ^ (c->flags >> 2)) & 1)
        return nullptr;

    unsigned op = (unsigned)b->opcode;
    if (b->kind == 0x11) {
        if (b->field_3c) {
            if (d) {
                Tuple *p = (Tuple *)b->src;
                p = (Tuple *)p->field_24;
                b = ((UnalignedTuplePtr *)p)->ptr;
            } else {
                if (!IsMergeCompareOp(op))
                    return nullptr;
            }
        } else {
            if (!IsMergeCompareOp(op))
                return nullptr;
        }
    }

    int changed = 0;
    Tuple *next = nullptr;
    Tuple *br = nullptr;
    if (b->kind == 0x11) {
        next = Tuple::FindPrevLabelOrInstr(b);
    }

    /* Work out the instruction that has to be removed and check that neither of the compared values is killed. */
    Tuple *prev = (Tuple *)b->prev;
    if (!prev || prev->kind == 0x16) {
        Tuple *p = (Tuple *)b->src;
        p = (Tuple *)p->field_24;
        next = ((UnalignedTuplePtr *)p)->ptr;
        Tuple *label = Tuple::FindNextLabelOrInstr(b);
        if (!label)
            return nullptr;
        b = label;
    }

    tagSYM *sym = (tagSYM *)b->field_28;
    if (sym && ItfKilledInRange(b, prev, sym))
        return nullptr;

    if (!IsSttniCmp(b)) {
        if (!Tuple::FindNextLabelOrInstr(b))
            return nullptr;
    }

    /* Check the following instructions for an interference with the condition-code setter. */
    Tuple *t = Tuple::FindNextLabelOrInstr(b);
    while (t) {
        if (t->kind == 0x1a) {
            if (!FgCanRemoveLabel(t))
                break;
        }
        if (t->flags & 1) {
            unsigned k = 1u << t->kind;
            if (k & 0xa0000)
                break;
            Tuple *s = (Tuple *)a->dst;
            if (Tuple::FindSrcRegInterf(t, (tagSYM *)s->field_28))
                break;
            if (Tuple::FindDstRegInterf(t, (tagSYM *)((Tuple *)a->dst)->field_28))
                break;
        }
        if (t->kind == 0x1a && !FgCanRemoveLabel(t))
            return nullptr;
        t = Tuple::FindNextLabelOrInstr(t);
    }

    if (a->kind == 0x11 && !a->field_3c)
        Tuple::Free(b);
    return changed ? a : nullptr;
}
