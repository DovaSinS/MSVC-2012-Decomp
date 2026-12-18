// Miscellaneous lister free functions.
#include "fleet/list_s050.h"

// @ 0x101d0900 open regalloc: the original keeps ecx across SSGetClosedListerBuffer; mine keeps sym in esi
void LiSpillBuffer(tagSYMBOL *sym)
{
    if (sym->kind != 4) return;
    if (!(sym->flags & 0x8000)) return;
    LISTER_BUFFER *b = SSGetClosedListerBuffer(sym);
    if (!b) return;
    b = SSGetClosedListerBuffer(sym);
    b->Spill();
}
