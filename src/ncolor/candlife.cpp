// Whether a candidate's value is used inside a lifetime.
struct tagNCOLLIFETIME {
    char pad[0x8];
    void *field_8;                                  // 0x8
    char pad_c[0x4];
    void *field_10;                                 // 0x10
    char pad_14[0x4];
    void *field_18;                                 // 0x18
};

// A link in the lifetime's chain; the last one's field_c is the lifetime's end.
struct LifeLink {
    LifeLink *next;                                 // 0x0
    char pad_4[0x8];
    unsigned field_c;                               // 0xc
};

// A range in a lifetime's range list.
struct Range {
    Range *next;                                    // 0x0
    unsigned start;                                 // 0x4
};

int NColIsNoLoadDef(tagNCOLLIFETIME *, tagNCOLLIFETIME *);

// @ 0x101ad5b0 open regalloc: the original keeps the first lifetime in ecx and the second in the [ebp-4] slot; the build swaps them
int NColCandUsedInLife(tagNCOLLIFETIME *a, tagNCOLLIFETIME *b)
{
    LifeLink *p = (LifeLink *)*(void **)((char *)b + 0x10);
    unsigned lo = *(unsigned *)((char *)p + 8);
    while (p->next)
        p = p->next;
    unsigned hi = p->field_c;
    for (Range *r = (Range *)*(void **)((char *)a + 0x18); r; r = r->next) {
        unsigned start = r->start;
        if (start < lo)
            continue;
        if (start > hi)
            break;
        if (start == lo)
            return 1;
        if (!NColIsNoLoadDef(a, b))
            return 1;
    }
    return 0;
}
