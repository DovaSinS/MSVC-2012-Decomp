#include "fleet/p2dpc_s016.h"

extern "C" int __fastcall sub_102347e0(unsigned short op);
extern "C" int __fastcall sub_102348f0(unsigned short op);

// @ 0x10234920 open regalloc: the build picks different registers for the result and the operand of the wrapped-intrinsic test
int IsDPWrappedIntrinsic(Tuple *t)
{
    int result = 0;
    if ((unsigned char)t->kind == 0x12) {
        unsigned short op = *(unsigned short *)((char *)t + 0x48);
        if ((sub_102347e0(op) || sub_102348f0(op)) &&
            op != 0x985 && op != 0x985 - 0x21 && op != 0x953)
            result = 1;
    }
    return result;
}
