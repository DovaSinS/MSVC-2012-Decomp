// Trying to improve an allocation by using a gap in a physical register's availability.
#include "recon_common.h"

struct LifeRegInfo {
    char pad[0x24];
    unsigned reg;
};
struct RegionHead {
    void *next;
    char pad[4];
    unsigned start;
    unsigned end;
};

tagSYM *NColSearchForRegionWithGap(unsigned, unsigned, unsigned, tagBV *, void *, void *, void *);
void NColAdjustWindow(unsigned *, unsigned *);
int NColUsesInWindow(tagNCOLREGION *, unsigned, unsigned);
void NColSubtractWindowFromRegion(tagNCOLREGION *, unsigned, unsigned, unsigned *, unsigned *);
void NColAddWindowToRegAvail(tagNCOLREGION *, unsigned, unsigned);
void NColNewTupleRangesFromWindow(tagSYM *, unsigned, unsigned, int *, tagSYM *, unsigned);
void NColDesiredReg(tagNCOLREGION *, unsigned);

// @ 0x100c6940 open other: the two window values and the desired-register choice need the exact callee signatures before the register allocation can settle
tagSYM *NColTryToImproveAllocation(tagNCOLLIFETIME *life, tagNCOLREGION *region, tagBV *bv,
                                   unsigned first, unsigned last, int *out, int flag)
{
    if (!tls_dcf4 || FWvmSafe)
        return 0;
    unsigned reg = ((LifeRegInfo *)life->field_4)->reg;
    void *gap;
    unsigned w1, w2;
    tagSYM *result = NColSearchForRegionWithGap(first, last, reg, bv, &w1, &w2, &gap);
    if (!result)
        return 0;
    NColAdjustWindow(&w1, &w2);
    if (flag) {
        result = (tagSYM *)gap;
    } else {
        if (tls_f670[w1] != tls_f670[last]) {
            if (!NColUsesInWindow(region, first, last))
                return 0;
            NColSubtractWindowFromRegion(region, first, last, &w1, &w2);
            NColAddWindowToRegAvail((tagNCOLREGION *)gap, w1, w2);
            NColNewTupleRangesFromWindow((tagSYM *)life->field_8, first, last, out, (tagSYM *)region, last);
            RegionHead *r = (RegionHead *)gap;
            if (((unsigned short)r->start & 0xfff) != reg)
                NColDesiredReg((tagNCOLREGION *)r, reg);
            result = (tagSYM *)r;
        } else {
            result = 0;
        }
    }
    return result;
}
