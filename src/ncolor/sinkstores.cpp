// Moving stores sink in the tuple stream: for each entry on the DDS sink list, if the tuple is not used
// or defined in either half of the range it is unlinked and put after the sink point.
#include "fleet/tuple_s003.h"

struct DdsListNode {
    DdsListNode *next;                          // 0
    Tuple *tuple;                               // 4
    Tuple *where;                               // 8
    Tuple *first;                               // 0xc
    Tuple *end;                                 // 0x10
};

extern __declspec(thread) DdsListNode *tls_f6cc;

Tuple *__fastcall ItfUseOrDefInRange(Tuple *first, Tuple *end, Tuple *probe);

// @ 0x1019dc60 open other: the original takes the thread block through add eax,8 before reading tls_f6cc (the build
// other: folds the adjustment into the load), and the profiled build places the list advance and the two calls' exits
// other: in a different block order (it tests the first call before advancing, the build after).
void __fastcall NColSinkStores()
{
    for (DdsListNode *d = tls_f6cc; d; d = d->next) {
        Tuple *t = d->tuple;
        if (ItfUseOrDefInRange(d->first, t->prev, t->dst))
            continue;
        if (ItfUseOrDefInRange(t->next, d->end, t->dst))
            continue;
        Tuple::Unlink(t);
        Tuple::InsertAfter(d->where, t);
    }
}
