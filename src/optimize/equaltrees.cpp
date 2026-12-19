#include "tuple.h"
int SduTreeQuerySideEffect(Tuple *t);

// 1 when two trees compute the same value and evaluating one has no side effect.
// @ 0x10170b80 forced 0,3,4,1,2
int OptAreEqualTrees(Tuple *a, Tuple *b)
{
    return !Tuple::CmpInstrs(a, b) && !SduTreeQuerySideEffect(a);
}
