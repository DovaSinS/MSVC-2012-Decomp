// Can a physical register be made available for a value without disturbing an overlapping one?
struct tagSYM {
    char pad[0xc];
    tagSYM *field_c;                            // 0xc: the next value tested
    tagSYM *field_10;                           // 0x10: the next one on the list
    char pad2[0x10];                            // 0x14
    int start;                                  // 0x24
    int size;                                   // 0x28
};

struct tagNCOLTUPRGN {
    tagNCOLTUPRGN *next;                        // 0
    int field_4;
    unsigned start;                             // 8
    unsigned end;                               // 0xc
};

tagNCOLTUPRGN *NColFindFirstOverlappingAvailRegion(tagSYM *, unsigned, unsigned);

// @ 0x100c7210 forced 0,8,9,1,2,3,4,5,6,7,11,12,10
int __fastcall NColCanMakeAvail(unsigned reg, unsigned flag, tagSYM *sym)
{
    for (tagSYM *s = sym->field_c; s; s = s->field_10) {
        if (s == sym)
            continue;
        if (s->size >= sym->start + sym->size)
            continue;
        if (sym->size >= s->start + s->size)
            continue;
        tagNCOLTUPRGN *r = NColFindFirstOverlappingAvailRegion(s, reg, reg);
        if (!r)
            return 0;
        if (r->end != reg)
            return 0;
        tagNCOLTUPRGN *next = r->next;
        if (next->start != flag)
            return 0;
    }
    return 1;
}
