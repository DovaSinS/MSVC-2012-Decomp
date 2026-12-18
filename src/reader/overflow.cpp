// Overflow-check insertion.
#include "fleet/reader_s073.h"

// @ 0x101e2100 open other: the 64-bit overflow arithmetic and FixIval/RdrQuestionOp sequence does not match yet
void RdrOverflowcheck(tagTUPSTACK **s)
{
    Tuple *t = RdrTupStackPop(s);
    (void)t;
}
