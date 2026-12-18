#include "lur.h"

// A second view of the tuple's kind byte, so the two tests below stay
// separate memory compares.
struct KindView { char field_0[0xc]; unsigned char kind; };

// @ 0x10089aa0 open schedule: the original tests the kind byte twice at the head of an unrotated loop; this compiler rotates the loop and either caches the byte in al or inverts the head branch. Volatile reads keep both memory compares but not the block order.
int __fastcall LurStillInLoop(tagLOOP *loop, Tuple *t)
{
    for (;;) {
        if (t->kind == KIND_SSA_DEF)
            return 0;
        if (((KindView *)t)->kind == KIND_SSA_REF) {
            BlockNest *nest = (BlockNest *)t->field_28;
            if (!nest || nest->owner != loop)
                return 0;
            return 1;
        }
        t = t->prev;
    }
}
