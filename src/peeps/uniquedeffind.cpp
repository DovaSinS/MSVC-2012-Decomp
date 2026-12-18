// Finding the single definition of a symbol, SSA peepholes.
#include "tuple.h"

struct SymCounts {
    char pad_0[0x40];
    int field_40;
    int field_44;
};

// @ 0x1019f7a0 open regalloc: the original reserves two stack words with push ecx/push ecx, keeps t and s in ecx/edx and the symbol count in edi across FindDef, and branches on the final comparison; the build reserves one word, reloads t, and uses a branchless sub/neg/sbb sequence (115 bytes vs 127)
Tuple *__fastcall PpFindUniqueDef(Tuple *t, Tuple *s)
{
    int one = 1;
    if (!((one << s->kind) & 6))
        return 0;
    SymCounts *sym = (SymCounts *)s->sym;
    int n = sym->field_40;
    if ((unsigned)(n - 1) > (unsigned)one || n != sym->field_44)
        return 0;
    Tuple *def = Tuple::FindDef(t, 0, 0);
    if (!def)
        return 0;
    if (n == one) {
        Tuple *src = def->src;
        if (!src)
            return 0;
        if (!((one << src->kind) & 6))
            return 0;
        if (src->sym != (tagSYM *)sym)
            return 0;
        return def;
    }
    Tuple *dst = t->dst;
    if (!dst)
        return 0;
    if (!((one << dst->kind) & 6))
        return 0;
    if (dst->sym != (tagSYM *)sym)
        return 0;
    return def;
}
