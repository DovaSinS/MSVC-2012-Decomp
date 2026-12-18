// Setting dereference bits over a symbol chain.
#include "internal.h"

void FbvSetBit(tagBV *, unsigned long);

// @ 0x101a86a0 open layout: the original splits the rare branch (a >= 0) into an 82-byte cold piece after the return, with the hot chain-walk as the fall-through and ebx saved in the prologue; this build keeps all blocks together with the branches inverted and saves ebx only on the cold path. No /O or ltcg variant moved the blocks. Not provable here: c2scope not set up
void __fastcall SetDerefSymBits(tagSYM *sym, tagBV *bv, int a, int b)
{
    if (a < 0) {
        while (sym) {
            FbvSetBit(bv, (unsigned long)sym->field_3c);
            sym = (tagSYM *)sym->field_10;
        }
    } else {
        int level = sym->field_28;
        if (level < 0) {
            while (sym) {
                FbvSetBit(bv, (unsigned long)sym->field_3c);
                sym = (tagSYM *)sym->field_10;
            }
        } else if (!b) {
            FbvSetBit(bv, (unsigned long)sym->field_3c);
        } else {
            a = level + b;
            tagSYM *s = (tagSYM *)((tagSYM *)sym->field_c)->field_10;
            while (s) {
                if (s->field_28 >= level && s->field_28 < a)
                    FbvSetBit(bv, (unsigned long)s->field_3c);
                s = (tagSYM *)s->field_10;
            }
        }
    }
}
