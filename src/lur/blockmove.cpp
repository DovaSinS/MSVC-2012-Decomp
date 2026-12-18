// Block-move initialisation of the loop unroller (lur.obj).
#include "lur.h"

void __fastcall LurBlockMoveInit(tagLOOP *loop);
int __fastcall LurPreferBlockMoveIntrinsics(tagLOOP *loop);

// @ 0x10087290 forced 0,5,6,1,2,4,3
void __fastcall LurBlockMoveInit(tagLOOP *loop)
{
    for (; loop; loop = loop->next) {
        LurBlockMoveInit(loop->nested);
        if (loop->lur && LurPreferBlockMoveIntrinsics(loop))
            *(int *)loop->lur = 0x10;
    }
}
