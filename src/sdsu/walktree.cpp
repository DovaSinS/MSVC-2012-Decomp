#include "tuple.h"
int SduWalkTree2(Tuple *t, unsigned char (*visit)(Tuple *, int *), int *result);

// Walks an expression tree with a callback. -1 when the walk was cut short.
// @ 0x101ae2c0 exact
int SduWalkTree(Tuple *t, unsigned char (*visit)(Tuple *, int *))
{
    int result;
    if (!SduWalkTree2(t, visit, &result))
        return -1;
    return result;
}
