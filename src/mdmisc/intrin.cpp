// Intrinsic-use safety checks in the global optimiser.
#include "tuple.h"

struct InnerValue {
    char pad_0[0x24];
    int field_24;                          // 0x24
};
struct KindHolder {
    char pad_0[0xc];
    unsigned char kind;                    // 0xc
    char pad_d[0x24 - 0xd];
    InnerValue *field_24;                  // 0x24
    char pad_28[0x30 - 0x28];
    KindHolder *field_30;                  // 0x30
};
struct RawSym {
    char pad_0[0x18];
    KindHolder *field_18;                  // 0x18
};

// @ 0x101aef20 open layout: the split profile moves the range and complex blocks to the cold area; the build keeps them inline and uses setge where the original branches on cmp 0x10
int __fastcall MdmGSOptCheckIntrinUseIsSafe(Tuple *t)
{
    unsigned n = t->intrinNum;
    if (n > 0x31d) {
        if (n == 0x5ee)
            return 1;
        if (n != 0x7b8)
            return 0;
        KindHolder *h = ((RawSym *)t->src->sym)->field_18->field_30;
        unsigned mask = 1u << h->kind;
        if ((mask & 0x18) == 0)
            return 0;
        if (h->field_24->field_24 < 0x10)
            return 0;
        return 1;
    }
    if (n == 0x31d) {
        Tuple *x = t->src->next->next;
        KindHolder *h = ((RawSym *)x->sym)->field_18->field_30;
        unsigned mask = 1u << h->kind;
        if ((mask & 0x18) == 0)
            return 0;
        if (h->field_24->field_24 < 0x10)
            return 0;
        return 1;
    }
    if (n < 0x206)
        return 0;
    if (n <= 0x20a)
        return 1;
    if (n <= 0x2b0)
        return 0;
    if (n <= 0x2b7)
        return 1;
    if (n <= 0x319)
        return 0;
    if (n <= 0x31c)
        return 1;
    return 0;
}
