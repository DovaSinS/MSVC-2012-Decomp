// Choosing a physical register to make available.
#include "fleet/ncolor_internal_s003.h"

struct tagSYM {
    unsigned bits;
    int field_4;
    int field_8;
    int field_c;
};

// @ 0x10222580 open other: not yet implemented; the original is a 615-byte two-pass search over overlapping regions
tagSYM *NColSelectPhysregToMakeAvail(tagSYM *a, unsigned b, unsigned c, tagBV *d, unsigned int *e)
{
    return a;
}
