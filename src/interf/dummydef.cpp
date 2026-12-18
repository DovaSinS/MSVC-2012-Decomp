// The number of the dummy definition of a symbol that may be restrict-qualified.
#include "internal.h"

struct SymDefInfo {
    tagBV *field_0;
    unsigned field_4;           // the dummy definition number when nothing better is found
};
struct SymScope {
    int field_0;
    int field_4;
};

int __fastcall WpaSymIsUserRestrict(tagSYM *sym);
int __fastcall WpaSymCanBeRestrict(tagSYM *sym);
struct tagSYMBOL;
unsigned __fastcall SSGetIsWpaNoRestrict(tagSYMBOL *scope);
unsigned __fastcall SbvNext(tagBV *bv);

// @ 0x1010e650 open regalloc: the original reloads sym->field_38 into eax then ecx=[eax] before SbvNext and places the return block before the loop block; this build loads ecx directly and puts the return last
unsigned __fastcall ItfGetDummyDefNo(tagSYM *sym)
{
    unsigned result = ((SymDefInfo *)sym->field_38)->field_4;
    if (WpaSymIsUserRestrict(sym) ||
        (WpaSymCanBeRestrict(sym) && !SSGetIsWpaNoRestrict((tagSYMBOL *)((SymScope *)sym->field_c)->field_4))) {
        SbvNext(0 ? 0 : *(tagBV **)sym->field_38);
        unsigned next = SbvNext(0);
        if (next != (unsigned)-1)
            result = next;
    }
    return result;
}
