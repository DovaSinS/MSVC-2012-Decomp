#include "alignment.h"
unsigned char MscRestrictAlign(TupleType, unsigned char);

// @ 0x10079a20 open 91% frame: shift result spills at -8 rather than reusing the type argument, and the size mask is materialized differently
unsigned char WpaTDRestrictAlignment(unsigned char alignment, TupleType type)
{
    if (alignment == 0xff || alignment == encodeAlignment(64) ||
        ((type.bits & 0xfff) && (1i64 << (unsigned char)(alignment - 1)) > (int)(type.bits & 0xfff))) {
        int size = type.bits & 0xfff;
        unsigned char limit = size ? encodeAlignment(size * 2 - 1) : encodeAlignment(8);
        alignment = MscRestrictAlign(type, limit);
    }
    return alignment;
}

// @ 0x10079c20 forced 0,1,17,2,3,4,11,12,13,14,15,16/5,6,7,8,9,10; speed off
void WpaTDAddAlignToIndir(tagFUNC *func, Tuple *, Tuple *indir)
{
    if (!indir->src || indir->src->kind != 2 || indir->dst)
        return;
    unsigned char source;
    if (!WpaTDLeafHasMemRefAlignInfo(indir->src, &source))
        return;
    unsigned char alignment;
    if (indir->field_38) {
        unsigned char bytes = WpaTDConvertIntValToAlign(indir->field_38);
        if (!bytes)
            return;
        unsigned char limit = encodeAlignment(bytes);
        alignment = source <= limit ? source : limit;
    } else {
        alignment = source;
    }
    alignment = WpaTDRestrictAlignment(alignment, indir->type);
    unsigned char &current = (unsigned char &)indir->field_3c;
    if (alignment > current) {
        if (NoCodeGenPass.value) {
            tagCALLGRAPHNODE *node = func->symbol->node;
            if (node)
                node->flags |= 2;
        } else {
            current = alignment;
        }
    }
}
