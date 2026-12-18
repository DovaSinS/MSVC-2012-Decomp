// Induction-variable recognition and binary-tuple generation.
#include "lur.h"

extern const unsigned char RegAttrib[];
extern unsigned char __fastcall FbvTestBit(tagBV *bv, unsigned long bit);
extern unsigned char __fastcall SbvTestBit(tagBV *bv, unsigned long bit);

enum SR_Action { SR_None = 0 };

extern Tuple *__fastcall FindPrev(Tuple *t, unsigned char kind);
extern Tuple *__fastcall LurFindIvWidenInsertionPoint(tagBLOCK *block);
extern void __fastcall LurSduMoveTreeBefore(Tuple *a, Tuple *b);
extern Tuple *__fastcall MakeTmpBinary(unsigned long opcode, TupleType type, Tuple *a,
                                       void (__fastcall *insert)(Tuple *, Tuple *), Tuple *b);
extern Tuple *__fastcall MakeBinary(unsigned long opcode, TupleType type, Tuple *a, Tuple *b, Tuple *c);
extern Tuple *__fastcall MakeIntConst(TupleType type, __int64 value);
extern void __fastcall InsertBefore(Tuple *where, Tuple *t);

extern __declspec(thread) unsigned char tls_0[0x12000];
#define IV_BUCKET(i) (*(Tuple **)&tls_0[0xf0dc + (i) * 4])
#define IV_USEBITS  (*(tagBV **)&tls_0[0xf2dc])

// @ 0x1004ac50 open  other: needs the exact opcode/kind tables and the profiled block order
int __fastcall LurIsIvInstr(Tuple *t, SR_Action action)
{
    unsigned long op = *(unsigned long *)((char *)t + 8);
    if (action != SR_None) {
        Tuple *leaf = ((Tuple *)((char *)t + 0x30))->next;
        return ((1u << leaf->kind) & 0x180) != 0;
    }
    if (op == 0x510 || op == 0x529 || op == 0x516)
        return 1;
    if (op <= 0x52b) {
        Tuple *src = (Tuple *)((char *)t + 0x30);
        Tuple *leaf = src->next;
        unsigned char kind = leaf->kind;
        unsigned bits = 1u << kind;
        if (!(bits & 6))
            return 0;
        if (kind == 1) {
            Tuple *reg = (Tuple *)leaf->reg;
            if (reg && *(unsigned char *)((char *)reg + 8) == kind
                && !(RegAttrib[*(unsigned *)((char *)reg + 0x20) * 4] & 4))
                return 1;
        }
        Tuple *next = (Tuple *)((char *)src + 4);
        if (next->kind != 7)
            return 0;
        int value = t->type.bits & 0xfff;
        int delta = -8 * value;
        Tuple *def = (Tuple *)next->reg;
        return def && def->field_2c >= delta && *(int *)((char *)def + 0x28) > delta;
    }
    return op >= 0x52c && op <= 0x52d;
}

// @ 0x1004ad50 open  other: needs the TLS hash layout and the profiled block order
Tuple *__fastcall LurFindInIvHash(Tuple *t, tagBLOCK *block, int action, SR_Action sr)
{
    unsigned long key = ((unsigned long)t >> 2);
    Tuple *bucket = IV_BUCKET(key & 0x3f);
    if (!bucket)
        return 0;
    if (*(unsigned *)((char *)bucket + 4) != key || *(int *)((char *)bucket + 8) != action)
        return 0;
    Tuple *found = *(Tuple **)bucket;
    Tuple *prev = *(Tuple **)((char *)found + 0x18);
    if (prev && action) {
        Tuple *iv = *(Tuple **)((char *)prev + 0x34);
        unsigned long bit = *(unsigned *)((char *)iv + 0x14) >> 2;
        if (SbvTestBit(IV_USEBITS, bit))
            return 0;
        if (FbvTestBit((tagBV *)block->domBits, block->number)) {
            tagBLOCK *other = *(tagBLOCK **)((char *)block + 0x74);
            if (FbvTestBit(*(tagBV **)((char *)block + 0x9c), other->number)) {
                Tuple *where = FindPrev((Tuple *)block, 0x19);
                LurSduMoveTreeBefore(LurFindIvWidenInsertionPoint(other),
                                     *(Tuple **)((char *)where + 0x28));
            }
        }
    }
    return found;
}

// @ 0x1008ac50 open  other: needs the exact type/opcode layout and the profiled block order
Tuple *__fastcall LurGenBinary(unsigned long opcode, Tuple *a, Tuple *b, Tuple *c, Tuple *d)
{
    TupleType type = *(TupleType *)((char *)b + 0x10);
    TupleType atype = *(TupleType *)((char *)a + 0x10);
    if (b->kind != 7) {
        if (a->kind != 7) {
            if ((type.bits & 0x1f000) == (atype.bits & 0x1f000))
                b = MakeIntConst(type, *(int *)((char *)a + 0x28));
        }
        Tuple *x = *(Tuple **)((char *)a + 0x28);
        return MakeBinary(opcode, type, b, x, c);
    }
    if (a->kind == 7) {
        if ((type.bits & 0x1f000) == (atype.bits & 0x1f000))
            a = MakeIntConst(type, *(int *)((char *)a + 0x28));
    }
    return MakeTmpBinary(opcode, type, a, InsertBefore, b);
}
