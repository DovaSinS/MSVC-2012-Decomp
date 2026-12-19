#include "tuple.h"

// All calls in the linked image leave the tail to be found here.
// @ 0x101acd70 open schedule: the compiler loads list->next before the loop instead of reading it at the shared loop head
void Tuple::InsertListBefore(Tuple *where, Tuple *list, Tuple *)
{
    Tuple *tail = list;
    while (Tuple *next = tail->next)
        tail = next;
    Tuple *before = where->prev;
    tail->next = where;
    where->prev = tail;
    list->prev = before;
    before->next = list;
}

// @ 0x100bd910 open schedule: the build hoists the first next load and puts the empty-suffix return after the splice
void Tuple::InsertListAfter(Tuple *where, Tuple *list, Tuple *tail)
{
    Tuple *after = where->next;
    where->next = list;
    list->prev = where;
    if (!after)
        return;
    if (!tail) {
        tail = list;
        while (Tuple *next = tail->next)
            tail = next;
    }
    tail->next = after;
    after->prev = tail;
}
