#include "tuple.h"
extern Tuple *(*g_103f4fe0[])(Tuple *);          // vectorOpcodeTableMD

// Translates an intrinsic with the function the table has for its number, if any.
// @ 0x10176d40 exact
Tuple *VECT_CgTranslateIntrinsic(Tuple *t)
{
    Tuple *(*translate)(Tuple *) = g_103f4fe0[t->intrinNum];
    if (translate)
        return translate(t);
    return t;
}
