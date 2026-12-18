// Remaining profile-guided flow-graph passes (pogofg.obj).
#include "fleet/pogofg_s048.h"

// Choose a compact scale factor for a 64-bit count.
// @ 0x1020e260 open
// other: source outline; the division is done with the compiler's allmul/alldiv helpers.
unsigned __fastcall PogoFgScaleCount(__int64 count)
{
    __int64 scale = (unsigned)tls_10860 | ((__int64)(unsigned)tls_10864 << 32);
    if (!scale)
        return !UseNewColor.value;
    unsigned int v;
    if (!count)
        v = 0;
    else
        v = (unsigned int)((count * 10000) / scale + 1);
    int n = 0;
    if (UseNewColor.value)
        while (v >>= 1)
            ++n;
    return (unsigned)((n + 1) / 2);
}

// Count the backedges represented by an arc.
// @ 0x1020a3f0 open
// regalloc: the low/high halves of the running count are kept in edi/ebx.
__int64 __fastcall PogoFgBackArcCount(tagARC *arc)
{
    tagBLOCK *b = arc->block;
    PogoTuple *t = b->last->prev;
    unsigned kind = t->kind;
    int op = t->opcode;
    if (kind == 0x11) {
        if (t->field_3c)
            return ((PogoCounts *)((char *)t + 0x28))->pairC;
        if (op != 0x54d && op > 0x5bb && op < 0x71d &&
            op != 0x627 && op != 0x63f && op != 0x6ae && op != 0x6af) {
            PogoTuple *s = t->src;
            PogoTuple *d = (PogoTuple *)((char *)t + 0x28);
            void *p = *(void **)((char *)s + 0x24);
            void *q = *(void **)((char *)p + 0x37);
            void *w = *(void **)((char *)q + 0x28);
            if (w == arc->field_c)
                return ((PogoCounts *)((char *)t + 0x28))->pairA;
            return ((PogoCounts *)((char *)t + 0x28))->pairC;
        }
    }
    __int64 total = 0;
    for (tagARC *a = (tagARC *)b->field_8; a; a = a->next) {
        PogoTuple *tt = a->block->last->prev;
        if (tt->kind == 0x13)
            total += ((__int64)a->countHi << 32) | a->countLo;
        else
            total += PogoFgBackArcCount(a);
    }
    return total;
}
