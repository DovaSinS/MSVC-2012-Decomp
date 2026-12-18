#include "ssa.h"

extern const long long Opcode_dope[];
extern const long long g_10009fdc[];
extern const unsigned char RegAttrib[];

struct TupleType {
    unsigned bits;
    static bool __fastcall EquivType(const TupleType &a, const TupleType &b);
};

struct RegOp {
    char pad[8];
    unsigned char byte8;
    char pad2[0x17];
    int reg;                 // +0x20
};

extern TupleType g_103e7370, g_103e736c, g_103e7368;
void __fastcall SsaRemoveAllUses(Tuple *);
void __fastcall SsaAddAllUses(Tuple *);
int __fastcall MscIsPackedBitwiseOperationForScalar(Tuple *);

// @ 0x10079530 open regalloc: the original keeps t in edi, the caller's out-pointer in edx and the opcode dope in esi, with a 0xc-byte frame; the build moves the out-pointer and reserves a different frame
int __fastcall PpSsaCanSwapSrcs(Tuple *t, Tuple **which)
{
    int savedFlags;
    unsigned op = t->opcode;
    if (!op || op >= 0x4f5)
        return 0;
    long long dope = Opcode_dope[op];
    savedFlags = (int)g_10009fdc[op];
    (void)savedFlags;
    if (!(dope & 0x1000))
        return 0;
    if (!(dope & 0x40))
        return 0;
    if (dope & 0x80000000)
        return 0;
    if (which != &t->src)
        return 0;
    Tuple *src = t->src;
    Tuple *reg = src->next;
    if (reg->kind != 1)
        return 0;
    RegOp *info = (RegOp *)reg->reg;
    if (!info || info->byte8 != 1)
        return 0;
    unsigned char k = reg->kind;
    if (!((1u << k) & 0x66))
        return 0;
    if (k == 1) {
        RegOp *inner = (RegOp *)reg->reg;
        if (inner && inner->byte8 == k) {
            if (RegAttrib[inner->reg * 4] & 4)
                return 0;
        }
    }
    Tuple *prev = reg->prev;
    if (!prev || src->prev == prev)
        return 0;
    if (dope & 0x10000000) {
        TupleType *ty = (TupleType *)&t->dst->type;
        if (TupleType::EquivType(*ty, g_103e7370))
            return 0;
        if (TupleType::EquivType(*ty, g_103e736c))
            return 0;
        if (TupleType::EquivType(*ty, g_103e7368))
            return 0;
        unsigned short low = (unsigned short)ty->bits;
        unsigned base = (ty->bits >> 12) & 0x1f;
        if (base == 12 && (low & 0xfff) <= 0x10)
            return 0;
        if (base == 13 && (low & 0xfff) <= 0x10)
            return 0;
        if (base == 14 && (low & 0xfff) <= 0x10)
            return 0;
    }
    if (MscIsPackedBitwiseOperationForScalar(t))
        return 0;
    SsaRemoveAllUses(t);
    Tuple::SwapSrcs(t);
    SsaAddAllUses(t);
    return 1;
}
