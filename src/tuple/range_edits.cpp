// build: ltcg /Ob1
#include "operand_lists.h"

// @ 0x1004b660 open 96% inline: CopyOneUnique ignores its second argument in the original; both calls here clear edx
Tuple *Tuple::CopyUniqueTupleList(Tuple *list, Tuple **last)
{
    Tuple *head = CopyOneUnique(list, 0);
    Tuple *tail = head;
    for (list = list->next; list; list = list->next) {
        Tuple *copy = CopyOneUnique(list, 0);
        tail->next = copy;
        copy->prev = tail;
        tail = tail->next;
    }
    if (last)
        *last = tail;
    return head;
}

// Keep Remove visible to LTCG so it can discard the unused second argument.
void Tuple::Remove(Tuple *t, int)
{
    t->prev->next = t->next;
    t->next->prev = t->prev;
    Free(t);
}

// @ 0x10086fc0 open 93% frame: missing local word and esi saved only after the empty range check
void Tuple::RemoveRange(Tuple *first, Tuple *end)
{
    while (first != end) {
        Tuple *next = first->next;
        switch (first->kind) {
        case 0x11: RemoveBranch(first); break;
        case 0x13: RemoveSwitch(first); break;
        case 0x19: break; // Keep block headers.
        case 0x1a: RemoveLabel(first); break;
        default: Remove(first, 0); break;
        }
        first = next;
    }
}
