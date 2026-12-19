// The value an induction variable starts from, from a loop's initialisation info.
#include "tuple.h"

struct tagLOOP;

Tuple *__fastcall LoptGetInitInfo(Tuple *t, tagLOOP *loop);
Tuple *__fastcall LoptGetInitValue(Tuple *t, tagLOOP *loop);

// @ 0x10158e50 forced frame align pad
Tuple *__fastcall LoptGetIVInitialValue(Tuple *t, tagLOOP *loop)
{
    Tuple *init = LoptGetInitInfo(t, loop);
    if (!init)
        init = LoptGetInitValue(t, loop);
    return init;
}
