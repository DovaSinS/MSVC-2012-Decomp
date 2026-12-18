// A definition of a restrict-qualified user variable.
#include "tuple.h"

// The symbol as this code reads it: the type bits at 0, and the pointer at 0x38 that is set on a restrict variable.
struct tagSYM {
    int type_bits;
    char pad_4[0x34];
    void *field_38;
};

char *getmem(unsigned pool, unsigned size);
tagSYM *GetDerefSym(tagSYM *sym, long a);

extern __declspec(thread) int tls_index;
extern __declspec(thread) void *tls_ec80;       // list of the definitions made

struct DefNode {
    DefNode *next;
    Tuple *def;
};

// @ 0x101a2570 exact
void CreateRestrictUserVarDef(tagSYM *sym, Tuple *where)
{
    if (sym->field_38) {
        TupleType type;
        type.bits = sym->type_bits;
        tagSYM *deref = GetDerefSym(sym, (long)where);
        Tuple *addr = Tuple::MakeDataAddr(0x4fd, deref);
        Tuple *use = Tuple::MakeUnary(0x510, type, Tuple::MakeSym(0x4fd, type, sym), addr, Tuple::InsertAfter, where);
        *((unsigned char *)&use->field_24 + 1) = 1;
        DefNode *n = (DefNode *)getmem(8, 8);
        n->def = use;
        n->next = (DefNode *)tls_ec80;
        tls_ec80 = n;
    }
}
