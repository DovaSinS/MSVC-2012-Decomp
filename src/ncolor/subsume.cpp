// Whether a copy instruction's subsumption point can be ignored.
#include "fleet/ncolor_internal_s003.h"
#include "fleet/ncolor_s003.h"

struct tagSYM {
    char pad[4];
    int field_4;
    char pad2[4];
    void *field_c;
};

struct tagNCOLLIFETIME {
    char pad[0x54];
};

extern __declspec(thread) tagBV *tls_f654[64];
extern "C" int NColMdIsCopyInstr(tagSYM *, unsigned);

// @ 0x101a4af0 open regalloc: the original keeps the sym in ecx and uses byte compares; the build uses movsx and a spill
int NColIgnoreSubsumptionPoint(tagNCOLLIFETIME *life, tagNCOLLIFETIME *other, unsigned position)
{
    tagSYM *sym = (tagSYM *)tls_f654[position];
    if (!NColMdIsCopyInstr(sym, position))
        return 0;
    Tuple *t = *(Tuple **)((char *)sym + 0x34);
    if (*(int *)((char *)t + 4))
        return 0;
    tagSYM *src = *(tagSYM **)((char *)t + 0x24);
    tagSYM *kind = (tagSYM *)*((char *)src + 0xc);
    if (kind != src)
        return 0;
    if (kind != *(tagSYM **)((char *)life + 4))
        return 0;
    if (*(unsigned char *)((char *)t + 0xc) != 1)
        return 0;
    if (*(unsigned *)((char *)t + 0x28))
        return 0;
    Tuple *srcTup = *(Tuple **)((char *)sym + 0x30);
    if (*(unsigned char *)((char *)srcTup + 0xc) != 1)
        return 0;
    if (*(unsigned *)((char *)srcTup + 0x28))
        return 0;
    tagSYM *k2 = *(tagSYM **)((char *)srcTup + 0x24);
    tagSYM *kind2 = (tagSYM *)*((char *)k2 + 0xc);
    if (kind2 != k2)
        return 0;
    if (kind2 != *(tagSYM **)((char *)other + 4))
        return 0;
    return *(unsigned *)((char *)life + 0x50) >= *(unsigned *)((char *)other + 0x50);
}
