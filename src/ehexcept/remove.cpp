// build: ltcg /Ob1
#include "flowblocks.h"

// Keep the list edit visible so the unused second argument drops out.
void Tuple::Remove(Tuple *t, int)
{
    t->prev->next = t->next;
    t->next->prev = t->prev;
    Free(t);
}

// @ 0x10191530 open frame: forcing 0,1,2,4,5,6,3 leaves esi saved only inside the nonempty range
void EhRemoveTuples(tagFUNC *func, unsigned long)
{
    Tuple *end = func->graph->last->last;
    for (Tuple *t = func->graph->first->marker->next; t != end; ) {
        Tuple *next = t->next;
        if (t->opcode == 0x54e)
            Tuple::Remove(t, 0);
        t = next;
    }
}
