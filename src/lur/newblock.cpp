#include "decls.h"

// @ 0x101b2e80 open  frame: every instruction matches except that the original reserves an extra unused 4-byte local (a second push ecx); no source form was found that keeps the slot without adding a store
tagBLOCK *__fastcall LurNewBlock(tagFUNC *fn, tagBLOCK *b, tagBLOCK *c)
{
    tagBLOCK *saved = b;
    Tuple *blk = Tuple::MakeBlock();
    Tuple::InsertAfter(c->field_1c->prev, blk);
    tagBLOCK *result = FgInsertBlock(fn, c, blk, c->field_1c);
    result->field_be = saved->field_be;
    result->field_c0 = saved->field_c0;
    result->field_ac = saved->field_ac;
    return result;
}
