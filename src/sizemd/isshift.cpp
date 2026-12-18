#include "tuple.h"

// 1 for the three shift opcodes.
// @ 0x101430c0 exact
int SmdOpcodeIsShift(Tuple *t)
{
    switch (t->opcode) {
    case 0x21a:
    case 0x288:
    case 0x28a:
        return 1;
    }
    return 0;
}
