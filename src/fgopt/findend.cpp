#include "tuple.h"

// @ 0x100b6190 forced 0,1,2,4,5,6,7,9,10,8~,3,11,12
Tuple *__fastcall FgDagFindEndTuple(Tuple *t, Tuple *end)
{
    Tuple *result = nullptr;
    for (int i = 0; i < 30; ++i) {
        t = t->next;
        result = t;
        unsigned char k = t->kind;
        if (k == 0x1a) { result = t->prev; break; }
        if (k == 0x16 && t->opcode != 0x59e) { result = t->prev; break; }
        if (t == end) { result = t->prev; break; }
        if (k == 0x18 || k == 0x19) { result = t->prev; break; }
        if (k == 0x11 && (t->flags & 8)) { result = t->prev; break; }
    }
    return result;
}
