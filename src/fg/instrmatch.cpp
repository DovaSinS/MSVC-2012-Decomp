// Matching two tuples for machine-instruction equivalence.
#include "tuple.h"

extern unsigned char __fastcall LeafListsAreEquivalent(void *a, void *b);
extern Tuple *__fastcall HasBranchLabel(Tuple *t);
extern unsigned char __fastcall FgMdMatchSimpleInstrs(Tuple *a, Tuple *b);
extern unsigned char __fastcall FgPragmasMatch(Tuple *a, Tuple *b);

// @ 0x100b53a0 open other: the build folds the kind dispatch into a jump table and keeps the branch-label result in registers; the original's cold FgPragmasMatch path and the FgMdMatchSimpleInstrs tail are present but placed differently
unsigned char __fastcall FgMdInstrsMatch(Tuple *a, Tuple *b)
{
    unsigned char kind = a->kind;
    if (kind == 0x1a || b->kind == 0x1a)
        return 0;
    if (a->opcode != b->opcode)
        return 0;

    if (kind == 0x16)
        return FgPragmasMatch(a, b);

    if (kind >= 0xc && kind <= 0xd) {
        if ((*(unsigned short *)((char *)a + 0x10) ^ *(unsigned short *)((char *)b + 0x10)) & 0xfff)
            return 0;
        if (!LeafListsAreEquivalent(*(void **)((char *)a + 0x34), *(void **)((char *)b + 0x34)))
            return 0;
        if (!LeafListsAreEquivalent(*(void **)((char *)a + 0x30), *(void **)((char *)b + 0x30)))
            return 0;
        return 1;
    }

    if (kind == 0xd) {
        if (!LeafListsAreEquivalent(*(void **)((char *)a + 0x34), *(void **)((char *)b + 0x34)))
            return 0;
        if (*(int *)((char *)a + 0x48) != *(int *)((char *)b + 0x48))
            return 0;
        if (a->opcode <= 0 || a->opcode >= 0x4f5 || b->opcode <= 0 || b->opcode >= 0x4f5)
            return 0;
        return 1;
    }

    if (kind == 0xe) {
        if (!LeafListsAreEquivalent(*(void **)((char *)a + 0x30), *(void **)((char *)b + 0x30)))
            return 0;
        return *(unsigned char *)((char *)a + 0x40) == *(unsigned char *)((char *)b + 0x40);
    }

    if (kind == 0xf)
        return FgMdMatchSimpleInstrs(a, b);

    if (kind == 0x11) {
        if ((*(unsigned char *)((char *)a + 0xf) ^ *(unsigned char *)((char *)b + 0xf)) & 0x1f)
            return 0;
        if (LeafListsAreEquivalent(*(void **)((char *)a + 0x30), *(void **)((char *)b + 0x30)))
            return 1;
        Tuple *la = HasBranchLabel(a);
        Tuple *lb = HasBranchLabel(b);
        void *symA = la ? *(void **)((char *)*(void **)((char *)*(void **)((char *)la + 0x30) + 0x24) + 0x37) : nullptr;
        void *symB = lb ? *(void **)((char *)*(void **)((char *)*(void **)((char *)lb + 0x30) + 0x24) + 0x37) : nullptr;
        if ((*(unsigned char *)((char *)a + 0xf) ^ *(unsigned char *)((char *)b + 0xf)) & 0x1f || !symA || !symB)
            return 0;
        if (*(void **)((char *)symA + 4) == symB || *(void **)((char *)symB + 4) == symA)
            return 1;
        return 0;
    }

    if (kind == 0x14) {
        if (a->opcode == 0x577)
            return *(int *)((char *)a + 0x3c) == *(int *)((char *)b + 0x3c) &&
                   *(int *)((char *)*(void **)((char *)a + 0x3c) + 0xc) ==
                   *(int *)((char *)*(void **)((char *)b + 0x3c) + 0xc);
        if (a->opcode == 0x580)
            return 1;
        if (a->opcode == 0x581)
            return LeafListsAreEquivalent(*(void **)((char *)a + 0x34), *(void **)((char *)b + 0x34));
    }

    return 0;
}
