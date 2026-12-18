// Finding a run of unique definitions, SSA peepholes.
// build: ltcg
#include "tuple.h"

extern Tuple *__fastcall PpFindUniqueDef(Tuple *t, Tuple *limit, Tuple *extra);

// The real callee reads only its first argument; let the link drop the others.
__declspec(noinline) Tuple *__fastcall PpFindUniqueDef(Tuple *t, Tuple *, Tuple *)
{
    return t;
}

// @ 0x1019f720 open regalloc: the original keeps the count pointer in ebx and the running tuple in esi, with no stack frame beyond the three saved registers (121 bytes); the build reloads both pointers after the call and carries an extra stack slot (129 bytes)
Tuple *__fastcall PpFindUniqueDefSequence(Tuple *t, Tuple *limit, Tuple **out, int *count, int flag)
{
    Tuple *p = t;
    for (;;) {
        Tuple *def = PpFindUniqueDef(p, limit, 0);
        if (!def)
            return 0;
        if (flag && def->opcode != 0x13b)
            return p;
        if (*count >= 8)
            return 0;
        out[(*count)++] = def;
        if (def->opcode != 0x13b)
            return def;
        Tuple *src = def->src;
        if (!src)
            return 0;
        if (flag) {
            if (src->kind != 1)
                return def;
            Tuple *reg = (Tuple *)src->field_28;
            if (!reg || reg->kind != 1)
                return def;
        } else {
            if (src->kind == 7)
                return def;
        }
        p = def;
    }
}
