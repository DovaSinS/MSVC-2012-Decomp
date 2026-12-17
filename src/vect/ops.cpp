// Small vectoriser helpers.
#include "vect.h"

// The operation width in bits, or `width` rescaled from the loop's natural width.
// @ 0x101eab20 exact
int __fastcall VECT_GetOperationWidth(Tuple *t, unsigned width, int scale)
{
    unsigned natural = ((VectInfo *)t->field_3c)->field_a0 & 0xfff;
    if (natural != width)
        return width * scale / natural;
    return scale;
}
