// Lowering: clearing the warning bit vectors.
enum tagMEMPOOL : int { MEMPOOL_9 = 9 };
struct tagBV {
    void *words;
    unsigned char pool;
};

extern __declspec(thread) tagBV *tls_ed60;
extern __declspec(thread) tagBV *tls_ed64;
void __fastcall SbvFree(tagBV *bv);
tagBV *__fastcall BvAllocPbv(tagMEMPOOL pool);

void __fastcall LoClearWarnBVs();

// @ 0x101b0210 exact
void __fastcall LoInitWarnBVs()
{
    tagBV *bv = BvAllocPbv(MEMPOOL_9);
    bv->pool = 9;
    tls_ed60 = bv;
    bv = BvAllocPbv(MEMPOOL_9);
    bv->pool = 9;
    tls_ed64 = bv;
}
