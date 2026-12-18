// The value an induction variable starts from, from a loop's initialisation info.
#include "tuple.h"

struct tagLOOP;

Tuple *__fastcall LoptGetInitInfo(Tuple *t, tagLOOP *loop);
Tuple *__fastcall LoptGetInitValue(Tuple *t, tagLOOP *loop);

// @ 0x10158e50 open frame: the original reserves four bytes with push ecx at entry, restores ecx before ret, and calls LoptGetInitValue before that epilogue; the build saves only esi/edi and tail-jumps. No source shape or /O or ltcg setting kept the frame.
Tuple *__fastcall LoptGetIVInitialValue(Tuple *t, tagLOOP *loop)
{
    Tuple *init = LoptGetInitInfo(t, loop);
    if (!init)
        init = LoptGetInitValue(t, loop);
    return init;
}
