// Whether a symbol is a bad single-register candidate in a multiplication chain.
#include "tuple.h"

struct tagSYMUses {
    char field_0[0x5c];
    void *field_5c;                 // the uses of the symbol
};

struct tagSRUse {
    tagSRUse *field_0;              // next use
    Tuple *field_4;                 // the tuple that uses it
};

struct tagSYMWithFlags {
    char field_0[0x1c];
    int field_1c;
};

extern int LoptSymHasSRBlockingHshDefs(tagSYM *);

// @ 0x1019cfc0 open regalloc: right instructions and stack frame, but the compiler puts the use pointer in esi and the tuple in edi (the original has them the other way), and places the 0x510 block last
int LoptSymIsBadSRCandidateMul(tagSYM *sym)
{
    volatile int found = 0;         // ebp-4
    volatile int block = 0;         // ebp-8
    volatile int bad = 0;           // ebp-0xc
    Tuple *other = 0;               // ebx
    Tuple *t = 0;                   // esi
    tagSRUse *use = (tagSRUse *)((tagSYMUses *)sym)->field_5c;

    for (;;) {
        if (!use)
            return 0;
        t = use->field_4;
        if (t->opcode == 0x510) {
            other = t->prev;
            int matched = 0;
            if (other->opcode == 0x52c || other->opcode == 0x52d) {
                if (!Tuple::CmpLeafs((Tuple *)other->dst, t->src) &&
                    !Tuple::CmpLeafs((Tuple *)t->dst, other->src))
                    matched = 1;
            }
            if (!matched && other->opcode == 0x52c) {
                if (!Tuple::CmpLeafs((Tuple *)other->dst, t->src) &&
                    !Tuple::CmpLeafs((Tuple *)t->dst, ((Tuple *)other->src)->next))
                    matched = 1;
            }
            if (!matched) {
                int k = 1 << t->src->kind;
                bad = 1;
                if ((k & 6) == 0)
                    break;
                if (((1 << t->src->kind) & 6) == 0)
                    break;
                tagSYM *s2 = t->src->sym;
                if (((tagSYMWithFlags *)s2)->field_1c) {
                    if (block)
                        block = 1;
                    else {
                        int r = LoptSymHasSRBlockingHshDefs(s2);
                        if (r)
                            block = 1;
                        else
                            block &= r;
                    }
                    break;
                }
                if (!found)
                    return block;
                return 0;
            }
            bad = 1;
            other = (Tuple *)bad;
            found = 1;
            if (other) {
                if (!found)
                    return block;
                return 0;
            }
            use = use->field_0;
            continue;
        }
        if (t->opcode == 0x52c) {
            found = 1;
            if (!found) {
                use = use->field_0;
                continue;
            }
            if (other) {
                if (!found)
                    return block;
                return 0;
            }
            use = use->field_0;
            continue;
        }
        if (t->opcode == 0x52d) {
            found = 1;
            if (!found) {
                use = use->field_0;
                continue;
            }
            if (other) {
                if (!found)
                    return block;
                return 0;
            }
            use = use->field_0;
            continue;
        }
        break;
    }
    if (!other)
        return 0;
    return block;
}
