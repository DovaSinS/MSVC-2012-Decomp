#include "tuple.h"
struct InlinedFrame {
    InlinedFrame *outer;
    int field_4;
    unsigned long line;
};
struct tagLINERANGE {
    char field_0[0x1c];
    InlinedFrame *frame;
};
tagLINERANGE *LinVirtualToLineRange(unsigned long line);

// The line of a tuple in the function it ended up in: that of the outermost inlined call.
// @ 0x100f8940 exact
unsigned long TupGetFlatLineNumber(Tuple *t)
{
    unsigned long line = t->line;
    tagLINERANGE *range = LinVirtualToLineRange(line);
    if (range) {
        for (InlinedFrame *f = range->frame; f; f = f->outer)
            line = f->line;
        return line;
    }
    return 0;
}
