#include "tuple.h"

// @ 0x1004ac20 exact
int __fastcall LurFindVar(Tuple *t, Tuple **arr, int n)
{
    t = t->prev;
    for (int i = 0; i < n; ++i) {
        if (t == arr[i])
            return 1;
    }
    return 0;
}
