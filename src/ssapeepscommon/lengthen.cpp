#include "ssa.h"

extern __declspec(thread) unsigned *tls_113f4;

Tuple *__fastcall PpSsaFindDef(Tuple *use, Tuple **definition);
unsigned __fastcall Init(unsigned *out, unsigned width, unsigned count);
SsaRegister *__fastcall RegGetSubReg(unsigned addr, int lo, int hi, int extra);

// Extend a narrow comparison to a wider one when the compared value comes
// from a single-use sign-extending definition.
// @ 0x1019c060 open layout: the original keeps the opcode dispatch and the value-range checks in a cold piece; the build leaves them in the hot path
int __fastcall PpSsaLengthenCompare(Tuple *t, Tuple **out)
{
    if ((t->type & 0xfff) != 2)
        return 0;
    Tuple *src = t->src;
    Tuple *next = src->next;
    if (!next || next->kind != 7 || src->kind != 1 || !src->reg || src->reg->kind != 1)
        return 0;
    Tuple *def;
    Tuple *d = PpSsaFindDef(src, &def);
    if (!d || (def->type & 0xfff) < 4)
        return 0;
    int v = next->field_28;
    int w = next->field_2c;
    unsigned op = d->opcode;
    if (op == 0xa) {
        if (v > 0x7f || w != 0 || v < 0)
            return 0;
    } else if (op == 0x15b || op == 0x15d) {
        if (v < -0x80 || w < 0 || w > 0 || v > 0x7f)
            return 0;
    } else if (op == 0x15e) {
        if (w != -1 || v < -0x80)
            return 0;
    } else if (op == 0x160) {
        if (w != 0 || v < 0)
            return 0;
    } else {
        return 0;
    }
    unsigned type = 0;
    unsigned bits = (t->type >> 12) & 0x1f;
    if (bits == 1)
        return 0;
    Init(&type, bits, 4);
    t->type = type;
    src->type = type;
    next->type = type;
    unsigned addr = tls_113f4[0] + src->reg->number * 0x64;
    src->reg = RegGetSubReg(addr, 0, 0x20, 0);
    *out = t;
    return 1;
}
