// Loop unrolling performed while turning a do-loop into tuple form.
#include "vect.h"
#include "vnf.h"

typedef void (__fastcall *InsCB)(Tuple *, Tuple *);

Tuple *__fastcall sub_1004b520(Tuple *, Tuple **);                         // Tuple::CopyUniqueList
void   __fastcall sub_100a8b50(Tuple *, Tuple *);                          // Tuple::InsertListAfter
__int64 __fastcall sub_100ae740(__int64, __int64, TupleType);              // Tuple::FixIval
void   __fastcall sub_100db600(Tuple *, Tuple *);                          // Tuple::InsertAfter
Tuple *__fastcall sub_100cec10(TupleType);                                 // Tuple::MakeTmpVar
Tuple *__fastcall sub_100bf6e0(unsigned long, TupleType, Tuple *, Tuple *, InsCB, Tuple *); // MakeTmpBinary
void   __fastcall sub_10111510(Tuple *, Tuple *);                          // Tuple::InsertBefore

// The loop record reached from the loop tuple's field_3c.
struct UnrollInfo {
    char field_0[0x1c];
    Tuple *stride;
    char field_20[0x4c];
    Tuple *body;                // +0x6c
    char field_70[0x38];
    unsigned char field_b0;
    unsigned char field_b1;
    unsigned char field_b5;
    char pad[0x28];
    int unrollCount;            // +0xd8
    int field_dc;
    int field_e0;
    char field_e4[0x224];
    Tuple *field_308;
};

// @ 0x101644c0 open regalloc: the original keeps the loop tuple in esi and reuses ebx for the zero count; this build keeps them in other registers and the first difference is in the prologue.
Tuple *__fastcall VNF_UnrollLoop(tagFUNC *func, Tuple *t)
{
    UnrollInfo *info = *(UnrollInfo **)&t->field_3c;
    if (!info->field_b1) {
        info->unrollCount = 0;
        return info->body;
    }

    if (info->field_e0 != 0 || info->field_b5 != 0 || info->field_b0 != 0)
        return info->body;

    int count = info->unrollCount;
    if (count == 0 || (unsigned)count > 0xff) {
        info->unrollCount = 0;
        return info->body;
    }

    // Clone the body once per unroll factor and chain the copies together.
    Tuple *first = info->stride;
    Tuple *list = sub_1004b520(first, 0);
    Tuple *prev = list;
    for (int i = 1; i < count; ++i) {
        Tuple *copy = sub_1004b520(first, 0);
        sub_100a8b50(prev, copy);
        prev = copy;
    }

    // Scale the loop invariant by the unroll factor.
    __int64 scaled = sub_100ae740((__int64)count, 0, *(TupleType *)&first->type);
    Tuple *ivar = sub_100cec10(*(TupleType *)&first->type);
    Tuple *mul = sub_100bf6e0(0x53e, *(TupleType *)&ivar->type, ivar,
                              (Tuple *)scaled, sub_10111510, t);
    sub_100db600(list, mul);
    info->field_308 = list;
    return info->body;
}
