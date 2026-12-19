#include "tuple.h"
struct InlinedFrame;
struct tagLINERANGE {
    char field_0[0x1c];
    InlinedFrame *frame;
};
tagLINERANGE *LinVirtualToLineRange(unsigned long line);

// The inlined call a tuple's line belongs to, or 0 without a line.
// @ 0x1019ae10 exact
InlinedFrame *TupGetInlinedFrame(Tuple *t)
{
    unsigned long line = t->line;
    if (line)
        return LinVirtualToLineRange(line)->frame;
    return 0;
}
