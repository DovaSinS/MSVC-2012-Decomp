// The condition code a compare instruction produces.
#include "peeps.h"

// @ 0x10081320 open other: the two 16-entry jump tables of the original could not be read from the public data; a plain switch builds its own tables and the case-to-value assignment is not confirmed.
unsigned char __fastcall CCPTupCondcode(Tuple *t)
{
    unsigned long op = (unsigned long)t->opcode;
    if (op > 0x100) {
        if (op > 0x546) {
            if (op == 0x552)
                return t->field_3c;
            return 0;
        }
        if (op == 0x546)
            return t->condition & 0x1f;
        switch (op - 0x276) {
        case 0:  return 1;
        case 1:  return 0xb;
        case 2:  return 3;
        case 3:  return 4;
        case 4:  return 9;
        case 5:  return 7;
        case 6:  return 8;
        case 7:  return 0xa;
        case 8:  return 6;
        case 9:  return 5;
        case 10: return 0xc;
        case 11: return 0;
        case 12: return 0xd;
        case 13: return 0xe;
        case 14: return 0xf;
        case 15: return 0x10;
        default: return 0;
        }
    }
    if (op < 0xff) {
        switch (op - 0x22) {
        case 0:  return 2;
        case 1:  return 1;
        case 2:  return 0xb;
        case 3:  return 3;
        case 4:  return 4;
        case 5:  return 9;
        case 6:  return 7;
        case 7:  return 8;
        case 8:  return 0xa;
        case 9:  return 6;
        case 10: return 5;
        case 11: return 0xc;
        case 12: return 0;
        case 13: return 0xd;
        case 14: return 0xe;
        case 15: return 0xf;
        default: return 0;
        }
    }
    return t->condition & 0x1f;
}
