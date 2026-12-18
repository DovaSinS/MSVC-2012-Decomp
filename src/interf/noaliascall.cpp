// Interference of calls and restrict dereferences through pointer arguments.
#include "internal.h"

extern __declspec(thread) int tls_index;

struct ItfArgInfo {
    char pad_0[0xb];
    unsigned char field_b;
    char pad_c[0xc];
    int field_18;
};
struct ItfListEntry {
    ItfListEntry *next;
    tagSYM *item;
};
extern __declspec(thread) ItfListEntry *tls_ebe8;

unsigned __fastcall IndirPasAux(tagSYM *item, tagBV *bv, unsigned arg, tagBLOCK *block, int *out);
unsigned __fastcall ItfIntrinArgInterf(Tuple *t, tagBV *bv, unsigned arg, tagBLOCK *block);

// @ 0x101ac550 exact
void __fastcall ItfAddRestrictUserVarDerefSideEffectBarrier(Tuple *t, tagBV *bv, unsigned arg, tagBLOCK *block)
{
    // The slot of the second field is what IndirPasAux gets; the frame is 4 bytes bigger than one int would need.
    struct { int a, b; } out;
    for (ItfListEntry *e = tls_ebe8; e; e = e->next) {
        if (e->item->byte_8 != 4) {
            unsigned pas = IndirPasAux(e->item, bv, arg, block, &out.b);
            Tuple::AppendDstSymSet(t, pas);
            Tuple::AppendSrcSymSet(t, pas);
        }
    }
}

// @ 0x101a06d0 open layout: the original keeps the loop with its test at the top (the next-pointer step sits before the body, jumping back) and pushes esi in the prologue; every source shape tried (for, while with continue, do-while, for(;;), volatile kind read) rotates the loop and pushes esi after the first test. Not provable here: c2scope not set up
void __fastcall ItfBuildNoAliasCallInterf(Tuple *t, tagBV *bv, unsigned arg, tagBLOCK *block)
{
    for (Tuple *s = t->src; s; s = s->next) {
        if ((1 << s->kind) & 6) {
            ItfArgInfo *info = (ItfArgInfo *)s->field_24;
            if (info->field_18 && (info->field_b & 0x20)) {
                unsigned pas = ItfIntrinArgInterf(s, bv, arg, block);
                Tuple::AppendDstSymSet(t, pas);
                Tuple::AppendSrcSymSet(t, pas);
            }
        }
    }
}
