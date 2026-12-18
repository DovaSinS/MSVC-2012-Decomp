// Global data-flow: mark the constants that are live across a function's loops.
struct tagLOOP { tagLOOP *next; };
struct tagFUNC {
    char pad_0[8];
    void *graph;                                // 0x8
    tagLOOP *loops;                             // 0xc
};
struct tagBV { char pad_0[4]; unsigned char field_4; };

enum tagMEMPOOL { MEMPOOL_8 = 8 };

tagBV *__fastcall GdfCalcUserSyms(tagMEMPOOL pool);
tagBV *__fastcall BvAllocPbv(tagMEMPOOL pool);
void __fastcall GrInitUnvisited(void *graph);
void __fastcall GdfMarkRegionConstantsLoop(tagLOOP *loop);
void __fastcall SbvFreeList(tagBV *bv);
void __fastcall freemem(tagMEMPOOL pool);

extern __declspec(thread) unsigned char tls_0[0xdf00];
#define DD70 (*(tagBV **)(tls_0 + 0xdd70))
#define DD78 (*(tagBV **)(tls_0 + 0xdd78))
#define DD7C (*(tagBV **)(tls_0 + 0xdd7c))

// @ 0x100861a0 open frame: the original pushes ecx and edi in the prologue and calls (not jumps to) freemem before a three-pop epilogue; this build shrink-wraps push edi and tail-calls freemem
void __fastcall GdfMarkRegionConstants(tagFUNC *func)
{
    if (func->loops) {
        DD70 = GdfCalcUserSyms((tagMEMPOOL)(unsigned long)func);
        tagBV *v1 = BvAllocPbv(MEMPOOL_8);
        v1->field_4 = 8;
        DD78 = v1;
        tagBV *v2 = BvAllocPbv(MEMPOOL_8);
        v2->field_4 = 8;
        DD7C = v2;
        GrInitUnvisited(func->graph);
        for (tagLOOP *l = func->loops; l; l = l->next) {
            GdfMarkRegionConstantsLoop(l);
            SbvFreeList(DD78);
            SbvFreeList(DD7C);
        }
    }
    freemem(MEMPOOL_8);
}
