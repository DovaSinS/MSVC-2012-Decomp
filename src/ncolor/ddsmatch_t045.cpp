// Recognising the copy patterns the dead-store scanner looks for.
#include "fleet/tuple_s003.h"

extern "C" int MscIsTupCopy(Tuple *);
extern "C" int MscAvoidGlobalRefetching(Tuple *);

// @ 0x1017adf0 open regalloc: the pattern tests are right but the build uses movsx where the original uses byte compares
int NColDdsMatchPatternX(Tuple *a, Tuple *b)
{
    if (!MscIsTupCopy(a))
        return 0;
    if (a->dst->kind != 1)
        return 0;
    unsigned char k = a->src->kind;
    if (k != 6 && k != 2) {
        if (!b || !MscIsTupCopy(b))
            return 0;
        if (b->src->kind != 1)
            return 0;
        if (!MscAvoidGlobalRefetching(b))
            return 0;
    }
    if (!b)
        return 0;
    unsigned char bk = b->dst->kind;
    if (bk != 2 && bk != 6)
        return 0;
    if (b->dst->kind != 2)
        return 0;
    if (!b->dst->field_24)
        return 0;
    if (a->src->field_28 != b->dst->field_28)
        return 0;
    return a->src->field_24 >= b->dst->field_24;
}
