// Whether an operand is being tracked through its definition.
#include "internal.h"

struct tagBV;
struct KindNode {
    char pad[8];
    unsigned char kind;                     // 0x08
};
struct MidNode {
    char pad[4];
    KindNode *field_4;
};
struct DEFINFO {
    char pad[4];
    MidNode *field_4;
    tagBV *field_8;
};

int __fastcall ProcessOprBeingTrackedAux(Tuple *t, tagBV *bv, DEFINFO *d, int flag, int *out);
void __fastcall SbvFreeList(tagBV *bv);

// @ 0x100d0750 exact
int __fastcall ProcessOprBeingTracked(Tuple *t, tagBV *bv, DEFINFO *d)
{
    int slots[2];
    slots[1] = 1;                               // the flag Aux reports back
    int result = ProcessOprBeingTrackedAux(t, bv, d, 1, &slots[1]);
    if (!slots[1] || !d->field_4 || d->field_4->field_4->kind == 0xc)
        return result;
    if (d->field_8)
        SbvFreeList(d->field_8);
    return 0;
}
