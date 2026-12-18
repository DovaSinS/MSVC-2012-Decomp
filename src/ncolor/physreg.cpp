// Making a physical register available.
#include "fleet/ncolor_internal_s003.h"
#include "fleet/ncolor_s003.h"

struct tagSYM {
    unsigned bits;
    int field_4;
    int field_8;
    int field_c;
};

struct RegBV {
    char pad[0xc];
    unsigned count;                                 // 0xc
};

struct RegRegion {
    char pad[0x10];
    RegBV *field_10;                                // 0x10
    char pad2[0x10];
    unsigned field_24;                              // 0x24
    unsigned field_28;                              // 0x28
};

struct PhysregState {
    unsigned field_0;
    unsigned field_4;
    unsigned field_8;
    unsigned field_c;
    unsigned field_10;
};

extern __declspec(thread) tagBV *tls_f654[64];
extern __declspec(thread) int tls_f694;
extern __declspec(thread) PhysregState *tls_f668;

tagSYM *NColSelectPhysregToMakeAvail(tagSYM *, unsigned, unsigned, tagBV *, unsigned int *);
void NColAddToPhysregSpillList(tagSYM *, unsigned, unsigned);

// @ 0x10222350 open other: the register allocation keeps the selected register in edi and the region fields in esi; the build spreads them across ebx/edi/exx
tagSYM *NColMakePhysregAvail(tagSYM *sym, tagNCOLREGION *region, tagBV *bv)
{
    RegRegion *r = (RegRegion *)region;
    RegBV *rb = r->field_10;
    unsigned reg = 0;
    unsigned width = r->field_28;
    tagSYM *result = 0;
    if (rb->count < width) {
        width = rb->count;
        unsigned val = r->field_24;
        result = NColSelectPhysregToMakeAvail(sym, val, width, bv, &reg);
        NColAddToPhysregSpillList(result, val, reg);
        RegBV *avail = (RegBV *)tls_f654[reg];
        if ((1u << (unsigned char)avail->count) & 0xa0000) {
            tls_f694 = 1;
            PhysregState *st = tls_f668;
            st->field_4 = reg;
            st->field_c = reg;
            st->field_0 = val;
            st->field_8 = val;
            st->field_10 = 1;
        }
    }
    return result;
}
