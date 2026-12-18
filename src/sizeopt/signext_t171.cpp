// Sign-extension tests on small integer leaves.
#include "fleet/tuple_s012.h"

struct SzoSym {
    int pad[14];
    unsigned short pad_38;
    unsigned char flags_3a;
};

void __stdcall Init(unsigned b, unsigned width, TupleType *out);
__int64 __stdcall FixIval(__int64 v);

// @ 0x10142a60 open layout: the Init/FixIval body matches, but the compiler places the kind==0 return and the frame differently
int __fastcall SzoLeafHiSignExtensionOfLo16(Tuple *t)
{
    unsigned char kind = t->kind;
    if (!kind)
        return 0;
    if (kind <= 2)
        return (((SzoSym *)t->field_24)->flags_3a >> 1) & 1;
    if (kind != 7)
        return 0;
    TupleType type;
    Init(1, t->type.bits & 0xfff, &type);
    __int64 v = *(const __int64 *)&t->field_28;
    __int64 fixed = FixIval(v);
    short lo = (short)t->field_28;
    if (fixed == (__int64)lo)
        return 1;
    return 0;
}
