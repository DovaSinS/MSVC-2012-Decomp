// Keeping the lists of symbols and tuples in order.
#include "color.h"

// @ 0x101b8840 forced 0,9,10,1,2,3,4,5,6,7,8,11,12
void __fastcall FlagAsNotReallyLastUseEasy(tagSYM *sym, Tuple *t)
{
    Tuple *dst = t->dst;
    unsigned regno = dst->sym->regno;
    Tuple *p = t;
    for (;;) {
        p = p->next;
        if (p->kind == 0x19)
            return;
        if (p->flags & 1) {
            for (Tuple *q = p->src; q; q = q->next) {
                if (q->kind == 1 && (q->flags2 & 0x4000) &&
                    (q->sym->regno == regno || q->sym == sym)) {
                    q->flags2 |= 0x200;
                    return;
                }
            }
        }
    }
}

// Insert a symbol into a list ordered by (start, benefit).
// @ 0x101ba0a0 open other: sorted insertion with two-phase comparison not reconstructed.
tagSYM *__fastcall InsertInList(tagSYM *sym, tagSYM *list)
{
    sym->flags &= ~1;
    sym->nextList = 0;
    tagSYM *p = list;
    if (!p)
        p = sym;
    else {
        int start = sym->start;
        tagSYM *q = p;
        while (q) {
            if (start < q->start ||
                (start == q->start && sym->benefit < q->benefit)) {
                sym->prevList = q->prevList;
                sym->nextList = q;
                if (q->prevList)
                    q->prevList->nextList = sym;
                q->prevList = sym;
                if (!sym->prevList)
                    p = sym;
                break;
            }
            q = q->nextList;
        }
        if (!q) {
            sym->prevList = 0;
            q->nextList = sym;
        }
    }
    return p;
}
