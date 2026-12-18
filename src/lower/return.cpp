// Lowering: materialising a return value in its architecturally required register.
#include "globopt.h"

extern unsigned g_103e8184, g_103e8188, g_103e818c;
extern int tls_index;

tagSYM *__fastcall RegGetSubReg(tagSYM *reg, int lo, int hi);
Tuple *__fastcall MakePhysReg(unsigned regno, TupleType type);
Tuple *__fastcall LoMOVorLEA(Tuple *t);
Tuple *__fastcall MakeUnary(unsigned opcode, TupleType type, Tuple *src, void *fn, Tuple *where);
Tuple *__fastcall AppendDst(Tuple *t, Tuple *d);
Tuple *__fastcall AppendSrc(Tuple *t, Tuple *s);
Tuple *__fastcall Remove(Tuple *t);

struct TlsRegs { char pad[0x113ec]; void *returnRegs; char pad2[0x116ac - 0x113f0]; void *lastPhysReg; };
extern __declspec(thread) unsigned char tls_0[0x12000];

// @ 0x1018d940 open layout: the three wide-type cases are in the original's cold area and the 15-type case has a short-circuit test on three globals; this build keeps them inline and folds the tests into one condition
Tuple *__fastcall LoReturn(Tuple *t)
{
    TupleType ty = t->type;
    unsigned base = ty.BaseType();
    unsigned low = ty.bits & 0xfff;
    if (ty.bits == g_103e8184 || ty.bits == g_103e8188 || ty.bits == g_103e818c)
        return t;

    bool wide = (base == 14 || base == 15) && low > 0x10;
    Tuple *result;
    if (!wide) {
        TlsRegs *st = (TlsRegs *)tls_0;
        unsigned regno = (base == 5) ? 0x10 : 0x70;
        tagSYM *table = (tagSYM *)((char *)st->returnRegs + regno * 0x64);
        tagSYM *sub = RegGetSubReg(table, (int)(low * 8), 0);
        int phys = *(int *)((char *)sub + 0x20);
        st->lastPhysReg = (void *)phys;
        Tuple *physTuple = MakePhysReg((unsigned)phys, ty);
        result = MakeUnary((unsigned)LoMOVorLEA(t), ty, physTuple, 0, t);
        AppendDst(t, result);
    } else {
        result = MakeUnary((unsigned)LoMOVorLEA(t), ty, t, 0, t);
        AppendDst(t, result);
    }
    for (Tuple *d = t->dst; d; d = d->next) {
        if (d->kind == 1)
            AppendSrc(t, d);
    }
    Remove(t);
    return result;
}
