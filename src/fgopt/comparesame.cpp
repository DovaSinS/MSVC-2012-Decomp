// Whether two compare instructions can be merged.
#include "fgopt_local.h"

unsigned char __fastcall FgMdInstrsMatch(Tuple *a, Tuple *b);
unsigned char __fastcall FgCanRemoveLabel(Tuple *t);

#pragma pack(1)
struct UnalignedTuplePtr { char pad[0x37]; Tuple *ptr; };
#pragma pack()

// @ 0x10185d70 open schedule: prologue register choices and Opcode_dope reloads differ
int __fastcall FgAreSameCompare(Tuple *a, Tuple *b, Tuple *c, int d, int e)
{
    if (FgMdInstrsMatch(a, b))
        return 1;
    if (c->kind != 0x11 || c->field_3c != 0)
        return 0;

    unsigned op = (unsigned)a->opcode;
    if (op && op < 0x4f5) {
        __int64 dope = Opcode_dope[op];
        if (dope & (__int64)0x80000000) {
            if (dope & (__int64)0x4000)
                return 0;
            if (dope & (__int64)0x80000)
                return 0;
            if (dope & (__int64)0x80000)
                return 0;
            if (dope & (__int64)0x4000000)
                return 0;
        }
    }
    if (op != (unsigned)b->opcode)
        return 0;
    if (((a->bits ^ b->bits) & 0xfff) != 0)
        return 0;
    if (!Tuple::AreSameFinalLeaf(a->src, b->src->next))
        return 0;
    if (!Tuple::AreSameFinalLeaf(a->dst, b->dst))
        return 0;

    if (a->opcode != 0x32)
        return 1;
    if (Tuple::FindPrevLabelOrInstrBB(c) != a)
        return 0;
    Tuple *next = Tuple::FindNextInstr(c);
    tagSYM *sym1 = (tagSYM *)((Tuple *)c->src->next)->field_28;
    if (Tuple::ListUsesReg(next, sym1))
        return 0;
    Tuple *p = (Tuple *)c->src;
    p = (Tuple *)p->field_24;
    Tuple *after = Tuple::FindNextInstr(((UnalignedTuplePtr *)p)->ptr);
    tagSYM *sym2 = (tagSYM *)((Tuple *)b->dst->next)->field_28;
    if (Tuple::ListUsesReg(after, sym2))
        return 0;
    unsigned cc = c->condition & 0x1f;
    if (TupCCReverse[cc] == 0)
        return 0;
    if (d != 0) {
        FgInvertConditional(a);
        Tuple::SwapSrcs(a);
        return 1;
    }
    if (e == 0)
        return 1;
    return 0;
}
