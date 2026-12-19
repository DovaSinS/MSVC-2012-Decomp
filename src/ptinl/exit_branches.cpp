// build: ltcg /Ob1
#include "flowblocks.h"

int InlIsNormalCall(Tuple *);

// As in tuple/list_edits.cpp, LTCG drops Remove's unused second argument.
void Tuple::Remove(Tuple *t, int)
{
    t->prev->next = t->next;
    t->next->prev = t->prev;
    Free(t);
}

// @ 0x1017fe40 forced 0,1,2,7,8,3,4,6,5
int PtInlRemoveExitGotos(tagFUNC *func)
{
    Tuple *end = func->graph->last->last;
    int changed = 0;
    Tuple *next;
    for (Tuple *t = func->graph->first->marker->next; t != end; t = next) {
        next = t->next;
        if (t->opcode == 0x54e && t->prev->kind == 0xe && InlIsNormalCall(t->prev)) {
            changed = 1;
            Tuple::Remove(t, 0);
        }
    }
    return changed;
}
