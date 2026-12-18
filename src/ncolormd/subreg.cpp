// A physical register's narrower sub-register.
#include "tuple.h"
#include "sym.h"

tagSYM *__fastcall RegGetSubReg(tagSYM *, int, int);

// @ 0x100c67f0 forced 0,2,3,1
tagSYM *__fastcall NColMdGetSubreg(Tuple *t, tagSYM *a, tagSYM *b)
{
    if (((unsigned short)b->field_0.bits & 0xfff) == 1)
        return b;
    tagSYM *reg = t->sym;
    unsigned wide = reg->field_28 * 8;
    return RegGetSubReg(b, (*(unsigned short *)((char *)t + 0x10) & 0xfff) * 8, wide);
}
