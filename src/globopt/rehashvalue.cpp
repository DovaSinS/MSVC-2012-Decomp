// Rehashing of a value produced by the global optimiser (globopt.obj).
#include "tuple.h"

struct tagSYM;

struct RefList {
    void *next;                                     // +0
    Tuple *item;                                    // +4
};

struct ExprRef {
    char pad_0[4];
    unsigned opcode;                                // +4
    tagSYM *sym;                                    // +8
    RefList *leaves;                                // +0xc
};

struct Avail {
    char pad_0[0x18];
    void *field_18;                                 // +0x18
    ExprRef *expr;                                  // +0x1c
    unsigned type;                                  // +0x20
    char pad_24[0x17];
    unsigned char flag_3b;                          // +0x3b
};

struct Chain {
    Chain *next;                                    // +0
    char pad_4[4];
    Avail *avail;                                   // +8
};

struct SymExtra {
    char pad_0[0x1c];
    Chain *chain;                                   // +0x1c
};

tagSYM *__fastcall HshEnter(unsigned long opcode, TupleType type, Tuple *a, Tuple *b);
void __fastcall HshUpdateKillLists(tagSYM *sym);
unsigned char __fastcall GoptIsSymAvail(tagSYM *sym);
tagSYM *__fastcall HshEnterAssign(Tuple *t, unsigned char flag);
unsigned char __fastcall IsOpcodeAssertion(unsigned long op);
void __fastcall GoptRehashExpr(Tuple *t, void *a, Tuple *b, Tuple *c, Tuple *d);

// @ 0x101568c0 open schedule: 635 bytes with a deeply nested chain walk and two interleaved leaf comparisons; the original tests kind bits with 1 << kind & 6 and keeps the chain pointer and availability flag in registers across calls, while this compiler recomputes them and splits the cold paths differently; the profile block placement is not reproducible without PGO
void __fastcall GoptRehashValue(Tuple *t)
{
    Tuple *savedT = t;
    if (t->flags & 0x20)
        return;
    unsigned base = t->type.BaseType();
    if (base == 6 || base == 7)
        return;

    Tuple *dst = t->dst;
    unsigned bit = 1;
    if (((bit << (unsigned)dst->kind) & 6) == 0)
        return;

    if (t->opcode == 0x510 || t->opcode == 0x553)
        return;

    SymExtra *sym = (SymExtra *)dst->sym;
    Chain *chain = sym->chain;
    if (!chain || !chain->avail || !chain->avail->expr)
        return;

    Avail *av = chain->avail;
    ExprRef *expr = av->expr;
    RefList *leaves = expr->leaves;
    if (!leaves || !leaves->item)
        return;

    if (Tuple::CmpLeafs(dst, leaves->item))
        return;
    if (((bit << (unsigned)dst->kind) & 6) == 0)
        return;

    // The leaf is still live; rehash it before rebuilding the expression.
    GoptRehashExpr(savedT, (void *)sym, t->src, leaves->item, leaves->item);

    tagSYM *symArg = expr->sym;
    unsigned op = expr->opcode;
    Tuple *leaf = leaves->item;
    tagSYM *hsym = HshEnter(op, *(TupleType *)expr, (Tuple *)symArg, leaf);
    HshUpdateKillLists(hsym);
    if (GoptIsSymAvail(hsym))
        return;
    if ((void *)av == (void *)hsym)
        return;

    Tuple *s1 = Tuple::MakeSym(0x4fc, *(TupleType *)av, symArg);
    Tuple *s2 = Tuple::MakeSym(0x4fc, *(TupleType *)hsym, symArg);
    Tuple *result = Tuple::MakeUnary(0x510, *(TupleType *)s2, (Tuple *)symArg, s1, Tuple::InsertAfter, savedT);
    if (IsOpcodeAssertion(op)) {
        *(unsigned char *)((char *)result + 0x25) = (unsigned char)bit;
        result->flags |= 0x20;
        HshEnterAssign(result, 0);
    }
}
