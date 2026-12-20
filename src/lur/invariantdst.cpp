// LurInvariantDst (lur.obj), moved from lur/targets.cpp so that it can use the real register attribute table (one
// 32-bit word per register: the original reads `[eax*4 + RegAttrib]`) without changing the placeholder the other
// functions of targets.cpp are measured with.
#include "lur.h"

int __fastcall LurIsInstrInLoop(tagLOOP *loop, Tuple *t);
int __fastcall LurInvariantSrc(tagLOOP *loop, Tuple *t);
extern const unsigned long RegAttrib[];            // ?RegAttrib@@3QBKB

// @ 0x1004a570 open 93% layout: logic read off the branch targets (pass 9); left the delayed push esi and the profile's block order (reg test in a cold piece, loop not rotated)
int __fastcall LurInvariantDst(tagLOOP *loop, Tuple *t)
{
    unsigned char kind = t->kind;
    unsigned mask = 1u << kind;
    if (((mask & 0x60) || kind == 2) && ((int)t->block & 0x2100))
        return 0;
    if (!(mask & 6))
        return 0;
    if (kind == 1) {
        char *r = (char *)t->reg;
        if (r && r[8] == 1 && (RegAttrib[*(int *)(r + 0x20)] & 4))
            return 0;
    }
    Tuple *s = t->ud_link;
    if (!s)
        return 0;
    if (!LurIsInstrInLoop(loop, s))
        return 1;
    if (s->opcode == 0x529 || s->dst->next)
        return 0;
    if (Tuple::QuerySideEffectHelper(s, 1))
        return 0;
    for (Tuple *src = s->src; src; src = src->next)
        if (!LurInvariantSrc(loop, src))
            return 0;
    return 1;
}
