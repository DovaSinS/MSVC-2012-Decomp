// Whether a tuple's symbol has an increment that is not a basic induction update.
#include "tuple.h"

struct IncNode {
    IncNode *next;                                 // 0
    tagSYM *sym;                                   // 4
};

struct tagSYM {
    char pad_0[0x25];
    unsigned char field_25;                        // 0x25
    char pad_26[0x36];
    IncNode *uses;                                 // 0x5c
};

// @ 0x101a2900 forced 0,3,4,1,2,6,7,5
unsigned char __fastcall LoptHasNonBasicIncrement(Tuple *t)
{
    for (IncNode *p = t->sym->uses; p; p = p->next)
        if (p->sym->field_25 != 4)
            return 1;
    return 0;
}
