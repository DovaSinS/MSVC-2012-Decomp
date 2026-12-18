// Flow-graph block inspection routines.
#include "fgopt_internal.h"

// True when an opcode is one of the branch opcodes whose cold test is shared.
static inline int isBranchOp(unsigned op)
{
    return op >= 0x71d || op == 0x627 || op == 0x63f || op == 0x6ae || op == 0x6af;
}

// @ 0x10189450 open other: loop structure and register allocation differ
unsigned char __fastcall FgBlockHasOnlyFlow(tagBLOCK *b)
{
    Tuple *t = b->marker->next;
    if (!t)
        return 0;
    if (t->kind == 0x14)
        return 1;
    if (t->kind == 0x16) {
        if (t->opcode == 0x598 || t->opcode == 0x599)
            return 0;
        return 1;
    }
    Tuple *p = (Tuple *)b->last->prev;
    if (!p)
        return 0;
    if (p->kind == 0x14)
        return 1;
    if (p->kind == 0x16)
        return 0;
    if (t == p)
        return 1;
    if (t->kind == 0x1a)
        return 1;

    if (p->kind == 0x11 && p->field_3c == 0 && p->opcode != 0x54d && isBranchOp(p->opcode)) {
        Tuple *q = t->next;
        if (!q)
            return 0;
        if (q->kind == 0x14)
            return 1;
        if (q->kind == 0x16)
            return 1;
        if (q == p)
            return 1;
    }
    if (t->kind == 0x11) {
        return 1;
    }
    if (t->opcode == 0x598 || t->opcode == 0x599)
        return 0;
    return 0;
}
