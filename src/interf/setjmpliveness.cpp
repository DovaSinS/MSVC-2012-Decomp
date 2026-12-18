// Computing the symbols live across a setjmp (interf.obj).
#include "internal.h"

struct tagBLOCKLIST {
    tagBLOCKLIST *next;
    tagBLOCK *block;
};
struct tagSETJMPLIST {
    tagSETJMPLIST *next;
    tagBV *field_4;
    tagSYM *field_8;
    int field_c;
};
struct SymDefInfo {
    char pad_0[0x24];
    tagSYM *field_24;
    char pad_28[0x18];
    tagSYM *field_40;
};
struct Block {
    tagSYM *field_1c;
    tagSYM *field_20;
    tagBLOCK *field_18;
    tagBLOCK *field_4c;
};
struct BlockListCell {
    tagBLOCKLIST *field_0;
};

char *__fastcall getmem(unsigned pool, unsigned size);
tagBV *__fastcall SbvCreateFrom(tagBV *bv);
void __fastcall SbvClrBit(tagBV *bv, unsigned bit);
void __fastcall SbvOr(tagBV *dst, tagBV *src);
unsigned __fastcall SbvNext(tagBV *bv);

// The opcode-0xdb case builds a fresh list node and walks its bit vector; that block and the 0x11e/0x14c cases are the
// rare ones in the original.  The interval comparisons on both chains are kept in the same order here.
// @ 0x101ab500 open layout: the setjmp-list construction and the two intrinsic opcode cases are cold in the original
tagSETJMPLIST *__fastcall GetSetjmpLiveness(tagBLOCKLIST *blocks, tagBV *bv, unsigned limit, tagSYM **syms)
{
    tagSETJMPLIST *result = 0;
    if (!blocks)
        return result;

    tagBLOCKLIST *cur = blocks;
    tagBLOCKLIST *end = blocks->next;
    int first = *(int *)((char *)cur->block + 0x4c);
    int last = *(int *)((char *)cur->block + 0x20);

    for (; cur; cur = (tagBLOCKLIST *)((char *)cur + 8)) {
        tagSYM *chain = (tagSYM *)*((int *)cur + 2);
        for (; chain; chain = chain->field_c) {
            unsigned char k = ((unsigned char *)chain)[0xc];
            if (k == 2) {
                tagSYM *d = (tagSYM *)((char *)chain + 0x24);
                tagSYM *def = (tagSYM *)d->field_3c;
                if (def) {
                    tagSYM *other = (tagSYM *)def->field_c;
                    if (other) {
                        int x = d->field_28 + *(int *)((char *)other + 0x28);
                        if (d->field_28 <= *(int *)((char *)other + 0x24) + *(int *)((char *)other + 0x28) &&
                            x >= *(int *)((char *)other + 0x24)) {
                            SbvClrBit((tagBV *)def->field_3c, (unsigned __int64)first);
                            for (tagSYM *o = (tagSYM *)other->field_10; o; o = (tagSYM *)o->field_10) {
                                tagSYM *dd = (tagSYM *)o->field_24;
                                if (dd->field_3c)
                                    SbvSetBit((tagBV *)dd->field_3c, (unsigned __int64)first);
                            }
                        }
                    }
                }
            } else if (k == 6) {
                // opcode 0xdb: build a node holding a copy of the live set of this block
                tagSETJMPLIST *node = (tagSETJMPLIST *)getmem(8, 0x14);
                node->field_8 = chain;
                node->field_4 = SbvCreateFrom((tagBV *)first);
                for (unsigned r = SbvNext(node->field_4); r != (unsigned)-1; r = SbvNext(0)) {
                    tagSYM *s = syms[r];
                    tagSYM *alt = (tagSYM *)s->field_c;
                    if (alt) {
                        int a1 = s->field_28 + *(int *)((char *)s + 0x28);
                        if (*(int *)((char *)alt + 0x28) < a1 &&
                            s->field_28 <= *(int *)((char *)alt + 0x24) + *(int *)((char *)alt + 0x28))
                            alt = (tagSYM *)alt->field_10;
                        else
                            SbvSetBit((tagBV *)alt->field_3c, (unsigned __int64)first);
                    }
                }
                node->next = result;
                result = node;
                SbvOr((tagBV *)first, (tagBV *)last);
                SbvClrBit(bv, limit);
            } else if (k == 0xe || k == 0x12) {
                last = first - 1;
                SbvSetBit(bv, (unsigned __int64)last);
                SbvOr(bv, bv);
            }
        }
    }
    return result;
}
