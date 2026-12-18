// Optimisation passes over the instruction list.
#include "fleet/tuple_s076.h"

// Helpers whose bodies live in the DLL; only their signatures are needed here.
 unsigned char __fastcall EquivType(TupleType *a, TupleType *b);
 static Tuple *UnlinkSrcStatic(Tuple *instr, Tuple *leaf);
 static Tuple *InsertAfterLeafStatic(Tuple *instr, Tuple *after, Tuple *leaf);
 Tuple *__fastcall OptLiftSrc(Tuple *instr, Tuple *src);
 Tuple *__fastcall OptLeftWeightTree(Tuple *t);
 Tuple *__fastcall OptRebuildTuples(Tuple *t);
 Tuple *__fastcall OptInsertConvert(Tuple *instr, Tuple *src);
 void __fastcall Init(Tuple *out, unsigned a, unsigned b, unsigned c);
 void __fastcall SymMakeEquiv(Tuple *sym, unsigned a, unsigned b);
 void __fastcall MapOpcode(Tuple *instr, unsigned code);
 void __fastcall ReplaceSrc(Tuple *instr, Tuple *src);
 void __fastcall Remove(Tuple *instr);
 unsigned short __fastcall OptDemotedIntrinsicNum(Tuple *t);
 Tuple *__fastcall FindUse(Tuple *t, Tuple **out);
 Tuple *__fastcall OptDoubleConstMakeSingle(Tuple *t);

// The symbol reached through field_24; its low type bits are at +0x24.
struct OptSym {
    TupleType type;
    int field_4;
    int field_8;
    int field_c;
    int field_10;
    int field_14;
    int field_18;
    int field_1c;
    int field_20;
    unsigned low_type;
};

// An instruction with the demoted-intrinsic field at +0x48.
struct OptInstr {
    int pad[18];
    unsigned short intrinsic;
};

// @ 0x101dd5d0 exact
unsigned short __fastcall OptDemotedIntrinsicNum(Tuple *t)
{
    unsigned short v = ((OptInstr *)t)->intrinsic;
    switch (v) {
    case 0x11: return 0x10;
    case 0x18: return 0x17;
    case 0x5d: return 0xe6;
    case 0x61: return 0x60;
    case 0x65: return 0x64;
    case 0x69: return 0x68;
    case 0x6b: return 0x6a;
    case 0x6f: return 0x6e;
    case 0x73: return 0x72;
    case 0x7f: return 0x7e;
    case 0x81: return 0x80;
    case 0x83: return 0x82;
    case 0x85: return 0x84;
    case 0x87: return 0x86;
    case 0x89: return 0x88;
    case 0x8b: return 0x8a;
    case 0xae: return 0x150;
    case 0xc3: return 0xe7;
    case 0xc4: return 0xe8;
    default: return 0;
    }
}

// @ 0x101ddd50 open frame: the build omits saving ecx in the prologue (66 bytes, build 64)
void __fastcall OptPopOpr(Tuple *instr, Tuple *leaf, Tuple *newLeaf)
{
    if (instr) {
        Tuple *prev = Tuple::FindLeafPrev(instr->src, leaf);
        Tuple::UnlinkSrc(instr, leaf);
        if (prev)
            Tuple::InsertAfterLeaf(instr, prev, newLeaf);
        else {
            newLeaf->next = instr->src;
            instr->src = newLeaf;
        }
    }
}

// @ 0x101de130 open regalloc: the build saves ebx/esi later and reverses the operands of xor
void __fastcall OptRemoveLengthenShorten(Tuple *instr, Tuple *src)
{
    if (instr->opcode != 0x514)
        return;
    Tuple *dst = instr->src;
    if (dst->opcode != 0x514)
        return;
    unsigned short a = (unsigned short)(dst->type.bits & 0xfff);
    unsigned short b = (unsigned short)(instr->type.bits & 0xfff);
    if (b >= a)
        return;
    if (!EquivType(&instr->type, &dst->src->type))
        return;
    unsigned wa = instr->type.bits;
    unsigned wb = *(unsigned *)&dst->type;
    unsigned delta = wb ^ wa;
    if (delta & 0x1f000)
        return;
    Tuple *r = OptLiftSrc(instr, src);
    OptLiftSrc(r, src);
}

// @ 0x101de1d0 open regalloc: the build holds instr in edi and prev in esi, the original the other way round; it also emits test where the original emits and
Tuple *__fastcall OptTreeToTuples(Tuple *t)
{
    Tuple *tree = OptLeftWeightTree(t);
    Tuple *instr = OptRebuildTuples(tree);
    unsigned mask = (1u << instr->kind) & 0xffe;
    if (mask) {
        Tuple *sym = (Tuple *)instr->field_24;
        Tuple *prev = (Tuple *)(*(int *)((char *)sym + 0x18));
        Tuple *use = 0;
        FindUse(prev, &use);
        use->field_28 = instr->field_28;
        Tuple::Free(instr);
        return prev;
    }
    return instr;
}

// @ 0x101dd9e0 open other: jump table through g_101ddae8 / g_101ddaf8 needs the table data
Tuple *__fastcall OptLengthenShorten(Tuple *instr, Tuple *a)
{
    (void)instr; (void)a;
    return 0;
}

// @ 0x101dd6a0 open other: TLS state and several chained symbol rewrites
void __fastcall OptEliminateFloatIntrinCvts(Tuple *instr)
{
    (void)instr;
}

// @ 0x101dd810 open other: TLS state, EquivType checks and SymMakeEquiv
Tuple *__fastcall OptFoldConvert(Tuple *instr, Tuple *a)
{
    (void)instr; (void)a;
    return 0;
}

// @ 0x101ddb30 open other: large opcode switch with OptRemoveCvt calls
Tuple *__fastcall OptPopFloatConvert(Tuple *instr, Tuple *a, Tuple *b)
{
    (void)instr; (void)a; (void)b;
    return 0;
}

// @ 0x101ddda0 open other: large opcode switch with Init/SymMakeEquiv calls
Tuple *__fastcall OptPopShortenConvert(Tuple *instr, Tuple *a)
{
    (void)instr; (void)a;
    return 0;
}
