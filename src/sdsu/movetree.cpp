#include "tuple.h"
Tuple *SduMoveExpr(Tuple *t);

// Moves a whole expression tree in front of `where`.
// @ 0x10159580 exact
void SduMoveTreeBefore(Tuple *where, Tuple *t)
{
    Tuple::Unlink(t);
    Tuple::InsertBefore(where, t);
    SduMoveExpr(t);
}

// Moves a whole expression tree behind `where`.
// @ 0x101b41f0 exact
void SduMoveTreeAfter(Tuple *where, Tuple *t)
{
    Tuple::Unlink(t);
    Tuple::InsertAfter(where, t);
    SduMoveExpr(t);
}
