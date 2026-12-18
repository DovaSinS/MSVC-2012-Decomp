// Folding a rotate intrinsic whose operands are constants.
#include "globopt.h"

Tuple *MakeIntConst(TupleType type, __int64 value, void *pool);
Tuple *MakeUnary(unsigned long opcode, TupleType type, Tuple *a,
                 void (__fastcall *insert)(Tuple *, Tuple *), Tuple *b);
void UnlinkDst(Tuple *t, Tuple *dst);
void SymSetSyDef(tagSYM *sym, Tuple *t);
void Copy(Tuple *dst, Tuple *src);
extern "C" unsigned long long aullshr(unsigned long long, unsigned);
extern "C" unsigned long long allshl(unsigned long long, unsigned);
extern void *g_103e7930;

static unsigned long long Rotl64(unsigned long long v, unsigned n)
{
    return (v << n) | (v >> (64 - n));
}

// @ 0x101adad0 open schedule: the original uses the profiled layout with the 8-, 16- and 64-bit rotate arms in the cold area and reuses ebx/esi for the two halves; this build keeps one switch and recomputes the halves
Tuple *__fastcall GoptFoldRotate(Tuple *t)
{
    Tuple *a = t->src;
    Tuple *b = a->dst ? a->dst : a->next;
    a = (Tuple *)((tagSYM *)a->sym)->field_18;
    b = (Tuple *)((tagSYM *)b->sym)->field_18;
    if (!a || !b || a->kind != 7 || b->kind != 7)
        return 0;

    unsigned hi = b->field_2c;
    unsigned lo = b->field_28;
    unsigned ahi = a->field_2c;
    unsigned alo = a->field_28;
    unsigned amount = lo;
    unsigned short op = t->intrinNum;

    unsigned long long value = ((unsigned long long)ahi << 32) | alo;
    unsigned long long result;
    if (op == 0x9f) {
        result = Rotl64(value, amount & 0x3f);
    } else if (op == 0x5f5 || op == 0x5f6) {
        unsigned char n = (unsigned char)value;
        result = (op == 0x5f5) ? ((value << n) | (value >> (8 - n)))
                               : ((value >> n) | (value << (8 - n)));
    } else if (op == 0x28d) {
        unsigned n = amount & 0x3f;
        result = (value >> (64 - n) | (value << n));
    } else if (op == 0x28e) {
        unsigned n = amount & 0x3f;
        result = (value << (64 - n) | (value >> n));
    } else if (op == 0x2f) {
        unsigned n = amount & 0xf;
        unsigned short v = (unsigned short)value;
        result = (v << n) | (v >> (16 - n));
    } else if (op == 0x30) {
        unsigned n = amount & 0xf;
        unsigned short v = (unsigned short)value;
        result = (v >> n) | (v << (16 - n));
    } else if (op == 0x31) {
        unsigned n = amount & 7;
        unsigned char v = (unsigned char)value;
        result = (v << n) | (v >> (8 - n));
    } else if (op == 0x32) {
        unsigned n = amount & 7;
        unsigned char v = (unsigned char)value;
        result = (v >> n) | (v << (8 - n));
    } else {
        return 0;
    }

    Tuple *c = MakeIntConst(t->type, (unsigned long long)hi << 32 | result, g_103e7930);
    Tuple *dst = t->dst;
    UnlinkDst(t, dst);
    Tuple *r = MakeUnary(0x510, t->type, c, Tuple::InsertAfter, t);
    if (((1 << dst->kind) & 6) == 0)
        return r;
    tagSYM *sym = (tagSYM *)dst->sym;
    if (!sym->field_18)
        return r;
    if (!((tagSYM *)((Tuple *)sym->field_18)->sym)->field_18)
        sym->field_18 = r;
    else
        SymSetSyDef(sym, r);
    return r;
}
