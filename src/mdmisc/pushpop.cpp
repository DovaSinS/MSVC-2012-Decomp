// Machine-dependent push and pop of a register.
#include "tuple.h"

Tuple *LoMakePopReg(int reg, Tuple *where);
Tuple *LoMakePushReg(int reg, Tuple *where);
unsigned long MapOpcode(unsigned long opcode);

// @ 0x101ac370 exact
Tuple *MdmMakePopReg(int reg, Tuple *where)
{
    Tuple *t = LoMakePopReg(reg, where);
    t->opcode = MapOpcode(0x80);
    return t;
}

// @ 0x101ac390 exact
Tuple *MdmMakePushReg(int reg, Tuple *where)
{
    Tuple *t = LoMakePushReg(reg, where);
    t->opcode = MapOpcode(0x81);
    return t;
}
