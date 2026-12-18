// Is a register live in one of the spill ranges that cover a tup?
struct tagSYM {
    char field_0[0xc];
    int field_c;                                    // 0xc: the value's type
    char field_10[0x14];
    int field_24;                                   // 0x24
    int field_28;                                   // 0x28
};

struct SpillRangeNode {
    SpillRangeNode *next;                           // 0x0
    tagSYM *sym;                                    // 0x4
    unsigned start;                                 // 0x8
    unsigned end;                                   // 0xc, inclusive
};

extern __declspec(thread) SpillRangeNode *tls_f660;
extern __declspec(thread) SpillRangeNode *tls_f664;

// @ 0x100c8a30 forced 0,10,19,20,11/1,2,3,4,5,6,7,8,9,12,13,14,15,16,17,18
int NColInSpillRange(tagSYM *sym, unsigned pos)
{
    int type = sym->field_c;
    for (SpillRangeNode *node = tls_f660; node; node = node->next) {
        tagSYM *other = node->sym;
        if (other->field_c != type)
            continue;
        if (sym != other) {
            int otherEnd = other->field_24 + other->field_28;
            if (sym->field_28 >= otherEnd)
                continue;
            int end = sym->field_24 + sym->field_28;
            if (other->field_28 >= end)
                continue;
        }
        if (node->start > pos)
            continue;
        if (node->end >= pos)
            return 1;
    }
    type = sym->field_c;
    for (SpillRangeNode *node = tls_f664; node; node = node->next) {
        tagSYM *other = node->sym;
        if (other->field_c != type)
            continue;
        if (sym != other) {
            int otherEnd = other->field_24 + other->field_28;
            if (sym->field_28 >= otherEnd)
                continue;
            int end = sym->field_24 + sym->field_28;
            if (other->field_28 >= end)
                continue;
        }
        if (node->start > pos)
            continue;
        if (node->end >= pos)
            return 1;
    }
    return 0;
}
