// build: /GS
#include "ssa.h"

struct V32 { unsigned int words[8]; };

int __fastcall PpSsaIsVectorConstant(Tuple *t, V32 *out);
int __fastcall PpSsaPackedFpConstFold(Tuple *t, V32 *a, V32 *b, V32 *c);
void __fastcall Init(V32 *out, unsigned base, unsigned low);
Tuple *__fastcall MscMakeVectorConstTuple(V32 *v);
unsigned __fastcall MapOpcode(unsigned op);
void __fastcall SsaRemoveAllUses(Tuple *t);
void __fastcall RemoveSrc(Tuple *t, Tuple *src);
void __fastcall PrependSrc(Tuple *t, Tuple *src);
void __fastcall SsaAddAllUses(Tuple *t);

// @ 0x101adda0 open layout: the cold blocks are placed in the profile's order; the opcode decision tree and the Init call's stack temporary are not reproduced byte-for-byte
int __fastcall PpSsaPackedFloatOp(Tuple *t, Tuple **out)
{
    V32 c, b, a;
    unsigned low = t->type & 0xfff;
    if (!PpSsaIsVectorConstant(t->src, &a))
        return 0;
    Tuple *second = t->src->next;
    if (!PpSsaIsVectorConstant(second, &b))
        return 0;
    if (PpSsaPackedFpConstFold(t, &a, &b, &c))
        return 0;
    unsigned base = (t->dst->type >> 12) & 0x1f;
    Init(&c, base, low);
    Tuple *n = MscMakeVectorConstTuple(&c);
    if (t->dst->kind != 1) return 0;
    SsaRegister *reg = t->dst->reg;
    if (!reg || reg->kind != 1) return 0;
    unsigned op = t->opcode;
    unsigned newop = 0x326;
    switch (op) {
        case 4: case 0x164: case 0x410: newop = 0x13d; break;
        case 5: case 0x329: newop = 0x13c; break;
        case 0x78: newop = 0x13c; break;
        case 0x411: newop = 0x13d; break;
        case 0x2d6: case 0x32: case 0x3d: case 0x94: newop = 0x327; break;
        case 0x33: case 0x3e: case 0x95: newop = 0x327; break;
        default: newop = 0x326; break;
    }
    t->opcode = MapOpcode(newop);
    SsaRemoveAllUses(t);
    RemoveSrc(t, t->src->next);
    RemoveSrc(t, t->src);
    PrependSrc(t, n);
    SsaAddAllUses(t);
    *out = t->udLink;
    return 1;
}
