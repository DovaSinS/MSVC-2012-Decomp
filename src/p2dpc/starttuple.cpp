#include "p2dpc.h"

class Tuple {
public:
    int pad[3];               // 0..0xb
    unsigned char field_c;    // 0xc
    unsigned char flags_d;    // 0xd
    int pad1[4];              // 0xe..0x1d
    unsigned short field_20;  // 0x20
    int pad2[9];              // 0x22..0x47
    unsigned short field_48;  // 0x48
};

class TupleToHLSLCodeSegLocMap {
public:
    Tuple *curTuple;          // 0x0
    Tuple *otherTuple;        // 0x4
    int field_8;
    unsigned short field_c;
    void __thiscall EndTuple(Tuple *, unsigned, unsigned);
    void __thiscall StartTuple(Tuple *, unsigned, short, unsigned, unsigned);
};

// @ 0x10237160 open regalloc: original keeps curTuple in ecx with push/pop save; this build uses eax. 91 vs 95 bytes, logic and offsets match.
void __thiscall TupleToHLSLCodeSegLocMap::StartTuple(Tuple *t, unsigned a2, short a3, unsigned a4, unsigned a5)
{
    if (!t || !(t->flags_d & 1))
        return;
    Tuple *prev = curTuple;
    if (prev == t)
        return;
    if (prev != otherTuple) {
        unsigned short w = t->field_20;
        if (w != 0)
            return;
        if (t->field_c != 0x12)
            return;
        if (t->field_48 != 0x992)
            return;
    }
    EndTuple(prev, a4, a5);
    field_8 = a2;
    curTuple = t;
    field_c = (unsigned short)a3;
}
