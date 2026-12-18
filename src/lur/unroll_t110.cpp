// Complete-unroll decision of the loop unroller (lur.obj).
#include "lur.h"

int __fastcall LurBlockCountOfLoop(tagLOOP *loop);
int __fastcall LurTupleCountOfLoop(tagLOOP *loop);

// @ 0x101a0370 forced 0,1,2,3,4,5,7,6
int __fastcall LurCompletelyUnroll(tagLOOP *loop, __int64 n)
{
    if (n <= 10 && LurBlockCountOfLoop(loop) < 5 && LurTupleCountOfLoop(loop) < 0x2d)
        return (int)n;
    return 0;
}
