// Finding the next comparison instruction.
#include "globopt.h"

Tuple *FindNextInstrBB(Tuple *t);
int HasBranchLabel(Tuple *t);

// @ 0x101c32a0 open other: the original is a 359-byte loop with copyprop bookkeeping; reproducing its stack layout byte-for-byte is impractical
Tuple *GoptFindNextCompareInstr(tagBLOCK **blk, Tuple **t, __int64 pos)
{
    return 0;
}
