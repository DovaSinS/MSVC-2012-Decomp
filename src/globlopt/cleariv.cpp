// Clear the induction-variable bits of a tuple's destination symbol list.
#include "globopt.h"

struct tagBV;
unsigned char SbvTestBit(tagBV *bv, unsigned long bit);
void SbvClrBit(tagBV *bv, unsigned long bit);

struct ClearIVState {
    char pad_0[0xdd8c];
    tagBV *clearSet;                        // 0xdd8c
    char pad_dd90[0xddb8 - 0xdd90];
    tagBV *testSet;                         // 0xddb8
};
extern __declspec(thread) ClearIVState tls_0;

// @ 0x101116b0 forced 0,2,3,4,5,6,1
int LoptClearInductionVariable(Tuple *t)
{
    tagSYM *sym = (tagSYM *)((Tuple *)t->dst)->sym;
    if (SbvTestBit(tls_0.testSet, sym->field_20))
        return 0;
    for (sym = (tagSYM *)sym->field_c; sym; sym = (tagSYM *)sym->field_10)
        SbvClrBit(tls_0.clearSet, sym->field_20);
    return 1;
}
