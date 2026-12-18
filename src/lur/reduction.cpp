// Loop unrolling of reduction loops (lur.obj).
#include "lur.h"

// The per-loop unrolling state holds the fixed trip count at +0x10.
struct LurUnrollState {
    char pad_0[0x10];
    int fixedTrip;
};

int __fastcall LurDivisableFixedTrip(tagLOOP *loop, int trip);
void __fastcall LurUnrollModuloDoLoop(tagFUNC *func, tagLOOP *loop, int trip, int flag);
void __fastcall LurUnrollDoFixedAmount(tagLOOP *loop, int trip, int flag);

// @ 0x1016ff90 forced 0,2,3,1
void __fastcall LurUnrollReduction(tagFUNC *func, tagLOOP *loop)
{
    int trip = ((LurUnrollState *)loop->lur)->fixedTrip;
    if (LurDivisableFixedTrip(loop, trip))
        LurUnrollDoFixedAmount(loop, trip, 1);
    else
        LurUnrollModuloDoLoop(func, loop, trip, 1);
}
