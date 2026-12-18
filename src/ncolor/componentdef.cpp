// build: ltcg
// Move the definition of one component ahead of a group of tuples, following the source chain of copies.
struct tagSYM;

class Tuple {
public:
    void *vtable;                                   // 0x0
    Tuple *next;                                    // 0x4
    int opcode;                                     // 0x8
    unsigned char kind;                             // 0xc
    unsigned char flags;                            // 0xd
    unsigned char field_e;                          // 0xe
    unsigned char condition;                        // 0xf
    int type;                                       // 0x10
    int field_14;                                   // 0x14
    Tuple *prev;                                    // 0x18
    void *block;                                    // 0x1c
    unsigned short line;                            // 0x20
    unsigned short field_22;                        // 0x22
    int field_24;                                   // 0x24
    int field_28;                                   // 0x28
    int field_2c;                                   // 0x2c
    Tuple *src;                                     // 0x30
    Tuple *dst;                                     // 0x34

    static Tuple *FindDstSym(Tuple *t, tagSYM *sym);
    static void MoveBefore(Tuple *where, Tuple *t);
};

enum { TUPLE_IS_INSTR = 1, KIND_REG = 1 };

// In the original this callee is in the same link unit, so the compiler knows it leaves edx alone.
Tuple *Tuple::FindDstSym(Tuple *t, tagSYM *sym)
{
    for (Tuple *p = t; p; p = p->next)
        if (p->kind == KIND_REG && (void *)p->field_28 == sym)
            return p;
    return 0;
}

// @ 0x100c6520 open layout: all instructions and registers match, but the build rotates the search loop: it keeps the first iteration's end test on edi (which is invariant) and moves the later tests to the bottom with an extra branch, while the original tests esi at the top each time
void NColMoveComponentDef(tagSYM *sym, Tuple *first, Tuple *last)
{
    Tuple *t = first;
    for (;;) {
        if (t == last->next)
            return;
        if ((t->flags & TUPLE_IS_INSTR) && Tuple::FindDstSym(t, sym))
            break;
        t = t->next;
    }
    if (t != first)
        Tuple::MoveBefore(first, t);
    for (Tuple *s = t->src; s; s = s->next) {
        if (s->kind == KIND_REG)
            NColMoveComponentDef((tagSYM *)s->field_24, t, last);
    }
}
