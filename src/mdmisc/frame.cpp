#include "sym.h"

struct tagFUNC {
    char field_0[0x58];
    unsigned long frameReg;
    char field_5c[0x18];
    tagSYM *frameSym;
    int field_78;
    tagSYM *stackSym;
    char field_80[0x68];
    unsigned flags;
};

// @ 0x101917e0 forced 0,1,2,3,5,6,7,4
int MdmIsOneOfFrameRegs(tagFUNC *func, unsigned long reg)
{
    return reg == func->frameReg || reg == func->frameSym->field_20 ||
           reg == func->stackSym->field_20 || ((func->flags & 0x4000000) && reg == 6);
}
