// Lower a comparison: choose the compare opcode and fix up the condition code for swapped or floating operands.
#include "globopt.h"

extern int tls_index;
extern int FWvmSafe;
extern int g_103fa6fc;
extern char TupCCReverse[];
extern char TupCCUnsigned[];
extern char TupCCSigned[];
extern __declspec(thread) int tls_1073c;

struct CmpState {
    unsigned char pad0[0x850];
    void *field_850;
    unsigned char pad1[0xdccc - 0x854];
    void *field_dccc;
    unsigned char pad2[0x113f4 - 0xddd0];
    char *regtemps;
};
extern __declspec(thread) CmpState tls_cmpstate;

Tuple *__fastcall FindUseSym(Tuple *t, tagSYM *sym, Tuple **out);
unsigned long __fastcall MapOpcode(unsigned long op);
int __fastcall CCPTupCondcode(Tuple *t);
void __fastcall CCPChangeCC(Tuple *t, unsigned char cc);
int __fastcall FPMOperationIsAllowed(int op);
int __fastcall LoCorrectRelativeCCForNanCompare(Tuple *t, unsigned char nan);
void __fastcall PogoMdProbeFloatCmp(Tuple *t, Tuple *use);
int __fastcall FMcompare(Tuple *a, void *flzero);
Tuple *__fastcall LoMakeTmpVarReg(void *type);
tagSYMBOL *__fastcall newlabel();

static unsigned char __fastcall ccOf(Tuple *use)
{
    return (unsigned char)CCPTupCondcode(use);
}

// @ 0x101860b0 open layout: profiled; the floating-point and swapped-operand cases were moved cold.
Tuple *__fastcall LoCmp(Tuple *t)
{
    Tuple *dst = t->dst;
    if (!dst)
        return t;
    dst->reg = (tagSYM *)(tls_cmpstate.regtemps + 0x89e4);

    Tuple *use = FindUseSym(t, dst->reg, 0);
    if (!use)
        return t;
    unsigned long useOp = use->opcode;

    TupleType ty = t->type;
    int base = ty.BaseType();
    unsigned long mvOp = 0;

    if (useOp == 2 || useOp > 0x109) {
        if (useOp > 0x10c) {
            if (useOp == 0x21b) {
                useOp = 0;
            } else if ((1u << base) & 0x1e) {
                mvOp = MapOpcode(0x32);
                t->opcode = mvOp;
            }
        } else if ((1u << base) & 0x1e) {
            t->opcode = MapOpcode(0x32);
            if (!mvOp)
                mvOp = t->opcode;
        }

        unsigned char cc = ccOf(use);
        unsigned char uns = TupCCUnsigned[cc];
        if (uns >= 1 && uns <= 2) {
            mvOp = MapOpcode(0x57 + (uns == 1));
            t->opcode = mvOp;
        } else if (base == 0) {
            mvOp = MapOpcode(0x2a5 + ((ty.bits & 0xfff) == 4));
            t->opcode = mvOp;
        }
        return t;
    }

    // Floating compare: build a branch that materialises the condition, then either a probe or the plain instruction.
    unsigned char cc = ccOf(use);
    unsigned char uns = TupCCUnsigned[cc];
    if (use->kind == 0x11) {
        unsigned char nan = (use->condition >> 5) & 1;
        cc = LoCorrectRelativeCCForNanCompare(t, nan);
        CCPChangeCC(use, cc);
    }

    Tuple *useDst = use->dst;
    Tuple *sym = useDst ? useDst->dst : 0;
    int ccVal = sym ? *(int *)((char *)sym + 0x37) : 0;

    Tuple *tmp = LoMakeTmpVarReg(&g_103fa6fc);
    tmp->reg = (tagSYM *)(tls_cmpstate.regtemps + 0x89e4);
    Tuple::AppendDst(t, tmp);
    Tuple::UnlinkSrc(use, *(Tuple **)((char *)tmp->reg + 0x18));

    Tuple *branch = Tuple::MakeBranch(0xff, 0xd, tmp, use, t, Tuple::InsertAfter,
                                      (Tuple *)(long)ccVal);
    (void)branch;
    if (tls_1073c) {
        PogoMdProbeFloatCmp(t, use);
        return t;
    }

    Tuple *instr = Tuple::MakeInstr(0x10c, ty, 0, t);
    Tuple::AppendSrc(instr, tmp, 0);
    Tuple *tmp2 = LoMakeTmpVarReg(&g_103fa6fc);
    tmp2->reg = (tagSYM *)(tls_cmpstate.regtemps + 0x89e4);
    Tuple::AppendDst(instr, tmp2);
    *(Tuple **)((char *)tmp2->reg + 0x18) = instr;
    Tuple::AppendSrc(use, tmp2, 0);
    CCPChangeCC(use, uns);

    if (t->src->kind == 8 && t->src->next && t->src->next->kind != 6)
        Tuple::SwapSrcs(t);
    else if (t->src->kind == 6 && t->src->next && t->src->next->kind == 8) {
        Tuple *lab = Tuple::MakeLabel(newlabel());
        Tuple::InsertAfter(lab, use);
    }
    return t;
}
