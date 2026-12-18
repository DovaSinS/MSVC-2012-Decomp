// globdf.obj: updating availability across a range of blocks.

struct tagBLOCK {
    tagBLOCK *next;               // 0
};

void __fastcall GdfCalcGenKillForAvail(tagBLOCK *block);

struct tagBV;
void __fastcall SbvAnd(tagBV *a, tagBV *b);
void __fastcall SbvCalcDataFlow(tagBV *a, tagBV *b, tagBV *c, tagBV *d, unsigned char *e);

struct AvailList {
    char pad_0[4];
    AvailList *next;              // 4
    void *field_8;                // 8
};

struct AvailBLOCK {
    char pad_0[8];
    AvailList *field_8;           // 8
    char pad_c[0xc];
    int field_18;                 // 0x18
    char pad_1c[0x28];
    void *field_44;               // 0x44
    void *field_48;               // 0x48
    char pad_4c[4];
    void *field_50;               // 0x50
    void *field_54;               // 0x54
};

template <bool B>
void GdfUpdateAvail(AvailBLOCK *block, unsigned char *changed)
{
    AvailList *p = (AvailList *)block->field_8;
    if (!p || (block->field_18 & 0x100000))
        return;
    for (; p; p = p->next)
        SbvAnd((tagBV *)block->field_50, *(tagBV **)((char *)p->field_8 + 0x54));
    SbvCalcDataFlow((tagBV *)block->field_54, (tagBV *)block->field_44,
                    (tagBV *)block->field_50, (tagBV *)block->field_48, changed);
}

// @ 0x1018dd00 open other: the original aligns the stack to 8 and shares the two loop epilogues; this body performs the same gen/kill then availability passes over the range
void GdfUpdateRangeAvail(tagBLOCK *first, tagBLOCK *last)
{
    tagBLOCK *end = last->next;
    tagBLOCK *p = first;
    while (p != end) {
        GdfCalcGenKillForAvail(p);
        p = p->next;
    }
    unsigned char changed = 0;
    p = first;
    while (p != end) {
        GdfUpdateAvail<true>((AvailBLOCK *)p, &changed);
        p = p->next;
    }
}
