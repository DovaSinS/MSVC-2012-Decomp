#include "decls.h"

// @ 0x101a50b0 forced 0,1,3,2
int __fastcall LurClassifyWhile(tagLOOP *loop, __int64 a, __int64 b, __int64 c)
{
    (void)c;
    struct Outs { int w, x, y, z; } o;
    int amount = LurDetermineWhileUnrollAmount(loop, a, &o.x, &o.y, &o.z);
    LurReplaceShiftsByRotates(loop);
    if (amount >= 2) {
        LurCacheUnrollInfo(loop, (lurClassTag)2, 0, amount, c, a, b, o.x, o.y, o.z);
        return 1;
    }
    LurCacheUnrollInfo(loop, (lurClassTag)0x12, 0, amount, c, a, b, o.x, o.y, o.z);
    return 0;
}
