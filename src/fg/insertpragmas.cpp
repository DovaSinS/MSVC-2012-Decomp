// Inserting the start and end pragmas around a flow graph.
#include "fleet/flowblocks_t192.h"

// @ 0x100979b0 exact
void __fastcall FgInsertPragmas(tagFUNC *func)
{
    Tuple *label = Tuple::FindNext(func->graph->first->marker, 0x17);
    Tuple::InsertAfter(label, Tuple::MakePragma(0x595));

    Tuple *prev = Tuple::FindPrev(func->graph->last->last, 0x18);
    Tuple::InsertBefore(prev, Tuple::MakePragma(0x597));
}
