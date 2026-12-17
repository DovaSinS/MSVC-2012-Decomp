// Setting the symbol a register holds, and finding it again.
#include "regasg.h"

// @ 0x101e3000 exact
tagSYM *__fastcall RegAssigned(unsigned long reg, tagSYM *sym)
{
    tls_0.regmap[reg] = sym;
    RegAllocate(reg);
    tls_0.temp[reg].field_3c = 0x1000000;
    return (tagSYM *)&tls_0.temp[reg];
}

// Walk the order in which registers are handed out; the table starts at address zero in this old code.
// @ 0x101e39e0 exact
tagSYM *__fastcall RegFindAssignedReg(tagSYM *sym)
{
    unsigned *order = (unsigned *)0;
    unsigned reg = *order;
    for (;;) {
        if (!reg)
            break;
        ++order;
        if (tls_0.regmap[reg] == sym)
            return (tagSYM *)((char *)tls_0.temp + reg * 0x64);
        reg = *order;
    }
    return (tagSYM *)tls_0.temp;
}
