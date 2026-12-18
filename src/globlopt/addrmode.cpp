// Keeping the uses of an address mode up to date.
#include "tuple.h"

struct tagSYM;
void GoptReplaceUse(tagSYM *sym, Tuple *from, Tuple *to);

// @ 0x1019fe30 exact
void LoptUpdateUseInAddressMode(Tuple *from, Tuple *to, Tuple *leaf)
{
    if (leaf && leaf->kind == 2)
        GoptReplaceUse((tagSYM *)leaf->field_24, from, to);
}
