// FgEliminateTailRecursions (fgopt.obj).
struct tagBLOCK;
struct tagFUNCInner {
    int field_0;
    tagBLOCK *block;              // 4
};
struct tagFUNC {
    char pad_0[4];
    int field_4;                  // 4
    tagFUNCInner *field_8;        // 8
    char pad_c[0xd8];
    unsigned field_e4;            // 0xe4
};

unsigned char __fastcall FgEliminateTailRecursionsInPredecessors(tagFUNC *f, tagBLOCK *b);

// @ 0x10189220 open schedule: bit 0x800000 is tested in a trailing block, and eax holds the intermediate
// The original checks bit 0x800000 in a block at the end and jumps back to the
// 0x4000000 test when it is set; ours checks it inline. The final address load also uses
// eax as the intermediate in the original but edx in ours (register allocation).
unsigned char __fastcall FgEliminateTailRecursions(tagFUNC *f)
{
    if (f->field_4 == 0 && !(f->field_e4 & 0x800) &&
        ((f->field_e4 & 0x20) || (f->field_e4 & 0x800000)) &&
        !(f->field_e4 & 0x4000000))
        return FgEliminateTailRecursionsInPredecessors(f, f->field_8->block);
    return 0;
}
