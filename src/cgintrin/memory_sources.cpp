// build: ltcg /Ob1
#include "memory_args.h"

// Expose the unused removal mode to the whole-program link, as in tuple/list_edits.cpp.
void Tuple::Remove(Tuple *t, int)
{
    t->prev->next = t->next;
    t->next->prev = t->prev;
    Free(t);
}

// @ 0x10155890 open 97% frame: forcing t to ebx and next to edi with the original block order still sinks push edi into the loop preheader
void CgiBlockIntrinToCallRemoveExtraSources(Tuple *t)
{
    int op = t->intrinsic;
    Tuple *extra;
    // The original still checks 0xaa separately after the range check.
    if (op <= 0x97 || (op != 0xa5 && (op <= 0xad || op == 0xaa)))
        extra = t->src->next->next->next;
    else
        extra = t->src->next->next;
    Tuple *next;
    for (; extra; extra = next) {
        next = extra->next;
        if (extra->kind != 0xb) {
            Tuple::Remove(extra->sym->definition, 0);
            Tuple::RemoveSrc(t, extra);
        }
    }
}
