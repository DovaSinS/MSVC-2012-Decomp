// Re-initialise induction variables and register constants inside a loop.
#include "globopt.h"

struct tagBLOCK;
struct tagLOOP {
    int field_0;
    int field_4;
    int field_8;
    int field_c;
    tagBLOCK *field_10;
    tagBLOCK *header;                           // 0x14
};

Tuple *__fastcall LoptUseOrDefInRange(Tuple *first, Tuple *end, Tuple *probe);
Tuple *__fastcall LoptGenExpression(TupleType type, Tuple *a, TupleType b, unsigned char c);
void __fastcall TupleInsertBefore(Tuple *where, Tuple *t);

struct ReinitState {
    char pad_0[0xde54];
    Tuple *expr;                                // 0xde54
};
extern __declspec(thread) ReinitState tls_0;

// @ 0x101a62d0 open regalloc: the original keeps the loop block in ebx and the use/def range in esi/edi and pushes ebx as a call argument; this build recomputes the range from ecx and rotates the registers
Tuple *LoptReInitIV(Tuple *t, tagLOOP *loop)
{
    tagBLOCK *b = loop->field_10;
    if (LoptUseOrDefInRange((Tuple *)((char *)b + 0x1c), b->first, t))
        return 0;
    TupleType type;
    type.bits = (unsigned)t->type.bits;
    Tuple *e = LoptGenExpression(type, t, type, 0);
    return Tuple::MakeUnary(0x510, type, t, e, Tuple::InsertBefore, tls_0.expr);
}

// @ 0x101a6260 open regalloc: the original keeps the loop block in edi and computes its range with lea edx+0x1c; this build reloads the block into a different register and orders the stores differently
void LoptReInitRC(Tuple *t, tagLOOP *loop)
{
    tagBLOCK *b = loop->field_10;
    if (LoptUseOrDefInRange((Tuple *)((char *)b + 0x1c), b->first, t))
        return;
    TupleType type;
    type.bits = (unsigned)t->type.bits;
    Tuple *e = LoptGenExpression(type, t, type, 0);
    Tuple::MakeUnary(0x510, type, t, e, Tuple::InsertBefore, tls_0.expr);
}
