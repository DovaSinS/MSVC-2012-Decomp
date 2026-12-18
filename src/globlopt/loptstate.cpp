// The global optimiser's per-thread bit-vector state: allocation at function entry, release at exit.
struct tagFUNC;
struct tagBV;
void __fastcall SbvFree(tagBV *bv);

extern __declspec(thread) tagBV *tls_dd8c;
extern __declspec(thread) tagBV *tls_dd90;
extern __declspec(thread) tagBV *tls_dd94;
extern __declspec(thread) tagBV *tls_dd98;
extern __declspec(thread) tagBV *tls_dd9c;
extern __declspec(thread) tagBV *tls_dda0;
extern __declspec(thread) tagBV *tls_dda4;
extern __declspec(thread) tagBV *tls_dda8;
extern __declspec(thread) tagBV *tls_ddac;
extern __declspec(thread) tagBV *tls_ddb0;
extern __declspec(thread) tagBV *tls_ddb4;
extern __declspec(thread) tagBV *tls_ddb8;
extern __declspec(thread) tagBV *tls_ddbc;

enum tagMEMPOOL { MP_9 = 9 };
tagBV *__fastcall BvAllocPbv(tagMEMPOOL pool);

#pragma pack(push, 1)
struct tagBV { char pad_0[4]; unsigned char pool_kind; };
struct LoptEntry {
    char pad_0[8];
    unsigned char kind;                 // +8
    char pad_9[0x3a - 9];
    unsigned short field_3a;            // +0x3a
    char pad_3c[0x5c - 0x3c];
    int field_5c;                       // +0x5c
    int field_60;                       // +0x60
};
struct LoptNode {
    LoptNode *next;                     // +0
    LoptEntry *end;                     // +4
    char pad_8[4];                      // +8
    LoptEntry entries[1];               // +0xc
};
struct LoptFuncState {
    char pad_0[0x10];
    LoptNode *field_10;                 // +0x10
};
#pragma pack(pop)
extern __declspec(thread) LoptFuncState *tls_11534;

// @ 0x1019a750 exact
void LoptTermFunc(tagFUNC *func)
{
    SbvFree(tls_dd8c);
    SbvFree(tls_dda4);
    SbvFree(tls_dd94);
    SbvFree(tls_dd98);
    SbvFree(tls_ddac);
    SbvFree(tls_ddb8);
    SbvFree(tls_dd9c);
    SbvFree(tls_dda0);
    SbvFree(tls_dda8);
    SbvFree(tls_ddb0);
    SbvFree(tls_ddb4);
    SbvFree(tls_ddbc);
    SbvFree(tls_dd90);

    tls_dd8c = 0;
    tls_dda4 = 0;
    tls_dd94 = 0;
    tls_dd98 = 0;
    tls_ddac = 0;
    tls_ddb8 = 0;
    tls_dd9c = 0;
    tls_dda0 = 0;
    tls_dda8 = 0;
    tls_ddb0 = 0;
    tls_ddb4 = 0;
    tls_ddbc = 0;
    tls_dd90 = 0;
}

// @ 0x101887e0 open frame: the original reserves a dead word with push ecx/pop ecx around the body (no source form keeps it); its inner-loop test block is also rotated
void LoptInitFunc(tagFUNC *func)
{
    // Clear the per-tuple scratch fields in the profiler's tuple buffer.
    for (LoptNode *node = tls_11534->field_10; node; node = node->next) {
        LoptEntry *e = node->entries;
        for (;;) {
            if ((char *)e >= (char *)node->end)
                break;
            if (e->kind != 0x10) {
                e->field_60 = 0;
                e->field_3a &= 0xffd9;
                e->field_5c = 0;
            }
            e = (LoptEntry *)((char *)e + 0x64);
        }
    }

    const tagMEMPOOL pool = MP_9;
    tagBV *bv = BvAllocPbv(pool);
    bv->pool_kind = pool;
    tls_dd8c = bv;
    bv = BvAllocPbv(pool);
    bv->pool_kind = pool;
    tls_dda4 = bv;
    bv = BvAllocPbv(pool);
    bv->pool_kind = pool;
    tls_dd94 = bv;
    bv = BvAllocPbv(pool);
    bv->pool_kind = pool;
    tls_dd98 = bv;
    bv = BvAllocPbv(pool);
    bv->pool_kind = pool;
    tls_dd9c = bv;
    bv = BvAllocPbv(pool);
    bv->pool_kind = pool;
    tls_dda0 = bv;
    bv = BvAllocPbv(pool);
    bv->pool_kind = pool;
    tls_ddac = bv;
    bv = BvAllocPbv(pool);
    bv->pool_kind = pool;
    tls_ddb8 = bv;
    bv = BvAllocPbv(pool);
    bv->pool_kind = pool;
    tls_dda8 = bv;
    bv = BvAllocPbv(pool);
    bv->pool_kind = pool;
    tls_ddb0 = bv;
    bv = BvAllocPbv(pool);
    bv->pool_kind = pool;
    tls_ddb4 = bv;
    bv = BvAllocPbv(pool);
    bv->pool_kind = pool;
    tls_ddbc = bv;
    bv = BvAllocPbv(pool);
    bv->pool_kind = pool;
    tls_dd90 = bv;
}
