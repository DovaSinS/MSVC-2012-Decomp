#include "lur.h"

void __fastcall LurInsertTreeForSrc(Tuple *t, Tuple *src);

// @ 0x1019c600 exact
void __fastcall LurInsertTree(Tuple *t)
{
    for (Tuple *src = t->src; src; src = src->next)
        LurInsertTreeForSrc(t, src);
}
