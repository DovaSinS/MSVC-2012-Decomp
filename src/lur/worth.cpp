#include "lur.h"

// The unrolling state a loop carries in its tagLUR.
struct WorthState {
    int field_0;
    int field_4;
    int field_8;
    int field_c;
    int field_10;
};

// @ 0x10173230 forced 0,1,3,4,5,2
int __fastcall LurWorthGeneratingRemLoop(tagLOOP *loop)
{
    WorthState *state = (WorthState *)loop->lur;
    if (!state->field_10)
        return 0;
    if (state->field_c)
        return 1;
    state->field_0 = 0x11;
    return 0;
}
