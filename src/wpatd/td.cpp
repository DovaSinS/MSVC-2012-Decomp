// Whole-program analysis of assembly conservativeness.
#include "fleet/tuple_s085.h"

struct tagSYM;
int __fastcall WpaSymIsGlobal(tagSYM *sym);
void __fastcall WpaSetSymNoRestrict(tagSYM *sym);

struct SymRef {
    char pad_0[0xc];
    void *target;
};

// @ 0x101ed140 open regalloc: the original saves edi first and uses esi for the inner operand, the build spills ebx as well
void __fastcall WpaTDMakeAsmConserv(Tuple *p)
{
    if (!p)
        return;
    for (Tuple *outer = p; outer; outer = outer->next) {
        Tuple *e;
        int form = (outer->flags & 1) ? 0 : 1;
        if (form == 0) {
            for (e = outer->src; e; e = e->next) {
                tagSYM *sym = nullptr;
                unsigned char k = e->kind;
                if (k < 2)
                    continue;
                if (k <= 3)
                    sym = (tagSYM *)e->field_24;
                else if (k == 5)
                    sym = (tagSYM *)e->field_2c;
                else
                    continue;
                SymRef *ref = (SymRef *)sym;
                if (ref->target && *(int *)((char *)ref->target + 4)) {
                    if (!WpaSymIsGlobal(sym))
                        WpaSetSymNoRestrict(sym);
                }
            }
            e = outer->dst;
        } else {
            e = outer->src;
        }
        for (; e; e = e->next) {
            tagSYM *sym = nullptr;
            unsigned char k = e->kind;
            if (k == 2)
                sym = (tagSYM *)e->field_24;
            else if (k == 6)
                sym = (tagSYM *)e->field_2c;
            else
                continue;
            SymRef *ref = (SymRef *)sym;
            if (ref->target && *(int *)((char *)ref->target + 4)) {
                if (!WpaSymIsGlobal(sym))
                    WpaSetSymNoRestrict(sym);
            }
        }
    }
}
