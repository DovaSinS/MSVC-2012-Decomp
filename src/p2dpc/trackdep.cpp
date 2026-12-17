struct tagSYM;
struct tagBV;
unsigned char __fastcall SbvTestBit(tagBV *, unsigned long);
void __fastcall SbvSetBit(tagBV *, unsigned long);

struct tagSYM {
    unsigned bits;
    int pad[0x1f/4];
    int field_20;
    int pad2[7];
    int field_40;
};

struct PointsToAnalysis {
private:
    int __thiscall TrackMultiDep(tagSYM *, tagSYM *);
    int __thiscall TrackDep(tagSYM *, tagSYM *);
};

// @ 0x102371c0 open regalloc: original keeps the result in esi with ebx saved; this build uses eax directly and shares return points differently.
int __thiscall PointsToAnalysis::TrackDep(tagSYM *a, tagSYM *b)
{
    int flag = 0;
    unsigned base = (a->bits >> 12) & 0x1f;
    if (base == 6 || base == 7)
        flag = 1;
    base = (b->bits >> 12) & 0x1f;
    if (base == 6 || base == 7) {
        if (flag)
            return TrackMultiDep(a, b);
        return 0;
    }
    unsigned long bit = b->field_20;
    tagBV *bv = (tagBV *)a->field_40;
    if (SbvTestBit(bv, bit))
        return 0;
    SbvSetBit(bv, bit);
    return 1;
}
