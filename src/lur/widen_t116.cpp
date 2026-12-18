// LurTryWidenComparison: widen a comparison when a matching widening instruction is present.

#include "lur.h"

struct LWChainA { char pad_0[8]; void *field_8; };
struct LWChainB { char pad_0[0x20]; void *field_20; };
struct LWLoopWide {
    char pad_0[0x10];
    LWChainA *field_10;     // 0x10
    char pad_14[4];
    void *field_18;         // 0x18
    char pad_1c[0x30];
    int field_4c;           // 0x4c
};
struct LWTupleWide {
    char pad_0[0x18];
    Tuple *prev;            // 0x18
    char pad_1c[0x14];
    int field_2c;           // 0x2c
    char pad_30[0xc];
    void *field_3c;         // 0x3c
};

int __fastcall LurIsWideningComparison(tagLOOP *loop, Tuple *t);
void __fastcall LurWidenComparison(tagLOOP *loop, Tuple *t);
int __fastcall LurIsZeroTripTestOfAnInnerLoop(Tuple *t, tagLOOP *loop, void **out);

static int WidenOpcodeOk(unsigned op)
{
    if (op == 0x54d)
        return 1;
    if (op <= 0x5bb || op >= 0x71d)
        return 0;
    if (op == 0x627 || op == 0x63f || op == 0x6ae || op == 0x6af)
        return 0;
    return 1;
}

// layout: the whole widening decision is present, but the profiled compiler moved the opcode-range tests and the zero-trip-test blocks into a cold area, and the build shares the two widen calls differently; the loop/field_2c compare also uses a different register.
// @ 0x1004a170 open layout: the profiled compiler moved the opcode-range and zero-trip blocks to a cold area
int __fastcall LurTryWidenComparison(tagLOOP *loop, Tuple *t)
{
    if (!LurIsWideningComparison(loop, t))
        return 0;
    LWLoopWide *l = (LWLoopWide *)loop;
    if (!(l->field_4c & 2) || ((LWTupleWide *)t)->field_2c != (int)(long)l->field_18)
        return 0;
    LWChainA *a = l->field_10;
    a = (LWChainA *)a->field_8;
    a = (LWChainA *)a->field_8;
    LWChainB *b = (LWChainB *)a;
    Tuple *instr = (Tuple *)b->field_20;
    Tuple *p = instr->prev;
    if ((p->flags & TUPLE_IS_INSTR) && p->opcode == 0x52a) {
        LurWidenComparison(loop, p);
        LurWidenComparison(loop, t);
        return 1;
    }
    if (p->kind != 0x11)
        return 0;
    if (((LWTupleWide *)p)->field_3c == 0 && !WidenOpcodeOk(p->opcode))
        return 0;
    Tuple *prev = p->prev;
    if (LurIsWideningComparison(loop, prev)) {
        LurWidenComparison(loop, prev);
        LurWidenComparison(loop, t);
        return 1;
    }
    void *ztt = 0;
    if (LurIsZeroTripTestOfAnInnerLoop(t, loop, &ztt)) {
        Tuple *z = (Tuple *)ztt;
        Tuple *zi = z->prev;
        zi = zi->prev;
        if ((zi->flags & TUPLE_IS_INSTR) && zi->opcode == 0x52a) {
            LurWidenComparison(loop, zi);
            LurWidenComparison(loop, t);
            return 1;
        }
        if (zi->kind != 0x11)
            return 0;
        if (((LWTupleWide *)zi)->field_3c != 0) {
            Tuple *zp = zi->prev;
            if (LurIsWideningComparison(loop, zp)) {
                LurWidenComparison(loop, zp);
                LurWidenComparison(loop, t);
                return 1;
            }
        }
    }
    return 0;
}
