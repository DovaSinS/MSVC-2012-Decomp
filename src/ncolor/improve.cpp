// Trying to improve an allocation by using a gap in a physical register's availability.
#include "fleet/ncolor_internal_s003.h"

struct tagNCOLREGION;

struct tagSYM {
    unsigned bits;
    char pad[0x20];
    unsigned reg;                                    // 0x24
};

struct LifeInfo {
    int field_0;
    tagSYM *field_4;                                 // 0x4
};

struct SearchResult {
    char pad[0x1c];
    tagSYM *field_1c;                                // 0x1c
};

extern __declspec(thread) int tls_dcf4;
extern __declspec(thread) unsigned *tls_f670;
extern int FWvmSafe;

tagNCOLREGION *NColSearchForRegionWithGap(unsigned, unsigned, unsigned, tagBV *, tagNCOLLIFETIME **, unsigned *, unsigned *, tagSYM *);
void NColAdjustWindow(unsigned *, unsigned *, unsigned, unsigned);
int NColUsesInWindow(tagNCOLREGION *, unsigned, unsigned);
void NColSubtractWindowFromRegion(tagNCOLLIFETIME *, tagNCOLREGION *, tagNCOLLIFETIME *, unsigned, unsigned *);
void NColAddWindowToRegAvail(tagSYM *, unsigned, unsigned);
void NColNewTupleRangesFromWindow(unsigned, unsigned, tagNCOLLIFETIME *, tagNCOLREGION *, int *);
tagSYM *NColDesiredReg(tagSYM *, unsigned, tagBV *);

// @ 0x100c6940 open 84% regalloc: the original reserves 0x1c bytes, spills life and region at entry and keeps reg in ebx; the build puts life in ebx and region in edi. Its return-0 block stands mid-function and the NColDesiredReg call after the return
tagSYM *NColTryToImproveAllocation(tagNCOLLIFETIME *life, tagNCOLREGION *region, tagBV *bv,
                                   unsigned first, unsigned last, int *out, int flag)
{
    if (!tls_dcf4 || FWvmSafe)
        return 0;
    tagSYM *sym = ((LifeInfo *)life)->field_4;
    unsigned reg = sym->reg;
    tagNCOLLIFETIME *gap;
    unsigned windowB;
    unsigned windowA;
    unsigned savedLast = last;
    tagNCOLREGION *found = NColSearchForRegionWithGap(first, last, reg, bv, &gap, &windowB, &windowA, sym);
    if (!found)
        return 0;
    NColAdjustWindow(&first, &last, windowB, windowA);
    if (!flag) {
        if (tls_f670[last] == tls_f670[savedLast])
            return 0;
        if (!NColUsesInWindow(region, first, last))
            return 0;
    }
    NColSubtractWindowFromRegion(gap, found, life, first, &last);
    tagSYM *avail = ((SearchResult *)found)->field_1c;
    NColAddWindowToRegAvail(avail, first, last);
    NColNewTupleRangesFromWindow(first, last, life, region, out);
    if (((unsigned short)avail->bits & 0xfff) != reg)
        avail = NColDesiredReg(avail, reg, bv);
    return avail;
}
