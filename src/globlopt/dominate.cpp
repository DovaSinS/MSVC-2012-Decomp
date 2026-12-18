// Whether a tuple is dominated by one of a symbol's definitions.
#include "tuple.h"

struct DomNode {
    DomNode *next;                                 // 0
    Tuple *instr;                                  // 4
};

struct tagSYM {
    char pad_0[0x5c];
    DomNode *defs;                                 // 0x5c
};

unsigned char __fastcall GoptInstrDominates(Tuple *instr, Tuple *t);

// @ 0x101b1740 forced 0,3,4,6,7/1,2,5
int __fastcall LoptHasDominateDef(Tuple *t, tagSYM *sym)
{
    for (DomNode *p = sym->defs; p; p = p->next)
        if (GoptInstrDominates(p->instr, t))
            return 1;
    return 0;
}
