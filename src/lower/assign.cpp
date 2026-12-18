// Lowering: turning an assignment into moves, with a fallback for wide or unaligned operands.
#include "globopt.h"

extern int g_103fa7bc;
extern unsigned long Vex_Opcodes[];
extern int tls_index;

unsigned __fastcall LoMOVorLEA(Tuple *t);
unsigned long __fastcall LoUnalignedMoveOpcode(TupleType type);
unsigned __fastcall MapOpcode(unsigned op);
Tuple *__fastcall LoMapAddr(Tuple *t);
Tuple *__fastcall LoMakeTmpVarReg(TupleType type);
Tuple *__fastcall MakeUnary(unsigned opcode, TupleType type, Tuple *src, void *fn, Tuple *where);
Tuple *__fastcall MakeIndir(unsigned opcode, TupleType type, void *base, __int64 off, Tuple *index,
                            unsigned scale, unsigned segment, unsigned disp);
Tuple *__fastcall MakeReg(unsigned opcode, TupleType type, tagSYM *sym);
Tuple *__fastcall Remove(Tuple *t);
void __fastcall SymMakeEquiv(tagSYM *dst, tagSYM *src, TupleType type, unsigned, __int64);
unsigned __fastcall log2(unsigned n);
struct VexState { char pad[0x394]; unsigned flags; };
struct TlsVex { char pad[0x848]; VexState *state; };
extern __declspec(thread) unsigned char tls_0[0x12000];

// @ 0x10146d30 open other: 506 of the 786 bytes are in the cold area and build a long chain of indirect loads; this source covers the same paths but the argument setup and the register plan differ throughout
Tuple *__fastcall LoAssign(Tuple *t)
{
    Tuple *dst = t->dst;
    Tuple *src = t->src;
    unsigned srcOp = LoMOVorLEA(src);
    if (srcOp == 0x114) {
        t->opcode = (int)LoUnalignedMoveOpcode(t->type);
        return t;
    }
    unsigned dstOp = LoMOVorLEA(dst);
    if (srcOp == dstOp) {
        TlsVex *v = (TlsVex *)((char *)tls_0 + 8);
        if (!(v->state->flags & 0x10000000)) {
            t->opcode = (int)srcOp;
            return t;
        }
        if (srcOp > 0x4f3 && srcOp - 1 <= 0x4f3)
            srcOp = Vex_Opcodes[srcOp - 1];
        t->opcode = (int)srcOp;
        return t;
    }

    TupleType ty = t->type;
    unsigned srcSize = 1u << (ty.bits & 0x3f ? (ty.bits >> 0x3c) & 0x1f : 0);
    unsigned dstSize = 1u << ((dst->type.bits >> 0x3c) & 0x1f);
    if (srcSize == dstSize && (ty.bits & 0xfff) == dstSize) {
        t->opcode = (int)LoMOVorLEA(dst);
        t->opcode = (int)MapOpcode(t->opcode);
        return t;
    }

    Tuple *mappedSrc = LoMapAddr(src);
    Tuple *mappedDst = LoMapAddr(dst);
    Tuple *tmp1 = LoMakeTmpVarReg(ty);
    Tuple *tmp2 = LoMakeTmpVarReg(ty);
    Tuple *load1 = MakeUnary((unsigned)LoMOVorLEA(mappedSrc), ty, mappedSrc, 0, t);
    Tuple *load2 = MakeUnary((unsigned)LoMOVorLEA(mappedDst), ty, mappedDst, 0, t);
    (void)load1;
    (void)load2;

    unsigned n = srcSize;
    unsigned shift = log2(n);
    Tuple *reg = MakeReg(0x4fb, ty, tmp1->sym);
    Tuple *indir1 = MakeIndir(0x4fe, ty, reg, 0, 0, 0, 0, 0);
    Tuple *indir2 = MakeIndir(0x4fe, ty, reg, 0, 0, 0, 0, 0);
    Tuple *mv1 = MakeUnary(0x13b, ty, indir1, 0, t);
    Tuple *mv2 = MakeUnary(0x13b, ty, indir2, 0, t);
    (void)mv1;
    (void)tmp2;
    (void)shift;
    Tuple *last = mv2;
    Remove(t);
    return last;
}
