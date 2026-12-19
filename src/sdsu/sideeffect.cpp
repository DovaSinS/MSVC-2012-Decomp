#include "tuple.h"
int SduTreeQuerySideEffect2(Tuple *t);

// 1 when the tree, or a tuple in it, has a side effect.
// @ 0x100b9d20 forced 0,2,1,3
int SduTreeQuerySideEffect(Tuple *t)
{
    if (Tuple::QuerySideEffectHelper(t, 1))
        return 1;
    return SduTreeQuerySideEffect2(t);
}
