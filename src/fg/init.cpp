// Flow graph construction.
struct tagFLOWGRAPH {
    int first;
    int last;
    int field_8;
    int field_c;
    int field_10;
    int field_14;
    int field_18;
    int field_1c;
    int field_20;
    char rest[0x34 - 0x24];
};

char *getmem(unsigned pool, unsigned size);

// @ 0x101ae3e0 exact
tagFLOWGRAPH *__fastcall FgInitialize(int pool)
{
    tagFLOWGRAPH *g = (tagFLOWGRAPH *)getmem((unsigned)pool, 0x34);
    g->field_10 = pool;
    g->first = 0;
    g->last = 0;
    g->field_8 = 0;
    g->field_c = 0;
    g->field_14 = 0xe0;
    g->field_18 = 0x38;
    g->field_1c = 0;
    g->field_20 = 0;
    return g;
}
