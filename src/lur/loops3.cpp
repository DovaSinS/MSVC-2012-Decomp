#include "lur.h"

// @ 0x101d2030 open  layout: loop rotated, loop argument kept in esi
int __fastcall LurContainedInLoop(tagLOOP *loop, Tuple *t)
{
    if (t->kind == KIND_SSA_DEF)
        return 0;
    while (t->kind != KIND_BLOCK)
        t = t->prev;
    tagBLOCK *b = *(tagBLOCK **)((char *)t + 0x28);
    tagLOOP *owner = *(tagLOOP **)((char *)b + 0xac);
    if (owner == loop)
        return 1;
    if (!owner)
        return 0;
    return LurContainedInNests(owner, loop) != 0;
}

// @ 0x101d2d10 open  layout: compiler places the return-0 blocks out of source order and saves edi
int __fastcall LurInvariantDef(tagLOOP *loop, Tuple *t)
{
    if (t->opcode == 0x529) {
        tagBLOCK *b = Tuple::FindBlock(t);
        if (b == loop->header)
            return 1;
        tagLOOP *owner = *(tagLOOP **)((char *)b + 0xac);
        if (owner == loop)
            return 0;
        if (LgIsParentLoop(owner, loop))
            return 0;
    }
    return LurContainedInLoop(loop, t);
}
