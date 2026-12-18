// Sorting the arcs leaving a block that has a case list.
#include "fleet/flowblocks_t192.h"

void __fastcall FgDeleteArcBlks(tagBLOCK *, tagBLOCK *, tagFUNC *);
tagARC *__fastcall FgAddArc(tagFUNC *, tagBLOCK *, tagBLOCK *);
void __fastcall FgCaseArcs(tagFUNC *, tagBLOCK *, Tuple *);

// @ 0x10108b20 open layout: loop rotation and branch polarity differ; the build also sinks push edi past the null test
void __fastcall FgSortFlow(tagFUNC *func)
{
    tagBLOCK *b = func->graph->first;
    if (!b)
        return;
    for (;;) {
        Tuple *t = (Tuple *)b->last->prev;
        if (t->kind == 0x13 && (t->field_50 & 1)) {
            FgDeleteArcBlks(b, (tagBLOCK *)((Tuple *)t->condSetterList)->field_28, func);
            FgAddArc(func, b, (tagBLOCK *)((Tuple *)t->condSetterList)->field_28);
            FgCaseArcs(func, b, (Tuple *)t->field_40);
        }
        b = b->next;
        if (!b)
            return;
    }
}
