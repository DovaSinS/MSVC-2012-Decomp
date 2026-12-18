#include "lur.h"

int __fastcall LurContainedInNests(tagLOOP *inner, tagLOOP *outer);

int __fastcall LurIsExitBlock(tagLOOP *loop, tagBLOCK *block);

// @ 0x101d1f60 exact
tagBLOCK *__fastcall LurBlockOutside(tagLOOP *loop, tagBLOCK *block)
{
    BlockNest *n;
    for (n = block->nests; n; n = n->next) {
        BlockNest *inner = n->nested;
        if (inner->owner != loop)
            return (tagBLOCK *)inner;
    }
    return 0;
}
