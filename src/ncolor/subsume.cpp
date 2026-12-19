// Whether a copy instruction's subsumption point can be ignored.
#include "fleet/ncolor_internal_s003.h"
#include "fleet/ncolor_s003.h"

struct tagSYM {
    char pad[0xc];
    tagSYM *home;                                   // 0xc
};

struct tagNCOLLIFETIME {
    int field_0;
    tagSYM *sym;                                    // 0x4
    char pad[0x48];
    int field_50;                                   // 0x50
};

int NColMdIsCopyInstr(Tuple *);

// @ 0x101a4af0 open 94% regalloc: the original reads the tuple from ecx after NColMdIsCopyInstr, which the whole-program link knows leaves it alone; the build saves it in esi
int NColIgnoreSubsumptionPoint(tagNCOLLIFETIME *life, tagNCOLLIFETIME *other, unsigned position)
{
    Tuple *t = tls_f654[position];
    if (!NColMdIsCopyInstr(t))
        return 0;
    Tuple *dst = t->dst;
    if (dst->next)
        return 0;
    tagSYM *sym = (tagSYM *)dst->field_24;
    if (sym->home != sym || sym->home != life->sym || dst->kind != KIND_REG || dst->field_28)
        return 0;
    Tuple *src = t->src;
    if (src->kind != KIND_REG || src->field_28)
        return 0;
    sym = (tagSYM *)src->field_24;
    if (sym->home != sym || sym->home != other->sym)
        return 0;
    return life->field_50 == other->field_50;
}
