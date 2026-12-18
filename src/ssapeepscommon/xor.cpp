#include "ssa.h"

struct SsaDefUses { unsigned count; unsigned capacity; void *list; };
extern __declspec(thread) SsaDefUses *tls_114cc;
extern const unsigned long RegAttrib[];

void __fastcall SsaRemoveUse(unsigned id, Tuple *use);
void __fastcall PpSsaTupRemove(Tuple *);

// Turn x ^ x into zero when the two sources are the same register-defined
// value and no intervening use keeps it alive.
// @ 0x1019f400 open layout: the original sends the opcode and use-list checks to a cold piece; the build keeps them in the main chain
int __fastcall PpSsaXOR(Tuple *t, Tuple **out)
{
    Tuple *dst = t->dst;
    Tuple *src = t->src;
    Tuple *next = src->next;
    if (dst->kind != 1 || !dst->reg || dst->reg->kind != 1)
        return 0;
    if (src->kind != 1 || !src->reg || src->reg->kind != 1)
        return 0;
    if (next->kind != 1 || !next->reg || next->reg->kind != 1)
        return 0;
    unsigned a = dst->reg->number;
    unsigned b = src->reg->number;
    unsigned c = next->reg->number;
    if (a != c || a != b)
        return 0;
    if (RegAttrib[src->reg->number] & 4)
        return 0;
    if (!dst->prev)
        return 0;
    unsigned id = dst->field_14 >> 2;
    SsaDefUses *du = &tls_114cc[id];
    if (!du || du->count == 0)
        return 0;
    Tuple *use = ((Tuple **)du->list)[0];
    unsigned op = use->opcode;
    if (op != 0x159 && op != 0x5e && op != 0x62 && op != 0x13b &&
        op != 0x14c && op != 0x14f && op != 0x328 && op != 0x33c)
        return 0;
    for (unsigned i = 0; i < du->count; ++i) {
        Tuple *u = ((Tuple **)du->list)[i];
        if (u->src && u->src->kind == 1)
            SsaRemoveUse(id, u);
        u->prev = 0;
    }
    *out = t->next;
    PpSsaTupRemove(t);
    return 1;
}
