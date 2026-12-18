#include "ssa.h"

struct tagSYM { char pad[0xc]; unsigned long field_c; };
extern const unsigned long RegAttrib[];
extern int __fastcall SymCmpSym(tagSYM *, tagSYM *);

// @ 0x100a3060 open frame: the original keeps a frame pointer and a stack slot and orders the four operand walks differently; the build folds them and uses different registers
int __fastcall PpSsaIndir1Compatible2(Tuple *a, Tuple *b)
{
    if ((((unsigned)a->block ^ (unsigned)b->block) & 0x1c00u) != 0)
        return 0;
    if (((unsigned char)((unsigned)a->block ^ (unsigned)b->block) & 0xfu) != 0)
        return 0;

    if (SymCmpSym((tagSYM *)a->field_2c, (tagSYM *)b->field_2c) != 0) {
        if (!b->src || !a->field_2c)
            return 0;
        if (b->src->kind != (unsigned char)((tagSYM *)a->field_2c)->field_c)
            return 0;
    }

    Tuple *as = a->src, *bs = b->src, *ad = a->dst, *bd = b->dst;

    if (((as != 0) + (bs != 0)) == 1)
        return 0;
    if (((ad != 0) + (bd != 0)) == 1)
        return 0;

    if (as) {
        unsigned char k = as->kind;
        if (((1u << k) & 0x66u) == 0)
            return 0;
        if (k == 1 && as->reg && as->reg->kind == k && (RegAttrib[as->reg->number] & 4))
            return 0;
        Tuple *ap = as->prev;
        if (!ap)
            return 0;
        if (bs) {
            unsigned char k2 = bs->kind;
            if (((1u << k2) & 0x66u) == 0)
                return 0;
            if (k2 == 1 && bs->reg && bs->reg->kind == k2 && (RegAttrib[bs->reg->number] & 4))
                return 0;
            Tuple *bp = bs->prev;
            if (!bp)
                return 0;
            if (((ap->field_14 ^ bp->field_14) & 0xfffffffcu) != 0)
                return 0;
        }
    }

    if (ad) {
        unsigned char k = ad->kind;
        if (((1u << k) & 0x66u) == 0)
            return 0;
        if (k == 1 && ad->reg && ad->reg->kind == k && (RegAttrib[ad->reg->number] & 4))
            return 0;
        Tuple *ap = ad->prev;
        if (!ap)
            return 0;
        if (bd) {
            unsigned char k2 = bd->kind;
            if (((1u << k2) & 0x66u) == 0)
                return 0;
            if (k2 == 1 && bd->reg && bd->reg->kind == k2 && (RegAttrib[bd->reg->number] & 4))
                return 0;
            Tuple *bp = bd->prev;
            if (!bp)
                return 0;
            if (((ap->field_14 ^ bp->field_14) & 0xfffffffcu) != 0)
                return 0;
        }
    }

    return 1;
}
