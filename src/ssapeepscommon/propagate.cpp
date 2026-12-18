class Tuple { public: char pad[0x38]; };

struct tagBLOCK {
    void *field_0;
    tagBLOCK *field_4;
    tagBLOCK *field_8;
    char pad_c[0xc];
    unsigned field_18;
    Tuple *field_1c;
    Tuple *field_20;
};

Tuple *__fastcall PpSsaDefInRange(Tuple *a, Tuple *b, Tuple *c);
int __fastcall PpCanPropagateForwardStep(Tuple *t, tagBLOCK *block);

// @ 0x10191de0 open layout: the loop's continue block and both return blocks stand in the profile's order; the built code has the same instructions but a rotated loop
int __fastcall PpCanPropagateForwardStep(Tuple *t, tagBLOCK *block)
{
    if (PpSsaDefInRange(block->field_1c, block->field_20, t))
        return 0;
    unsigned flag = 0x100000;
    block->field_18 |= flag;
    tagBLOCK *p = block->field_8;
    while (p) {
        tagBLOCK *child = p->field_8;
        if (child->field_18 & flag)
            continue;
        if (PpCanPropagateForwardStep(t, child))
            continue;
        return 0;
    }
    return 1;
}
