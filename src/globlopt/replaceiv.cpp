// Replacing an induction variable with a copy of the loop's final value.
#include "globopt.h"

struct tagLOOP;
struct tagGOPTLIST;
struct tagBV;

Tuple *__fastcall GoptGetUse(tagSYM *sym);
Tuple *__fastcall GoptGetDef(tagSYM *sym);
Tuple *__fastcall FindUse(Tuple *t, Tuple **out);
void __fastcall LoptChangeLeafType(Tuple *t, TupleType type);
void __fastcall GoptRehashLexicalHelper(Tuple *t, unsigned char a, unsigned char b,
                                        unsigned char c, unsigned char d);
tagGOPTLIST *__fastcall GoptListPush(tagGOPTLIST *list, void *item);
void __fastcall SbvSetBit(tagBV *bv, unsigned long bit);
void __fastcall ItfUseInRange(Tuple *a, Tuple *b, void *c, void *d);
void __fastcall Remove(Tuple *t);

// @ 0x1015daa0 open layout: a 659-byte rewrite with rare blocks moved to the cold area; the source below is the walk the disassembly describes but the build's block placement and register choices differ
void __fastcall LoptReplaceInductionVariable(tagLOOP *loop, Tuple *t, Tuple *other, Tuple *extra, int *count)
{
    Tuple *dst = t->dst;
    Tuple *otherDst = other->dst;
    tagSYM *sym = dst->sym;
    tagSYM *otherSym = otherDst->sym;
    if (otherSym == sym)
        return;

    for (Tuple *use = GoptGetUse(sym); use; use = GoptGetUse(sym)) {
        if (use->field_24 == 4) {                 // already rewritten
            Remove(use);
            continue;
        }
        if (use->get_kind() != 7)
            continue;
        if (use->field_28 || use->field_2c) {
            Tuple *leaf = Tuple::FindSrcSym(use, sym);
            if (!leaf)
                continue;
            TupleType type = leaf->type;
            Tuple *copy = Tuple::Copy(otherDst, 0);
            LoptChangeLeafType(copy, type);
            Tuple *copy2 = Tuple::Copy(other, 0);
            LoptChangeLeafType(copy2, type);
            Tuple *cmp = Tuple::MakeHshBinary(0x52c, type, copy, copy2,
                                              Tuple::InsertBefore, use);
            Tuple *repl = Tuple::Copy(copy, 0);
            repl->type = type;
            if (repl->type.bits == type.bits) {
                Tuple::ReplaceSrc(use, leaf, repl);
                GoptRehashLexicalHelper(use, 0, 0, 0, 0);
                tagGOPTLIST *list = *(tagGOPTLIST **)((char *)other + 0x60);
                *(tagGOPTLIST **)((char *)other + 0x60) = GoptListPush(list, use);
                ++*count;
                if (use->opcode == 0x50d) {
                    Tuple *found = FindUse(use, 0);
                    GoptRehashLexicalHelper(found, 0, 0, 0, 0);
                }
            }
        }
    }

    if (!GoptGetDef(sym) && !sym->field_1c && (sym->field_40[0] & 1))
        Remove(dst);
}
