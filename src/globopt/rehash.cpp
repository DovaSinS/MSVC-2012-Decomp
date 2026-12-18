// Rehashing of available expressions in the global optimiser (globopt.obj).
#include "tuple.h"

struct tagSYM;

struct RefList {
    void *next;                                     // +0
    Tuple *item;                                    // +4
};

struct ExprRef {
    char pad_0[4];
    unsigned opcode;                                // +4
    char pad_8[4];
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

struct BvEntry {
    unsigned key;                                   // +0
    unsigned mask_4;                                // +4
    unsigned mask_8;                                // +8
    BvEntry *next;                                  // +0xc
};

struct SymExtra {
    char pad_0[0x3c];
    Chain *chain;                                   // +0x3c
};

struct tagHASHENTRY {
    char pad_0[4];
    unsigned field_4;                               // +4: opcode for HshEnter
    tagSYM *field_8;                                // +8: the symbol
    char pad_c[4];
    void *field_10;                                 // +0x10: the symbol's type
    char pad_14[0x14];
    SymExtra *field_24;                             // +0x24
};

tagSYM *__fastcall HshEnter(unsigned long opcode, TupleType type, Tuple *a, Tuple *b);
void __fastcall HshUpdateKillLists(tagSYM *sym);
unsigned char __fastcall GoptIsSymAvail(tagSYM *sym);
tagSYM *__fastcall HshEnterAssign(Tuple *t, unsigned char flag);
unsigned char __fastcall IsOpcodeAssertion(unsigned long op);

extern __declspec(thread) void *tls_de08;            // available-expression bit-vector list
extern __declspec(thread) Tuple *tls_de40;           // most recently created expression tuple
extern const unsigned long long BIT_masks[];
extern const unsigned long long g_100013b4[];        // high half of each BIT_masks entry

// @ 0x10156b40 open regalloc: 497 bytes against 473; the original keeps b in edi and the chain in ebx and reuses [ebp-4] for base type/index/hash symbol, while this compiler puts b in ebx, the chain in edi and spills the type into the dead argument slot [ebp+8]; it also places the EquivType check in a cold block, a profile placement we cannot reproduce without PGO
void __fastcall GoptRehashExpr(Tuple *t, tagHASHENTRY *a, Tuple *b, Tuple *c, Tuple *d)
{
    Tuple *savedT = t;
    tagHASHENTRY *savedA = a;
    for (Chain *e = ((SymExtra *)b->sym)->chain; e; e = e->next) {
        Avail *av = e->avail;
        if (av->flag_3b & 1)
            continue;
        ExprRef *expr = av->expr;
        if (!expr)
            continue;
        if (expr->opcode != 0x510)
            continue;
        if (av->field_18)
            continue;
        unsigned type = av->type;
        unsigned base = type & 0xffffffc0;
        BvEntry *bv;
        for (bv = *(BvEntry **)tls_de08; bv; bv = bv->next)
            if (bv->key >= base)
                break;
        if (!bv)
            continue;
        unsigned idx = type & 0x3f;
        unsigned lo = (unsigned)BIT_masks[idx];
        unsigned hi = (unsigned)g_100013b4[idx];
        lo &= bv->mask_4;
        hi &= bv->mask_8;
        if ((lo | hi) == 0)
            continue;
        if (Tuple::CmpLeafs((Tuple *)b, expr->leaves->item))
            continue;
        if (!Tuple::CmpLeafs((Tuple *)expr->leaves, expr->leaves->item))
            continue;
        if (t->opcode == 0x514) {
            TupleType t1 = *(TupleType *)((char *)b + 0x10);
            TupleType t2 = *(TupleType *)((char *)expr->leaves->item + 0x10);
            if (!TupleType::EquivType(t1, t2))
                continue;
        }
        tagSYM *symArg = a->field_8;
        unsigned op = a->field_4;
        Tuple *other = (b == c || b == d) ? c : d;
        tagSYM *hsym = HshEnter(op, *(TupleType *)expr->leaves, (Tuple *)symArg, other);
        HshUpdateKillLists(hsym);
        if (GoptIsSymAvail(hsym))
            continue;
        if (a->field_10 == (void *)hsym)
            continue;
        Tuple *s1 = Tuple::MakeSym(0x4fc, *(TupleType *)a->field_10, symArg);
        Tuple *s2 = Tuple::MakeSym(0x4fc, *(TupleType *)hsym, symArg);
        Tuple *result = Tuple::MakeUnary(0x510, *(TupleType *)s2, (Tuple *)symArg, s1, Tuple::InsertAfter, savedT);
        tls_de40 = result;
        if (IsOpcodeAssertion(op)) {
            *(unsigned char *)((char *)result + 0x25) = 1;
            result->flags |= 0x20;
            HshEnterAssign(result, 0);
        }
    }
}
