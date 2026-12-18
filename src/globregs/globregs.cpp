// The global-register pass: set up the thread's state and run the sub-passes in order.
struct tagFUNC;
struct tagBV;

enum tagMEMPOOL { MEMPOOL_9 = 9, MEMPOOL_10 = 10 };

struct tagTHREADSTATE {
    char pad_0[0xdf00];
    tagBV *bitvectors[0x32];                    // 0xdf00 .. 0xe098
    char pad_e098[0x113ec - 0xe098];
    int field_113ec;
};
extern __declspec(thread) int tls_index;
extern __declspec(thread) tagTHREADSTATE tls_0;
extern "C" void *memset(void *, int, unsigned);

char *__fastcall getmem(unsigned pool, unsigned size);
void __fastcall freemem(unsigned pool);
tagBV *__fastcall BvAllocPbv(tagMEMPOOL pool);
void __fastcall SbvFree(tagBV *bv);
unsigned __fastcall CmdIdentifyImmedCandidates(tagFUNC *func);
unsigned __fastcall EnumerateSymbols(tagFUNC *func);
unsigned char __fastcall FPMOperationIsAllowed(int op);
void __fastcall GrgCollectEnterKilledLocal(tagFUNC *func);
char *__fastcall ReachingOccurGenKill(tagFUNC *func, unsigned count);
void __fastcall GrgAvoidLousyLoadsInLoops(tagFUNC *func, void *loops);
void __fastcall GrgPropagateSetsBackwards(tagFUNC *func);
void __fastcall GrgPropagateSetsForwards(tagFUNC *func, int forward);
void __fastcall GrgComputeMinimalSets(tagFUNC *func);
void __fastcall AvoidAirlocks(tagFUNC *func);
void __fastcall Enterloads(tagFUNC *func);
void __fastcall InitLoopRefdSyms(void *loops, unsigned count);
int __fastcall ComputeLifetimes(tagFUNC *func, unsigned count);
void __fastcall PropagateRefsUp(tagFUNC *func);
void __fastcall CreateGlobregs(void **result);
void __fastcall RewriteAsGlobregs(tagFUNC *func, void **globregs);
void __fastcall NColHandleWorthlessCandidates(tagFUNC *func);
void __fastcall GrgAvoidFpConstantLoads(tagFUNC *func);
void __fastcall MscVolatileCleanup(tagFUNC *func);
void __fastcall GrgAvoidFpEnterloads(tagFUNC *func);
extern int UseNewColor;

// @ 0x1016a6e0 open regalloc: the build keeps the thread block in ebx only after the two initial freemem calls and spills the candidate and symbol counts; the original holds the thread block from the first TLS read and keeps both counts in esi
void __fastcall Globregs(tagFUNC *func)
{
    freemem(9);
    freemem(9);
    tagTHREADSTATE *ts = &tls_0;
    for (int i = 0; i < 0x32; ++i)
        ts->bitvectors[i] = BvAllocPbv(MEMPOOL_9);

    ts->field_113ec = 1;
    *(int *)((char *)ts + 0xdf20) = 0;
    if (*(int *)((char *)ts + 0xe0a0) == 0) {
        *(int *)((char *)ts + 0xe0a0) = 1;
        memset((char *)ts + 0xca20, 0, 0x1000);
        memset((char *)ts + 0xdfa0, 0, 0x100);
    }

    unsigned candidates = CmdIdentifyImmedCandidates(func);
    tagBV *allowed = BvAllocPbv(MEMPOOL_9);
    *(tagBV **)((char *)ts + 0xdf28) = allowed;
    int fpAllowed = FPMOperationIsAllowed(10);
    if (fpAllowed) {
        *(tagBV **)((char *)ts + 0xdf2c) = BvAllocPbv(MEMPOOL_9);
        *(unsigned char *)((char *)ts + 0xdf30) = 1;
    } else {
        *(unsigned char *)((char *)ts + 0xdf30) = 0;
    }

    unsigned symbols = EnumerateSymbols(func);
    GrgCollectEnterKilledLocal(func);
    *(void **)((char *)ts + 0xdf9c) = getmem(8, symbols * 4);
    ReachingOccurGenKill(func, symbols);
    if (!*(unsigned char *)((char *)ts + 0xdf30) && *(int *)allowed) {
        GrgAvoidLousyLoadsInLoops(func, *(void **)((char *)func + 0xc));
        GrgPropagateSetsBackwards(func);
        GrgPropagateSetsForwards(func, 1);
        GrgComputeMinimalSets(func);
    }
    if (!(*(int *)((char *)func + 0xe4) & 0x4800000))
        AvoidAirlocks(func);

    void *blockList = *(void **)((char *)func + 8);
    void *block = *(void **)blockList;
    while (block) {
        if (*(void **)((char *)block + 0x58)) {
            GrgAvoidFpEnterloads(func);
            break;
        }
        block = *(void **)block;
    }

    Enterloads(func);
    *(int *)((char *)ts + 0xdf24) = 0;
    InitLoopRefdSyms(*(void **)((char *)func + 0xc), symbols);
    int lifetimes = ComputeLifetimes(func, candidates);
    PropagateRefsUp(func);
    GrgPropagateSetsBackwards(func);
    void **globregs = (void **)getmem(8, symbols * 4);
    CreateGlobregs(globregs);
    RewriteAsGlobregs(func, globregs);
    if (UseNewColor)
        NColHandleWorthlessCandidates(func);
    GrgAvoidFpConstantLoads(func);
    if (*(int *)((char *)ts + 0xec38))
        MscVolatileCleanup(func);
}
