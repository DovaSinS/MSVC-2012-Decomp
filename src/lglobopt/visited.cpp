// Clearing the visited marks of a function's code.
#include "tuple.h"

struct tagFUNCBODY { char pad_0[0x1c]; Tuple *first; };
struct tagFUNC { int field_0[2]; tagFUNCBODY **body; };

// @ 0x1007c500 exact
void LgoClearCodeVisited(tagFUNC *func)
{
    for (Tuple *t = (*func->body)->first; t; t = t->next)
        *(unsigned char *)&t->field_24 = 0;
}
