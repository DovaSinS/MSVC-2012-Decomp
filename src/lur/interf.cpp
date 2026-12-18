#include "lur.h"

void __fastcall LurIntermediateLoopInterfInfo(tagLOOP *loop);

// Walk the loop tree, building the intermediate interference information of
// each nested loop before the loop itself.
// @ 0x10179090 exact
void __fastcall LurIntermediateInterfInfo(tagLOOP *loop)
{
    for (; loop; loop = loop->next) {
        LurIntermediateInterfInfo(loop->nested);
        LurIntermediateLoopInterfInfo(loop);
    }
}
