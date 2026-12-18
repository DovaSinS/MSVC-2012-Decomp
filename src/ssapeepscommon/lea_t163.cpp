#include "ssa.h"

extern __declspec(thread) unsigned tls_1073c;

int __fastcall PpSsaCanRewrite(Tuple *, Tuple *);

// Try to rewrite an LEA whose two register operands differ only in their
// register numbers and whose source has a single def-use link.
// @ 0x100793c0 open layout: the original places the PpSsaCanRewrite failure paths in a cold piece; the build keeps them inline
int __fastcall PpSsaTryRewriteLea(Tuple *t, Tuple **out)
{
    if (tls_1073c != 1)
        return 0;
    Tuple *dst = t->dst;
    if (!dst || dst->kind != 1 || !dst->reg || dst->reg->kind != 1)
        return 0;
    Tuple *src = t->src;
    if (((1u << src->kind) & 0x60) == 0)
        return 0;
    if (src->block && (((unsigned)src->block) & 0xf) != 0)
        return 0;
    if (src->field_34)
        return 0;
    if (src->field_2c != 0)
        return 0;
    Tuple *other = src->src;
    if (!other || other->kind != 1 || !other->reg || other->reg->kind != 1)
        return 0;
    unsigned a = other->reg->number;
    unsigned b = dst->reg->number;
    if (a == b)
        return 0;
    if (!PpSsaCanRewrite(t, dst))
        return 0;
    Tuple *d = src->dst;
    if (!d || d->kind != 1 || !d->reg || d->reg->kind != 1)
        return 0;
    if (d->reg->number == b)
        return 0;
    if (!PpSsaCanRewrite(t, d))
        return 0;
    *out = t;
    return 1;
}
