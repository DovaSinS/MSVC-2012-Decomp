// Vectoriser: demote an integer conversion back to its original form.
#include "vect.h"

extern "C" {
    Tuple *__fastcall FindUse(Tuple *t, Tuple **use);
    void __fastcall SsaRemoveAllUses(Tuple *t);
    Tuple *__fastcall MakeTmpInstrNoSrc(int opcode, void *before, int, int);
    Tuple *__fastcall ReplaceSrc(Tuple *t, Tuple *src);
    Tuple *__fastcall UnlinkSrc(Tuple *t, Tuple *src);
    Tuple *__fastcall AppendSrc(Tuple *t, Tuple *src);
    Tuple *__fastcall Remove(Tuple *t);
    void __fastcall SsaAddAllUses(Tuple *t);
}
extern "C" bool EquivType(const TupleType &a, const TupleType &b);
extern "C" const unsigned InsertBeforeValue = 1;

static bool InMask(unsigned kind, unsigned mask) { return ((1u << kind) & mask) != 0; }
static Tuple *&At24(Tuple *t) { return *(Tuple **)((char *)t + 0x24); }

// @ 0x101620a0 open layout: rare blocks were moved away; the build's register allocation also differs
Tuple *__fastcall VECT_DemoteIntConvert(Tuple *t, int)
{
    if ((unsigned)t->opcode < 0x52c || t->opcode > 0x52e)
        return 0;
    Tuple *src = t->dst;
    if (!InMask(src->kind, 6) || At24(src)->prev == 0)
        return 0;
    Tuple *info = At24(src)->prev;
    if (info->type.bits == 0)
        return 0;
    Tuple *use = 0;
    Tuple *found = FindUse(t, &use);
    if (((unsigned short)src->type.bits & 0xfff) >= ((unsigned short)use->type.bits & 0xfff))
        return 0;
    Tuple *src2 = t->src;
    if (src2 && src2->kind != 7 && InMask(src2->kind, 6) &&
        At24(src2)->prev && ((Tuple *)At24(src2)->prev)->opcode == 0x514) {
        TupleType a, b;
        a.bits = (unsigned)src2->src + 0x10;
        b.bits = (unsigned)use + 0x10;
        if (!EquivType(a, b))
            return 0;
        src2 = src2->next;
    }
    SsaRemoveAllUses(t);
    SsaRemoveAllUses(found);
    Tuple *instr = MakeTmpInstrNoSrc(t->opcode, (void *)InsertBeforeValue, 0, 0);
    instr->dst = use->dst;
    Tuple *newSrc = ReplaceSrc(instr, use->dst);
    (void)newSrc;
    Tuple *p = t->src;
    while (p) {
        SsaRemoveAllUses(p);
        UnlinkSrc(p, p->src);
        Remove(p);
        AppendSrc(instr, p->src);
        p = p->next;
    }
    Tuple *dest = instr->dst;
    dest->dst = instr;
    instr->dst = dest;
    SsaAddAllUses(instr);
    SsaAddAllUses(found);
    Remove(t);
    return instr;
}
