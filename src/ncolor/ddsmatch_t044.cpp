// Recognising the Y-shaped DDS pattern: a copy of a register from a kind-6 or kind-2 source, first
// checking whether the refetch avoider accepts it, then testing the source/destination shapes again.
#include "fleet/tuple_s003.h"

int __fastcall MscIsTupCopy(Tuple *t, int n);
char __fastcall MscAvoidGlobalRefetching(Tuple *t);

// @ 0x1017ad80 open other: the original calls MscIsTupCopy with only ecx set, relying on a second argument the
// other: caller left in edx; the source has to pass an explicit zero, which costs a xor edx,edx before each call.
// other: The profiled build also places the MscAvoidGlobalRefetching block after the returns.
int __fastcall NColDdsMatchPatternY(Tuple *t)
{
    if (MscIsTupCopy(t, 0) && t->dst->kind == KIND_REG &&
        (t->src->kind == 6 || t->src->kind == 2)) {
        if (MscAvoidGlobalRefetching(t))
            return 0;
    }
    int found = 0;
    if (MscIsTupCopy(t, 0) && t->dst->kind == KIND_REG &&
        (t->src->kind == 6 || t->src->kind == 2)) {
        if (t->src->kind == 2 && t->dst->next == 0)
            found = 1;
    }
    return found;
}
