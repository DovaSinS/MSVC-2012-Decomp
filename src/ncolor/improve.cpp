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

// Notes (measured with tools/check.py). The callees above are declared with signatures that do not match their public
// names; the ones below do (decoded from the names in data/functions.csv), and a body that uses them reaches 84% of the instructions:
//   tagNCOLREGION *NColSearchForRegionWithGap(unsigned, unsigned, unsigned, tagBV *, tagNCOLLIFETIME **, unsigned *, unsigned *, tagSYM *);
//   void NColAdjustWindow(unsigned *, unsigned *, unsigned, unsigned);
//   int  NColUsesInWindow(tagNCOLREGION *, unsigned, unsigned);
//   void NColSubtractWindowFromRegion(tagNCOLLIFETIME *, tagNCOLREGION *, tagNCOLLIFETIME *, unsigned, unsigned *);
//   void NColAddWindowToRegAvail(tagSYM *, unsigned, unsigned);
//   void NColNewTupleRangesFromWindow(unsigned, unsigned, tagNCOLLIFETIME *, tagNCOLREGION *, int *);
//   tagSYM *NColDesiredReg(tagSYM *, unsigned, tagBV *);          // returns the register symbol
// The gap (a SearchResult, field 0x1c is the available-register symbol) comes back from the search, so the result
// is avail = found->field_1c; the shared return is `if ((avail->bits & 0xfff) != reg) avail = NColDesiredReg(avail, reg, bv); return avail;`.
// The remaining difference is the register assignment (256 bytes against 251): the original has sub esp,0x1c, spills
// life and region at entry, keeps reg in ebx and uses no edi; builds without the profile put life in ebx and region
// in edi and give reg a slot. The original also places the return-0 block in the middle of the function and the
// NColDesiredReg block after the epilogue, as the profile's block weights would.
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
