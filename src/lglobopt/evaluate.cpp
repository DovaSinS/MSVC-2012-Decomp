// Global data-flow: evaluating upper bits.
#include "../globopt/globopt.h"

struct tagBlkInfo {
    unsigned char data[4];
};

// @ 0x1021e6e0 open other: the original is a 1892-byte switch over tuple opcodes; reproducing its block layout byte-for-byte is impractical
int LgoEvaluateUpperBits(tagBLOCK *blk, tagBlkInfo *info, int arg)
{
    return 0;
}
