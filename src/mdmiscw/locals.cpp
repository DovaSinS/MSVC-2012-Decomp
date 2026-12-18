#include "stacklocals.h"

// @ 0x101b0250 forced 0,3,1,2
void WvmFreeLocal(tagSYMBOL *sym)
{
    if (sym->IsAutomatic())
        sym->flags &= ~0x800u;
}
