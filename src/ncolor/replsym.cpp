// Choosing a replacement symbol for a value that spans two ranges.
#include "fleet/ncolor_s003.h"

struct SymRange {
    SymRange *next;                                 // 0x0
    char pad[4];
    SymRange *link;                                 // 0x8
    char pad2[0x14];
    int field_24;                                   // 0x24
    int field_28;                                   // 0x28
};

extern "C" int NColMdCanEnregType(void *);
extern "C" tagSYM *SymMakeEquiv(void *, int, int, int);

// @ 0x1008f7b0 open regalloc: the original starts with push ebx and holds the range pointers in different registers
tagSYM *NColGetReplacementSym(tagSYM *a, tagSYM *b)
{
    SymRange *sa = (SymRange *)a;
    SymRange *sb = (SymRange *)b;
    if (sa->field_24 == sb->field_24)
        return b;
    SymRange *best = sa;
    SymRange *p = sa->link;
    while (p) {
        if (p == sa) {
            SymMakeEquiv(sb, sa->field_24, sa->field_28 - best->field_28, 0);
            break;
        }
        if (sa->field_28 >= p->field_24 + p->field_28) {
            p = p->link;
            continue;
        }
        if (p->field_28 >= sa->field_24 + sa->field_28) {
            p = p->link;
            continue;
        }
        if (p->field_24 <= best->field_24) {
            p = p->link;
            continue;
        }
        if (NColMdCanEnregType(p))
            best = p;
        p = p->link;
    }
    return (tagSYM *)best;
}
