// Which operands the value hashing looks at.
#include "tuple.h"

// What an operand leaf holds at +0x1c.
struct HshLeaf {
    char pad_0[0x1c];
    unsigned flags_1c;                            // bit 7: not to be hashed
};

// @ 0x100a5780 forced 0,2,3,4,1,5,6,7
Tuple *HshOperand(Tuple *t)
{
    if (!t)
        return 0;
    if (t->kind <= 2) {
        if (((HshLeaf *)t)->flags_1c & 0x80)
            return 0;
    } else if (t->kind > 8)
        return 0;
    return t;
}
