struct tagBV;
unsigned char SbvTestBit(tagBV *bv, unsigned long bit);

struct tagSYM {
    unsigned char field_0[0x18];
    void *field_18;
    void *field_1c;
    unsigned long bitIndex;
    unsigned char field_24[0x14];
    unsigned char live;
    unsigned char dead;
};

// @ 0x101a2dc0 exact
unsigned char GdfIsSymLive(tagSYM *sym, tagBV *live)
{
    if (!sym->field_18)
        return SbvTestBit(live, sym->bitIndex);
    return sym->live;
}

// @ 0x101aa510 exact
unsigned char GdfIsSymDead(tagSYM *sym, tagBV *dead)
{
    if (!sym->field_18)
        return SbvTestBit(dead, sym->bitIndex);
    return sym->dead;
}
