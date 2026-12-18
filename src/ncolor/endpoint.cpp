// Whether a physical register can be used at a lifetime's end point.

// A block as read here: bit 0 of flags at 0xd, the instruction list at 0x34.
struct tagBLOCK {
    char pad[0xd];
    unsigned char flags;                            // 0xd
    char pad_0e[0x26];
    void *field_34;                                 // 0x34
};

struct tagSYM;
struct tagNCOLLIFETIME {
    int field_0;
    tagSYM *field_4;                                // 0x4
};

struct Tuple {
    static Tuple *FindDstSym(Tuple *t, tagSYM *sym);
};

extern __declspec(thread) tagBLOCK **tls_f654;
int NColPhysregInOprList(Tuple *t, unsigned block, tagSYM *sym);

// @ 0x101925c0 open other: the original reads the block table with add eax,8 / mov eax,[eax+0xf64c]; the build folds the +8 into the load's displacement
int NColCanUsePhysregAtEndPoint(unsigned block, tagSYM *sym, tagNCOLLIFETIME *life)
{
    tagBLOCK *b = tls_f654[block];
    if (!(b->flags & 1))
        return 1;
    if (!NColPhysregInOprList((Tuple *)b->field_34, block, sym))
        return 1;
    if (Tuple::FindDstSym((Tuple *)b, life->field_4))
        return 0;
    return 1;
}
