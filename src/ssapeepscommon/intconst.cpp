#include "ssa.h"

struct Worklist {
    Tuple *items[100];
    int visited;
    int count;
};

int __fastcall PpSsaWLAddToUnvisitedNoDup(Worklist *, Tuple *);
int __fastcall PpSsaWLAllVisited(Worklist *);
Tuple *__fastcall PpSsaFindDef(Tuple *, Tuple **);
int __fastcall TupleCmpLeafs(Tuple *, Tuple *);

// Recognise a tuple that is a known integer constant, following the def-use
// chain through type conversions and leaf comparisons.
// @ 0x1007e8e0 open regalloc: the original keeps the accumulated hi/lo pair in ebp-relative slots and a flag in ebx; the build uses a different register plan
int __fastcall PpSsaIsIntConst(Tuple *t, __int64 *value)
{
    unsigned char kind = t->kind;
    if (kind == 7) {
        if (!value)
            return 1;
        *(unsigned *)value = t->field_28;
        *((unsigned *)value + 1) = t->field_2c;
        return 1;
    }
    if (kind != 1 || !t->reg || t->reg->kind != 1)
        return 0;
    Tuple *def = t->prev;
    if (!def || (def->field_14 & 3) != 2)
        return 0;
    Tuple *d = def->udLink;
    if (!d)
        return 0;
    if (d->opcode == 0x13b) {
        Tuple *s = d->src;
        if (s->kind != 7)
            return 0;
        if (value) {
            *(unsigned *)value = s->field_28;
            *((unsigned *)value + 1) = s->field_2c;
        }
        return 1;
    }
    if (d->opcode == 0x2b5) {
        if (TupleCmpLeafs(d->src, d->dst) != 0)
            return 0;
        if (value) {
            *(unsigned *)value = 0;
            *((unsigned *)value + 1) = 0;
        }
        return 1;
    }
    if (d->opcode != 0x529)
        return 0;
    Worklist wl;
    wl.count = 0;
    wl.visited = 0;
    PpSsaWLAddToUnvisitedNoDup(&wl, d);
    unsigned lo = 0, hi = 0;
    int found = 0;
    while (!PpSsaWLAllVisited(&wl)) {
        Tuple *cur = wl.items[wl.visited++];
        Tuple *s = cur->src;
        if (!s)
            return 0;
        Tuple *next;
        Tuple *use = PpSsaFindDef(s, &next);
        if (!use)
            return 0;
        if (use->opcode == 0x529) {
            if (!PpSsaWLAddToUnvisitedNoDup(&wl, use))
                return 0;
        } else if (use->opcode == 0x2b5) {
            if (TupleCmpLeafs(use->src, use->dst) != 0)
                return 0;
        } else if (use->opcode == 0x13b) {
            Tuple *leaf = use->src;
            if (leaf->kind != 7)
                return 0;
            if (!found) {
                lo = leaf->field_28;
                hi = leaf->field_2c;
                found = 1;
            } else if (leaf->field_28 != hi || leaf->field_2c != lo) {
                return 0;
            }
        } else {
            return 0;
        }
    }
    if (!found)
        return 0;
    if (value) {
        *(unsigned *)value = lo;
        *((unsigned *)value + 1) = hi;
    }
    return 1;
}
