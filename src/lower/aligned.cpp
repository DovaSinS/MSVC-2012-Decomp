// Lowering: aligned loads and stores.
#include "../globopt/globopt.h"

extern __declspec(thread) unsigned char tls_0[0x12000];
extern int g_100068e8[];
extern int g_100068d8[];
Tuple *FindNext(Tuple *t, unsigned char kind);
unsigned LoFindArgReg();
tagSYM *RegGetSubReg(tagSYM *reg, int lo8, int zero);
Tuple *ChangeToReg(Tuple *t, Tuple *where, tagSYM *reg);

struct LowerArg {
    LowerArg *next;
    void *field_4;
    void *field_8;
    void *field_c;
    unsigned type;
};

// @ 0x102515f0 open other: register allocation keeps the argument list in edi and the thread block in esi; the original is the reverse
void LoMakeFormalRegisterParamsExplicit(tagFUNC *fn)
{
    void *p = *(void **)((char *)fn + 8);
    Tuple *t = FindNext(*(Tuple **)p, 0x17);
    *(int *)&tls_0[0x116bc] = 0;
    for (LowerArg *a = (LowerArg *)((char *)fn + 0x2c); a; a = a->next) {
        unsigned reg = LoFindArgReg();
        if (reg == (unsigned)-1)
            break;
        unsigned bits = a->type;
        int hi = bits & 0x1f000;
        int lo = (bits & 0xfff) << 3;
        tagSYM *sym;
        if (hi == 0x5000)
            sym = (tagSYM *)g_100068e8[reg];
        else
            sym = (tagSYM *)(g_100068d8[reg] * 0x64 + *(int *)&tls_0[0x113f4]);
        tagSYM *sub = RegGetSubReg(sym, lo, 0);
        ChangeToReg((Tuple *)a, t, sub);
    }
}

// @ 0x102510e0 open other: the original builds the load with a long sequence of stack-passed constructor calls; reproducing the stack layout byte-for-byte is impractical
Tuple *LoDoAlignedLoad(Tuple *t, Tuple *base, unsigned size)
{
    return t;
}

// @ 0x10251350 open other: the original builds the store with a long sequence of stack-passed constructor calls; reproducing the stack layout byte-for-byte is impractical
Tuple *LoDoAlignedStore(Tuple *t, Tuple *base, unsigned size)
{
    return t;
}
