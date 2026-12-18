// globdf.obj: resetting region constants after data-flow analysis.

struct GdfRegion {
    char pad_0[4];
    GdfRegion *next;              // 4
    char pad_8[5];                // 8..0xc
    unsigned char flags;          // 0xd
    char pad_e[0xe];              // 0xe..0x1b
    void *field_1c;               // 0x1c
    char pad_20[0x10];            // 0x20..0x2f
    void *field_30;               // 0x30
    void *field_34;               // 0x34
};

struct GdfConstNode {
    void *field_0;                // 0
    GdfConstNode *next;           // 4
    char pad_8[0x14];             // 8..0x1b
    unsigned int field_1c;        // 0x1c
};

struct GdfFuncNode {
    void *field_0;                // 0
};

struct tagFUNC {
    char pad_0[8];
    GdfFuncNode *field_8;         // 8
};

// @ 0x1017b360 open layout: the original places the second clear loop in a cold block after the epilogue and jumps into it; ours keeps it inline with an extra entry jmp; all other instructions match
void GdfResetRegionConstants(tagFUNC *func)
{
    GdfRegion *region = (GdfRegion *)*(void **)((char *)func->field_8->field_0 + 0x1c);
    while (region) {
        unsigned int mask = 0xfffdffff;
        if (region->flags & 1) {
            for (GdfConstNode *p = (GdfConstNode *)region->field_30; p; p = p->next)
                p->field_1c &= mask;
        }
        if (region->field_34) {
            GdfConstNode *p = (GdfConstNode *)region->field_34;
            do {
                p->field_1c &= mask;
                p = p->next;
            } while (p);
        }
        region = region->next;
    }
}
