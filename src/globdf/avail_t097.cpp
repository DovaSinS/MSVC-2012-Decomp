// globdf.obj: availability data-flow over bit vectors.

struct tagBV {
    void *bits;                   // 0
    unsigned char cBit;           // 4
};

enum tagMEMPOOL { MEMPOOL_GLOBAL = 9 };
void __fastcall SbvOr(tagBV *a, tagBV *b);
void __fastcall SbvMinus(tagBV *a, tagBV *b);
void __fastcall SbvFreeList(tagBV *bv);
tagBV *__fastcall BvAllocPbv(tagMEMPOOL pool);
extern __declspec(thread) unsigned char tls_0[0x13000];
extern __declspec(thread) void *tls_11534;

struct tagSYM {
    char pad_0[0x48];
    void *field_48;               // 0x48
    char pad_4c[4];               // 0x4c
    void *field_50;               // 0x50
};

// @ 0x10199c20 exact
void GdfZeroGenKillForAvail()
{
    SbvFreeList(*(tagBV **)&tls_0[0xdd64]);
    SbvFreeList(*(tagBV **)&tls_0[0xdd68]);
    SbvFreeList(*(tagBV **)&tls_0[0xdd6c]);
}

// @ 0x10086230 open regalloc: the original spills the unused fastcall pool argument with push/pop ecx around the whole body; ours omits that pair (69 of 71 bytes identical)
tagBV *GdfCalcUserSyms(tagMEMPOOL pool)
{
    tagBV *bv = BvAllocPbv((tagMEMPOOL)8);
    bv->cBit = 8;
    SbvOr(bv, *(tagBV **)((char *)*(void * volatile *)&tls_0[0x11534] + 0x40));
    SbvOr(bv, *(tagBV **)((char *)*(void * volatile *)&tls_0[0x11534] + 0x44));
    return bv;
}

// @ 0x10194dc0 open regalloc: the original saves ecx and esi in the entry block and shares a cold-body epilogue with a jmp back; ours saves only edi up front and inlines the epilogue (all body instructions match)
void GdfKillExprList(tagSYM *sym)
{
    if (sym->field_48) {
        SbvOr(*(tagBV **)&tls_0[0xdd6c], (tagBV *)sym->field_48);
        SbvOr(*(tagBV **)&tls_0[0xdd68], (tagBV *)sym->field_48);
        SbvMinus(*(tagBV **)&tls_0[0xdd64], (tagBV *)sym->field_48);
        sym->field_50 = *(void **)&tls_0[0xde4c];
    }
}
