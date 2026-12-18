// Rotate-opcode selection of the loop unroller (lur.obj).
#include "lur.h"

// @ 0x1019bbc0 forced 0,1,2,4,3,6,7/5
unsigned short __fastcall LurGetRotateOpcode(int kind, int neg)
{
    switch (kind) {
    case 1: return neg ? 0x5f7 : 0x5f5;
    case 2: return neg ? 0x5f8 : 0x5f6;
    case 4: return neg ? 0x9f : 0xa0;
    default: return neg ? 0x32d : 0x32e;
    }
}
