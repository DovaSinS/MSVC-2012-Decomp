#include "decls.h"

// @ 0x101a0410 open  regalloc: the original keeps the running count in edi and the exit marker in esi, loads both unroll fields before the sign test and shares the nest search's advance block; this build swaps count and marker, loads field_14 in the taken branch, and duplicates the search test
int __fastcall LurTupleCountOfLoop(tagLOOP *loop)
{
    int count = 0;
    Tuple *marker = (Tuple *)loop->latch->field_0;
    BlockNest *n = (BlockNest *)loop->header;
    for (;;) {
        n = n->next;
        if ((void *)n == (void *)marker)
            break;
        if (n->owner == loop) {
            Tuple *t = n->field_1c;
            while ((t = t->next) != n->field_20)
                ++count;
        }
    }
    for (tagLOOP *sub = loop->nested; sub; sub = sub->next) {
        int c = LurTupleCountOfLoop(sub);
        tagLUR *lur = sub->lur;
        if (!lur) {
            count += c;
            continue;
        }
        int unroll = lur->field_10;
        int total = lur->field_14 + unroll;
        if (unroll > 0)
            count += total * c;
        else
            count += c;
    }
    return count;
}
