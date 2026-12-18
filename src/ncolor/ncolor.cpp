// The driver of the new register allocator: clear the per-thread state, run the analysis passes over
// the function's candidates, then free the scratch storage.
#include "fleet/ncolor_internal_s003.h"

struct tagFUNC {
    char field_0[8];
    void *reach;                                    // 0x8
};

extern int FWvmSafe;
extern int tls_index;
extern __declspec(thread) void *tls_f6b0;

char *getmem(unsigned pool, unsigned size);
void freemem(unsigned pool);
void LgFreeReachInfoGraph(void *);

void NColZeroSymScratch();
void NColBlockInfo(tagFUNC *);
void NColCanon(tagFUNC *);
void NColMdPerFuncInit(tagFUNC *);
void NColInitializeSyms(tagFUNC *, unsigned *, unsigned *);
void NColDoLiveness(tagFUNC *, void *);
void NColBuildInfo(tagFUNC *, unsigned);
void *NColPrioritizeCandidates(tagFUNC *, unsigned);
void NColBuildSpillAvoid(tagFUNC *);
void NColPostspill(tagFUNC *);
void NColInsertPhysregSpills(tagFUNC *);
void NColRewriteCandidate(tagFUNC *, void *);
void NColProcessCandidate(tagFUNC *, void *);
void NColSinkStores(tagFUNC *);
void NColDetectDuplicateSpills(tagFUNC *);
void NColSubsumption(void *);
void NColFoldTooCheap(void *);
void NColBuildTraces(tagFUNC *);
void NColAdjustTransferSpills(tagFUNC *);
void NColRemovePlaceholders(tagFUNC *);

extern "C" void NColAddingLoopBodyToCluster();
extern "C" void NColAddingHotTraceToCluster();

// @ 0x10066390 open other: not matched; the original is a 738-byte driver (114 bytes cold) whose profile moves the hot-trace and subsumption blocks away and forces a different register allocation
void NColor(tagFUNC *func)
{
    unsigned char *state = tls_state;
    unsigned nsyms = 0, ncandidates = 0;

    freemem(8);
    freemem(9);
    *(unsigned *)(state + 0xda24) = 0;
    *(unsigned *)(state + 0xf660) = 0;
    *(unsigned *)(state + 0xf664) = 0;
    *(unsigned *)(state + 0xf694) = 0;
    *(unsigned *)(state + 0xf6a4) = 0;
    *(unsigned *)(state + 0xf6a8) = 0;
    *(unsigned *)(state + 0xf6ac) = 0;
    *(unsigned *)(state + 0xf6d4) = 0;
    *(unsigned *)(state + 0xf6dc) = 0;
    *(unsigned *)(state + 0xf6e0) = 0;

    if (*(unsigned *)(state + 0x1073c) == 2)
        tls_f6b0 = (void *)NColAddingHotTraceToCluster;
    else
        tls_f6b0 = (void *)NColAddingLoopBodyToCluster;

    NColZeroSymScratch();
    *(unsigned *)(state + 0x1196c) = 0;
    NColBlockInfo(func);
    NColCanon(func);
    NColMdPerFuncInit(func);
    NColInitializeSyms(func, &nsyms, &ncandidates);

    void *candidates = getmem(8, (nsyms + 1) * 0x5c);
    *(void **)(state + 0xf6b8) = candidates;
    *(void **)(state + 0xf640) = getmem(8, (ncandidates + 1) * 0xc);
    *(void **)(state + 0xf644) = getmem(8, nsyms * 0x18);
    *(void **)(state + 0xf668) = getmem(8, nsyms * 0x18);
    *(void **)(state + 0xf66c) = getmem(8, nsyms * 4);
    *(void **)(state + 0xf678) = getmem(8, nsyms * 4);
    *(unsigned *)(state + 0xf67c) = nsyms;
    *(void **)(state + 0xf6d0) = getmem(8, 0x5b0);

    NColDoLiveness(func, candidates);
    NColBuildInfo(func, nsyms);

    if (*(unsigned *)(state + 0xdcf4) == 0)
        *(unsigned *)(state + 0xf688) = 0;
    void *ordered = NColPrioritizeCandidates(func, nsyms);
    for (void **p = (void **)ordered; *p; ++p) {
        if (*(unsigned *)(state + 0xdcf4) != 0)
            NColProcessCandidate(func, *p);
        else
            NColRewriteCandidate(func, *p);
    }

    NColSinkStores(func);
    if (*(unsigned *)(state + 0xf694) == 0 && *(unsigned *)(state + 0xdcf4) == 0)
        NColDetectDuplicateSpills(func);

    freemem(8);
    freemem(0xf);
    LgFreeReachInfoGraph(func->reach);
}
