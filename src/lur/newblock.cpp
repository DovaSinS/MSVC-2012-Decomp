#include "decls.h"

// @ 0x101b2e80 forced frame align pad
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
