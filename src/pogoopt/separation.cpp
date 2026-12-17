// Separation of Pogo-separated code: computing the size of the runs separated from the main trace.
#include "pogo.h"

static __forceinline bool IsSepBranch(unsigned op)
{
    if (op == 0x54d) return false;
    if (op <= 0x5bb) return false;
    if (op >= 0x71d) return false;
    if (op == 0x627) return false;
    if (op == 0x63f) return false;
    if (op == 0x6ae) return false;
    return true;
}

// @ 0x10214c00 open regalloc: first 15 instructions match exactly; the remaining differences are kind/opcode in
// al/ecx here versus cl/eax there, setcc versus push/pop for the 5/6 increment, and the second loop's block register.
unsigned __fastcall PogoOptInitSeparation(tagFUNC *func)
{
    unsigned sum = 1;
    for (Tuple *t = func->flow->firstBlock->firstTuple; t; t = t->next) {
        unsigned char kind = t->kind;
        if (kind == 0x1a || kind == 0x11 || kind == 0x13) {
            *(unsigned short *)&t->field_24 = (unsigned short)sum;
            if ((t->flags & 1) && t->opcode != 0x577) {
                unsigned op = t->opcode;
                if (kind == 0x11) {
                    if (t->field_3c == 0 && IsSepBranch(op))
                        sum += (op == 0x6af) ? 5 : 6;
                    else
                        sum += 6;
                } else if (kind == 0x13) {
                    Tuple *x = (Tuple *)t->field_40;
                    unsigned n = 0;
                    while (x) { x = x->next; n++; }
                    sum += (t->field_50 & 1) ? n * 8 : 10;
                } else
                    sum += csize(func, t);
            }
        }
    }

    tagBLOCK *b = func->field_fc;
    if (!b)
        b = func->flow->lastBlock;
    else {
        while (b) {
            if (b->firstTuple->next != b->endTuple)
                break;
            b = b->next;
        }
    }

    for (; b; b = b->next) {
        Tuple *u = b->firstTuple->next;
        if (u == b->endTuple)
            continue;
        if (b->field_d0 | b->field_d4)
            continue;
        for (; u != b->endTuple; u = u->next)
            *(unsigned short *)&u->field_24 = 0;
        Tuple *t = Tuple::FindPrevInstrBB(u);
        if (!t)
            continue;
        unsigned char k = t->kind;
        if (k == 0x13)
            *(unsigned short *)&t->field_24 = 0;
        if (k == 0x11 && t->field_3c == 0 && IsSepBranch(t->opcode)) {
            Tuple *v = (Tuple *)t->src;
            if (v->kind == 0x11)
                *(unsigned short *)&v->field_24 = 0;
        }
    }
    return sum;
}
