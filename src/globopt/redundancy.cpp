// Deciding whether a store is redundant and whether a symbol is available.
#include "globopt.h"

unsigned char __fastcall GoptIsSymAvail(tagSYM *sym);

// The record reached through sym->field_1c that describes the pending store.
struct tagStoreSite {
    int field_0;
    int field_4;
    int field_8;
    Tuple *leaf;
};

// @ 0x10156870 forced 0,7,8,1,2,3,4,5,6
unsigned char __fastcall GoptIsRedundantStore(Tuple *a, Tuple *b)
{
    Tuple *dst = a->dst;
    if (dst->kind == 6) {
        if (((1u << b->kind) & 6) != 0) {
            tagSYM *sym = b->sym;
            tagStoreSite *site = (tagStoreSite *)sym->field_1c;
            if (site) {
                if (GoptIsSymAvail(sym)) {
                    if (site->field_4 == 0x512) {
                        if (!Tuple::CmpLeafs(dst, site->leaf))
                            return 1;
                    }
                }
            }
        }
    }
    return 0;
}
