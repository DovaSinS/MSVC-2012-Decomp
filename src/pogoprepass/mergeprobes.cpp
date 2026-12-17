// Merge sorted runs of value-count records, expanding aux-encoded runs first.
// tagPGDVALUECOUNTRECORD is a union in the original (mangling uses T, not U).
#include "pogo.h"

#pragma pack(push, 1)

union tagPGDVALUECOUNTRECORD {
    DWORD dwords[4];
    struct {
        DWORD keyLow;
        DWORD keyHigh;
        DWORD countLow;
        DWORD countHigh;
    } r;
};

// @ 0x10219290 open
// other: the original loops over consecutive run pairs (the WORD argument counts runs, not
// records), decodes aux records with PogoPrepReadValueCountAux, and merges with movsd copies and
// adc count accumulation. Reproducing that loop and its register allocation exceeds ten tries.
void __fastcall PogoPrepMergeValueProbes(
    WORD runs, tagPGDVALUECOUNTRECORD *run2, tagPGDVALUECOUNTRECORD *end, int includeCounts)
{
    (void)runs; (void)run2; (void)end; (void)includeCounts;
}

#pragma pack(pop)
