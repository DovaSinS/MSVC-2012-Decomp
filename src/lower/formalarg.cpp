// Allocate a hardware register to a formal argument of a function.
#include "globopt.h"

extern int g_100068d8[];
extern int g_100068e8[];
extern int g_103fa7b8;
extern int FWvmSafe;
extern char g_1003efe0[];

struct ArgState {
    unsigned char pad0[0x113f4];
    char *regtemps;
    unsigned char pad1[0x116b4 - 0x113f8];
    int field_116b4;
};
extern __declspec(thread) ArgState tls_argstate;

unsigned __fastcall LoFindArgReg(tagFUNC *fn);
tagSYM *__fastcall RegGetSubReg(tagSYM *reg, tagSYM *scratch, int regno, int sub);
unsigned long __fastcall LoMoveOpcode(TupleType type, unsigned long size);
unsigned long __fastcall MapOpcode(unsigned long op);
int __fastcall SSGetPASIndex(void *pas);
Tuple *__fastcall MakeIndir(unsigned long op, TupleType type, tagSYM *sym, unsigned long disp,
                            Tuple *where, int a, int b);
void __fastcall assert(int line, void *file);

static char *__fastcall argRegTemp(int reg, int high)
{
    int idx = high ? g_100068e8[reg] : g_100068d8[reg];
    return tls_argstate.regtemps + idx * 0x64;
}

// @ 0x10064e40 open layout: profiled; the preallocated-register and exception cases were moved cold.
unsigned long __fastcall LoAllocFormalArgReg(tagFUNC *fn, Tuple *t, Tuple *a, Tuple *b,
                                             int *out, Tuple **outTuple)
{
    TupleType ty = t->type;
    if ((ty.bits & 0x1f000) == 0x5000)
        return 0;

    int regNo;
    if (tls_argstate.field_116b4 < 4) {
        regNo = tls_argstate.field_116b4++;
        if (regNo == -1)
            return 0;
    } else {
        regNo = LoFindArgReg(fn);
        if (regNo == (unsigned)-1)
            return 0;
    }

    char *reg = argRegTemp(regNo, (ty.bits & 0x1f000) == 0x5000);
    tagSYM *sub = RegGetSubReg((tagSYM *)reg, 0, ty.bits & 0xfff, 0);
    unsigned long mvOp = LoMoveOpcode(ty, 0x2c);

    Tuple *first = Tuple::MakeReg(MapOpcode(0x4fb), ty, sub, sub);
    if (!first)
        return 0;
    first->type = ty;

    Tuple *baseReg = Tuple::MakeReg(MapOpcode(0x4fb), ty,
                                    (tagSYM *)(tls_argstate.regtemps + 0x1f4),
                                    (tagSYM *)(tls_argstate.regtemps + 0x1f4));
    if (!baseReg)
        return 0;

    Tuple *ind = MakeIndir(0x4ff, ty, baseReg->reg, g_103fa7b8, t, 0, 0);
    Tuple *mv = Tuple::MakeUnary(mvOp, ty, first, ind, Tuple::InsertAfter, t);

    tagSYM *owner = *(tagSYM **)((char *)fn + 0x24);
    if (owner && !(owner->field_20 & 2)) {
        owner->field_20 |= 2;
        if (!*(void **)((char *)owner + 0x10)) {
            Tuple *d = mv->dst;
            *(unsigned int *)((char *)d + 0x1c) |= 0x2000;
        }
    }

    if (out) {
        *out = 8;
        *(unsigned short *)out = *(unsigned short *)((char *)t + 0x20);
    }
    if (outTuple)
        *outTuple = mv;
    return mvOp;
}
