// Find the best induction variable for a use in a loop.
#include "globopt.h"

struct tagLOOP;

struct _induct {
    tagSYM *sym;                                // +0
    char pad_4[0xc];
    _induct *next;                              // +0x10
};

_induct *__fastcall LoptFindNextIV(tagLOOP *loop, _induct *prev, tagSYM *sym,
                                   Tuple **probe, TupleType type, int a5, int a6);

// @ 0x1015b320 open schedule: the original passes the incoming symbol as the induct predecessor in ebx and writes the chain link into the previous node; this build passes zero on the first call and keeps the link in a different register, so the call setup and block order differ
_induct *LoptFindBestIV(tagSYM *sym, Tuple *t, tagLOOP *loop, TupleType type, int a5, int a6)
{
    Tuple *probe = t;
    _induct *best = LoptFindNextIV(loop, 0, sym, &probe, type, a5, a6);
    if (!best)
        return 0;
    _induct *cur = best;
    for (;;) {
        _induct *next = LoptFindNextIV(loop, cur, sym, &probe, type, a5, a6);
        if (!next)
            break;
        cur->next = next;
        cur = next;
    }
    return best;
}
