#include "decls.h"

// @ 0x1008b350 open  layout: the instruction stream is the same length and the same instructions, but the compiler puts the early-return and advance blocks in a different order and reverses the entry test, so the block-pair walk cannot line them up
int __fastcall LurIsLinearIv(tagLOOP *loop, tagSYM *sym, __int64 *out)
{
    if (!(sym->flags_3a & 1))
        return 0;
    tagLUR *lur = loop->lur;
    StrideEntry *e;
    if (lur->field_48 && sym->field_c != ((LinearCheck *)lur->field_48)->field_24->field_c) {
        e = (StrideEntry *)loop->field_44;
        if (!e)
            return 0;
    } else {
        e = (StrideEntry *)lur->field_44;
    }
    for (;;) {
        if (sym->field_c == ((LinearCheck *)*((void **)e))->field_24->field_c)
            break;
        e = e->next;
        if (!e)
            return 0;
    }
    *out = *(__int64 *)((char *)e->field_4 + 0x28);
    return 1;
}
