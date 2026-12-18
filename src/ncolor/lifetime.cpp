// Lifetime ranges: the def/use positions of a value.
#include "fleet/ncolor_s003.h"

struct tagNCOLLIFETIME {
    int field_0;
    int field_4;
    int field_8;
    int field_c;
    int field_10;
    NCOLUSE *defUse;                                // 0x14
    NCOLUSE *lastUse;                               // 0x18
};

// Does the single use immediately follow the single def?
// @ 0x10222550 open schedule: the original subtracts the use position from the def position, then adds 1
int NColSDSULife(tagNCOLLIFETIME *life)
{
    NCOLUSE *use = life->lastUse;
    if (!use || use->next)
        return 0;
    NCOLUSE *def = life->defUse;
    if (!def || def->next)
        return 0;
    return def->position - use->position + 1 == 0;
}
